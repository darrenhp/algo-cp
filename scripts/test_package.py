"""Check that every public snippet compiles from the ZIP, outside the repository."""
from concurrent.futures import ThreadPoolExecutor
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile
from zipfile import ZipFile
from supplements import ds_examples, game_examples, supplements

out = Path(__file__).resolve().parents[1]/'dist'
index = json.loads((out/'site-index.js').read_text().split('=',1)[1].rstrip(';'))
names = list(index['entries'].values())
cc = [os.getenv('CXX','g++'),'-std=c++23']
with tempfile.TemporaryDirectory() as tmp:
    root = Path(tmp)
    with ZipFile(out/'templates.zip') as archive:
        assert archive.read('THIRD_PARTY_NOTICES.md') == (out/'THIRD_PARTY_NOTICES.md').read_bytes()
        assert {n for n in archive.namelist() if n.endswith('.hpp')} == set(index['headers'])
        archive.extractall(root)
    starter = root/'contest.hpp'
    starter.write_text('#include <cassert>\n'+(root/'main.cpp').read_text().split('int main')[0])
    subprocess.run([*cc,'-x','c++-header',starter],check=True)
    for name in index['headers']:
        header = (root/name).read_text()
        assert 'MIT License' not in header, name
        assert header == (out/'library'/name).read_text(), name
        assert not re.search(r'^\s*#include\s*<(?!ext/pb_ds/)',header,re.M),name
        clean = re.sub(r'//[^\n]*|/\*[\s\S]*?\*/','',header)
        for cls in re.findall(r'\b(?:class|struct)\s+(\w+)\s*(?:final\s*)?(?:\{|:(?!:))',clean):
            assert re.fullmatch('[A-Z][A-Za-z0-9]*',cls),(name,cls)
    # 按网页给出的依赖单独编译每个可运行示例，避免从别的示例意外引入类型。
    examples = {}
    groups = {}
    for key, _ in [*supplements(out.parent/'topics'), *ds_examples(out.parent/'topics')]:
        group = key.split('/')[0]
        if group not in groups:
            groups[group] = json.loads((out/'library'/(group+'.json')).read_text())
        row = groups[group][key]
        source = index['entries'][index['items'][key]['source']]
        files = [source, *row.get('exampleDeps', [])]
        includes = ''.join(f'#include "{f}"\n' for f in files)
        examples[key] = includes + 'int main() {\n' + row['example'] + '\n}\n'

    # 博弈章节含多个独立的调用示例，每段只引入自身声明的模板。
    for key, row in game_examples(out.parent/'topics'):
        files = [index['entries'][src] for src in [row['source'], *row['example_deps']]]
        includes = ''.join(f'#include "{f}"\n' for f in files)
        examples[key] = includes + 'int main() {\n' + row['example'] + '\n}\n'

    def check(name):
        r = subprocess.run([*cc,'-include','contest.hpp','-x','c++','-fsyntax-only','-'],
                           cwd=root,input=examples.get(name, f'#include "{name}"\n'),text=True,capture_output=True)
        if r.returncode:
            print(name,r.stderr[:1200],flush=True)
        return r.returncode
    with ThreadPoolExecutor(4) as pool:
        errors=sum(bool(x) for x in pool.map(check,[*names, *examples]))
    if errors:
        raise SystemExit(f'{errors} failed')
    print(len(names),'entry headers compiled in isolation')
    print(len(examples),'lesson examples compiled in isolation')
    # 同一份提交中允许跨专题组合。检查名称冲突及包含顺序相关的问题。
    for order in (names, reversed(names)):
        includes = ''.join(f'#include "{name}"\n' for name in order)
        subprocess.run([*cc,'-include','contest.hpp','-x','c++','-fsyntax-only','-'],
                       cwd=root,input=includes,text=True,check=True)
    print('All public templates compiled together in both orders')
