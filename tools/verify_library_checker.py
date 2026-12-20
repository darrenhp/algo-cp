"""Run the standalone program against an already generated Library Checker data set."""
from bisect import bisect_left
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]


PROBLEMS = {}
for name, item in json.loads((ROOT / "examples/cases.json").read_text()).items():
    if "officialCases" in item:
        PROBLEMS.setdefault(item["problem"], []).append((name + ".cpp", item["officialCases"]))


def check_mode(src, actual, expected):
    """Ties are valid. Check optimal frequency and membership independently."""
    data = iter(map(int, src.read_bytes().split()))
    n, q = next(data), next(data)
    if len(actual) != 2 * q or len(expected) != 2 * q:
        return False
    positions = {}
    for i in range(n):
        positions.setdefault(next(data), []).append(i)
    for i in range(q):
        l, r = next(data), next(data)
        value, count = int(actual[2*i]), int(actual[2*i+1])
        indices = positions.get(value, [])
        if count != int(expected[2*i+1]) or count != bisect_left(indices, r) - bisect_left(indices, l):
            return False
    return True


def verify(directory):
    for source, expected in PROBLEMS[directory.name]:
        verify_source(directory, source, expected)


def verify_source(directory, source, expected):
    hashes = json.loads((directory / "hash.json").read_text())
    inputs = sorted(name for name in hashes if name.endswith(".in"))
    if len(inputs) != expected:
        raise ValueError(f"{source}: expected {expected} registered cases, found {len(inputs)}")
    with tempfile.TemporaryDirectory() as temp:
        binary = Path(temp) / "test"
        subprocess.run([os.getenv("CXX", "c++"), "-std=c++23", "-O2", "-I", str(ROOT),
                        str(ROOT / "examples" / source), "-o", str(binary)], check=True)
        for name in inputs:
            src = directory / "in" / name
            ref = directory / "out" / (src.stem + ".out")
            for path in (src, ref):
                if hashlib.sha256(path.read_bytes()).hexdigest() != hashes[path.name]:
                    raise ValueError(f"Unexpected test data: {path}")
            with src.open("rb") as f:
                result = subprocess.run([str(binary)], stdin=f, stdout=subprocess.PIPE,
                                        check=True, timeout=20)
            got, answer = result.stdout.split(), ref.read_bytes().split()
            ok = check_mode(src, got, answer) if directory.name == "static_range_mode_query" else got == answer
            if not ok:
                raise AssertionError(f"Wrong answer: {source} {name}")
    print(f"{source}: {len(inputs)} Library Checker cases passed", flush=True)


if __name__ == "__main__":
    if sys.argv[1:] == ["--list"]:
        print(*PROBLEMS, sep="\n")
    else:
        for directory in sys.argv[1:]:
            verify(Path(directory))
        if len(sys.argv) == 1:
            sys.exit("Pass generated problem directories or --list")
