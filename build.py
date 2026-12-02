# Builds index.html from src/template.html.
# Version number comes from the file VERSION and is shown behind the title.
# Inserts the goal list, the wasm solver, ALL languages found in lang/ and ALL sounds in sound/.
# A language = lang/<id>.json (code, name, strings) + optional lang/<id>.png (flag, 48x32 px).
import base64, glob, json, os

goals = [l for l in open('solver/tools/goals.txt').read().split('\n')[1:] if len(l) == 38][:16]
wasm = base64.b64encode(open('solver/wasm/beam.wasm', 'rb').read()).decode()

langs = []
order = []
if os.path.exists('lang/order.txt'):
    order = [l.strip().lower() for l in open('lang/order.txt', encoding='utf-8') if l.strip() and not l.startswith('#')]
paths = {os.path.splitext(os.path.basename(p))[0].lower(): p for p in glob.glob('lang/*.json')}
ids = [i for i in order if i in paths] + sorted(i for i in paths if i not in order)
for lid in ids:
    path = paths[lid]
    data = json.load(open(path, encoding='utf-8'))
    flag = ''
    png = os.path.join('lang', lid + '.png')
    if os.path.exists(png):
        flag = 'data:image/png;base64,' + base64.b64encode(open(png, 'rb').read()).decode()
    langs.append({'id': lid, 'code': data.get('code', lid[:2].upper()), 'name': data.get('name', lid),
                  'flag': flag, 'strings': data.get('strings', {})})
    print('language:', lid, 'flag' if flag else 'no flag')

sounds = []
for path in sorted(glob.glob('sound/*')):
    ext = os.path.splitext(path)[1].lower()
    mime = {'.mp3': 'audio/mpeg', '.wav': 'audio/wav', '.ogg': 'audio/ogg'}.get(ext)
    if mime:
        sounds.append('data:' + mime + ';base64,' + base64.b64encode(open(path, 'rb').read()).decode())
        print('sound:', os.path.basename(path))

font = base64.b64encode(open('fonts/lilita-one-latin-400-normal.woff2', 'rb').read()).decode()
version = open('VERSION', encoding='utf-8').read().strip()
def b64f(p): return base64.b64encode(open(p, 'rb').read()).decode()
icon_svg = 'data:image/svg+xml;base64,' + b64f('icon/favicon.svg')
icon_32 = 'data:image/png;base64,' + b64f('icon/favicon-32.png')
icon_apple = 'data:image/png;base64,' + b64f('icon/apple-touch-icon.png')
lj = json.dumps(langs, ensure_ascii=False).replace('</', '<\\/')
t = open('src/template.html', encoding='utf-8').read()
out = t.replace('__GOALS__', json.dumps(goals)).replace('__WASM__', wasm).replace('__LANGS__', lj).replace('__SOUNDS__', json.dumps(sounds)).replace('__VERSION__', version).replace('__FONT__', font).replace('__ICONSVG__', icon_svg).replace('__ICON32__', icon_32).replace('__ICONAPPLE__', icon_apple)
open('index.html', 'w', encoding='utf-8').write(out)
print('index.html written')
