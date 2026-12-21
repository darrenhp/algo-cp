"""Compile and run large deterministic cases locally. No network or judge required."""
import os
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def check(task, data, expected):
    with tempfile.TemporaryDirectory() as tmp:
        exe = Path(tmp) / "solve"
        subprocess.run([os.getenv("CXX", "g++"), "-O2", "-std=c++23", "-I../../include/string",
                        f"verify/cf{task}.cpp", "-o", exe], cwd=ROOT, check=True)
        result = subprocess.run([exe], input=data, text=True, stdout=subprocess.PIPE, check=True)
        if result.stdout != expected:
            raise ValueError(f"CF {task} output mismatch: {result.stdout[:80]!r}")
        print(f"CF {task} OK")


if __name__ == "__main__":
    n = 400_000
    chain = "".join(f"2 {i} a\n" for i in range(1, n))
    check("1207g", f"{n}\n1 a\n{chain}{n}\n" + f"{n} a\n" * n, f"{n}\n" * n)
    word = "a" * 1_000_000
    check("163e", f"1 1\n{word}\n?{word}\n", "1\n")
    check("932g", word + "\n", str(pow(2, 499_999, 1_000_000_007)) + "\n")
    check("906e", ("a" * 500_000 + "\n") * 2, "0\n")
    # 每个文档只有一个字符，覆盖平局与全零两条查询分支。
    docs = "a\n" * 50_000
    queries = "2 50000 1 1\n1 50000 1 2\n" * 250_000
    check("666e", "a" * 500_000 + "\n50000\n" + docs + "500000\n" + queries,
          "2 1\n1 0\n" * 250_000)
    check("700e", "200000\n" + "a" * 200_000 + "\n", "200000\n")
