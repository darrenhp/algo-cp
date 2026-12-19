"""Format contest snippets, including short filtered loops."""

import os
import re
import subprocess
from shared import ROOT, SOURCE, sync


def compact(text):
    lines = text.splitlines()
    for i in reversed(range(len(lines) - 1)):
        line = lines[i]
        if not re.fullmatch(r" *for \(.*\)", line):
            continue
        indent = len(line) - len(line.lstrip())
        guard = lines[i + 1].strip()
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


if __name__ == "__main__":
    files = sorted(SOURCE.glob("*/*.hpp")) + sorted(
        (ROOT / "tests/solutions").glob("*.cpp")
    )
    subprocess.run(
        [os.getenv("CLANG_FORMAT", "clang-format"), "-i", *files], check=True
    )
    for path in files:
        path.write_text(compact(path.read_text()))
    sync(True)
