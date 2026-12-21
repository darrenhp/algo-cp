"""对展开后的 CF 解题程序运行公开样例和固定种子的小规模对拍。"""
import itertools
import json
import math
from pathlib import Path
import random
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
BIN = Path(sys.argv[1])
rng = random.Random(744)
rounds = 40


def check(problem, data, expected):
    output = subprocess.check_output([BIN / problem], input=data, text=True, timeout=10)
    actual, want = output.split(), expected.split()
    ok = actual == want
    if problem in ("600D", "598F", "744D") and want != ["-1"]:
        tol = 1e-4 if problem == "744D" else 1e-6
        ok = len(actual) == len(want) and all(
            math.isclose(float(a), float(b), abs_tol=tol, rel_tol=tol)
            for a, b in zip(actual, want)
        )
    if not ok:
        raise AssertionError(f"{problem}\n{data}\n期望 {expected}\n实际 {output}")


def lines(rows):
    return "".join(" ".join(map(str, row)) + "\n" for row in rows)


def rect(x, y, w, h):
    return [(x, y), (x + w, y), (x + w, y + h), (x, y + h)]


def circle():
    # 两等半径圆独立使用圆心角公式。
    r = rng.randint(1, 100)
    d = rng.randint(0, 2 * r + 2)
    t = 2 * math.acos(min(1, d / (2 * r)))
    check("600D", f"0 0 {r}\n{d} 0 {r}\n", str(r * r * (t - math.sin(t))))


def cities():
    # 三个轴对齐矩形的重心取值范围可逐坐标直接求出。
    data = ""
    left = right = bottom = top = 0
    for _ in range(3):
        x, y = rng.randint(-8, 0), rng.randint(-8, 0)
        w, h = rng.randint(1, 12), rng.randint(1, 12)
        p = rect(x, y, w, h)
        k = rng.randrange(4)
        data += "4\n" + lines(p[k:] + p[:k])
        left += x
        right += x + w
        bottom += y
        top += y + h
    queries = list(itertools.product(range(-8, 13), repeat=2))
    ans = ["YES" if left <= 3*x <= right and bottom <= 3*y <= top else "NO"
           for x, y in queries]
    check("87E", data + f"{len(queries)}\n" + lines(queries), " ".join(ans))


def lattice():
    # 逐段枚举实际格点，直接取并集。
    occupied, used, seg = set(), set(), []
    while len(seg) < 12:
        x, y, u, v = [rng.randint(-6, 6) for _ in range(4)]
        g = math.gcd(u - x, v - y)
        if not g:
            continue
        a, b = (u - x) // g, (v - y) // g
        if (a, b) < (0, 0):
            a, b = -a, -b
        key = a, b, a*y - b*x
        if key in used:
            continue
        used.add(key)
        seg.append((x, y, u, v))
        occupied.update((x + i*(u-x)//g, y + i*(v-y)//g) for i in range(g+1))
    check("1036E", f"{len(seg)}\n" + lines(seg), str(len(occupied)))


def sections():
    # 将凹多边形分成三个矩形，单独裁剪参数区间后求并。
    p = [(0, 0), (6, 0), (6, 5), (4, 5), (4, 2), (2, 2), (2, 5), (0, 5)]
    if rng.randrange(2):
        p.reverse()
    queries = [(0, 2, 6, 2), (0, 5, 6, 5), (0, 0, 1, -1), (2, 5, 2, 2)]
    for _ in range(15):
        x, y, u, v = [rng.randint(-2, 8) for _ in range(4)]
        if (x, y) != (u, v):
            queries.append((x, y, u, v))
    ans = []
    for x, y, u, v in queries:
        ranges = []
        for l, b, r, t in [(0, 0, 6, 2), (0, 2, 2, 5), (4, 2, 6, 5)]:
            lo, hi = -math.inf, math.inf
            for a, d, lower, upper in [(x, u-x, l, r), (y, v-y, b, t)]:
                if d:
                    s, e = sorted(((lower-a)/d, (upper-a)/d))
                    lo, hi = max(lo, s), min(hi, e)
                elif not lower <= a <= upper:
                    hi = -math.inf
            if lo < hi:
                ranges.append((lo, hi))
        end, length = -math.inf, 0
        for l, r in sorted(ranges):
            length += max(0, r - max(l, end))
            end = max(end, r)
        ans.append(str(length * math.hypot(u-x, v-y)))
    data = f"{len(p)} {len(queries)}\n" + lines(p) + lines(queries)
    check("598F", data, " ".join(ans))


def empty_disk():
    # 用四角保证有界。枚举三点外接圆，分母清除后用整数检查所有红蓝点。
    pts = rng.sample(list(itertools.product(range(2, 20), repeat=2)), 9)
    red, blue = pts[:3], pts[3:] + rect(1, 1, 20, 20)
    best = 0
    for (x, y), (u, v), (a, b) in itertools.combinations(blue + red, 3):
        u, v, a, b = u-x, v-y, a-x, b-y
        d = 2*(u*b-v*a)
        if not d:
            continue
        s, t = u*u+v*v, a*a+b*b
        cx, cy = s*b-t*v, t*u-s*a
        radius = cx*cx + cy*cy

        def dist(p):
            return ((p[0]-x)*d-cx)**2 + ((p[1]-y)*d-cy)**2

        if min(map(dist, red)) <= radius <= min(map(dist, blue)):
            best = max(best, math.sqrt(radius)/abs(d))
    check("744D", f"{len(red)} {len(blue)}\n" + lines(red+blue), str(best))


samples = json.loads((ROOT / "verify/codeforces/samples.json").read_text())
for problem, cases in samples.items():
    for data, answer in cases:
        check(problem, data, answer)
# 外切、内切、重复交点、共圆、红点落在蓝点凸包边界。
check("600D", "0 0 5\n8 0 3\n", "0")
check("600D", "0 0 5\n2 0 3\n", str(9 * math.pi))
check("1036E", "3\n-1 0 1 0\n0 -1 0 1\n-1 -1 1 1\n", "7")
check("744D", "1 4\n2 2\n1 1\n1 3\n3 3\n3 1\n", str(math.sqrt(2)))
check("744D", "1 4\n2 1\n1 1\n1 3\n3 3\n3 1\n", "-1")
for _ in range(rounds):
    for generate in (circle, cities, lattice, sections, empty_disk):
        generate()
print(f"CF 样例 {sum(map(len, samples.values()))} 组，随机对拍 {rounds * 5} 组通过")
