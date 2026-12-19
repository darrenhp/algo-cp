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
        entry = x["api"]["entry"]
        if not entry.startswith("cp::") or entry not in x["example"]:
            raise ValueError(f"Use the qualified cp:: entry point in {path}")
        if '#include "' in x["code"] or "assert(" not in x["example"]:
            raise ValueError(path)
    if paths:
        raise ValueError(paths)
    examples = ROOT / "examples"
    cases = json.loads((examples / "cases.json").read_text())
    headers = {x["path"]: x for x in items}
    for path in sorted(examples.glob("*.cpp")):
        body = path.read_text()
        # First include owns the article. Keep additional snippets in source order.
        dependencies = []
        while body.startswith('#include "snippets/'):
            first, body = body.split("\n", 1)
            dependencies.append(headers[first.removeprefix('#include "').removesuffix('"')])
        if not dependencies or '#include "' in body:
            raise ValueError(f"List all snippet includes first in {path}")
        x = dependencies[0]
        data_ids = [dep["id"] for dep in dependencies]
        data = cases.pop(path.stem)
        if data["problem"] not in x["problem"].split(",") or not data["cases"]:
            raise ValueError(path)
        x.setdefault("solutions", []).append(dict(data, body=body, id=path.stem, headers=data_ids))
    if cases:
        raise ValueError(f"Missing solution sources: {list(cases)}")
    return items


def test(items):
    sources = {item["id"]: item["code"] for item in items}
    with tempfile.TemporaryDirectory() as tmp:
        def run(name, code, cases=None):
            src = Path(tmp) / (name + ".cpp")
            src.write_text(code)
            exe = src.with_suffix("")
            subprocess.run([os.getenv("CXX", "c++"), "-std=c++20", "-I", str(ROOT),
                            str(src), "-o", str(exe)], check=True)
            if cases is None:
                subprocess.run([str(exe)], check=True, timeout=20)
                return
            for i, (stdin, expected) in enumerate(cases, 1):
                result = subprocess.run([str(exe)], input=stdin, text=True,
                                        stdout=subprocess.PIPE, check=True, timeout=20)
                if result.stdout != expected:
                    raise ValueError(f"{name} case {i}: {result.stdout!r} != {expected!r}")

        def check(x):
            run(x["id"], x["code"] + "\nint main() {\n" + x["example"] + "\n}\n")

            for sol in x.get("solutions", []):
                program = "\n".join([sources[key] for key in sol["headers"]] + [sol["body"]])
                run("solution_" + sol["id"], program, sol["cases"])

        with ThreadPoolExecutor(4) as pool:
            list(pool.map(check, items))
        run("combined", "".join(f'#include "{x["path"]}"\n' for x in items)
            + (ROOT / "tests/random.cpp").read_text())
        # Public names must also coexist with a contestant's global types and ACL.
        run("namespaces", """
#define ATCODER_INTERNAL_BITOP_HPP 1
#define ATCODER_LAZYSEGTREE_HPP 1
#define ATCODER_SEGTREE_HPP 1
struct UnionFind {};
namespace atcoder { struct segtree {}; struct lazy_segtree {}; }
#include "snippets/unionfind.hpp"
#include "snippets/segtree.hpp"
#include "snippets/lazy_segtree.hpp"
int main() {
    cp::UnionFind d(2);
    d.unite(0, 1);
    assert(d.same(0, 1));
    cp::segtree<int, [](int a, int b){return a+b;}, [](){return 0;}> t(2);
    t.set(1, 3);
    assert(t.all_prod()==3);
}
""")
        run("extensions", (ROOT / "tests/extensions.cpp").read_text())
        run("advanced", (ROOT / "tests/advanced.cpp").read_text())
        programs = [s for x in items for s in x.get("solutions", [])]
        print(len(items), "templates,", len(programs), "solutions,",
              sum(len(s["cases"]) for s in programs), "I/O cases and random tests passed")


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
