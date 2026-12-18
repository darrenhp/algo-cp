"""Run the upstream Library Checker generators and compare all integer outputs."""
from pathlib import Path
import argparse
import os
import subprocess as sp
import sys
import tempfile

REV = '3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8'
# Keep the advertised counts and the reproducible task set in sync.
catalog = Path(__file__).resolve().parents[1] / 'web' / 'problems.txt'
expected_counts = {}
for line in catalog.read_text().splitlines():
    fields = line.split('|')
    if fields[0] == 'lc' and len(fields) == 6:
        expected_counts[fields[1]] = int(fields[5])
TASKS = list(expected_counts)
parser = argparse.ArgumentParser()
parser.add_argument('checkout', type=Path)
parser.add_argument('--only', nargs='+', choices=TASKS)
args = parser.parse_args()
if args.only:
    TASKS = args.only
root = args.checkout.resolve()
if sp.check_output(['git','rev-parse','HEAD'], cwd=root, text=True).strip() != REV:
    sys.exit('Check out library-checker-problems revision ' + REV)
sp.run([sys.executable, 'generate.py', '-p', *TASKS], cwd=root, check=True)
with tempfile.TemporaryDirectory() as tmp:
    binary = Path(tmp) / 'solve'
    sp.run([os.getenv('CXX','c++'), '-O2', '-std=c++17',
            Path(__file__).with_name('solve.cpp'), '-o', binary], check=True)
    for task in TASKS:
        folder, = root.glob('*/' + task)
        inputs = sorted((folder / 'in').glob('*.in'))
        if not inputs or len(inputs) != expected_counts[task]:
            sys.exit(f'{task}: expected {expected_counts[task]} cases, found {len(inputs)}')
        for case in inputs:
            with case.open('rb') as source:
                out = sp.check_output([binary,task], stdin=source, timeout=60)
            expected = folder / 'out' / case.with_suffix('.out').name
            if out.split() != expected.read_bytes().split():
                sys.exit(f'Wrong answer on {case}')
        print(task, len(inputs), 'passed', flush=True)
