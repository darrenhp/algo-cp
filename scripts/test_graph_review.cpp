#include "graph/tree/tree_matching_polynomial.hpp"
#include "graph/tree/centroid_decomposition.hpp"
#include "graph/tree_walk.hpp"
#include "graph/structure/cycle.hpp"
#include "graph/dense_paths.hpp"
#include "linear/hessenberg.hpp"
#include "ds/unionfind.hpp"
#include <bits/stdc++.h>
using namespace std;
using namespace cp;

int main() {
    mt19937 gen(57472);
    auto pick = [&](int n) { return int(gen() % n); };
    for (int n : {1, 2, 5, 8, 11, 63, 64, 65, 129})
        for (int rep = 0; rep < 12; ++rep) {
            vector<DynamicBitset> g(n, DynamicBitset(n));
            vector w(n, vector<int>(n));
            vector reach(n, vector<int>(n));
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) {
                    if (!pick(2 + rep))
                        g[i].set(j), reach[i][j] = 1;
                    w[i][j] = pick(17) - 8;
                }
            auto mn = w, mx = w;
            for (int k = 0; k < n; ++k)
                for (int i = 0; i < n; ++i)
                    for (int j = 0; j < n; ++j) {
                        mn[i][j] = min(mn[i][j], max(mn[i][k], mn[k][j]));
                        mx[i][j] = max(mx[i][j], min(mx[i][k], mx[k][j]));
                        reach[i][j] |= reach[i][k] & reach[k][j];
                    }
            assert(mn == bottleneck_paths(w));
            assert(mx == bottleneck_paths(w, greater<>{}));
            auto c = bitset_closure(g);
            auto d = bitset_closure(g, true);
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) {
                    assert(c[i].test(j) == reach[i][j]);
                    assert(d[i].test(j) == (i == j || reach[i][j]));
                }
            vector<int> src{0, 0, n / 2}, dist(n, -1), q;
            for (int i : src)
                if (dist[i] < 0)
                    dist[i] = 0, q.push_back(i);
            for (int i = 0; i < int(q.size()); ++i)
                for (int j = 0; j < n; ++j)
                    if (g[q[i]].test(j) && dist[j] < 0)
                        dist[j] = dist[q[i]] + 1, q.push_back(j);
            BitsetBFS b(g, src);
            assert(b.dist == dist);
            for (int v = 0; v < n; ++v)
                if (dist[v] > 0)
                    assert(g[b.parent[v]].test(v) && dist[b.parent[v]] + 1 == dist[v]);
        }
    auto check_cycle = [](const Graph &g, const GraphCycle &c, bool found) {
        assert(c.edges.empty() != found && c.edges.size() == c.vertices.size());
        set<int> seen, used;
        for (int j = 0; j < int(c.edges.size()); ++j) {
            int u = c.vertices[j], v = c.vertices[(j + 1) % c.edges.size()], id = c.edges[j];
            assert(seen.insert(u).second && used.insert(id).second);
            auto [a, b, w] = g.edges[id];
            assert((a == u && b == v) || (!g.directed_count && a == v && b == u));
        }
    };
    for (int rep = 0; rep < 1500; ++rep) {
        int n = 1 + pick(30);
        Graph a(n), b(n), t(n);
        UnionFind uf(n);
        bool cyclic = false;
        for (int i = 0, m = pick(2 * n); i < m; ++i) {
            int u = pick(n), v = pick(n);
            a.arc(u, v);
            b.add(u, v);
            if (!uf.unite(u, v))
                cyclic = true;
        }
        check_cycle(a, find_cycle(a), int(a.topo().size()) < n);
        check_cycle(b, find_cycle(b), cyclic);
        for (int i = 1; i < n; ++i)
            t.add(i, pick(i), i);
        t.add(pick(n), pick(n), n);
        UnicyclicGraph u(t);
        check_cycle(t, u.cycle, true);
        set<int> edges(u.cycle.edges.begin(), u.cycle.edges.end());
        for (int v = 0; v < n; ++v) {
            int k = u.tree_id[v], j = u.local[v];
            assert(u.vertices[k][j] == v);
            if (!j) {
                assert(u.cycle.vertices[k] == v && u.parent[v] == -1);
                continue;
            }
            assert(u.tree_id[u.parent[v]] == k && u.local[u.parent[v]] < j);
            assert(edges.insert(u.parent_edge[v]).second);
            assert(u.forest[k].edges[j - 1].w == t.edges[u.parent_edge[v]].w);
        }
        assert(int(edges.size()) == n);
    }
    for (int n = 1; n <= 12; ++n)
        for (int rep = 0; rep < 50; ++rep) {
            vector<int> p(n);
            iota(p.begin(), p.end(), 0);
            shuffle(p.begin(), p.end(), gen);
            AdjGraph<> g(n);
            vector<vector<int>> adj(n);
            CentroidDecomposition cd(n);
            Matrix<mint> mat(n, n);
            vector<pair<int, int>> edges;
            for (int i = 0; i < n; ++i) {
                mat[i][i] = pick(9) - 4;
                if (!i)
                    continue;
                int u = p[pick(i)], v = p[i];
                g.arc(u, v);
                adj[u].push_back(v);
                adj[v].push_back(u);
                cd.add(u, v);
                mat[u][v] = pick(11) - 5;
                mat[v][u] = pick(11) - 5;
                edges.emplace_back(u, v);
            }
            auto got = tree_determinant(g, [&](int u, int v) { return mat[u][v]; }, p[0]);
            reverse(got.begin(), got.end());
            assert(got == characteristic_poly(mat));
            vector<mint> count(n / 2 + 1);
            for (int mask = 0; mask < (1 << (n - 1)); ++mask) {
                int used = 0;
                bool ok = true;
                for (int i = 0; i < n - 1; ++i)
                    if (mask >> i & 1) {
                        auto [u, v] = edges[i];
                        int bits = (1 << u) | (1 << v);
                        if (used & bits) {
                            ok = false;
                            break;
                        }
                        used |= bits;
                    }
                if (ok)
                    count[popcount(unsigned(mask))] += 1;
            }
            assert(tree_matchings(g, p[0]) == count);
            TreeWalk t(adj, p[0]);
            TreeLevels levels(t);
            vector<int> bfs{p[0]}, centers;
            for (int i = 0; i < n; ++i)
                for (int v : adj[bfs[i]])
                    if (v != t.parent[bfs[i]])
                        bfs.push_back(v);
            assert(levels.order == bfs);
            for (int u = 0; u < n; ++u) {
                int largest = n - (t.out[u] - t.in[u]);
                for (int v : adj[u])
                    if (v != t.parent[u])
                        largest = max(largest, t.out[v] - t.in[v]);
                if (largest <= n / 2)
                    centers.push_back(u);
                for (int dep = -1; dep <= n; ++dep) {
                    auto [l, r] = levels.range(u, dep);
                    for (int v = 0; v < n; ++v)
                        assert((l <= levels.id[v] && levels.id[v] < r) ==
                               (t.depth[v] == dep && t.in[u] <= t.in[v] && t.in[v] < t.out[u]));
                }
            }
            cd.work();
            assert(cd.centroids() == centers);
            vector<long long> weight(n);
            for (auto &x : weight)
                x = rep ? pick(5) : 0;
            vector<int> weighted;
            for (int u = 0; u < n; ++u) {
                long long largest = 0;
                for (int v : adj[u]) {
                    auto visit = [&](auto &&self, int x, int prev) -> long long {
                        long long sum = weight[x];
                        for (int y : adj[x])
                            if (y != prev)
                                sum += self(self, y, x);
                        return sum;
                    };
                    largest = max(largest, visit(visit, v, u));
                }
                if (largest <= accumulate(weight.begin(), weight.end(), 0LL) / 2)
                    weighted.push_back(u);
            }
            assert(cd.centroids(weight) == weighted);
            for (int u = 0; u < n; ++u)
                assert(!cd.alive(u));
        }
    // 长链上的匹配数有闭式，确保卷积走大规模分支。
    int n = 1024;
    AdjGraph<> path(n);
    for (int i = 1; i < n; ++i)
        path.arc(i - 1, i);
    auto ans = tree_matchings(path);
    for (int k = 0; k <= n / 2; ++k)
        assert(ans[k] == mint::C(n - k, k));
}
