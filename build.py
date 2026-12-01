# Builds index.html from src/template.html.
# Version number comes from the file VERSION and is shown behind the title.
# Inserts the goal list, the wasm solver, ALL languages found in lang/ and ALL sounds in sound/.
# A language = lang/<id>.json (code, name, strings) + optional lang/<id>.png (flag, 48x32 px).
import base64, glob, json, os

goals = [l for l in open('solver/tools/goals.txt').read().split('\n')[1:] if len(l) == 38][:16]
wasm = base64.b64encode(open('solver/wasm/beam.wasm', 'rb').read()).decode()

langs = []
FIRST = ['de-de', 'en-us']  # shown first in the menu, the rest alphabetical
for path in sorted(glob.glob('lang/*.json'), key=lambda p: (os.path.splitext(os.path.basename(p))[0].lower() not in FIRST, FIRST.index(os.path.splitext(os.path.basename(p))[0].lower()) if os.path.splitext(os.path.basename(p))[0].lower() in FIRST else 0, p)):
    lid = os.path.splitext(os.path.basename(path))[0].lower()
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

version = open('VERSION', encoding='utf-8').read().strip()
lj = json.dumps(langs, ensure_ascii=False).replace('</', '<\\/')
t = open('src/template.html', encoding='utf-8').read()
out = t.replace('__GOALS__', json.dumps(goals)).replace('__WASM__', wasm).replace('__LANGS__', lj).replace('__SOUNDS__', json.dumps(sounds)).replace('__VERSION__', version)
open('index.html', 'w', encoding='utf-8').write(out)
print('index.html written')
