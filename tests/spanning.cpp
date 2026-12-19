#include "seed.hpp"
#include "snippets/core/graph.hpp"
#include "snippets/optimization/mst_classification.hpp"
#include "snippets/optimization/mst_count.hpp"
#include "snippets/optimization/mst_sensitivity.hpp"
#include "snippets/optimization/second_mst.hpp"
#include "snippets/tree/hld.hpp"
#include <map>
#include <random>
#include <sstream>
using namespace std;
using namespace cp;
using W = long long;
mt19937 rng(test_seed(609160));
int pick(int n) {
    return rng() % n;
}

void check(const Graph &g) {
    int n = g.n, m = g.edges.size(), rank = 0;
    map<int, W> forests;
    for (int mask = 0; mask < (1 << m); mask++) {
        int k = __builtin_popcount(mask);
        if (k < rank || k >= n) continue;
        vector<int> c(n);
        iota(c.begin(), c.end(), 0);
        bool ok = true;
        W cost = 0;
        for (int i = 0; i < m; i++)
            if (mask >> i & 1) {
                auto [u, v, w] = g.edges[i];
                int a = c[u], b = c[v];
                if (a == b) {
                    ok = false;
                    break;
                }
                for (int &x : c)
                    if (x == a) x = b;
                cost += w;
            }
        if (!ok) continue;
        if (k > rank) rank = k, forests.clear();
        forests[mask] = cost;
    }
    auto [cost, ids] = g.mst();
    int mask = 0;
    for (int i : ids) mask |= 1 << i;
    assert(forests.at(mask) == cost);
    auto roles = g.solve_undirected<MSTClassification>();
    auto a = g.solve_undirected<MSTSensitivity>();
    auto b = g.solve_undirected<SecondMST>();
    assert(bool(a) == (rank == n - 1) && bool(a) == bool(b));
    int ways = 0;
    vector<optional<W>> force(m), ban(m);
    optional<W> alt, strict;
    auto relax = [](optional<W> &x, W y) {
        if (!x || y < *x) x = y;
    };
    for (auto [s, w] : forests) {
        assert(w >= cost);
        ways += w == cost;
        if (s != mask) relax(alt, w);
        if (w > cost) relax(strict, w);
        for (int i = 0; i < m; i++) relax((s >> i & 1) ? force[i] : ban[i], w);
    }
    for (int i = 0; i < m; i++)
        assert(roles[i] == (force[i] != cost ? MSTClassification::Never
                            : ban[i] != cost ? MSTClassification::Required
                                             : MSTClassification::Optional));
    assert(g.solve_undirected<MSTCount<>>() == (a ? ways : 0));
    assert(g.solve_undirected<MSTCount<2>>() == (a ? ways % 2 : 0));
    if (!a) return;
    assert(a->ids == ids && b->ids == ids && a->cost == cost && b->cost == cost);
    assert(b->alternative == alt && b->strict == strict);
    assert(a->force == force && a->ban == ban);
    auto tree = g.subgraph(ids).edge_tree<TreeSum>();
    for (int j = 0; j < rank; j++) {
        auto [u, v, w] = g.edges[ids[j]];
        assert(tree.prod_path(u, v) == w);
    }
    for (int i = 0; i < m; i++) {
        auto want = (mask >> i & 1) ? ban[i] : force[i];
        int j = a->partner[i];
        if (!want)
            assert(j == -1);
        else
            assert(j >= 0 && j < m && j != i && forests.at(mask ^ (1 << i) ^ (1 << j)) == want);
    }
}
int main() {
    for (int it = 0; it < 1600; it++) {
        Graph g(1 + pick(7));
        for (int m = pick(12); m; m--) g.add(pick(g.n), pick(g.n), pick(7) - 3);
        check(g);
    }
    Graph g(2);
    g.add(0, 1, LLONG_MIN);
    g.add(0, 1, LLONG_MAX);
    assert(g.solve_undirected<SecondMST>()->strict == LLONG_MAX);
    assert(g.solve_undirected<MSTSensitivity>()->ban[0] == LLONG_MAX);
    MSTCount<> c(3);
    istringstream in("0 1 2 0 2 2 1 2 2");
    c.read_edges(3, 0, in);
    assert(c.work() == 3);
    c.reset(4);
    for (int u = 0; u < 4; u++)
        for (int v = 0; v < u; v++) c.add(u, v);
    assert(c.work() == 16);
}
