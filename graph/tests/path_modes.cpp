#include "seed.hpp"
#include "snippets/core/graph.hpp"
#include "snippets/paths/johnson.hpp"
#include "snippets/paths/shortest_stats.hpp"
#include <random>
using namespace std;
using namespace cp;
using W = long long;
mt19937 gen(test_seed(11951202));
int pick(int n) {
    return gen() % n;
}

template <class P> void check_path(const Graph &g, const P &p, int s, int t) {
    auto vs = p.path(t), ids = p.edge_path(t);
    if (!p.reachable(t)) {
        assert(vs.empty() && ids.empty());
        return;
    }
    assert(vs.size() == ids.size() + 1 && vs.front() == s && vs.back() == t);
    __int128 cost = 0;
    for (int j = 0; j < (int)ids.size(); j++) {
        auto [u, v, w] = g.edges.at(ids[j]);
        assert(u == vs[j] && v == vs[j + 1]);
        cost += w;
    }
    assert(cost == p[t]);
}
void test(int mode) {
    int n = 1 + pick(8);
    Graph g(n);
    const W inf = 1000000;
    vector<vector<W>> d(n, vector<W>(n, inf)), cost = d;
    for (int u = 0; u < n; u++) d[u][u] = 0;
    for (int i = pick(22); i; i--) {
        int u = pick(n), v = pick(n);
        if (mode == 3 && u >= v) continue;
        W w = mode == 0 ? pick(2) : mode == 1 ? pick(5) : pick(11) - 5;
        g.arc(u, v, w);
        cost[u][v] = min(cost[u][v], w);
        d[u][v] = min(d[u][v], w);
    }
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (d[i][k] != inf && d[k][j] != inf) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
    bool ok = true;
    for (int i = 0; i < n; i++)
        if (d[i][i] < 0) ok = false;
    auto john = g.directed<Johnson>();
    assert(john.work() == ok);
    if (!ok) {
        auto &ids = john.negative_cycle();
        assert(!ids.empty());
        W total = 0;
        for (int i = 0; i < (int)ids.size(); i++) {
            auto e = g.edges.at(ids[i]);
            total += e.w;
            assert(e.v == g.edges.at(ids[(i + 1) % ids.size()]).u);
        }
        assert(total < 0);
        return;
    }
    int rows = 0;
    john.each_row([&](int s, const auto &p) {
        assert(s == rows++);
        for (int t = 0; t < n; t++) {
            assert(p[t] == (d[s][t] == inf ? Johnson::INF : d[s][t]));
            check_path(g, p, s, t);
        }
    });
    assert(rows == n);
    if (mode >= 2) return;
    ImplicitGraph h(n);
    for (int s = 0; s < n; s++) {
        auto a = ShortestStats<7>::solve(g, s);
        auto p = h.dense(s, [&](int u, int v) { return cost[u][v] == inf ? h.INF : cost[u][v]; });
        assert(p.dist == a.dist);
        if (!mode) assert(g.bfs01(s).dist == p.dist);
        // Independent DP by exact length. An optimal walk with >=n edges
        // repeats a vertex; if one exists, one has length below 2n.
        vector<W> best(n, inf);
        vector<int> cnt(n), lo(n, -1), hi(n, -1), ways(n);
        best[s] = 0;
        cnt[s] = 1;
        for (int k = 0; k < 2 * n; k++) {
            vector<W> next(n, inf);
            vector<int> num(n);
            for (int t = 0; t < n; t++)
                if (best[t] < inf && best[t] == d[s][t]) {
                    if (lo[t] < 0) lo[t] = k;
                    hi[t] = k;
                    ways[t] = (ways[t] + cnt[t]) % 7;
                }
            for (auto [u, v, w] : g.edges)
                if (best[u] < inf && best[u] + w <= next[v]) {
                    if (best[u] + w < next[v]) num[v] = 0;
                    next[v] = best[u] + w;
                    num[v] = (num[v] + cnt[u]) % 7;
                }
            best.swap(next);
            cnt.swap(num);
        }
        for (int t = 0; t < n; t++) {
            assert(a[t] == (d[s][t] == inf ? Graph::INF : d[s][t]));
            check_path(g, a, s, t);
            assert(a.min_edges[t] == lo[t] && a.infinite[t] == (hi[t] >= n));
            assert(a.ways[t] == (hi[t] >= n ? -1 : ways[t]));
            assert(a.max_edges[t] == (hi[t] >= n ? -1 : hi[t]));
            if (a.reachable(t)) assert((int)a.edge_path(t).size() == lo[t]);
        }
    }
}
int main() {
    for (int i = 0; i < 1200; i++) test(i % 4);
    Johnson j(4);
    j.arc(0, 1, LLONG_MIN);
    j.arc(1, 2, LLONG_MIN);
    j.arc(2, 3, LLONG_MAX);
    assert(j.work() && j.from(0)[3] == __int128(LLONG_MIN) - 1);
    j.arc(3, 0, 0);
    assert(!j.work());
    j.reset(3);
    j.arc(2, 2, -1);
    assert(!j.work());
    ImplicitGraph h(6);
    auto step = [](int u, auto emit) {
        if (u < 5) emit(u + 1, 1);
    };
    auto a = h.bfs01({0, 3, 3}, step);
    assert((a.path(5) == vector<int>{3, 4, 5} && a.edge_path(5) == vector<int>{-1, -1}));
    assert(h.dijkstra({0, 3, 3}, step).dist == a.dist);
    Graph g(3);
    g.add(0, 1, 0);
    g.add(1, 2, 1);
    auto r = ShortestStats<>::solve(g, 0);
    assert(r.infinite[2] && r.min_edges[2] == 2);
}
