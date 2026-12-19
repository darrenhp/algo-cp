"""Run the standalone program against an already generated Library Checker data set."""
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]


PROBLEMS = {
    item["problem"]: (name + ".cpp", item["officialCases"])
    for name, item in json.loads((ROOT / "examples/cases.json").read_text()).items()
    if "officialCases" in item
}


def verify(directory):
    source, expected = PROBLEMS[directory.name]
    hashes = json.loads((directory / "hash.json").read_text())
    inputs = sorted(name for name in hashes if name.endswith(".in"))
    if len(inputs) != expected:
        raise ValueError(f"{source}: expected {expected} registered cases, found {len(inputs)}")
    with tempfile.TemporaryDirectory() as temp:
        binary = Path(temp) / "test"
        subprocess.run([os.getenv("CXX", "c++"), "-std=c++20", "-O2", "-I", str(ROOT),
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
            if result.stdout.split() != ref.read_bytes().split():
                raise AssertionError(f"Wrong answer: {name}")
    print(f"{source}: {len(inputs)} Library Checker cases passed", flush=True)


if __name__ == "__main__":
    if sys.argv[1:] == ["--list"]:
        print(*PROBLEMS, sep="\n")
    else:
        for directory in sys.argv[1:]:
            verify(Path(directory))
        if len(sys.argv) == 1:
            sys.exit("Pass generated problem directories or --list")
