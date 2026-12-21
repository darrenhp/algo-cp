"""Run the randomized C++ suites with reproducible seeds and optional sanitizers."""

import argparse
import os
import subprocess
import tempfile
import time
from datetime import datetime
from pathlib import Path

from shared import ROOT


def run(args):
    flags = [os.getenv("CXX", "clang++"), "-std=c++23", "-O1", "-I", str(ROOT), "-I", str(ROOT.parents[1]/"include")]
    if args.sanitize:
        flags.extend(
            [
                "-fsanitize=address,undefined",
                "-fno-sanitize-recover=all",
                "-fno-omit-frame-pointer",
                "-gline-tables-only" if "clang" in flags[0] else "-g1",
            ]
        )
    suites = {p.stem: p for p in sorted((ROOT / "tests").glob("*.cpp"))}
    deadline = args.until.timestamp() if args.until else None

    def execute(cmd, timeout=180, **options):
        if deadline:
            timeout = min(timeout, deadline - time.time())
            if timeout <= 0:
                return False
        try:
            subprocess.run(cmd, timeout=timeout, check=True, **options)
        except subprocess.TimeoutExpired:
            if deadline and time.time() >= deadline:
                return False
            raise
        return True

    with tempfile.TemporaryDirectory() as tmp:
        programs = []
        for name in args.suite or suites:
            exe = Path(tmp) / name
            print("compile", name, flush=True)
            if not execute([*flags, str(suites[name]), "-o", str(exe)]):
                return
            programs.append(exe)
        seed = args.seed
        while True:
            for exe in programs:
                try:
                    if not execute(
                        [str(exe)],
                        env={**os.environ, "CP_GRAPH_SEED": str(seed)},
                        stdout=subprocess.DEVNULL,
                    ):
                        return
                except subprocess.SubprocessError:
                    print(
                        f"Replay with --suite {exe.name} --seed {seed}"
                        + (" --sanitize" if args.sanitize else ""),
                        flush=True,
                    )
                    raise
            print(
                f"{datetime.now().isoformat(timespec='seconds')} seed={seed} passed={len(programs)}",
                flush=True,
            )
            if not deadline:
                return
            seed = (seed + 1) % (2**32)
            time.sleep(min(args.interval, max(0, deadline - time.time())))
            if time.time() >= deadline:
                return


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--seed", type=int, default=0)
    parser.add_argument(
        "--suite",
        action="append",
        choices=sorted(p.stem for p in (ROOT / "tests").glob("*.cpp")),
    )
    parser.add_argument("--sanitize", action="store_true")
    parser.add_argument(
        "--until",
        type=datetime.fromisoformat,
        help="ISO 8601 deadline, e.g. 2027-01-01T08:00:00+08:00",
    )
    parser.add_argument(
        "--interval", type=float, default=0, help="Seconds between passes"
    )
    args = parser.parse_args()
    if not 0 <= args.seed < 2**32 or args.interval < 0:
        parser.error("Expected a 32-bit unsigned seed and a nonnegative interval")
    run(args)
