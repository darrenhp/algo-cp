"""Build the offline site and verify the exact examples shown in the reader."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import json
import os
from pathlib import Path
import subprocess
import tempfile
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED

ROOT = Path(__file__).resolve().parents[1]
WEB = ROOT / "web"
OUT = ROOT / "docs"


def catalog():
    items = json.loads((WEB / "catalog.json").read_text())
    paths = {p.stem: p for p in (ROOT / "snippets").glob("*.hpp")}
    for x in items:
        path = paths.pop(x["id"])
        x["path"] = path.relative_to(ROOT).as_posix()
        x["code"] = path.read_text().removeprefix("#pragma once\n")
        if '#include "' in x["code"] or "assert(" not in x["example"]:
            raise ValueError(path)
    if paths:
        raise ValueError(paths)
    return items


def test(items):
    with tempfile.TemporaryDirectory() as tmp:
        def run(name, code):
            src = Path(tmp) / (name + ".cpp")
            src.write_text(code)
            exe = src.with_suffix("")
            subprocess.run([os.getenv("CXX", "c++"), "-std=c++20", "-I", str(ROOT),
                            str(src), "-o", str(exe)], check=True)
            subprocess.run([str(exe)], check=True, timeout=20)

        def check(x):
            run(x["id"], x["code"] + "\nint main() {\n" + x["example"] + "\n}\n")

        with ThreadPoolExecutor(4) as pool:
            list(pool.map(check, items))
        run("combined", "".join(f'#include "{x["path"]}"\n' for x in items)
            + (ROOT / "tests/random.cpp").read_text())
        run("extensions", (ROOT / "tests/extensions.cpp").read_text())
        print(len(items), "standalone examples and combined tests passed")


def build(items):
    OUT.mkdir(exist_ok=True)
    html = (WEB / "index.html").read_text()
    for name in ("style.css", "app.js"):
        html = html.replace("/*" + name + "*/", (WEB / name).read_text())
    for key, value in [("roadmap", (ROOT / "ROADMAP.md").read_text()), ("catalog", items)]:
        html = html.replace("/*" + key + "*/", json.dumps(value, ensure_ascii=False).replace("<", r"\u003c"))
    (OUT / "index.html").write_text(html)
    with ZipFile(OUT / "cp-ds-snippets.zip", "w") as archive:
        for x in items:
            archive.writestr(ZipInfo(x["path"]), (ROOT / x["path"]).read_bytes(), compress_type=ZIP_DEFLATED)
    print(len(items), "templates built")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--test", action="store_true")
    args = parser.parse_args()
    items = catalog()
    if args.test:
        test(items)
    else:
        build(items)
