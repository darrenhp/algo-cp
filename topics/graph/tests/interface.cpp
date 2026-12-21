#include "seed.hpp"
#include "snippets/core/graph.hpp"
#include "snippets/dynamic/dynamic_mwis.hpp"
#include "snippets/dynamic/link_cut.hpp"
#include "snippets/flow/maxflow.hpp"
#include "snippets/flow/mincostflow_nonegativeloop.hpp"
#include "snippets/flow/submodular_optimization_via_graph_cut.hpp"
#include "snippets/matching/edge_coloring.hpp"
#include "snippets/optimization/euler_count.hpp"
#include "snippets/paths/difference_constraints.hpp"
#include "snippets/paths/k_shortest_path.hpp"
#include "snippets/paths/k_shortest_walk.hpp"
#include "snippets/structure/dominator.hpp"
#include "snippets/structure/euler_path.hpp"
#include "snippets/structure/eulerian_trail.hpp"
#include "snippets/structure/strongly_connected_components.hpp"
#include "snippets/tree/auxiliary_tree.hpp"
#include "snippets/tree/centroid_decomposition.hpp"
#include "snippets/tree/hld.hpp"
#include "snippets/tree/lazy_hld.hpp"
#include "snippets/tree/nearest_marked.hpp"
#include "snippets/tree/reroot.hpp"
#include "snippets/tree/tree_difference.hpp"
#include <concepts>
#include <random>
#include <sstream>

using namespace cp;
template <class T>
concept Resettable = std::constructible_from<T, int> && requires(T x, int n) {
    { x.reset(n) } -> std::same_as<void>;
};
template <class T>
concept StaticTree = Resettable<T> && requires(T x, int u, int v, std::istream &in) {
    x.add(u, v);
    x.work();
    x.work(u);
    x.read_tree(in, 0);
    x.read_tree();
};
template <class T>
concept PathValues = Resettable<T> && requires(T x, int u, int v, long long value) {
    x.set(u, value);
    { x.get(u) } -> std::same_as<long long>;
    { x.prod_path(u, v) } -> std::same_as<long long>;
};
static_assert(StaticTree<HLD> && StaticTree<TreeSum> && StaticTree<TreeDist> &&
              StaticTree<Centroid> && StaticTree<NearestMarked>);
static_assert(PathValues<TreeSum> && PathValues<LazyHLD<RangeAddSum>> && PathValues<LinkCut>);
static_assert(Resettable<SCC> && Resettable<Graph> && Resettable<Dinic<>> &&
              Resettable<CostFlow<>>);
static_assert(requires(SCC g) {
    g.arc(0, 1);
    { g.work() } -> std::same_as<int>;
    g.same(0, 1);
});
static_assert(requires(Dinic<> d, CostFlow<> f) {
    { d.arc(0, 1, 4) } -> std::same_as<int>;
    { f.arc(0, 1, 4, 5) } -> std::same_as<int>;
    { d.flow(0, 1) } -> std::same_as<long long>;
    { f.flow(0, 1, 3) } -> std::same_as<std::pair<long long, long long>>;
});
template <class T>
concept ReplaysArcs = requires(const Graph &g) { g.directed<T>(); };
template <class T>
concept ReplaysEdges = requires(const Graph &g) { g.undirected<T>(); };
template <class T>
concept ArcsOnly = ReplaysArcs<T> && !ReplaysEdges<T>;
static_assert(ArcsOnly<KShortestWalk> && ArcsOnly<Dominator> && ArcsOnly<DifferenceConstraints>);
static_assert(ArcsOnly<EulerCount<>> && ArcsOnly<EulerPath<true>> && ArcsOnly<EulerianTrail<true>>);
static_assert(ReplaysEdges<EulerPath<>> && !ReplaysArcs<EulerPath<>>);
static_assert(ReplaysEdges<KShortestPath> && ReplaysArcs<KShortestPath>);
static_assert(requires(AuxiliaryTree &t, const std::vector<std::vector<int>> &a) {
    t.reset(a, 0);
    t.clear();
});
static_assert(requires(BipartiteEdgeColoring &g) {
    { g.add(0, 1) } -> std::same_as<int>;
    { g.colors() } -> std::same_as<std::vector<int>>;
});
static_assert(requires(GraphCut<> &g) {
    g.penalize_different(0, 1, 2);
    g.penalize_same(0, 1, 2);
    g.reset();
});
void check_directed() {
    std::mt19937 rng(test_seed(21003000));
    Dinic<> f;
    SCC g;
    for (int it = 0; it < 1000; ++it) {
        int n = 2 + rng() % 7;
        f.reset(n);
        g.reset(n);
        int cap[8][8]{};
        bool adj[8][8]{}, reach[8][8]{};
        for (int m = rng() % 40; m > 0; --m) {
            int u = rng() % n, v = rng() % n, w = rng() % 10;
            f.arc(u, v, w);
            cap[u][v] += w;
            g.arc(u, v);
            adj[u][v] = reach[u][v] = true;
        }
        for (int k = 0; k < n; ++k)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) reach[i][j] |= reach[i][k] && reach[k][j];
        auto cycle = g.DetectCycle();
        bool cyclic = false;
        for (int i = 0; i < n; ++i) {
            cyclic |= reach[i][i];
            for (int j = 0; j < n; ++j)
                assert(g.same(i, j) == (i == j || (reach[i][j] && reach[j][i])));
        }
        assert(cyclic == !cycle.empty());
        for (int i = 0; i < (int)cycle.size(); ++i)
            assert(adj[cycle[i]][cycle[(i + 1) % cycle.size()]]);
        int best = INT_MAX;
        for (int mask = 1; mask < (1 << (n - 1)); mask += 2) {
            int cut = 0;
            for (int i = 0; i < n; ++i)
                if ((mask >> i) & 1)
                    for (int j = 0; j < n; ++j)
                        if (!((mask >> j) & 1)) cut += cap[i][j];
            best = std::min(best, cut);
        }
        int limit = rng() % 12;
        auto sent = f.flow(0, n - 1, limit);
        assert(sent == std::min(best, limit));
        sent += f.flow(0, n - 1);
        assert(sent == best && f.flow(0, n - 1) == 0);
        auto side = f.min_cut(0);
        assert(side[0] && !side[n - 1]);
        for (auto e : f.edges())
            if (side[e.from] && !side[e.to]) sent -= e.cap;
        assert(sent == 0);
    }
}

int main() {
    check_directed();
    std::istringstream in("1 2 3 2 3 5");
    Graph g(3);
    g.read(2, true, false, 1, in);
    auto h = g.tree<HLD>(2);
    auto t = g.tree<TreeDist>();
    assert(h.dist(0, 2) == 2 && h.lca(0, 1) == 1 && t.ans[0] == 11);
    g.reset(2);
    std::istringstream zero("0 1 7");
    g.read_arcs(1, true, 0, zero);
    assert(g.dijkstra(0).dist[1] == 7 && !g.dijkstra(1).reachable(0));
    TreeSum s(1, true);
    s.reset(4);
    std::istringstream tree("0 1 1 2 1 3");
    s.read_tree(tree, 0);
    s.work();
    s.set(1, 4);
    s.apply_path(2, 3, 2);
    s.set(2, 6);
    assert(s.get(2) == 6 && s.prod_path(2, 3) == 8);
    LazyHLD<RangeAddSum> a(1);
    a.reset(4);
    a.add(0, 1);
    a.add(1, 2);
    a.add(2, 3);
    a.work({1, 2, 3, 4});
    assert(a.prod_path(3, 0) == 10);
    TreeDifference diff(5);
    diff.reset(1);
    diff.work();
    diff.apply_path(0, 0);
    assert(diff.values()[0] == 1);
    DynamicMWIS b(1);
    b.reset(2);
    b.add(0, 1);
    b.work();
    assert(b.set(1, 9) == 9);
    t.reset(1);
    t.work();
    assert(t.ans.size() == 1 && t.ans[0] == 0);
    TwoSat sat(1);
    sat.reset(2);
    sat.add_x_or_y_constraint(true, 1, true, 1);
    assert(sat.run() && sat.solution[1]);
    NearestMarked nearest(1);
    nearest.reset(2);
    nearest.add(0, 1);
    nearest.work();
    nearest.set(0, true);
    assert(nearest.query(1) == 1);
    LinkCut l(2);
    l.link(0, 1);
    l.reset(3);
    assert(!l.same(0, 1) && l.get(2) == 0);
    Centroid c(4);
    c.reset(3);
    c.add(0, 1);
    c.add(1, 2);
    assert(c.work()[1] == -1 && c.parent[0] == 1);
}
