#include "seed.hpp"
#include "snippets/core/graph.hpp"
#include "snippets/matching/bipartite_cover.hpp"
#include "snippets/matching/bipartite_matching.hpp"
#include "snippets/matching/dag_path_cover.hpp"
#include "snippets/structure/extended_block_cut_trees.hpp"
#include "snippets/structure/failure_connectivity.hpp"
#include <random>
#include <set>
using namespace std;
using namespace cp;
mt19937 rng(test_seed(8026));
int pick(int n) {
    return rng() % n;
}

void matching(int n, int m, int mask) {
    BipartiteFlow f(n, m);
    BipartiteMatching h(n + m);
    for (int u = 0; u < n; u++)
        for (int v = 0; v < m; v++)
            if (mask >> (u * m + v) & 1) {
                f.add(u, v);
                h.add(u, n + v);
                if (pick(2)) f.add(u, v);
            }
    vector<pair<int, int>> now, best;
    auto dfs = [&](auto &&self, int u, int used) -> void {
        if (u == n) {
            if (now.size() > best.size() || (now.size() == best.size() && now < best)) best = now;
            return;
        }
        self(self, u + 1, used);
        for (int v = 0; v < m; v++)
            if ((mask >> (u * m + v) & 1) && !(used >> v & 1)) {
                now.emplace_back(u, v);
                self(self, u + 1, used | (1 << v));
                now.pop_back();
            }
    };
    dfs(dfs, 0, 0);
    int k = best.size();
    assert(f.matching_size() == k && h.work() == k && f.lex_max_matching() == best);
    auto [x, y] = f.hall_witness();
    set<int> neighbors;
    for (int u : x)
        for (int v : f.g[u]) neighbors.insert(v);
    assert(vector<int>(neighbors.begin(), neighbors.end()) == y &&
           int(x.size() - y.size()) == n - k);
    auto [a, b] = f.cover();
    assert(a.size() + b.size() == best.size());
    auto packed = a;
    for (int v : b) packed.push_back(v + n);
    assert(packed == f.min_vertex_cover());
    for (auto cover : {f.min_vertex_cover(), h.min_vertex_cover()}) {
        assert((int)cover.size() == k);
        vector<bool> chosen(n + m);
        for (int v : cover) chosen.at(v) = true;
        for (int u = 0; u < n; u++)
            for (int v : f.g[u]) assert(chosen[u] || chosen[n + v]);
    }
    for (auto independent : {f.max_independent_set(), h.max_independent_set()}) {
        assert((int)independent.size() == n + m - k);
        vector<bool> chosen(n + m);
        for (int v : independent) chosen.at(v) = true;
        for (int u = 0; u < n; u++)
            for (int v : f.g[u]) assert(!chosen[u] || !chosen[n + v]);
    }
}
// Enumerate all DAGs on five vertices with a fixed topological order.
// A subset forms a path iff consecutive vertices in that order are adjacent.
void paths(int mask) {
    int n = 5;
    DAGPathCover g(n);
    bool adj[5][5] = {};
    for (int u = 0; u < n; u++)
        for (int v = u + 1; v < n; v++) {
            if (mask & 1) g.arc(u, v), adj[u][v] = true;
            mask >>= 1;
        }
    int dp[32] = {};
    for (int s = 1; s < 32; s++) {
        dp[s] = n;
        for (int t = s; t; t = (t - 1) & s) {
            int prev = -1;
            bool valid = true;
            for (int i = 0; i < n; i++)
                if (t >> i & 1) {
                    if (prev >= 0 && !adj[prev][i]) valid = false;
                    prev = i;
                }
            if (valid) dp[s] = min(dp[s], 1 + dp[s ^ t]);
        }
    }
    auto result = g.work();
    assert((int)result.size() == dp[31]);
    set<int> seen;
    for (auto &path : result) {
        assert(!path.empty());
        int prev = -1;
        for (int v : path) {
            assert(seen.insert(v).second && (prev < 0 || adj[prev][v]));
            prev = v;
        }
    }
    assert(seen.size() == 5);
}

void failures() {
    int n = 1 + pick(9);
    Graph g(n);
    for (int i = pick(20); i; i--) g.add(pick(n), pick(n));
    auto f = g.undirected<FailureConnectivity>();
    auto b = g.undirected<BlockCutTree>();
    for (int round = 0; round < 2; round++) {
        int u = pick(n), v = pick(n), id = g.add(u, v);
        assert(f.add(u, v) == id && b.add(u, v) == id);
        f.work();
        b.work();
        auto &ll = f.graph;
        auto forest = ll.bridge_forest();
        assert(forest.size() + ll.root_ids.size() == (size_t)ll.tecc_num);
        for (auto [a, c, i] : forest) {
            auto e = g.edges[i];
            assert(a != c && a == ll.tecc_id[e.u] && c == ll.tecc_id[e.v] && ll.is_bridge[i]);
        }
        assert(b.get_edges().size() + ll.root_ids.size() == (size_t)b.size());
        for (int i = 0; i <= id; i++) {
            auto [a, c, w] = g.edges[i];
            int z = b.block_of[i];
            if (a == c)
                assert(z == -1);
            else
                for (int t : {a, c})
                    assert(z >= n && count(b.to[z].begin(), b.to[z].end(), t) == 1);
        }
        for (int x = 0; x < n; x++)
            assert(b.is_articulation_point(x) == bool(ll.is_articulation[x]));
        for (int skip = 0; skip < n + ll.E; skip++)
            for (int s = 0; s < n; s++) {
                vector<bool> seen(n);
                vector<int> q;
                if (s != skip) q.push_back(s), seen[s] = true;
                for (int i = 0; i < (int)q.size(); i++)
                    for (auto e : g[q[i]])
                        if (!seen[e.to] && e.to != skip && n + e.id != skip) {
                            seen[e.to] = true;
                            q.push_back(e.to);
                        }
                for (int t = 0; t < n; t++)
                    assert(seen[t] == (skip < n ? f.without_vertex(s, t, skip)
                                                : f.without_edge(s, t, skip - n)));
            }
    }
}
int main() {
    for (int mask = 0; mask < 1024; mask++) paths(mask);
    for (int n = 0; n <= 3; n++)
        for (int m = 0; m <= 4; m++)
            for (int mask = 0; mask < (1 << (n * m)); mask++) matching(n, m, mask);
    for (int i = 0; i < 500; i++) failures();
    int n = 200000;
    {
        BipartiteFlow f(n, n);
        for (int i = 0; i + 1 < n; i++) f.add(i, i), f.add(i, i + 1);
        f.add(n - 1, 0);
        assert(f.matching_size() == n && f.match_l[n - 1] == 0);
    }
    {
        BlockCutTree b(n);
        for (int i = 1; i < n; i++) b.add(i - 1, i);
        b.work();
        assert(b.B == n - 1 && b.is_articulation_point(n / 2));
    }
}
