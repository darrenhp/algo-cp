"""Format C++ headers, tests, examples and the code embedded in website data."""
import argparse
import json
from pathlib import Path
import subprocess
import textwrap

ROOT = Path(__file__).resolve().parents[1]


def format_code(code, fragment=False):
    if fragment:
        code = "void example() {\n" + code + "\n}\n"
    result = subprocess.run(
        ["clang-format", "--style=file", "--assume-filename=example.cpp"],
        cwd=ROOT, input=code, text=True, stdout=subprocess.PIPE, check=True,
    ).stdout
    if fragment:
        return textwrap.dedent(result.split("{", 1)[1].rsplit("}", 1)[0]).strip()
    return result.rstrip() + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="report differences without editing")
    args = parser.parse_args()
    paths = sorted(ROOT.parents[1].glob("include/ds/*.hpp")) + sorted(ROOT.glob("examples/*.cpp"))
    paths += sorted(ROOT.glob("tests/*.cpp")) + sorted(ROOT.glob("tests/*.hpp"))
    mode = ["--dry-run", "--Werror"] if args.check else ["-i"]
    failed = subprocess.run(["clang-format", "--style=file", *mode, *paths]).returncode != 0
    for filename, field in [("catalog.json", "example"), ("recipes.json", "body")]:
        path = ROOT / "web" / filename
        items = json.loads(path.read_text())
        for item in items:
            code = format_code(item[field], fragment=field == "example")
            if code == item[field]:
                continue
            if args.check:
                print(filename, item["title"])
                failed = True
            item[field] = code
        if not args.check:
            path.write_text(json.dumps(items, ensure_ascii=False, indent=2) + "\n")
    return int(failed)


if __name__ == "__main__":
    raise SystemExit(main())
