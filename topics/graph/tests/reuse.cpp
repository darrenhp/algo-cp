#include "seed.hpp"
#include "graph/flow/b-flow.hpp"
#include "graph/flow/maxflow_lowerbound.hpp"
#include "graph/flow/maxflow_pushrelabel.hpp"
#include "graph/flow/mincostflow_nonegativeloop.hpp"
#include "graph/flow/scaling_dinic.hpp"
#include "graph/matching/bipartite_cover.hpp"
#include "graph/matching/bipartite_matching.hpp"
#include "graph/matching/blossom.hpp"
#include "graph/matching/weighted_blossom.hpp"
#include "graph/structure/eulerian_trail.hpp"
#include "graph/structure/lowlink.hpp"
#include "graph/structure/treewidth_two.hpp"
#include "graph/tree/lca_rmq.hpp"
#include "graph/tree/tree_diameter.hpp"
#include <iostream>
#include <numeric>
#include <random>
using namespace std;
using namespace cp;
mt19937 rng(test_seed(30002100));
int pick(int n) {
    return rng() % n;
}

void check_blocks() {
    int n = 1 + pick(9);
    Lowlink g(n);
    auto count = [&](int skip, int edge) {
        vector<int> label(n);
        iota(label.begin(), label.end(), 0);
        int ans = n - (skip >= 0);
        for (int i = 0; i < g.E; ++i) {
            auto [u, v] = g.edges[i];
            if (i == edge || u == skip || v == skip || label[u] == label[v]) continue;
            int from = label[v], to = label[u];
            for (int &x : label)
                if (x == from) x = to;
            --ans;
        }
        return ans;
    };
    for (int iter = 0; iter < 14; iter++) {
        g.add(pick(n), pick(n));
        g.work();
        int base = count(-1, -1);
        for (int i = 0; i < n; i++) assert(g.is_articulation[i] == (count(i, -1) > base));
        for (int i = 0; i < g.E; i++) assert(g.is_bridge[i] == (count(-1, i) > base));
        vector<int> hit(g.E);
        for (auto &block : g.biconnected_components_by_edges())
            for (int i : block) ++hit.at(i);
        for (int x : hit) assert(x == 1);
        assert(g.biconnected_components_by_vertices().size() >= size_t(g.tvcc_num));
        assert(g.two_edge_connected_components().size() ==
               base + accumulate(g.is_bridge.begin(), g.is_bridge.end(), 0));
    }
}

void check_matching() {
    int n = 2 + pick(8);
    GeneralWeightedMatching w(n);
    Blossom b(n);
    vector<vector<int>> cost(n, vector<int>(n));
    for (int rep = 0; rep < 4; ++rep) {
        for (int i = 0; i < 8; i++) {
            int u = pick(n), v = pick(n), c = 1 + pick(100);
            w.add(u, v, c);
            b.add(u, v);
            if (u != v) cost[u][v] = cost[v][u] = max(cost[u][v], c);
        }
        vector<int> value(1 << n), card(1 << n);
        for (int mask = 1; mask < (1 << n); mask++) {
            int u = __builtin_ctz(mask), rest = mask ^ (1 << u);
            value[mask] = value[rest];
            card[mask] = card[rest];
            for (int v = u + 1; v < n; v++)
                if ((rest >> v & 1) && cost[u][v]) {
                    int s = rest ^ (1 << v);
                    value[mask] = max(value[mask], cost[u][v] + value[s]);
                    card[mask] = max(card[mask], 1 + card[s]);
                }
        }
        for (int repeat = 0; repeat < 2; repeat++) {
            auto mate = w.work();
            int sum = 0;
            for (auto [u, v] : w.pairs()) {
                assert(mate[u] == v && mate[v] == u && cost[u][v] > 0);
                sum += cost[u][v];
            }
            assert(sum == value.back());
            assert(b.work() == card.back() && int(b.pairs().size()) == card.back());
        }
    }
    BipartiteFlow f(n, n);
    vector<vector<int>> alive(n, vector<int>(n));
    for (int i = 0; i < 30; i++) {
        int u = pick(n), v = pick(n);
        if (i % 3 == 2 && !f.pairs().empty()) {
            auto e = f.pairs().front();
            u = e.first;
            v = e.second;
        }
        if (alive[u][v]) {
            assert(f.erase_edge(u, v) && !f.erase_edge(u, v));
        } else
            f.add(u, v);
        alive[u][v] ^= 1;
        auto cover = f.min_vertex_cover();
        vector<bool> used(2 * n);
        for (int a : cover) used.at(a) = true;
        BipartiteMatching h(2 * n);
        for (int a = 0; a < n; ++a)
            for (int d = 0; d < n; ++d)
                if (alive[a][d]) {
                    assert(used[a] || used[n + d]);
                    h.add(a, n + d);
                }
        int best = h.work();
        assert(h.work() == best && int(h.pairs().size()) == best);
        assert(int(cover.size()) == best && int(f.work().size()) == best);
    }
}

void check_bounds() {
    int n = 2 + pick(4), demand = pick(4);
    BFlow<> f(n);
    BoundedFlow<> g(n);
    f.add_supply(0, demand);
    f.add_demand(n - 1, demand);
    for (int step = 0; step < 6; ++step) {
        int u = pick(n), v = pick(n), lo = pick(2), hi = lo + pick(3), c = pick(11) - 5;
        assert(f.arc(u, v, lo, hi, c) == step && g.arc(u, v, lo, hi) == step);
        int maxf = -1, minf = 100000, best = 100000, extra = 100000;
        vector<int> bal(n);
        auto dfs = [&](auto &&self, int i, int cost) -> void {
            if (i > step) {
                for (int j = 1; j < n - 1; j++)
                    if (bal[j]) return;
                maxf = max(maxf, bal[0]);
                if (bal[0] >= 0) minf = min(minf, bal[0]);
                if (bal[0] == demand + 1) extra = min(extra, cost);
                if (bal[0] == demand) best = min(best, cost);
                return;
            }
            auto [a, b, l, r, w] = f.input[i];
            for (int x = l; x <= r; x++) {
                bal[a] += x;
                bal[b] -= x;
                self(self, i + 1, cost + x * w);
                bal[a] -= x;
                bal[b] += x;
            }
        };
        dfs(dfs, 0, 0);
        for (int rep = 0; rep < 2; rep++) {
            assert(g.feasible() == (minf == 0));
            assert(g.min_flow(0, n - 1) == (maxf < 0 ? -1 : minf));
            assert(g.exact(0, n - 1, demand) == (best != 100000));
            if (best != 100000) {
                vector<int> net(n);
                for (auto e : g.edges()) {
                    net[e.from] += e.flow;
                    net[e.to] -= e.flow;
                }
                assert(net.front() == demand && net.back() == -demand);
                for (int i = 1; i < n - 1; i++) assert(net[i] == 0);
            }
            auto [sent, fee] = f.exact(0, n - 1, 1);
            assert(sent == (extra != 100000) && (!sent || fee == extra));
            assert(g.flow(0, n - 1) == maxf);
            auto [ok, total] = f.work();
            assert(ok == (best != 100000));
            if (!ok)
                assert(f.f.empty());
            else
                assert(total == best);
            for (int kind = 0; kind < 2; kind++) {
                if (kind ? !ok : maxf < 0) continue;
                fill(bal.begin(), bal.end(), 0);
                int score = 0;
                for (int i = 0; i <= step; i++) {
                    auto [a, b, l, r, w] = f.input[i];
                    int x = kind ? f.f.at(i) : g.get_edge(i).flow;
                    assert(l <= x && x <= r);
                    bal[a] += x;
                    bal[b] -= x;
                    score += x * w;
                }
                assert(bal[0] == (kind ? demand : maxf) && bal[n - 1] == -bal[0]);
                for (int j = 1; j < n - 1; j++) assert(!bal[j]);
                if (kind) assert(score == best);
            }
        }
    }
}

int main() {
    // All costs zero must still produce a feasible witness.
    BFlow<> zero(2);
    zero.add_supply(0, 1);
    zero.add_demand(1, 1);
    zero.arc(0, 1, 0, 1, 0);
    assert(zero.work().first && zero.f[0] == 1);
    // Removing a matched edge exposes an alternative augmenting path.
    BipartiteFlow cover(1, 3);
    cover.add(0, 0);
    cover.add(0, 1);
    cover.add(0, 2);
    cover.work();
    cover.erase_edge(0, 0);
    auto nodes = cover.min_vertex_cover();
    assert(nodes.size() == 1 && nodes[0] == 0);
    BipartiteMatching a(3);
    a.add(0, 1);
    a.add(1, 2);
    assert(a.work() == 1);
    a.add(2, 0);
    assert(a.work() == -1);
    EulerianTrail<true> e(3);
    e.arc(0, 1);
    e.arc(1, 0);
    auto tour = e.work();
    assert(tour.size() == 1 && tour == e.work());
    e.arc(2, 2);
    assert(e.work().size() == 2);
    TreeDecompositionWidth2 t(4);
    for (int i = 0; i < 4; i++) t.add(i, (i + 1) % 4);
    auto before = t.g;
    assert(!t.work().empty() && t.g == before);
    CostFlow<> c(2);
    c.arc(0, 1, 5, -2);
    assert(c.flow(0, 1, 2).second == -4);
    auto [sent, fee] = c.exact(0, 1, 4);
    assert(sent && fee == -8);
    assert(!c.exact(0, 1, 6).first && c.get_edge(0).flow == 0);
    tie(sent, fee) = c.exact(0, 1, 0);
    assert(sent && fee == 0);
    c.clear_flow();
    assert(c.flow(0, 1, 5).second == -10);
    for (int i = 0; i < 200; ++i) {
        check_blocks();
        check_matching();
        check_bounds();
    }
    {
        TreeDiameter<long long> diameter(200000);
        PMORMQLowestCommonAncestor<> lca(200000);
        for (int i = 1; i < 200000; i++) {
            diameter.add(i - 1, i, 3);
            lca.add(i - 1, i);
        }
        assert(diameter.work() == 3 * 199999 && diameter.path.size() == 199999);
        for (int i = 1; i < 199999; i++) assert(diameter.path[i - 1].to == diameter.path[i].from);
        lca.work(100000);
        assert(lca.lca(0, 199999) == 100000);
        lca.work();
        assert(lca.lca(12345, 199999) == 12345);
    }
    DinicCapacityScaling<> flow(200000);
    for (int i = 1; i < 200000; i++) flow.arc(i - 1, i, 7);
    assert(flow.flow(0, 199999, 4) == 4 && flow.flow(0, 199999) == 3);
    Lowlink chain(200000);
    for (int i = 1; i < 200000; i++) chain.add(i - 1, i);
    chain.work();
    assert(chain.tvcc_num == 199999);
    chain.add(0, 199999);
    chain.work();
    assert(chain.tvcc_num == 1);
}
