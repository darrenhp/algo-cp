"""Independent small-instance oracles for the complete programs."""

import heapq
import itertools
import random


def lines(rows):
    return "".join(" ".join(map(str, row)) + "\n" for row in rows)


def path(edges, u, v):
    queue = [[u]]
    for p in queue:
        if p[-1] == v:
            return p
        for a, b in edges:
            if b == p[-1]:
                a, b = b, a
            if a == p[-1] and b not in p:
                queue.append(p + [b])
    return []


def small(key, seed):
    r = random.Random(seed)
    n = r.randint(2, 7)
    vertices = range(n)
    edges = [(r.randrange(v), v) for v in range(1, n)]
    tree = lines((u + 1, v + 1) for u, v in edges)
    if key == "kuhn_munkres":
        w = {
            (u, v): r.randint(-20, 20)
            for u in vertices
            for v in vertices
            if u == v or r.randrange(2)
        }
        best = max(
            sum(w[u, v] for u, v in enumerate(p))
            for p in itertools.permutations(vertices)
            if all((u, v) in w for u, v in enumerate(p))
        )
        return f"{n} {len(w)}\n" + lines(
            (u + 1, v + 1, x) for (u, v), x in w.items()
        ), [best]
    if key == "weighted_bipartite_matching":
        offers = [
            (r.randint(1, n), r.randint(1, n), r.randint(1, 100))
            for _ in range(r.randint(1, 11))
        ]
        best = []
        for k in range(1, n + 1):
            value = max(
                (
                    sum(x for u, v, x in chosen)
                    for chosen in itertools.combinations(offers, k)
                    if len({u for u, v, x in chosen})
                    == len({v for u, v, x in chosen})
                    == k
                ),
                default=0,
            )
            if not value:
                break
            best.append(value)
        return f"{len(offers)}\n" + lines(offers), [len(best), *best]
    if key == "edge_coloring":
        m = r.randint(1, 8)
        pairs = [(r.randrange(n), r.randrange(m)) for _ in range(1 + seed)]
        return f"{n} {m} {len(pairs)}\n" + lines(pairs), [
            max(max(col.count(v) for v in col) for col in zip(*pairs))
        ]
    if key == "distance_histogram":
        ans = [0] * n
        for u, v in itertools.combinations(vertices, 2):
            ans[len(path(edges, u, v)) - 1] += 1
        return f"{n}\n" + lines(edges), ans[1:]
    if key == "planar_dual":
        n, m = 3, 3 + seed % 2
        arcs = []
        data = f"{n} {m}\n"
        for di, dj in [(0, 1), (1, 0), (1, 1)]:
            for i in range(n - di):
                row = []
                for j in range(m - dj):
                    u = i * m + j
                    w = r.randint(1, 100)
                    arcs.append((u, u + di * m + dj, w))
                    row.append(w)
                data += lines([row])
        cost = min(
            sum(w for u, v, w in arcs if (mask >> u ^ mask >> v) & 1)
            for mask in range(1, 1 << (n * m - 1), 2)
        )
        return data, [cost]
    if key == "dominator":
        arcs = {(u, u + 1) for u in range(n - 1)}
        arcs.update((r.randrange(n), r.randrange(n)) for _ in range(seed % 16))
        critical = []
        for skip in vertices:
            seen = {0} if skip else set()
            for _ in vertices:
                for u, v in arcs:
                    if u in seen and v != skip:
                        seen.add(v)
            if n - 1 not in seen:
                critical.append(skip + 1)
        return f"{n} {len(arcs)}\n" + lines((u + 1, v + 1) for u, v in sorted(arcs)), [
            len(critical),
            *critical,
        ]
    if key == "replacement_paths":
        n = max(n, 3)
        pairs = [
            (i, j, r.randint(1, 20))
            for i, j in itertools.combinations(range(n), 2)
            if j == i + 1 or (i == 0 and j == n - 1) or r.randrange(2)
        ]
        worst = 0
        for skip in range(len(pairs)):
            d = [0] + [10**9] * (n - 1)
            for _ in range(n):
                for j, (u, v, w) in enumerate(pairs):
                    if j != skip:
                        d[v] = min(d[v], d[u] + w)
                        d[u] = min(d[u], d[v] + w)
            worst = max(worst, d[-1])
        return f"{n} {len(pairs)}\n" + lines((u + 1, v + 1, w) for u, v, w in pairs), [
            worst
        ]
    if key == "k_shortest_walk":
        k = r.randint(1, 10)
        arcs = [(i, (i + 1) % n, r.randint(1, 5)) for i in vertices]
        arcs.extend(
            (r.randrange(n), r.randrange(n), r.randint(1, 9)) for _ in range(seed % 15)
        )
        q = [(0, 0)]
        seen = [0] * n
        ans = []
        while len(ans) < k:
            d, u = heapq.heappop(q)
            if seen[u] >= k:
                continue
            seen[u] += 1
            if u == n - 1:
                ans.append(d)
            for x, v, w in arcs:
                if x == u:
                    heapq.heappush(q, (d + w, v))
        return f"{n} {len(arcs)} {k}\n" + lines(
            (u + 1, v + 1, w) for u, v, w in arcs
        ), ans
    if key == "cactus":
        graph = []
        i = 1
        while i < n:
            u = r.randrange(i)
            length = r.randint(1, n - i)
            chain = [u, *range(i, i + length)]
            if length > 1:
                chain.append(u)
            graph.extend((u, v, r.randint(1, 100000)) for u, v in zip(chain, chain[1:]))
            i += length
        r.shuffle(graph)
        d = [[0 if u == v else 10**12 for v in vertices] for u in vertices]
        for u, v, w in graph:
            d[u][v] = d[v][u] = w
        for k in vertices:
            for u in vertices:
                for v in vertices:
                    d[u][v] = min(d[u][v], d[u][k] + d[k][v])
        qs = list(itertools.product(vertices, repeat=2))
        return f"{n} {len(graph)} {len(qs)}\n" + lines(
            (u + 1, v + 1, w) for u, v, w in graph
        ) + lines((u + 1, v + 1) for u, v in qs), [d[u][v] for u, v in qs]
    if key == "quota_matching":
        a = [[r.randint(1, 15) for _ in vertices] for _ in vertices]
        return f"{n}\n" + lines(a), [
            min(
                sum(a[i][j] for i, j in enumerate(p))
                for p in itertools.permutations(vertices)
            )
        ]
    if key == "edge_link_cut":
        weights = {e: r.randint(1, 10**9) for e in edges}
        data = (
            f"{n}\n"
            + lines((u + 1, v + 1, w) for (u, v), w in weights.items())
            + "40\n"
        )
        out = []
        for i in range(40):
            if i % 3:
                u, v = r.choices(vertices, k=2)
                data += f"2 {u + 1} {v + 1}\n"
                route = path(edges, u, v)
                out.append(
                    sum(weights[min(a, b), max(a, b)] for a, b in zip(route, route[1:]))
                )
            else:
                j = r.randrange(n - 1)
                weights[edges[j]] = w = r.randint(1, 10**9)
                data += f"1 {j + 1} {w}\n"
        return data, out
    if key == "lazy_hld":
        a = [r.randint(1, 50) for _ in vertices]
        data = f"{n} 40\n" + lines([a]) + tree
        out = []
        for i in range(40):
            u, v = r.choices(vertices, k=2)
            if i % 3:
                data += f"2 {u + 1} {v + 1}\n"
                out.append(max(a[x] for x in path(edges, u, v)))
            else:
                a[u] = r.randint(1, 50)
                data += f"1 {u + 1} {a[u]}\n"
        return data, out
    if key == "max_closure":
        a = [r.randint(1, 20) for _ in vertices]
        projects = [
            (u, v, r.randint(1, 24))
            for u, v in itertools.combinations(vertices, 2)
            if r.randrange(2) or (u, v) == (0, 1)
        ]
        best = max(
            sum(w for u, v, w in projects if mask >> u & 1 and mask >> v & 1)
            - sum(a[u] for u in vertices if mask >> u & 1)
            for mask in range(1 << n)
        )
        return f"{n} {len(projects)}\n" + lines([a]) + lines(
            (u + 1, v + 1, w) for u, v, w in projects
        ), [best]
    if key == "vertex_cut":
        n = max(3, n)
        pairs = [
            (u, v)
            for u, v in itertools.combinations(range(n), 2)
            if v == u + 1 or ((u, v) != (0, n - 1) and r.randrange(3) == 0)
        ]
        a = [0] + [r.randint(1, 10**9) for _ in range(n - 2)] + [0]
        best = min(
            sum(a[u] for u in range(n) if mask >> u & 1)
            for mask in range(0, 1 << (n - 1), 2)
            if not path(
                [(u, v) for u, v in pairs if not (mask >> u & 1 or mask >> v & 1)],
                0,
                n - 1,
            )
        )
        return f"{n} {len(pairs)}\n" + lines((u + 1, v + 1) for u, v in pairs) + lines(
            [a]
        ), [best]
    if key == "two_sat":
        clauses = [
            (r.choice("+-"), r.randrange(n), r.choice("+-"), r.randrange(n))
            for _ in range(1 + seed % 22)
        ]
        ok = any(
            all(bits[x] == a or bits[y] == b for a, x, b, y in clauses)
            for bits in itertools.product("+-", repeat=n)
        )
        return f"{len(clauses)} {n}\n" + lines(
            (a, x + 1, b, y + 1) for a, x, b, y in clauses
        ), [int(ok)]
    if key == "dag_reachability":
        arcs = [(r.randrange(n), r.randrange(n)) for _ in range(seed + 1)]
        qs = list(itertools.product(vertices, repeat=2))
        d = [[i == j for j in vertices] for i in vertices]
        for i, j in arcs:
            d[i][j] = True
        for k, i, j in itertools.product(vertices, repeat=3):
            d[i][j] |= d[i][k] and d[k][j]
        return f"{n} {len(arcs)} {len(qs)}\n" + lines(
            (u + 1, v + 1) for u, v in arcs + qs
        ), [int(d[i][j]) for i, j in qs]
    if key == "incremental_mst":
        es = [(u, v, r.randint(1, 10)) for u, v in edges]
        es += [(*r.sample(vertices, 2), r.randint(1, 10)) for _ in range(20)]
        ans = []
        for end in range(n, len(es) + 1):
            seen = {0}
            cost = 0
            while len(seen) < n:
                w, u, v = min(
                    (w, u, v) for u, v, w in es[:end] if (u in seen) != (v in seen)
                )
                seen.update([u, v])
                cost += w
            ans.append(cost)
        return f"{n} 20\n" + lines((u + 1, v + 1, w) for u, v, w in es), ans
    if key == "expiry_connectivity":
        live = set(edges)
        ans = [1]
        ops = []
        for _ in range(35):
            u, v = r.sample(vertices, 2)
            edge = tuple(sorted((u, v)))
            ops.append((2 if edge in live else 1, u + 1, v + 1))
            live.symmetric_difference_update({edge})
            colors = list(vertices)
            for a, b in live:
                x, y = colors[a], colors[b]
                colors = [x if c == y else c for c in colors]
            ans.append(len(set(colors)))
        return f"{n} {n - 1} 35\n" + tree + lines(ops), ans
    if key == "tree_mo_updates":
        v = [r.randint(1, 1000000) for _ in vertices]
        w = sorted((r.randint(1, 1000000) for _ in vertices), reverse=True)
        a = [r.randrange(n) for _ in vertices]
        data = f"{n} {n} 40\n" + lines([v, w]) + tree + lines([[x + 1 for x in a]])
        ops, ans = [], []
        for i in range(40):
            x, y = r.randrange(n), r.randrange(n)
            op = r.randrange(2) if i else 1
            ops.append((op, x + 1, y + 1))
            if not op:
                a[x] = y
                continue
            colors = [a[u] for u in path(edges, x, y)]
            ans.append(sum(v[c] * sum(w[: colors.count(c)]) for c in set(colors)))
        return data + lines(ops), ans
    if key == "long_chain":
        ans = []
        for u in vertices:
            counts = [0] * n
            for v in vertices:
                route = path(edges, 0, v)
                if u in route:
                    counts[len(route) - 1 - route.index(u)] += 1
            ans.append(counts.index(max(counts)))
        return f"{n}\n" + tree, ans
    if key == "tree_mo":
        a = [r.randint(-2, 2) for _ in vertices]
        qs = list(itertools.product(vertices, repeat=2))
        r.shuffle(qs)
        return f"{n} {len(qs)}\n" + lines([a]) + tree + lines(
            (u + 1, v + 1) for u, v in qs
        ), [len({a[x] for x in path(edges, u, v)}) for u, v in qs]
    if key == "johnson":
        inf = 10**12
        h = [r.randint(-20, 20) for u in vertices]
        es = edges + [(r.randrange(n), r.randrange(n)) for _ in range(seed % 14)]
        arcs = [(u, v, h[v] - h[u] + r.randrange(5)) for u, v in es]
        if seed % 4 == 0:
            arcs.append((n - 1, n - 1, -1))
        data = f"{n} {len(arcs)}\n" + lines((u + 1, v + 1, w) for u, v, w in arcs)
        d = [[0 if u == v else inf for v in vertices] for u in vertices]
        for u, v, w in arcs:
            d[u][v] = min(w, d[u][v])
        for k, u, v in itertools.product(vertices, repeat=3):
            if d[u][k] < inf and d[k][v] < inf:
                d[u][v] = min(d[u][v], d[u][k] + d[k][v])
        if any(d[u][u] < 0 for u in vertices):
            return data, [-1]
        return data, [
            sum((v + 1) * (10**9 if row[v] == inf else row[v]) for v in vertices)
            for row in d
        ]
    if key in ("shortest_stats", "implicit_graph"):
        es = edges + [(r.randrange(n), r.randrange(n)) for _ in range(seed % 10)]
        arcs = [(u, v, r.randint(1, 8)) for u, v in es]
        data = f"{n} {len(arcs)}\n" + lines((u + 1, v + 1, w) for u, v, w in arcs)
        routes = []

        def visit(u, seen, cost, discount):
            if u == n - 1:
                routes.append((cost, len(seen) - 1, cost - discount))
                return
            for a, b, w in arcs:
                if a == u and b not in seen:
                    visit(b, seen | {b}, cost + w, max(discount, (w + 1) // 2))

        visit(0, {0}, 0, 0)
        if key == "implicit_graph":
            return data, [min(x[2] for x in routes)]
        best = min(routes)[0]
        hops = [h for d, h, _ in routes if d == best]
        return data, [best, len(hops), min(hops), max(hops)]
    if key.startswith("mst_"):
        extra = [e for e in itertools.combinations(vertices, 2) if e not in edges]
        r.shuffle(extra)
        es = [(u, v, r.randint(1, 4)) for u, v in edges + extra[:5]]
        r.shuffle(es)
        trees = []
        for ids in itertools.combinations(range(len(es)), n - 1):
            seen = {0}
            for _ in vertices:
                for i in ids:
                    u, v, _ = es[i]
                    if u in seen or v in seen:
                        seen.update([u, v])
            if len(seen) == n:
                trees.append((sum(es[i][2] for i in ids), ids))
        data = f"{n} {len(es)}\n" + lines((u + 1, v + 1, w) for u, v, w in es)
        if key == "mst_sensitivity":
            return data, [min(w for w, t in trees if i in t) for i in range(len(es))]
        best = min(trees)[0]
        opts = [t for w, t in trees if w == best]
        return data, [
            int(any(i in t for t in opts)) + int(all(i in t for t in opts))
            for i in range(len(es))
        ]
    if key == "failure_connectivity":
        es = edges + [
            e
            for e in itertools.combinations(vertices, 2)
            if e not in edges and r.randrange(4) == 0
        ]
        queries = list(itertools.product(vertices, repeat=3))
        answers = []
        for x in vertices:
            adj = [[] for _ in vertices]
            for u, v in es:
                if x not in (u, v):
                    adj[u].append(v)
                    adj[v].append(u)
            labels = [-1] * n
            for u in vertices:
                if labels[u] >= 0:
                    continue
                labels[u] = u
                q = [u]
                for a in q:
                    for b in adj[a]:
                        if labels[b] < 0:
                            labels[b] = u
                            q.append(b)
            answers.append(labels)
        data = f"{n} {len(es)} {len(queries)}\n" + lines(
            tuple(i + 1 for i in row) for row in es + queries
        )
        return data, [
            int(x not in (u, v) and answers[x][u] == answers[x][v])
            for u, v, x in queries
        ]
    if key in ("shortest_path", "shortest_dag"):
        source, target = 0, n - 1
        pairs = list(itertools.permutations(vertices, 2))
        r.shuffle(pairs)
        chosen = list(
            dict.fromkeys(
                (edges if key == "shortest_dag" else [])
                + pairs[: r.randrange(1, len(pairs) + 1)]
            )
        )
        arcs = [(u, v, r.randint(int(key == "shortest_dag"), 4)) for u, v in chosen]

        def distance(skip):
            d = [10**6] * n
            d[source] = 0
            for _ in range(n - 1):
                for u, v, w in arcs:
                    if skip not in (u, v):
                        d[v] = min(d[v], d[u] + w)
            return d[target]

        best = distance(-1)
        header = f"{n} {len(arcs)}"
        if key == "shortest_path":
            return header + f" {source} {target}\n" + lines(arcs), [
                -1 if best == 10**6 else best
            ]
        must = [u + 1 for u in vertices if distance(u) > best]
        return header + "\n" + lines((u + 1, v + 1, w) for u, v, w in arcs), [
            len(must),
            *must,
        ]
    if key in ("graph", "strongly_connected_components"):
        arcs = edges + [(r.randrange(n), r.randrange(n)) for _ in range(seed % 16)]
        arcs = [(u, v, r.randint(1, 25)) for u, v in arcs]
        d = [[0 if i == j else 10**6 for j in vertices] for i in vertices]
        for u, v, w in arcs:
            d[u][v] = min(d[u][v], w)
        for k, i, j in itertools.product(vertices, repeat=3):
            d[i][j] = min(d[i][j], d[i][k] + d[k][j])
        header = f"{n} {len(arcs)}\n"
        if key == "graph":
            return header + lines((u + 1, v + 1, w) for u, v, w in arcs), d[0]
        # Canonical representative for each equivalence class.
        ids = [
            min(j for j in vertices if d[i][j] < 10**6 and d[j][i] < 10**6)
            for i in vertices
        ]
        return header + lines((u + 1, v + 1) for u, v, w in arcs), ids
    if key in ("maxflow", "mincostflow_nonegativeloop"):
        arcs = [(r.randrange(n), r.randrange(n)) for _ in range(5)]
        arcs += [(0, n - 1), (0, n - 1)]
        arcs = [(u, v, r.randint(1, 2), r.randint(1, 9)) for u, v in arcs]
        if key == "maxflow":

            def cut(mask):
                return sum(
                    c for u, v, c, w in arcs if (mask >> u) & 1 and not (mask >> v) & 1
                )

            best = min(cut(mask) for mask in range(1, 1 << (n - 1), 2))
            return f"{n} 7\n" + lines((u + 1, v + 1, c) for u, v, c, w in arcs), [best]
        demand = seed % 5 + 1
        best = 10**6
        for flows in itertools.product(*(range(c + 1) for u, v, c, w in arcs)):
            balance = [0] * n
            cost = 0
            for (u, v, c, w), f in zip(arcs, flows):
                balance[u] -= f
                balance[v] += f
                cost += f * w
            if balance == [-demand] + [0] * (n - 2) + [demand]:
                best = min(best, cost)
        return f"{n} 7 {demand}\n" + lines(
            (u + 1, v + 1, c, w) for u, v, c, w in arcs
        ), [best if best < 10**6 else -1]
    if key == "reroot":
        return f"{n}\n" + tree, [
            sum(len(path(edges, u, v)) - 1 for v in vertices) for u in vertices
        ]
    if key in ("centroid_decomposition", "edge_decomposition"):
        k = r.randrange(1, n)
        count = sum(
            len(path(edges, u, v)) == k + 1
            for u, v in itertools.combinations(vertices, 2)
        )
        return f"{n} {k}\n" + tree, [count]
    weights = [r.randrange(1, 20) for _ in vertices]
    data = f"{n} 24\n"
    if key != "nearest_marked":
        data += lines([weights])
    data += lines(edges) if key == "link_cut" else tree
    red, ans, ops = {0}, [], []
    for i in range(24):
        u, v, x = r.randrange(n), r.randrange(n), r.randrange(1, 20)
        if key == "link_cut" and i % 4 == 0:
            a, b = edges.pop(r.randrange(len(edges)))
            u, v = r.choice(
                [(s, t) for s in vertices for t in vertices if not path(edges, s, t)]
            )
            edges.append((u, v))
            ops.append((0, a, b, u, v))
        elif i % 2 == 0:
            if key == "nearest_marked":
                red.add(u)
                ops.append((1, u + 1))
            elif key == "hld":
                weights[u] = x
                ops.append((1, u + 1, x))
            else:
                weights[u] += x
                ops.append((1, u, x))
        elif key == "nearest_marked":
            ans.append(min(len(path(edges, u, w)) - 1 for w in red))
            ops.append((2, u + 1))
        else:
            if key == "hld":
                v = 0
                ops.append((2, u + 1))
            else:
                ops.append((2, u, v))
            ans.append(sum(weights[w] for w in path(edges, u, v)))
    return data + lines(ops), ans


def large(key, star, n):
    def edges():
        return ((1 if star else i, i + 1) for i in range(1, n))

    if key == "kuhn_munkres":
        if star:
            return f"{n} {n * n}\n" + lines(
                (u, v, v) for u in range(1, n + 1) for v in range(1, n + 1)
            ), [n * (n + 1) // 2]
        return f"{n} {n}\n" + lines((u + 1, (u + 1) % n + 1, -u) for u in range(n)), [
            -n * (n - 1) // 2
        ]
    if key == "weighted_bipartite_matching":
        k = 1 if star else 150
        return f"{n}\n" + lines(
            (1 if star else u % 150 + 1, u % 150 + 1, 10**9) for u in range(n)
        ), [k, *[i * 10**9 for i in range(1, k + 1)]]
    if key == "edge_coloring":
        return f"{n} {n} {n}\n" + lines((0 if star else i, i) for i in range(n)), [
            n if star else 1
        ]
    if key == "distance_histogram":
        a = (
            [n - 1, (n - 1) * (n - 2) // 2] + [0] * (n - 3)
            if star
            else list(range(n - 1, 0, -1))
        )
        return f"{n}\n" + lines((u - 1, v - 1) for u, v in edges()), a
    if key == "planar_dual":
        # Three edge-disjoint routes along both boundary arcs and the diagonal.
        data = f"{n} {n}\n"
        for di, dj in [(0, 1), (1, 0), (1, 1)]:
            row = ["1"] * (n - dj)
            if star:
                row[0] = "2"
            data += " ".join(row) + "\n"
            data += (" ".join(["1"] * (n - dj)) + "\n") * (n - di - 1)
        return data, [3]
    if key == "dominator":
        arcs = list(edges())
        if star:
            arcs.extend((i, n) for i in range(2, n))
        ans = [1, n] if star else list(range(1, n + 1))
        return f"{n} {len(arcs)}\n" + lines(arcs), [len(ans), *ans]
    if key == "replacement_paths":
        pairs = [(u, v, 1) for u, v in edges()]
        if star:
            pairs.extend((i, n, 1) for i in range(2, n))
        else:
            pairs.append((1, n, n))
        return f"{n} {len(pairs)}\n" + lines(pairs), [2 if star else n]
    if key == "k_shortest_walk":
        if star:
            arcs = [(1, i, 1) for i in range(2, n)] + [(i, n, 1) for i in range(2, n)]
            ans = [2] * 10
        else:
            arcs = [(u, v, 1) for u, v in edges()] + [(n, 1, 1)]
            ans = [i * n - 1 for i in range(1, 11)]
        return f"{n} {len(arcs)} 10\n" + lines(arcs), ans
    if key == "cactus":
        graph = [(u, v, 1) for u, v in edges()]
        if star:
            graph.extend((i, i + 1, 1) for i in range(2, n, 2))
        else:
            graph.extend((i, i + 2, 1) for i in range(1, n - 1, 2))
        return f"{n} {len(graph)} {n}\n" + lines(graph) + lines(
            (1, i) for i in range(1, n + 1)
        ), [int(i != 1) if star else i // 2 for i in range(1, n + 1)]
    if key == "quota_matching":
        a = [
            [1 + (int(i != j) if not star else int(j != 0)) for j in range(n)]
            for i in range(n)
        ]
        return f"{n}\n" + lines(a), [2 * n - 1 if star else n]
    if key == "edge_link_cut":
        data = f"{n}\n" + lines((u, v, 1) for u, v in edges()) + f"{n}\n"
        data += lines(
            op for i in range(1, n // 2 + 1) for op in [(1, i, 10**9), (2, 1, i + 1)]
        )
        return data, [10**9 * (1 if star else i) for i in range(1, n // 2 + 1)]
    if key == "vertex_cut":
        pairs = (
            [e for i in range(2, n) for e in [(1, i), (i, n)]]
            if star
            else list(edges())
        )
        return f"{n} {len(pairs)}\n" + lines(pairs) + lines(
            [[0] + [1] * (n - 2) + [0]]
        ), [n - 2 if star else 1]
    if key == "max_closure":
        return f"{n} {n - 1}\n" + lines([[1] * n]) + lines(
            (u, v, 2) for u, v in edges()
        ), [n - 2]
    if key == "lazy_hld":
        return f"{n} {n}\n" + lines([[1] * n]) + lines(
            edges()
        ) + "1 2 9\n" + f"2 1 {n}\n" * (n - 1), [1 if star else 9] * (n - 1)
    if key == "two_sat":
        return f"{n} {n}\n+ 1 + 1\n" + lines(("-", u, "+", v) for u, v in edges()), [1]
    if key == "dag_reachability":
        # Distinct sources on the chain and many identical targets on the star.
        qs = [
            (n if i % 2 else 1, n) if star else (i, i + 1 if i < n else 1)
            for i in range(1, n + 1)
        ]
        qs += [(i, 1) for i in range(1, n + 1)]
        return f"{n} {n - 1} {len(qs)}\n" + lines(edges()) + lines(qs), [
            int(u == v or (u == 1 if star else u < v)) for u, v in qs
        ]
    if key == "incremental_mst":
        data = f"{n} {n - 1}\n" + lines((u, v, w) for w in (10, 1) for u, v in edges())
        return data, [10 * (n - 1) - 9 * i for i in range(1, n)]
    if key == "expiry_connectivity":
        return f"{n} {n - 1} {n - 1}\n" + lines(edges()) + lines(
            (2, v, u) for u, v in edges()
        ), list(range(1, n + 1))
    if key == "tree_mo_updates":
        r = random.Random(4074)
        data = (
            f"{n} 2 {n}\n1 2\n" + lines([[1] * n]) + lines(edges()) + lines([[1] * n])
        )
        ops, ans = [], []
        for i in range(1, n // 2 + 1):
            u, v = sorted((r.randint(1, n), r.randint(1, n)))
            ops.extend([(0, i, 2), (1, u, v)])
            if star:
                nodes = {u, v, 1} if u != v else {u}
                ans.append(sum(1 + (x <= i) for x in nodes))
            else:
                ans.append(v - u + 1 + max(0, min(i, v) - u + 1))
        return data + lines(ops), ans
    if key == "long_chain":
        return f"{n}\n" + lines(edges()), [int(star)] + [0] * (n - 1)
    if key == "tree_mo":
        r = random.Random(10707)
        qs = [(r.randint(1, n), r.randint(1, n)) for _ in range(100000)]
        data = (
            f"{n} {len(qs)}\n"
            + lines([[v % 23 for v in range(1, n + 1)]])
            + lines(edges())
            + lines(qs)
        )
        return data, [
            len({u % 23, v % 23, 1}) if star and u != v else min(23, abs(u - v) + 1)
            for u, v in qs
        ]
    if key == "johnson":
        # Every arc costs h[v]-h[u]. The telescoping sum is independent of the path.
        h = [0] + [-1 if star else -i for i in range(1, n)]
        data = f"{n} {2 * n - 2}\n" + lines(
            e for u, v in edges() for e in ((u, v, -1), (v, u, 1))
        )
        base = sum((i + 1) * x for i, x in enumerate(h))
        return data, [base - x * (n * (n + 1) // 2) for x in h]
    if key in ("shortest_stats", "implicit_graph"):
        hops = 1 if star else n - 1
        data = f"{n} {n - 1}\n" + lines((u, v, 3) for u, v in edges())
        return data, [3 * hops - 2] if key == "implicit_graph" else [
            3 * hops,
            1,
            hops,
            hops,
        ]
    if key.startswith("mst_"):
        # One chord exercises every tree edge on the chain, only two on the star.
        classification = key == "mst_classification"
        data = (
            f"{n} {n}\n"
            + lines((u, v, 1) for u, v in edges())
            + f"{2 if star else 1} {n} {1 if classification else 2}\n"
        )
        if not classification:
            return data, [n - 1] * (n - 1) + [n]
        return data, ([1] + [2] * (n - 3) + [1, 1] if star else [1] * n)
    if key == "failure_connectivity":
        queries = ((2, n, x) for x in range(1, n + 1))
        return f"{n} {n - 1} {n}\n" + lines(edges()) + lines(queries), [
            int(x not in (1, 2, n) if star else x == 1) for x in range(1, n + 1)
        ]
    d = 1 if star else n - 1
    if key == "shortest_path":
        return f"{n} {n - 1} 0 {n - 1}\n" + lines(
            (u - 1, v - 1, 1) for u, v in edges()
        ), [d]
    if key == "shortest_dag":
        return f"{n} {n - 1}\n" + lines((u, v, 1) for u, v in edges()), [
            2,
            1,
            n,
        ] if star else [n, *range(1, n + 1)]
    if key == "graph":
        return f"{n} {n - 1}\n" + lines((u, v, 1) for u, v in edges()), [0] + [1] * (
            n - 1
        ) if star else list(range(n))
    if key == "maxflow":
        if star:
            return f"{n} {2 * (n - 2)}\n" + lines(
                e for i in range(2, n) for e in [(1, i, 1), (i, n, 1)]
            ), [n - 2]
        return f"{n} {n - 1}\n" + lines((u, v, 1) for u, v in edges()), [1]
    if key == "mincostflow_nonegativeloop":
        return f"{n} {n - 1} 1\n" + lines((u, v, 1, 1) for u, v in edges()), [d]
    tree = lines(edges())
    if key == "strongly_connected_components":
        return f"{n} {n - 1}\n" + tree, list(range(n))
    if key in ("centroid_decomposition", "edge_decomposition"):
        return f"{n} 2\n" + tree, [(n - 1) * (n - 2) // 2 if star else n - 2]
    if key == "reroot":
        ans = (
            [n - 1] + [2 * n - 3] * (n - 1)
            if star
            else [i * (i + 1) // 2 + (n - i) * (n - i - 1) // 2 for i in range(n)]
        )
        return f"{n}\n" + tree, ans
    if key == "nearest_marked":
        return f"{n} 3\n" + tree + f"2 {n}\n1 {n}\n2 {n}\n", [d, 0]
    data = f"{n} 3\n" + lines([[1] * n])
    if key == "hld":
        return data + tree + f"2 {n}\n1 1 3\n2 {n}\n", [d + 1, d + 3]
    return data + lines(
        (u - 1, v - 1) for u, v in edges()
    ) + f"2 0 {n - 1}\n1 0 2\n2 0 {n - 1}\n", [d + 1, d + 3]
