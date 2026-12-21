"""Compile the same standalone solutions as the browser, then validate their output."""

import argparse
import hashlib
import json
import os
from pathlib import Path
import platform
import re
import subprocess
import tempfile
import time
from cases import small, large

ROOT = Path(__file__).resolve().parents[1]
SOL = ROOT / "tests/solutions"
REPORT = ROOT / "web/verification.json"
TRIALS = 32


def stress_size(key):
    return {
        "dag_reachability": 50000,
        "two_sat": 100000,
        "johnson": 3000,
        "vertex_cut": 100,
        "quota_matching": 200,
        "kuhn_munkres": 500,
        "weighted_bipartite_matching": 30000,
        "cactus": 10000,
        "edge_coloring": 100000,
        "planar_dual": 1000,
        "replacement_paths": 1000,
        "k_shortest_walk": 100000,
        "dominator": 100000,
        "max_closure": 1000,
        "tree_mo": 40_000,
        "tree_mo_updates": 100_000,
    }.get(key, 200_000)


def sources():
    for key, (title, url, tip) in json.loads(
        (SOL / "problems.json").read_text()
    ).items():
        inc, body = (SOL / f"{key}.cpp").read_text().split("\n", 1)
        path = re.fullmatch(r'#include "(graph/.+\.hpp)"', inc)[1]
        assert Path(path).stem == key
        yield key, dict(title=title, url=url, tip=tip, body=body, path=path)


def fingerprint():
    from shared import SOURCE, bundle
    _, dependencies = bundle(sorted(SOURCE.glob("*/*.hpp")))
    h = hashlib.sha256()
    for file in sorted(
        [
            Path(__file__),
            ROOT / "tools/cases.py",
            ROOT / "tests/interface.cpp",
            ROOT / "tests/seed.hpp",
            *SOL.glob("*.*"),
            *dependencies,
        ]
    ):
        h.update(
            str(file.relative_to(ROOT.parents[1])).encode() + b"\0" + file.read_bytes() + b"\0"
        )
    return h.hexdigest()


def attach(items):
    if not REPORT.exists():
        return
    data = json.loads(REPORT.read_text())
    if data["sha256"] != fingerprint():
        print("Verification expired. Run python3 tools/quality.py --record")
        return
    by_id = {x["id"]: x for x in items}
    for key, sol in sources():
        assert by_id[key]["path"] == sol["path"]
        by_id[key]["solution"] = dict(
            **sol,
            **data["results"][key],
            machine=data["machine"],
            n=stress_size(key),
            trials=TRIALS,
        )


def check(exe, key, case, measure=False):
    data, expected = case
    mac = platform.system() == "Darwin"
    cmd = [str(exe)]
    if measure:
        cmd = ["/usr/bin/time", *(["-l"] if mac else ["-f", "%M"]), *cmd]
    start = time.perf_counter()
    p = subprocess.run(
        cmd, input=data, text=True, capture_output=True, timeout=25, check=True
    )
    ms = round((time.perf_counter() - start) * 1000)
    if key == "mst_classification":
        got = [
            {"none": 0, "at least one": 1, "any": 2}[x] for x in p.stdout.splitlines()
        ]
    elif key == "two_sat":
        tokens = p.stdout.split()
        if tokens == ["IMPOSSIBLE"]:
            got = [0]
        else:
            header, *rows = data.splitlines()
            n, m = map(int, header.split())
            assert len(tokens) == m and set(tokens) <= {"+", "-"} and len(rows) == n
            for row in rows:
                a, x, b, y = row.split()
                assert tokens[int(x) - 1] == a or tokens[int(y) - 1] == b
            got = [1]
    elif key in ("failure_connectivity", "dag_reachability"):
        got = [{"YES": 1, "NO": 0}[x] for x in p.stdout.split()]
    else:
        got = list(map(int, p.stdout.split()))
    if key == "kuhn_munkres":
        header, *rows = data.splitlines()
        n, m = map(int, header.split())
        weight = {}
        for row in rows:
            u, v, w = map(int, row.split())
            weight[u, v] = w
        value, *match = got
        assert len(weight) == m and sorted(match) == list(range(1, n + 1))
        assert sum(weight[u, v] for v, u in enumerate(match, 1)) == value
        got = [value]
    if key == "edge_coloring":
        header, *rows = data.splitlines()
        l, r, m = map(int, header.split())
        count, *colors = got
        assert len(colors) == len(rows) == m
        used = set()
        for row, c in zip(rows, colors):
            u, v = map(int, row.split())
            assert 0 <= c < count and (u, c) not in used and (l + v, c) not in used
            used.update(((u, c), (l + v, c)))
        got = [count]
    if key == "quota_matching":
        header, *rows = data.splitlines()
        n = int(header)
        a = [list(map(int, row.split())) for row in rows]
        cost, *ids = got
        u, v = ids[::2], ids[1::2]
        assert sorted(u) == sorted(v) == list(range(1, n + 1))
        assert cost == sum(a[i - 1][j - 1] for i, j in zip(u, v))
        got = [cost]
    if key == "vertex_cut":
        header, *rows, prices = data.splitlines()
        n, m = map(int, header.split())
        costs = list(map(int, prices.split()))
        cost, count, *selected = got
        removed = set(selected)
        assert len(removed) == count == len(selected) and all(
            1 < u < n for u in selected
        )
        assert sum(costs[u - 1] for u in selected) == cost and len(rows) == m
        adj = [[] for _ in range(n + 1)]
        for row in rows:
            u, v = map(int, row.split())
            adj[u].append(v)
            adj[v].append(u)
        seen = {1}
        queue = [1]
        for u in queue:
            for v in adj[u]:
                if v not in removed and v not in seen:
                    seen.add(v)
                    queue.append(v)
        assert n not in seen
        got = [cost]
    if key == "shortest_path" and expected != [-1]:
        # Any simple optimal route is valid. Check the entire witness.
        header, *arcs = data.splitlines()
        n, m, s, t = map(int, header.split())
        w = {(u, v): c for u, v, c in (map(int, row.split()) for row in arcs)}
        cost, count, *route = got
        assert len(w) == m and 0 < count < n and len(route) == 2 * count
        seen = {s}
        total = 0
        for u, v in zip(route[::2], route[1::2]):
            assert u == s and v not in seen
            total += w[u, v]
            seen.add(v)
            s = v
        assert s == t and total == cost
        got = [cost]
    if key == "strongly_connected_components":
        count, *ids = got
        rep = {}
        got = [rep.setdefault(v, i) for i, v in enumerate(ids)]
        assert count == len(rep) and set(rep) == set(range(1, count + 1))
    if got != expected:
        raise ValueError((key, data[:400], got[:20], expected[:20]))
    if measure:
        rss = (
            int(re.search(r"(\d+)\s+maximum resident set size", p.stderr)[1])
            if mac
            else int(p.stderr.strip()) * 1024
        )
        return dict(ms=ms, mib=round(rss / 2**20, 1))


def run(record):
    cc = os.getenv("CXX", "g++")
    machine = (
        f"{platform.system()} {platform.machine()} · "
        + subprocess.check_output([cc, "--version"], text=True).splitlines()[0]
    )
    results = {}
    stamp = fingerprint()
    with tempfile.TemporaryDirectory() as tmp:
        exe = Path(tmp) / "test"
        src = Path(tmp) / "solution.cpp"
        flags = [cc, "-std=c++23", "-O2", "-o", str(exe)]
        subprocess.run(
            [*flags, "-I", str(ROOT), "-I", str(ROOT.parents[1]/"include"), str(ROOT / "tests/interface.cpp")], check=True
        )
        subprocess.run([str(exe)], check=True, timeout=10)
        for key, sol in sources():
            from shared import SOURCE, render
            src.write_text(render(SOURCE / Path(sol["path"]).relative_to("graph")) + "\n" + sol["body"])
            subprocess.run([*flags, str(src)], check=True)
            for seed in range(TRIALS):
                check(exe, key, small(key, seed))
            results[key] = {
                shape: check(
                    exe, key, large(key, shape == "star", stress_size(key)), True
                )
                for shape in ["chain", "star"]
            }
            print(key, results[key], flush=True)
    assert stamp == fingerprint()
    if record:
        REPORT.write_text(
            json.dumps(dict(sha256=stamp, machine=machine, results=results), indent=2)
            + "\n"
        )


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--record", action="store_true")
    run(parser.parse_args().record)
