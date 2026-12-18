"""Compile every article example against only its own expanded header."""
from pathlib import Path
import os
import subprocess
import tempfile

examples = {}
for path in ['web/topics.txt','web/extended.txt']:
    for line in Path(path).read_text().splitlines():
        if line.startswith('# '):
            continue
        fields = line.split('|')
        assert len(fields) == 13, line
        examples.setdefault(fields[1],[]).append(fields[10])
headers = {p.stem for p in Path('snippets').glob('*.hpp')}
assert headers == set(examples) == {p.stem for p in Path('include').glob('*.hpp')}
with tempfile.TemporaryDirectory() as tmp:
    for name, expressions in examples.items():
        code = f'#include "{name}.hpp"\nusing namespace comb;\nint main() {{\n'
        code += ''.join(f'    assert(({expr}));\n' for expr in expressions)
        code += '}\n'
        program = Path(tmp) / 'test'
        subprocess.run([os.environ.get('CXX','c++'), '-std=c++17', '-Isnippets',
                        '-x','c++','-', '-o',program],input=code,text=True,check=True)
        subprocess.run([program], check=True)
print(sum(map(len,examples.values())), 'examples passed with standalone headers')
