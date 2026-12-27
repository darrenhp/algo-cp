"""Build the contest exports and run lesson examples plus differential tests."""
import os
import subprocess
import tempfile
from pathlib import Path
from supplements import ds_examples, game_examples, supplements

root = Path(__file__).resolve().parents[1]
rows = [*supplements(root/'topics'), *ds_examples(root/'topics'), *game_examples(root/'topics')]
sources = dict.fromkeys([src for _,row in rows for src in (row['source'], *row.get('example_deps', []))] + [
    'ds/treap','string/dynamic_hash','string/rolling_hash','ds/segtree','ds/lazy_segtree','ds/xor_basis','ds/partial_unionfind','ds/weighted_dsu',
    'graph/strongly_connected_components','graph/hld','graph/boruvka'])
code = '#include <cassert>\n' + (root/'snippets/main.cpp').read_text().split('int main')[0]
import json
entries = json.loads((root/'dist/site-index.js').read_text().split('=',1)[1].rstrip(';'))['entries']
for source in sources:
    code += '#include "'+entries[source]+'"\n'
code += 'int main() {\n'
for key, row in rows:
    code += '{ // '+key+'\n'+row['example']+'\n}\n'
code += (root/'scripts/test_lessons.cpp').read_text()+'\n}\n'
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp)/'check'
    subprocess.run([os.environ.get('CXX','g++'),'-std=c++23','-I',root/'dist/library','-O2','-x','c++','-','-o',exe],
                   input=code,text=True,check=True)
    subprocess.run([exe],check=True)
print(len(rows),'examples and differential tests passed')
