"""Compile the exact standalone programs shipped in the modeling cases."""
import json
import os
from pathlib import Path
import subprocess
import tempfile

cases = json.loads(Path('examples/cases.json').read_text())
with tempfile.TemporaryDirectory() as tmp:
    for case in cases:
        name = case['file']
        program = Path(tmp) / name
        if not program.exists():
            subprocess.run([os.environ.get('CXX','c++'), '-std=c++23', '-O2',
                            f'dist/examples/{name}.cpp', '-o', program], check=True)
        result = subprocess.check_output([program], input=case['input'], text=True, timeout=5)
        if result.strip() != case['output']:
            raise ValueError(f"case {case['model']}: {result!r}")
print(len(cases), 'modeling examples passed')
