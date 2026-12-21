"""检查图论头文件，按需生成单文件测试代码。"""

from pathlib import Path
import re
import argparse
import sys

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT.parents[1] / "include/graph"
LOCAL = re.compile(r'^#include "([^"]+)"[ \t]*$', re.M)


SYSTEM = re.compile(r"^#include <[^>]+>[ \t]*\n", re.M)


def bundle(paths):
    """Expand a collection of modular headers once, keeping their include guards."""
    ordered = {}

    def expand(path, stack=()):
        path = path.resolve()
        if not path.is_relative_to(SOURCE.parent) or path in stack:
            raise ValueError(f"Invalid dependency: {stack} -> {path}")
        if path in ordered:
            return ""
        ordered[path] = None
        return LOCAL.sub(
            lambda m: expand(path.parent / m[1], (*stack, path)).rstrip(),
            re.sub(r"^#pragma once\s*\n", "", path.read_text()),
        )

    code = "\n".join(expand(path).rstrip() for path in paths)
    seen = set()

    def once(match):
        if match[0] in seen:
            return ""
        seen.add(match[0])
        return match[0]

    code = SYSTEM.sub(once, code)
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
