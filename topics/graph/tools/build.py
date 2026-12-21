"""Build the offline catalogue and compile samples from the very same source."""

import argparse
import json
import os
import re
import subprocess
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from example_text import decode_example
from quality import attach
from shared import SOURCE, bundle, public_headers, sync
from style import check_style

ROOT = Path(__file__).resolve().parents[1]
WEB = ROOT / "web"


def catalog():
    sync()
    for path in [*SOURCE.glob("*/*.hpp"), *(ROOT / "tests/solutions").glob("*.cpp")]:
        check_style(path, path.read_text())
    contracts = {}
    for line in (WEB / "api.txt").read_text().splitlines():
        key, entry, calls, inputs, outputs, reset = line.split("|")
        if key in contracts:
            raise ValueError(f"Duplicate contract: {key}")
        contracts[key] = dict(
            entry="cp::" + entry,
            calls=calls.split() if calls != "-" else [],
            inputs=inputs,
            outputs=outputs,
            reset=reset if reset != "-" else None,
        )
    notes = {}
    for row in (WEB / "ideas.txt").read_text().splitlines():
        key, idea, tip = row.split("|")
        if key in notes:
            raise ValueError(f"Duplicate idea: {key}")
        notes[key] = (idea, tip)
    paths = {p.stem: p for p in (ROOT / "snippets").glob("*/*.hpp")}
    if len(paths) != len(public_headers()):
        raise ValueError("Template file stems must be unique")
    result = []
    for row in (WEB / "catalog.txt").read_text().splitlines():
        key, title, name, rating, cost, desc, note, example, problem = row.split("|")
        example = decode_example(example)
        check_style(key, example)
        path = paths.pop(key)
        if "cp::" not in example or any(
            old in example
            for old in (
                ".add_edge(",
                ".add_bi_edge(",
                ".build(",
                ".Solve(",
                ".max_flow(",
            )
        ):
            raise ValueError(f"{key}: use the public cp API in the example")
        api = contracts.pop(key)
        if not re.search(r"\b" + re.escape(api["entry"]) + r"\b", example):
            raise ValueError(f"{key}: example must use {api['entry']}")
        start = 0
        for call in api["calls"]:
            match = re.search(r"(?:\.|::)" + re.escape(call) + r"\(", example[start:])
            if not match:
                raise ValueError(f"{key}: example must demonstrate {call} in order")
            start += match.end()
        idea, tip = notes.pop(key)
        code, files = bundle([SOURCE / path.parent.name / path.name])
        dependencies = [str(f.relative_to(SOURCE)) for f in files[1:]]
        result.append(
            dict(
                id=key,
                api=api,
                idea=idea,
                tip=tip,
                title=title,
                name=name,
                rating=int(rating),
                category=path.parent.name,
                cost=cost,
                desc=desc,
                note=note,
                example=example,
                problem=problem,
                path=str(path.relative_to(ROOT)),
                code=code,
                dependencies=dependencies,
                lines=len(code.splitlines()),
            )
        )
    if contracts:
        raise ValueError(f"Unused contracts: {list(contracts)}")
    if notes:
        raise ValueError(f"Unused notes: {list(notes)}")
    if paths:
        raise ValueError(f"Missing entries: {paths}")
    attach(result)
    return result


def test(items, standalone=False):
    cc = [os.environ.get("CXX", "g++"), "-std=c++23", "-I", str(ROOT)]
    with tempfile.TemporaryDirectory() as tmp:
        if standalone:

            def check(it):
                file = Path(tmp) / (it["id"] + ".cpp")
                binary = file.with_suffix("")
                header = ROOT / "include/cp" / it["category"] / (it["id"] + ".hpp")
                main = "\nint main(){\n" + it["example"] + "\n}\n"
                file.write_text(f'#include "{header}"' + main)
                subprocess.run(cc + ["-fsyntax-only", str(file)], check=True)
                file.write_text(it["code"] + main)
                subprocess.run(cc + [str(file), "-o", str(binary)], check=True)
                subprocess.run([str(binary)], check=True, timeout=15)

            with ThreadPoolExecutor(max_workers=4) as pool:
                list(pool.map(check, items))
            print(len(items), "modular headers compiled and standalone examples passed")
        src = Path(tmp) / "examples.cpp"
        exe = Path(tmp) / "run"
        includes = "".join(f'#include "{it["path"]}"\n' for it in items)
        cases = ""
        resets = 0
        for it in items:
            sample = it["example"]
            reset = it["api"]["reset"]
            if reset:
                # Keep the declared object alive but scope auxiliary variables to one run.
                declaration, body = sample.split(";", 1)
                sample = f"{declaration};\n{{{body}}}\n{reset};\n{{{body}}}"
                resets += 1
            cases += f'{{\n#line 1 "{it["id"]}"\n{sample}\n}}\n'
        print(resets, "examples with reset and replay")
        main = "#include <cassert>\nint main(){\n" + cases + "}\n"
        src.write_text(includes + main)
        merged = Path(tmp) / "bundle.cpp"
        merged.write_text(bundle(public_headers())[0] + main)
        modular = Path(tmp) / "modular.cpp"
        modular.write_text(
            src.read_text().replace('#include "snippets/', '#include "include/cp/')
        )
        for file in [
            src,
            modular,
            merged,
            ROOT / "tests/random.cpp",
            ROOT / "tests/review.cpp",
            ROOT / "tests/interface.cpp",
            ROOT / "tests/composition.cpp",
            ROOT / "tests/reuse.cpp",
            ROOT / "tests/routes.cpp",
            ROOT / "tests/certificates.cpp",
            ROOT / "tests/spanning.cpp",
            ROOT / "tests/path_modes.cpp",
            ROOT / "tests/tree_modes.cpp",
            ROOT / "tests/dynamic_modes.cpp",
            ROOT / "tests/condensation.cpp",
            ROOT / "tests/models.cpp",
            ROOT / "tests/edge_quota.cpp",
            ROOT / "tests/assignment.cpp",
            ROOT / "tests/counting.cpp",
            ROOT / "tests/path_enumeration.cpp",
            ROOT / "tests/dual_tree.cpp",
            ROOT / "tests/design.cpp",
        ]:
            subprocess.run(cc + [str(file), "-o", str(exe)], check=True)
            subprocess.run([str(exe)], check=True)
            print(file.name, "passed")


def build(items):
    html = (WEB / "index.html").read_text()
    for name in ("style.css", "app.js", "km.css", "km.js"):
        html = html.replace("/*" + name + "*/", (WEB / name).read_text())
    data = json.dumps(items, ensure_ascii=False).replace("<", r"\u003c")
    roadmap = (ROOT / "ROADMAP.md").read_text()
    html = html.replace(
        "/*roadmap*/", json.dumps(roadmap, ensure_ascii=False).replace("<", r"\u003c")
    )
    output = ROOT / "docs/index.html"
    output.parent.mkdir(exist_ok=True)
    output.write_text(html.replace("/*catalog*/", data))
    print(output, len(items), "templates")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--test", action="store_true")
    parser.add_argument("--standalone", action="store_true")
    args = parser.parse_args()
    items = catalog()
    if args.test or args.standalone:
        test(items, args.standalone)
    else:
        build(items)
