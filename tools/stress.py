"""Compile each selected differential test once and run consecutive input seeds."""
import argparse
import os
from pathlib import Path
import subprocess
import tempfile
import time

ROOT = Path(__file__).resolve().parents[1]
SUITES = {p.stem: p for p in sorted((ROOT / "tests").glob("*.cpp"))}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("suites", nargs="*", help="test names without .cpp, default all")
    parser.add_argument("--seed", type=int, default=1, help="first 32-bit seed")
    parser.add_argument("--rounds", type=int, default=1)
    parser.add_argument("--sanitize", action="store_true", help="enable ASan and UBSan")
    parser.add_argument("--timeout", type=int, default=90, help="seconds per test process")
    args = parser.parse_args()
    if args.rounds < 1 or args.timeout < 1 or args.seed < 0 or args.seed + args.rounds > 2**32:
        parser.error("use positive rounds and timeout, and seeds in [0, 2^32)")
    suites = args.suites or list(SUITES)
    for name in suites:
        if name not in SUITES:
            parser.error(f"unknown test {name}, choose from {', '.join(SUITES)}")
    flags = ["-std=c++20", "-I", str(ROOT)]
    if args.sanitize:
        flags.extend(["-O1", "-g", "-fsanitize=address,undefined", "-fno-sanitize-recover=all"])
    else:
        flags.append("-O2")
    with tempfile.TemporaryDirectory() as tmp:
        for name in suites:
            print(f"Compiling {name}", flush=True)
            subprocess.run([os.getenv("CXX", "c++"), *flags, str(SUITES[name]),
                            "-o", str(Path(tmp) / name)], check=True)
        start = time.monotonic()
        for i in range(args.rounds):
            seed = args.seed + i
            for name in suites:
                try:
                    subprocess.run([str(Path(tmp) / name)], timeout=args.timeout, check=True,
                                   env=dict(os.environ, CP_DS_SEED=str(seed)))
                except (subprocess.CalledProcessError, subprocess.TimeoutExpired) as exc:
                    mode = " --sanitize" if args.sanitize else ""
                    raise SystemExit(f"{exc}\nReplay: python3 tools/stress.py{mode} "
                                     f"--timeout {args.timeout} --seed {seed} {name}") from exc
            if i == 0 or (i + 1) % 10 == 0 or i + 1 == args.rounds:
                print(f"Passed through seed {seed} ({i+1}/{args.rounds}, "
                      f"{len(suites)} suites, {time.monotonic()-start:.1f}s)", flush=True)


if __name__ == "__main__":
    main()
