#include "graph/paths/segment_edge_shortest_path.hpp"
#include "graph/optimization/maximum_independent_set.hpp"
#include <bit>
#include "seed.hpp"
#include "graph/flow/submodular_optimization_via_graph_cut.hpp"
#include "graph/optimization/matroid_intersection.hpp"
#include "graph/tree/auxiliary_tree.hpp"
#include "graph/tree/hld.hpp"
#include <climits>
#include <random>
using namespace std;
mt19937 gen(test_seed(19002100));
int pick(int n) {
    return gen() % n;
}
void virtual_tree() {
    int n = 1 + pick(55), root = pick(n);
    cp::HLD t(n);
    for (int i = 1; i < n; i++) t.add(pick(i), i);
    t.work(root);
    cp::AuxiliaryTree a(t.g, root);
    vector<int> active(n);
    for (int it = 0; it < 150; it++) {
        int u = pick(n);
        if (it == 73) {
            a.clear();
            active.assign(n, 0);
        } else if (pick(2)) {
            active[u] = 1;
            a.activate(u);
        } else {
            active[u] = 0;
            a.deactivate(u);
        }
        vector<int> vertices;
        for (int i = 0; i < n; i++)
            if (active[i]) vertices.push_back(i);
        auto edges = t.virtual_tree(vertices);
        assert(a.auxiliary_root() == (edges.empty() ? -1 : edges.front().second));
        vector<bool> used(n);
        for (auto [p, v] : edges) {
            used[v] = true;
            assert(a.get_parent(v) == p);
        }
        for (int i = 0; i < n; i++)
            assert(a.is_active(i) == active[i] && a.is_semiactive(i) == used[i]);
    }
    a.reset({{}});
    a.activate(0);
    assert(a.auxiliary_root() == 0);
}
void cuts() {
    int n = 1 + pick(8);
    cp::GraphCut<> g;
    vector<int> flip(n), a(n);
    for (int i = 0; i < n; i++) {
        flip[i] = pick(2);
        a[i] = pick(15) - 7;
        g.impose(i, true, a[i]);
    }
    vector<tuple<int, int, int>> es;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < i; j++)
            if (pick(2)) {
                int w = pick(8);
                es.emplace_back(i, j, w);
                if (flip[i] == flip[j])
                    g.penalize_different(i, j, w);
                else
                    g.penalize_same(i, j, w);
            }
    auto cost = [&](int m) {
        int c = 0;
        for (int i = 0; i < n; i++)
            if (m >> i & 1) c += a[i];
        for (auto [i, j, w] : es)
            if ((flip[i] ^ flip[j] ^ (m >> i) ^ (m >> j)) & 1) c += w;
        return c;
    };
    int best = INT_MAX;
    for (int m = 0; m < 1 << n; m++) best = min(best, cost(m));
    auto r = g.work();
    assert(r.solved && r.total_cost == best);
    int mask = 0;
    for (int i = 0; i < n; i++) mask |= int(r.x.at(i)) << i;
    assert(cost(mask) == best);
}
void independent_sets() {
    cp::MaximumIndependentSet<128> g;
    for (int n : {0, 1, 63, 64, 65, 96, 128}) {
        g.reset(n);
        assert(g.work() == n);
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n && j / 3 == i / 3; ++j) g.add(i, j);
        assert(g.work() == (n + 2) / 3);
        if (n <= 64) {
            cp::SmallIndependentSet legacy{vector<vector<int>>(n)};
            assert(legacy.nret == n && popcount(legacy.ret) == n);
        }
    }
    for (int it = 0; it < 100; ++it) {
        int n = pick(13);
        vector<vector<int>> adj(n);
        vector<unsigned> nb(n);
        g.reset(n);
        for (int u = 0; u < n; ++u) {
            g.add(u, u);
            for (int v = 0; v < u; ++v) if (pick(2)) {
                g.add(u, v);
                g.add(v, u);
                adj[u].push_back(v);
                nb[u] |= 1u << v;
                nb[v] |= 1u << u;
            }
        }
        auto valid = [&](unsigned s) {
            for (int u = 0; u < n; ++u) if ((s >> u & 1) && (s & nb[u])) return false;
            return true;
        };
        int best = 0;
        for (unsigned s = 0; s < (1u << n); ++s) if (valid(s)) best = max(best, popcount(s));
        cp::MaximumIndependentSet<> packed(adj);
        assert(packed.nret == best && valid(packed.ret.to_ulong()));
        assert(g.work() == best && g.work() == best);
        unsigned selected = 0;
        for (int v : g.vertices()) selected |= 1u << v;
        assert(popcount(selected) == best && valid(selected));
    }
}
void range_edges() {
    using T = long long;
    constexpr T inf = numeric_limits<T>::max()/2;
    cp::SegmentEdgeShortestPath<T> graph;
    for (int trial = 0; trial < 400; ++trial) {
        int n = pick(15)+1;
        graph.reset(n);
        vector d(n, vector<T>(n, inf));
        for (int i = 0; i < n; ++i) d[i][i] = 0;
        for (int i = pick(32); i--; ) {
            int l = pick(n+1), r = pick(n+1), a = pick(n+1), b = pick(n+1);
            if (l > r) swap(l, r);
            if (a > b) swap(a, b);
            T w = trial%2 ? pick(2) : pick(90);
            graph.arc(l,r,a,b,w);
            for (int u = l; u < r; ++u)
                for (int v = a; v < b; ++v) d[u][v] = min(d[u][v],w);
        }
        for (int k = 0; k < n; ++k)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) d[i][j] = min(d[i][j],d[i][k]+d[k][j]);
        for (int i = 0; i < n; ++i) {
            graph.work(i);
            assert(d[i] == graph.dist);
            if (trial%2) {
                graph.solve01dfs(i);
                assert(d[i] == graph.dist);
            }
        }
    }
}

int main() {
    range_edges();
    independent_sets();
    for (int i = 0; i < 200; i++) {
        virtual_tree();
        cuts();
    }
    cp::GraphicMatroid a(3, {{0, 1}, {0, 2}, {1, 2}});
    cp::PartitionMatroid b(3, {{0, 1, 2}}, {2});
    auto take = cp::MatroidIntersection(a, b, vector<long long>{LLONG_MAX, LLONG_MIN, -2});
    assert(!take[0] && take[1] && take[2]);
    auto plain = cp::MatroidIntersection(a, b);
    assert(count(plain.begin(), plain.end(), true) == 2);
    cp::GraphCut<> odd;
    for (int i = 0; i < 3; i++) odd.penalize_same(i, (i + 1) % 3, 1);
    assert(!odd.work().solved);
    constexpr int n = 200000;
    {
        vector<vector<int>> to(n);
        for (int i = 1; i < n; i++) {
            to[i].push_back(i - 1);
            to[i - 1].push_back(i);
        }
        cp::AuxiliaryTree t(to, 0);
        t.activate(n - 1);
        t.activate(n / 2);
        assert(t.get_parent(n - 1) == n / 2);
        t.clear();
        assert(t.auxiliary_root() == -1);
    }
    cp::GraphCut<> g;
    for (int i = 1; i < n; i++) g.penalize_same(i - 1, i, 1);
    auto r = g.work();
    assert(r.solved && r.total_cost == 0);
}
