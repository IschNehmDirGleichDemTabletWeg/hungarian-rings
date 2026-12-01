# Builds index.html from src/template.html.
# Inserts the goal list, the wasm solver and ALL languages found in lang/.
# A language = lang/<id>.json (code, name, strings) + optional lang/<id>.png (flag, 48x32 px).
import base64, glob, json, os

goals = [l for l in open('solver/tools/goals.txt').read().split('\n')[1:] if len(l) == 38][:16]
wasm = base64.b64encode(open('solver/wasm/beam.wasm', 'rb').read()).decode()

langs = []
for path in sorted(glob.glob('lang/*.json')):
    lid = os.path.splitext(os.path.basename(path))[0].lower()
    data = json.load(open(path, encoding='utf-8'))
    flag = ''
    png = os.path.join('lang', lid + '.png')
    if os.path.exists(png):
        flag = 'data:image/png;base64,' + base64.b64encode(open(png, 'rb').read()).decode()
    langs.append({'id': lid, 'code': data.get('code', lid[:2].upper()), 'name': data.get('name', lid),
                  'flag': flag, 'strings': data.get('strings', {})})
    print('language:', lid, 'flag' if flag else 'no flag')

lj = json.dumps(langs, ensure_ascii=False).replace('</', '<\\/')
t = open('src/template.html', encoding='utf-8').read()
out = t.replace('__GOALS__', json.dumps(goals)).replace('__WASM__', wasm).replace('__LANGS__', lj)
open('index.html', 'w', encoding='utf-8').write(out)
print('index.html written')
