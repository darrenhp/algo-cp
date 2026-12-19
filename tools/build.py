"""Build the offline catalogue and compile samples from the very same source."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import json
import os
from pathlib import Path
import subprocess
import tempfile
from shared import sync
from quality import attach

ROOT = Path(__file__).resolve().parents[1]
WEB = ROOT / "web"


def catalog():
    sync()
    notes = {}
    for row in (WEB / 'ideas.txt').read_text().splitlines():
        key, idea, tip = row.split('|')
        notes[key] = (idea, tip)
    paths = {p.stem: p for p in (ROOT / "snippets").glob("*/*.hpp")}
    result = []
    for row in (WEB / "catalog.txt").read_text().splitlines():
        key, title, name, rating, cost, desc, note, example, problem = row.split("|")
        path = paths.pop(key)
        idea, tip = notes.pop(key)
        result.append(dict(id=key, idea=idea, tip=tip, title=title, name=name, rating=int(rating),
                           category=path.parent.name, cost=cost, desc=desc, note=note,
                           example=example.replace("; ", ";\n"), problem=problem,
                           path=str(path.relative_to(ROOT)), code=path.read_text()))
    if notes:
        raise ValueError(f"Unused notes: {list(notes)}")
    if paths:
        raise ValueError(f"Missing entries: {paths}")
    attach(result)
    return result


def test(items, standalone=False):
    cc = [os.environ.get("CXX", "g++"), "-std=c++20", "-I", str(ROOT)]
    with tempfile.TemporaryDirectory() as tmp:
        if standalone:
            def check(it):
                file = Path(tmp) / (it['id'] + '.cpp')
                binary = file.with_suffix('')
                file.write_text(it['code'] + '\nint main(){\n' + it['example'] + '\n}\n')
                subprocess.run(cc + [str(file), '-o', str(binary)], check=True)
                subprocess.run([str(binary)], check=True, timeout=15)
            with ThreadPoolExecutor(max_workers=4) as pool:
                list(pool.map(check, items))
            print(len(items), "standalone examples passed")
        src = Path(tmp) / "examples.cpp"
        exe = Path(tmp) / "run"
        includes = "".join(f'#include "{it["path"]}"\n' for it in items)
        cases = "".join(f'{{\n#line 1 "{it["id"]}"\n{it["example"]}\n}}\n' for it in items)
        src.write_text(includes + '#include <cassert>\nint main(){\n' + cases + '}\n')
        for file in [src, ROOT / 'tests/random.cpp', ROOT / 'tests/review.cpp', ROOT / 'tests/interface.cpp']:
            subprocess.run(cc + [str(file), '-o', str(exe)], check=True)
            subprocess.run([str(exe)], check=True)
            print(file.name, "passed")


def build(items):
    html = (WEB / 'index.html').read_text()
    for name in ('style.css', 'app.js'):
        html = html.replace('/*' + name + '*/', (WEB / name).read_text())
    data = json.dumps(items, ensure_ascii=False).replace('<', r'\u003c')
    roadmap = (ROOT / 'ROADMAP.md').read_text()
    html = html.replace('/*roadmap*/', json.dumps(roadmap, ensure_ascii=False).replace('<', r'\u003c'))
    output = ROOT / 'docs/index.html'
    output.parent.mkdir(exist_ok=True)
    output.write_text(html.replace('/*catalog*/', data))
    print(output, len(items), 'templates')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--test', action='store_true')
    parser.add_argument('--standalone', action='store_true')
    args = parser.parse_args()
    items = catalog()
    if args.test or args.standalone:
        test(items, args.standalone)
    else:
        build(items)
