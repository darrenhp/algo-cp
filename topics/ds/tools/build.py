"""Build the offline site and verify the exact examples shown in the reader."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import json
import os
import re
import runpy
from pathlib import Path
import subprocess
import tempfile
from zipfile import ZipFile, ZipInfo, ZIP_DEFLATED

ROOT = Path(__file__).resolve().parents[1]
WEB = ROOT / "web"
OUT = ROOT / "docs"
RECIPES = json.loads((WEB / "recipes.json").read_text())


def catalog():
    items = json.loads((WEB / "catalog.json").read_text())
    paths = {p.stem: p for p in (ROOT.parents[1] / "include/ds").glob("*.hpp")}
    for x in items:
        path = paths.pop(x["id"])
        x["path"] = path.relative_to(ROOT.parents[1]/"include").as_posix()
        x["code"] = path.read_text().removeprefix("#pragma once\n")
        entry = x["api"]["entry"]
        if not entry.startswith("cp::") or entry not in x["example"]:
            raise ValueError(f"Use the qualified cp:: entry point in {path}")
        # Flat sibling includes are expanded for the reader and single-file exports.
        x["deps"] = re.findall(r'^#include "(\w+)\.hpp"$', x["code"], re.M)
        x["code"] = re.sub(r'^#include "\w+\.hpp"\n', '', x["code"], flags=re.M)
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
        while body.startswith('#include "ds/'):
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


def split_sources(items):
    """Intern identical include lines and guarded definitions once, retaining source order."""
    chunks = {}
    guards = {}
    pattern = re.compile(r"(^#include <[^>]+>\n|^#ifndef (?:CP_DS_\w+)\n.*?^#endif // CP_DS_\w+\n)", re.M | re.S)
    dependencies = {name for x in items for name in x["deps"]}
    for x in items:
        keys = []
        # Expanded headers can be included together even outside the repository.
        if x["id"] in dependencies:
            guard = "CP_DS_EXPORT_" + x["id"].upper()
            pre, sep, body = x["code"].partition("namespace cp {")
            if not sep:
                raise ValueError(x["id"])
            x["code"] = f"{pre}#if !defined({guard})\n#define {guard}\n{sep}{body}\n#endif\n"
        for part in filter(None, pattern.split(x["code"])):
            shared = part.startswith(("#include <", "#ifndef CP_DS_"))
            if part.startswith("#ifndef"):
                guard = part.splitlines()[0]
                if guards.setdefault(guard, part) != part:
                    raise ValueError(f"Inconsistent shared definition: {guard}")
            # Never deduplicate matching closing braces or other unguarded fragments.
            key = part if shared else (x["id"], len(keys))
            keys.append(chunks.setdefault(key, (len(chunks), part))[0])
        x["parts"] = keys
    parts = [part for _, part in chunks.values()]
    sources = {x["id"]: x for x in items}
    def expand(x, stack):
        if x["id"] in stack:
            raise ValueError(f"Cyclic snippet dependency: {stack + [x['id']]}")
        for name in x["deps"]:
            yield from expand(sources[name], stack + [x["id"]])
        yield from x["parts"]

    expanded = [list(dict.fromkeys(expand(x, []))) for x in items]
    for x, keys in zip(items, expanded):
        x["own"] = x["parts"]
        x["parts"] = keys
        x["code"] = bundle([x], parts)
    return parts


def bundle(templates, chunks):
    indices = dict.fromkeys(k for x in templates for k in x["parts"])
    return "".join(chunks[i] for i in indices)


def test(items, chunks):
    sources = {item["id"]: item for item in items}
    with tempfile.TemporaryDirectory() as tmp:
        def run(name, code, cases=None):
            src = Path(tmp) / (name + ".cpp")
            src.write_text(code)
            exe = src.with_suffix("")
            subprocess.run([os.getenv("CXX", "c++"), "-std=c++23", "-I", str(ROOT), "-I", str(ROOT.parents[1]/"include"),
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
                program = bundle([sources[k] for k in sol["headers"]], chunks) + "\n" + sol["body"]
                cases = sol["cases"]
                problem = sol["problem"].replace("/", "").lower()
                oracle = ROOT / "tests" / f"{problem}.py"
                if oracle.is_file():
                    brute = runpy.run_path(str(oracle))["brute_case"]
                    cases = cases + [brute()]
                run("solution_" + sol["id"], program, cases)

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
#include "ds/unionfind.hpp"
#include "ds/segtree.hpp"
#include "ds/lazy_segtree.hpp"
int main() {
    cp::UnionFind d(2);
    d.unite(0, 1);
    assert(d.same(0, 1));
    cp::SegTreeBase<int, [](int a, int b){return a+b;}, [](){return 0;}> t(2);
    t.set(1, 3);
    assert(t.all_prod()==3);
}
""")
        for i, recipe in enumerate(RECIPES):
            code = bundle([sources[k] for k in recipe["headers"]], chunks)
            run(f"recipe_{i}", code + "\n" + recipe["body"])
        run("bundle", bundle(items, chunks) + "\nint main() {}")
        for x in items:
            (Path(tmp) / (x["id"] + ".hpp")).write_bytes(standalone(x))
        run("expanded", "".join(f'#include "{x["id"]}.hpp"\n' for x in reversed(items))
            + "int main() {}")
        # random.cpp was run above with all headers in a single translation unit.
        for test_path in sorted((ROOT / "tests").glob("*.cpp")):
            if test_path.stem != "random":
                run(test_path.stem, test_path.read_text())
        programs = [s for x in items for s in x.get("solutions", [])]
        print(len(items), "templates,", len(RECIPES), "recipes,", len(programs), "solutions,",
              sum(len(s["cases"]) for s in programs), "I/O cases and random tests passed")


def standalone(x):
    return ("#pragma once\n" + x["code"]).encode()


def check_archive(items):
    with ZipFile(OUT / "cp-ds-snippets.zip") as archive:
        if sorted(archive.namelist()) != sorted(x["path"] for x in items):
            raise ValueError("Stale template list in ZIP")
        for x in items:
            if archive.read(x["path"]) != standalone(x):
                raise ValueError(f"Stale template in ZIP: {x['path']}")


def build(items, chunks):
    OUT.mkdir(exist_ok=True)
    html = (WEB / "index.html").read_text()
    for name in ("style.css", "app.js"):
        html = html.replace("/*" + name + "*/", (WEB / name).read_text())
    data = {
        "roadmap": (ROOT / "ROADMAP.md").read_text(),
        "recipes": RECIPES,
        "chunks": chunks,
        "catalog": [{k: v for k, v in x.items() if k != "code"} for x in items],
    }
    for key, value in data.items():
        html = html.replace("/*" + key + "*/", json.dumps(value, ensure_ascii=False).replace("<", r"\u003c"))
    (OUT / "index.html").write_text(html)
    with ZipFile(OUT / "cp-ds-snippets.zip", "w") as archive:
        for x in items:
            archive.writestr(ZipInfo(x["path"]), standalone(x), compress_type=ZIP_DEFLATED)
    print(len(items), "templates built")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--test", action="store_true")
    mode.add_argument("--check-archive", action="store_true")
    mode.add_argument("--bundle", nargs="+", metavar="ID", help="Print combined standalone C++ headers")
    args = parser.parse_args()
    items = catalog()
    chunks = split_sources(items)
    if args.bundle:
        by_id = {x["id"]: x for x in items}
        for name in args.bundle:
            if name not in by_id:
                parser.error(f"Unknown template: {name}")
        print(bundle([by_id[name] for name in args.bundle], chunks), end="")
    elif args.check_archive:
        check_archive(items)
    elif args.test:
        test(items, chunks)
    else:
        build(items, chunks)
