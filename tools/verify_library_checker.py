"""Run the standalone program against an already generated Library Checker data set."""
import hashlib
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def verify(directory):
    source = {"persistent_range_affine_range_sum": "persistent_affine.cpp",
              "persistent_unionfind": "persistent_unionfind.cpp",
              "range_parallel_unionfind": "range_parallel_unionfind.cpp",
              "point_set_range_composite": "point_set_range_composite.cpp",
              "range_set_range_composite": "range_set_range_composite.cpp"}[directory.name]
    hashes = json.loads((directory / "hash.json").read_text())
    inputs = sorted(name for name in hashes if name.endswith(".in"))
    if not inputs:
        raise ValueError("No registered test inputs")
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
    print(f"{len(inputs)} Library Checker cases passed")


if __name__ == "__main__":
    verify(Path(sys.argv[1]))
