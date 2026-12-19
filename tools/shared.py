"""Generate self-contained Compro files from ordinary modular C++ headers."""

from pathlib import Path
import re
import argparse
import sys

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "include/cp"
OUTPUT = ROOT / "snippets"
LOCAL = re.compile(r'^#include "([^"]+)"[ \t]*$', re.M)
LICENSE = re.compile(r"/\*\nMIT License\n.*?\*/", re.S)


SYSTEM = re.compile(r"^#include <[^>]+>[ \t]*\n", re.M)


def bundle(paths):
    """Expand a collection of modular headers once, keeping their include guards."""
    ordered = {}

    def expand(path, stack=()):
        path = path.resolve()
        if not path.is_relative_to(SOURCE) or path in stack:
            raise ValueError(f"Invalid dependency: {stack} -> {path}")
        if path in ordered:
            return ""
        ordered[path] = None
        return LOCAL.sub(
            lambda m: expand(path.parent / m[1], (*stack, path)).rstrip(),
            path.read_text(),
        )

    code = "\n".join(expand(path).rstrip() for path in paths)
    seen = set()

    def once(match):
        if match[0] in seen:
            return ""
        seen.add(match[0])
        return match[0]

    code = SYSTEM.sub(once, LICENSE.sub(once, code))
    return code.rstrip() + "\n", list(ordered)


def render(path):
    return bundle([path])[0]


def public_headers():
    return sorted(p for p in SOURCE.glob("*/*.hpp") if p.parent.name != "detail")


def check_namespace(p):
    """Check named header scopes before expanding any local includes."""
    s = re.sub(
        r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'',
        "",
        p.read_text(),
        flags=re.S,
    )
    guard = re.match(r"\s*#ifndef (\w+)\n#define \1\n", s)
    if not guard or not s.rstrip().endswith("#endif"):
        raise ValueError(f"{p}: wrap all includes and declarations in a header guard")
    d = 0
    for i, ln in enumerate(s.splitlines(), 1):
        if not ln.strip() or ln.lstrip().startswith("#"):
            continue
        if d == 0 and not re.match(r"namespace cp(?:::\w+)*\s*\{", ln.strip()):
            raise ValueError(f"{p}:{i}: put declarations inside namespace cp")
        d += ln.count("{") - ln.count("}")
    if d:
        raise ValueError(f"{p}: unbalanced namespace braces")
    return guard[1]


def sync(write=False):
    guards = {}
    for path in SOURCE.glob("*/*.hpp"):
        guard = check_namespace(path)
        if guard in guards:
            raise ValueError(f"{guard} is shared by {guards[guard]} and {path}")
        guards[guard] = path
    expected = set()
    for src in public_headers():
        dest = OUTPUT / src.relative_to(SOURCE)
        expected.add(dest)
        code = render(src)
        if dest.exists() and code == dest.read_text():
            continue
        if not write:
            raise ValueError(
                f"{dest} is stale. Edit {src}, then run python3 tools/shared.py --sync"
            )
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_text(code)
    extra = set(OUTPUT.glob("*/*.hpp")) - expected
    if extra:
        raise ValueError(f"Orphan snippets: {extra}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    actions = parser.add_mutually_exclusive_group()
    actions.add_argument("--sync", action="store_true")
    actions.add_argument(
        "--bundle",
        nargs="+",
        metavar="TEMPLATE",
        help="print standalone C++ from template file stems",
    )
    args = parser.parse_args()
    if args.bundle:
        by_name = {p.stem: p for p in public_headers()}
        selected = []
        for name in args.bundle:
            if name not in by_name:
                parser.error(f"unknown template: {name}")
            selected.append(by_name[name])
        sys.stdout.write(bundle(selected)[0])
    else:
        sync(args.sync)
