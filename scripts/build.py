"""Build the standalone Pages directory with Python 3.9+ and Node.js."""
import json
import re
import shutil
import subprocess
import sys
from pathlib import Path
from navigation import build_navigation
from supplements import ds_catalog
from dependencies import package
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

# 将 KM 演示嵌入算法阅读页。
graph_web = topics/'graph/web'
shutil.copyfile(graph_web/'km.css',out/'km.css')
reader = out/'reader.js'
reader.write_text(reader.read_text().replace('/*km.js*/',(graph_web/'km.js').read_text()))

def copy(src, dst):
    if src.is_dir():
        shutil.copytree(src, dst, dirs_exist_ok=True, ignore=shutil.ignore_patterns('.*','__pycache__'))
    else:
        shutil.copy2(src, dst)

copy(ROOT/'playground/article',out/'lab/article')
build_lab(out)
from content import build_experiments
build_experiments(topics,out)

geo = topics/'geometry'
notes = {}
for line in (geo/'MODULES.md').read_text().splitlines():
    cells = [c.strip().replace('`','') for c in line.split('|')[1:-1]]
    if cells and re.fullmatch('[a-z0-9_]+', cells[0]):
        notes.setdefault(cells[0],[]).append(' · '.join(cells[1:]))
catalog = []
ds_terms = {row['id']: row['search_terms'] for row in ds_catalog(topics)}
with ZipFile(out/'templates.zip','w',ZIP_DEFLATED) as archive:
    archive.write(ROOT/'snippets/main.cpp','main.cpp')
    source = ROOT/'include'
    notices = ROOT/'THIRD_PARTY_NOTICES.md'
    copy(notices,out/notices.name)
    archive.write(notices,notices.name)
    for key in sorted(p.name for p in source.iterdir() if p.is_dir()):
        root = topics/key
        target = out/key
        if key=='game':
            target.mkdir(exist_ok=True)
            copy(root/'vendor',target/'vendor')
            (target/'js').mkdir(exist_ok=True)
            for item in [root/'js/utils.js',*(root/'js').glob('lab-*.js')]:
                copy(item,target/'js'/item.name)
        base = source/key
        folder = 'library'
        for src in sorted(base.rglob('*.hpp')):
            name = src.relative_to(base).as_posix()
            if name.startswith(('modules/','detail/')):
                continue
            text = src.read_text()
            description = next((s.strip()[2:].strip().removeprefix('@brief ') for s in text.splitlines()[:30] if s.strip().startswith('//') and '致谢' not in s and re.search('[一-龥]',s)), '')
            symbols = re.findall(r'\b(?:struct|class|using)\s+([A-Za-z_]\w{2,})',text)
            if key == 'ds':
                symbols.extend(ds_terms.get(src.stem, ()))
            catalog.append([key,name,description,' '.join(sorted(set(symbols))),folder])
        if key=='geometry':
            for path in [*root.glob('examples/*.cpp'), *root.glob('verify/codeforces/*.cpp')]:
                code = subprocess.check_output([sys.executable,root/'tools/expand.py',path],text=True)
                dest = out/'library/geometry/examples'/path.name
                dest.parent.mkdir(parents=True,exist_ok=True)
                dest.write_text(code)
            target.mkdir(exist_ok=True)
            copy(root/'MODULES.md',target/'MODULES.md')

    manifest = package(out,source,catalog,archive)

(out/'catalog.js').write_text('const catalog='+json.dumps(catalog,ensure_ascii=False)+';\n')

print(len(catalog),'headers')

# Preserve the same numeric lesson IDs as the DP reader.
dp = topics/'dp/web'
data = '\n'.join((dp/file).read_text() for file in ['data.js','training.js'])
lessons = subprocess.check_output(['node','-'],input=data+"""
console.log(JSON.stringify([basic,advanced,training].join('\\n').split('\\n').map(line=>{
  const [key,title,cost,lead,idea,note,source='',task='']=line.split('|');
  return [key,title,cost,lead,idea,note,source,task,usage[source]||''];
})));
""",text=True)
for key, name, _, _, folder in catalog:
    assert (out/'library'/key/name).is_file()
build_navigation(out, topics, json.loads(lessons), catalog, notes, manifest)
