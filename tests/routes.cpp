#include "seed.hpp"
#include "snippets/core/graph.hpp"
#include "snippets/dynamic/dynamic_mwis.hpp"
#include "snippets/dynamic/link_cut.hpp"
#include "snippets/paths/shortest_dag.hpp"
#include "snippets/paths/shortest_path.hpp"
#include "snippets/tree/hld.hpp"
#include "snippets/tree/lazy_hld.hpp"
#include "snippets/tree/reroot.hpp"
#include <random>
using namespace std;
using namespace cp;
using W = long long;
mt19937 gen(test_seed(21003000));
int pick(int n) {
    return gen() % n;
}

void witness(const Graph &g, int s, int t, W cost, const vector<int> &vs, const vector<int> &ids) {
    if (cost == Graph::INF) {
        assert(vs.empty() && ids.empty());
        return;
    }
    assert(!vs.empty() && vs.front() == s && vs.back() == t && vs.size() == ids.size() + 1);
    vector<bool> used(g.n);
    W total = 0;
    for (int i = 0; i < (int)vs.size(); i++) {
        assert(!used[vs[i]]);
        used[vs[i]] = true;
        if (i == 0) continue;
        auto &adj = g[vs[i - 1]];
        auto it = find_if(adj.begin(), adj.end(),
                          [&](auto e) { return e.to == vs[i] && e.id == ids[i - 1]; });
        assert(it != adj.end());
        total += it->w;
    }
    assert(cost == total);
}
void shortest(int mode) {
    int n = 1 + pick(8);
    Graph g(n);
    ShortestPath<> solver(n);
    vector<vector<W>> d(n, vector<W>(n, Graph::INF));
    for (int i = 0; i < n; i++) d[i][i] = 0;
    for (int m = pick(26); m; m--) {
        int u = pick(n), v = pick(n);
        if (mode == 3 && u >= v) continue;
        W w = mode == 0 ? pick(2) : mode == 1 ? pick(10) : mode == 2 ? pick(50) : pick(21) - 10;
        d[u][v] = min(d[u][v], w);
        if (mode != 3 && pick(2)) {
            d[v][u] = min(d[v][u], w);
            assert(g.add(u, v, w) == solver.add(u, v, w));
        } else
            assert(g.arc(u, v, w) == solver.arc(u, v, w));
    }
    for (int k = 0; k < n; k++)
        for (int u = 0; u < n; u++)
            for (int v = 0; v < n; v++)
                if (d[u][k] != Graph::INF && d[k][v] != Graph::INF)
                    d[u][v] = min(d[u][v], d[u][k] + d[k][v]);
    for (int s = 0; s < n; s++) {
        auto check = [&]() {
            for (int t = 0; t < n; t++) {
                assert(solver.reachable(t) == (d[s][t] != Graph::INF));
                witness(g, s, t, d[s][t], solver.path(t), solver.edge_path(t));
            }
        };
        assert(solver.work(s));
        check();
        if (mode == 3) {
            assert(solver.dag_solver(s));
            check();
            solver.spfa(s);
            check();
            continue;
        }
        solver.dijkstra(s);
        check();
        solver.dijkstra_vquad(s);
        check();
        int second = pick(n);
        auto back = g.dijkstra_to({s, second, s});
        auto one = g.dijkstra_to(s);
        auto forward = g.dijkstra(s);
        for (int v = 0; v < n; v++) {
            assert(forward.dist[v] == d[s][v] && one.dist[v] == d[v][s]);
            witness(g, v, s, d[v][s], one.path(v), one.edge_path(v));
            auto p = back.path(v);
            assert(back.dist[v] == min(d[v][s], d[v][second]));
            if (!p.empty()) assert(p.back() == s || p.back() == second);
            witness(g, v, p.empty() ? s : p.back(), back.dist[v], p, back.edge_path(v));
        }
    }
}
void all_routes() {
    int n = 1 + pick(7);
    Graph g(n);
    for (int i = pick(17); i; i--) g.arc(pick(n), pick(n), 1 + pick(4));
    auto dag = g.directed<ShortestDAG>();
    for (int j = 0; j < 5; j++) {
        int s = pick(n), t = pick(n), count = 0;
        vector<int> ids, edges(g.edges.size()), vertices(n);
        W best = Graph::INF;
        auto dfs = [&](auto &&self, int u, int seen, W cost) -> void {
            if (cost > best) return;
            if (u == t) {
                if (cost < best) {
                    best = cost;
                    count = 0;
                    fill(vertices.begin(), vertices.end(), 0);
                    fill(edges.begin(), edges.end(), 0);
                }
                ++count;
                for (int id : ids) ++edges[id];
                for (int v = 0; v < n; v++)
                    if (seen >> v & 1) ++vertices[v];
                return;
            }
            for (auto [v, id, w] : g[u])
                if (!(seen >> v & 1)) {
                    ids.push_back(id);
                    self(self, v, seen | (1 << v), cost + w);
                    ids.pop_back();
                }
        };
        dfs(dfs, s, 1 << s, 0);
        assert(dag.work(s, t) == best);
        for (int i = 0; i < (int)edges.size(); i++) {
            assert(dag.on_path[i] == (edges[i] > 0));
            assert(dag.mandatory_edge[i] == (count && edges[i] == count));
        }
        for (int i = 0; i < n; i++) assert(dag.mandatory[i] == (count && vertices[i] == count));
    }
}
void trees() {
    int n = 1 + pick(30), r = pick(n);
    Graph g(n);
    vector<W> a(n);
    for (int i = 0; i < n; i++) {
        a[i] = pick(100) - 50;
        if (i) g.add(i, pick(i), pick(20));
    }
    auto h = g.tree<TreeSum>(a, r);
    auto lazy = g.tree<LazyHLD<RangeAddSum>>(a, r);
    auto lct = g.tree<LinkCut>(a, r);
    auto edges = g.edge_tree<TreeSum>(r);
    auto edge_lazy = g.edge_tree<LazyHLD<RangeAddSum>>(r);
    auto td = g.tree<TreeDist>(a, r);
    auto mw = g.tree<DynamicMWIS>(a, r);
    assert(mw.weight == a);
    for (int u = 0; u < n; u++) {
        auto p = g.dijkstra(u);
        W sum = 0;
        for (int v = 0; v < n; v++) {
            assert(edges.prod_path(u, v) == p.dist[v] && edge_lazy.prod_path(v, u) == p.dist[v]);
            sum += a[v] * p.dist[v];
        }
        assert(td.ans[u] == sum);
    }
    for (int it = 0; it < 120; it++) {
        int u = pick(n), v = pick(n), k = pick(n + 2) - 1;
        W x = pick(100) - 50;
        auto op = [&](auto &t) {
            if (it % 4 == 0)
                t.set(u, x);
            else if (it % 4 == 1)
                t.add_value(u, x);
            else
                t.apply_path(u, v, x);
        };
        op(h);
        op(lazy);
        op(lct);
        assert(as_const(lct).get(u) == h.get(u));
        assert(h.prod_path(u, v) == lct.prod_path(v, u) &&
               h.prod_path(u, v) == lazy.prod_path(u, v));
        assert(h.jump(u, v, k) == lct.jump(u, v, k) && h.dist(u, v) == lct.dist(u, v));
        if (it == 60) {
            h.work(a, r);
            lazy.work(a, r);
            lct.work(a, r);
        }
    }
}
int main() {
    ShortestPath<> cyclic(3);
    cyclic.arc(0, 1, 1);
    cyclic.arc(1, 0, -2);
    assert(!cyclic.work(0) && cyclic.work(2) && !cyclic.dag_solver(0));
    for (int i = 0; i < 400; i++) {
        shortest(i % 4);
        all_routes();
    }
    for (int i = 0; i < 120; i++) trees();
}
