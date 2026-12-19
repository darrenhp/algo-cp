"""Generate self-contained Compro files from ordinary modular C++ headers."""

from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
SOURCE = ROOT / "include/cp"
OUTPUT = ROOT / "snippets"
LOCAL = re.compile(r'^#include "([^"]+)"[ \t]*$', re.M)
LICENSE = re.compile(r"/\*\nMIT License\n.*?\*/", re.S)


def expand(path, stack=()):
    path = path.resolve()
    if not path.is_relative_to(SOURCE) or path in stack:
        raise ValueError(f"Invalid dependency: {stack} -> {path}")
    # Retain guards so snippets pasted together can share definitions.
    return LOCAL.sub(
        lambda m: expand(path.parent / m[1], (*stack, path)).rstrip(), path.read_text()
    )


def render(path):
    seen = set()

    def license_once(match):
        if match[0] in seen:
            return ""
        seen.add(match[0])
        return match[0]

    return LICENSE.sub(license_once, expand(path)).rstrip() + "\n"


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
    d = 0
    for i, ln in enumerate(s.splitlines(), 1):
        if not ln.strip() or ln.lstrip().startswith("#"):
            continue
        if d == 0 and not re.match(r"namespace cp(?:::\w+)*\s*\{", ln.strip()):
            raise ValueError(f"{p}:{i}: put declarations inside namespace cp")
        d += ln.count("{") - ln.count("}")
    if d:
        raise ValueError(f"{p}: unbalanced namespace braces")


def sync(write=False):
    for path in SOURCE.glob("*/*.hpp"):
        check_namespace(path)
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
    sync("--sync" in sys.argv)
