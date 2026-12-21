"""Build the standalone Pages directory with Python 3.9+ and Node.js."""
import json
import re
import shutil
import subprocess
import sys
from pathlib import Path
from navigation import build_navigation
from library import competition_code
from lab import build_lab
from zipfile import ZipFile, ZIP_DEFLATED

ROOT = Path(__file__).resolve().parents[1]
out = ROOT / 'dist'
topics = ROOT / 'topics'
comb = topics / 'comb'
if not (comb / 'node_modules').exists():
    subprocess.run(['npm', 'ci'], cwd=comb, check=True)
subprocess.run(['npm', 'run', 'build'], cwd=comb, check=True)
if out.exists():
    shutil.rmtree(out)
shutil.copytree(ROOT / 'web', out)
(out / '.nojekyll').touch()

# The offline graph catalogue and the unified reader share the same KM demo.
graph_web = topics/'graph/web'
shutil.copyfile(graph_web/'km.css',out/'km.css')
reader = out/'reader.js'
reader.write_text(reader.read_text().replace('/*km.js*/',(graph_web/'km.js').read_text()))

def copy(src, dst):
    if src.is_dir():
        shutil.copytree(src, dst, dirs_exist_ok=True, ignore=shutil.ignore_patterns('.*','__pycache__'))
    else:
        shutil.copy2(src, dst)

for folder in ['css','js','index.html','article']:
    (out/'lab').mkdir(exist_ok=True)
    copy(ROOT/'playground'/folder,out/'lab'/folder)
build_lab(out)
tabs = out/'lab/js/app.js'
tabs.write_text(tabs.read_text().replace('if (savedTab) {',"""var tab = location.hash.slice(1);
    window.addEventListener('hashchange', function () {
      const next = location.hash.slice(1);
      if (Array.from(buttons).some(b => b.dataset.tab === next)) setActiveTab(next);
    });
    if (tab && Array.from(buttons).some(b => b.dataset.tab === tab)) savedTab = tab;
    if (savedTab) {"""))

geo = topics/'geometry'
notes = {}
for line in (geo/'MODULES.md').read_text().splitlines():
    cells = [c.strip().replace('`','') for c in line.split('|')[1:-1]]
    if cells and re.fullmatch('[a-z0-9_]+', cells[0]):
        notes.setdefault(cells[0],[]).append(' · '.join(cells[1:]))
catalog = []
with ZipFile(out/'templates.zip','w',ZIP_DEFLATED) as archive:
    archive.write(ROOT/'snippets/main.cpp','main.cpp')
    for key in 'ds graph dp string number comb greedy game geometry'.split():
        root = topics/key
        target = out/key
        target.mkdir(exist_ok=True)
        if key in ['ds','graph','comb']:
            copy(root/('dist' if key=='comb' else 'docs'),target)
        elif key!='geometry':
            for item in root.iterdir():
                if item.name in ['web','vendor','styles','assets','js','cpp','modules','examples','snippets'] or item.suffix in ['.js','.css','.html','.zip']:
                    copy(item,target/item.name)
        for sub in ['tests','verify','include','tools','examples']:
            if key in ['graph','ds','string'] and (root/sub).is_dir():
                copy(root/sub,target/sub)
        folder = {'game':'cpp','geometry':'geometry'}.get(key,'snippets')
        base = root/folder
        copy(base,target/folder)
        for license in root.glob('LICENSE*'):
            copy(license,target/license.name)
            archive.write(license,key+'/'+license.name)
        for src in sorted(base.rglob('*.hpp')):
            name = src.relative_to(base).as_posix()
            text = src.read_text()
            snippet = (root/'include'/name).read_text() if key=='comb' else text
            archive.writestr(key+'/'+name,competition_code(snippet))
            description = next((s.strip()[2:].strip() for s in text.splitlines()[:30] if s.strip().startswith('//') and re.search('[一-龥]',s)), '')
            symbols = re.findall(r'\b(?:struct|class|using)\s+([A-Za-z_]\w{2,})',text)
            catalog.append([key,name,description,' '.join(sorted(set(symbols))),folder])
        if key=='geometry':
            for path in [*base.glob('*.hpp'), *root.glob('examples/*.cpp'), *root.glob('verify/codeforces/*.cpp')]:
                code = subprocess.check_output([sys.executable,root/'tools/expand.py',path],text=True)
                (target/path.name).write_text(code)
            copy(root/'MODULES.md',target/'MODULES.md')

# Keep the published site independent of the old Pages URLs.
for path in out.rglob('*'):
    if path.suffix not in ['.html','.js'] or 'article' in path.parts:
        continue
    original = path.read_text()
    text = re.sub(r'https://darrenhp.github.io/cp_(dp|graph|ds|game|greedy|string|comb|geometry)/',r'../\1/',original)
    text = re.sub(r'https://github.com/darrenhp/cp_(dp|graph|ds|game|greedy|string|comb|geometry)/(?:blob|tree)/main/',r'../\1/',text)
    text = re.sub(r'https://github.com/darrenhp/cp_(dp|graph|ds|game|greedy|string|comb|geometry)(?=["\'])',r'../\1/',text)
    if path==out/'dp/web/app.js':
        text = text.replace('https://github.com/darrenhp/cp_', '../').replace('"/blob/main/"','"/"')
    text = text.replace('https://github.com/darrenhp/cp_graph/releases/latest','../templates.zip')
    if path==out/'dp/web/data.js':
        text=text.replace('ds/doubling|','ds/binary_lifting|').replace('ds/fenwick_monoid|','ds/fenwick|')
    if original!=text:
        path.write_text(text)
(out/'catalog.js').write_text('const catalog='+json.dumps(catalog,ensure_ascii=False)+';\n')
(out/'geometry/notes.js').write_text('const notes='+json.dumps(notes,ensure_ascii=False)+';\n')
print(len(catalog),'headers')

# Preserve the same numeric lesson IDs as the DP reader.
dp = out/'dp/web'
data = '\n'.join((dp/file).read_text() for file in ['data.js','training.js'])
lessons = subprocess.check_output(['node','-'],input=data+"""
console.log(JSON.stringify([basic,advanced,training].join('\\n').split('\\n').map(line=>{
  const [key,title,cost,lead,idea,note,source='',task='']=line.split('|');
  return [key,title,cost,lead,idea,note,source,task,usage[source]||''];
})));
""",text=True)
for key, name, _, _, folder in catalog:
    assert (out/key/folder/name).is_file()
    if key=='geometry':
        assert (out/key/name).is_file()
for key in ['dp','string']:
    (out/key/'snippets/index.html').write_text(f'<meta charset="utf-8"><meta http-equiv="refresh" content="0;url=../../?topic={key}#templates">')

(out/'number/index.html').write_text('<meta charset="utf-8"><meta http-equiv="refresh" content="0;url=../#/number">')
build_navigation(out, topics, json.loads(lessons), catalog, notes)
