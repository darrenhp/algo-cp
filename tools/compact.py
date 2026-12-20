"""Format contest snippets, including short filtered loops."""

import os
import re
import subprocess

from example_text import decode_example, encode_example
from shared import ROOT, SOURCE, sync


def compact(text):
    lines = text.splitlines()
    for i in reversed(range(len(lines) - 1)):
        line = lines[i]
        if not re.fullmatch(r" *for \(.*\)", line):
            continue
        indent = len(line) - len(line.lstrip())
        guard = lines[i + 1].strip()
        if lines[i + 1] != " " * (indent + 4) + guard:
            continue
        if i + 2 < len(lines) and lines[i + 2].lstrip().startswith("else"):
            continue
        joined = line + " " + guard
        if not guard.startswith("if (") or len(joined) > 100:
            continue
        if guard.endswith(" {"):
            j = i + 2
            while j < len(lines) and (
                not lines[j].strip() or lines[j].startswith(" " * (indent + 5))
            ):
                j += 1
            if j == len(lines) or lines[j] != " " * (indent + 4) + "}":
                continue
            lines[i + 2 : j + 1] = [s[4:] for s in lines[i + 2 : j + 1]]
        elif not guard.endswith(";"):
            continue
        lines[i : i + 2] = [joined]
    return "\n".join(lines) + "\n"


def format_catalog(formatter):
    """Keep real statement boundaries, including inside lambdas and for headers."""
    catalog = ROOT / "web/catalog.txt"
    rows = [line.split("|") for line in catalog.read_text().splitlines()]
    source = "".join(
        "void example() {\n" + decode_example(row[7]) + "\n}\n" for row in rows
    )
    result = subprocess.run(
        [formatter, "--assume-filename=example.cpp", "--style=file"],
        input=source,
        cwd=ROOT,
        text=True,
        capture_output=True,
        check=True,
    ).stdout
    bodies = re.findall(
        r"^void example\(\) \{\n(.*?)^\}", result, re.MULTILINE | re.DOTALL
    )
    if len(bodies) != len(rows):
        raise ValueError("Cannot separate formatted examples")
    for row, body in zip(rows, bodies):
        row[7] = encode_example(
            "\n".join(line.removeprefix("    ") for line in compact(body).splitlines())
        )
    catalog.write_text("".join("|".join(row) + "\n" for row in rows))


if __name__ == "__main__":
    formatter = os.getenv("CLANG_FORMAT", "clang-format")
    format_catalog(formatter)
    files = sorted(SOURCE.glob("*/*.hpp")) + sorted(
        (ROOT / "tests/solutions").glob("*.cpp")
    )
    subprocess.run([formatter, "-i", *files], check=True)
    for path in files:
        path.write_text(compact(path.read_text()))
    sync(True)
