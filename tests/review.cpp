#include "snippets/tree/hld.hpp"
#include "snippets/core/graph.hpp"
#include "snippets/flow/max_closure.hpp"
#include "snippets/flow/mincostflow_nonegativeloop.hpp"
#include "snippets/matching/edge_coloring.hpp"
#include "snippets/matching/weighted_blossom.hpp"
#include "snippets/optimization/euler_count.hpp"
#include "snippets/optimization/second_mst.hpp"
#include "snippets/paths/shortest_dag.hpp"
#include "snippets/structure/chordal.hpp"
#include "snippets/structure/four_cycles.hpp"
#include "snippets/tree/distance_histogram.hpp"
#include "snippets/tree/lazy_hld.hpp"
#include "snippets/tree/lca_rmq.hpp"
#include "snippets/tree/nearest_marked.hpp"
#include "snippets/tree/prufer.hpp"
#include "snippets/tree/static_top_tree.hpp"
#include "snippets/tree/tree_difference.hpp"
#include <bit>
#include <random>
#include <set>
#include <string>
using namespace std;
mt19937 rng(3000);
int pick(int n) {
    return rng() % n;
}

void lifecycle() {
    cp::TreeSum sum(3);
    cp::NearestMarked nearest(3);
    for (int i = 1; i < 3; i++) {
        sum.add(i - 1, i);
        nearest.add(i - 1, i);
    }
    sum.work();
    sum.apply_path(0, 0, 5);
    sum.work(2);
    assert(sum.prod_subtree(2) == 0);
    nearest.work();
    nearest.set(1, true);
    nearest.work(2);
    assert(nearest.query(1) == -1);
    nearest.set(2, true);
    nearest.set(2, false);
    assert(nearest.query(2) == -1);

    cp::Graph g(4);
    g.arc(0, 1, 1);
    int e = g.arc(0, 1, 0);
    auto a = g.bfs01({0, 2});
    assert(a.edge_path(1) == vector<int>{e} && a.reachable(2) && !a.reachable(3));

    // First augment A-X. Second requires B-X, X-A (reverse), A-Y.
    MinCostFlow<int, long long> f(6);
    f.add_edge(0, 1, 1, 0);
    f.add_edge(0, 2, 1, 0);
    f.add_edge(1, 3, 1, 5);
    f.add_edge(1, 4, 1, 6);
    f.add_edge(2, 3, 1, 7);
    f.add_edge(0, 5, 1, 10);
    f.add_edge(3, 5, 1, 0);
    f.add_edge(4, 5, 1, 0);
    assert(f.flow(0, 5, 1).second == 5);
    assert(f.flow(0, 5, 1).second == 8);
    assert(f.flow(0, 5, 1).second == 10);
}
struct SumInfo {
    struct Point {
        int sum;
    };
    struct Path {
        int sum;
    };
    vector<int> w;
    Path vertex(int u) const { return {w[u]}; }
    Path add_vertex(Point t, int u) const { return {t.sum + w[u]}; }
    Point add_edge(Path a, int) const { return {a.sum}; }
    Point rake(Point a, Point b) const { return {a.sum + b.sum}; }
    Path compress(Path a, Path b, int) const { return {a.sum + b.sum}; }
};
void trees(int n) {
    vector<int> code(n - 2);
    for (int &u : code)
        u = pick(n);
    assert(cp::Prufer::encode(n, cp::Prufer::decode(code)) == code);
    cp::TreeDifference h(n);
    cp::PMORMQLowestCommonAncestor<> rmq(n);
    cp::AdjGraph<> g(n);
    for (int i = 1; i < n; i++) {
        int p = pick(i);
        g.arc(p, i);
        h.add(p, i);
        rmq.add(p, i);
    }
    cp::StaticTopTree st(g);
    SumInfo info{vector<int>(n, 1)};
    cp::StaticTopTreeDP dp(st, info);
    info.w[1] = 4;
    assert(dp.update_vertex(1).sum == n + 3);
    for (int r : {0, n - 1}) {
        h.work(r);
        rmq.build(r);
        vector<long long> expected(n);
        for (int i = 0; i < 100; i++) {
            int u = pick(n), v = pick(n);
            assert(h.lca(u, v) == rmq.lca(u, v));
            h.apply_path(u, v);
            for (int k = 0; k <= h.distance(u, v); k++)
                ++expected[h.jump(u, v, k)];
        }
        assert(expected == h.values());
    }
}
void weighted(int n) {
    cp::GeneralWeightedMatching g(n);
    cp::FourCycles c(n);
    cp::Chordal h(n);
    vector<vector<int>> w(n, vector<int>(n));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < i; j++)
            if (pick(2)) {
                w[i][j] = w[j][i] = pick(50) + 1;
                g.add_edge(i, j, w[i][j]);
                c.add(i, j);
                h.add(i, j);
            }
    vector<int> dp(1 << n);
    vector<bool> ok(1 << n);
    ok[0] = true;
    for (int s = 1; s < (1 << n); s++) {
        int v = __builtin_ctz(s), a = s ^ (1 << v);
        dp[s] = dp[a];
        for (int i = 0; i < n; i++)
            if (s >> i & 1) {
                int rem = s ^ (1 << i);
                bool clique = true;
                for (int j = 0; j < n; j++)
                    if (rem >> j & 1 && w[i][j]) {
                        for (int k = 0; k < j; k++)
                            if ((rem >> k & 1) && w[i][k] && !w[j][k])
                                clique = false;
                    }
                if (clique && ok[rem])
                    ok[s] = true;
                if (i != v)
                    dp[s] = max(dp[s], w[i][v] + dp[a ^ (1 << i)]);
            }
    }
    assert(h.work() == ok.back());
    auto p = g.run();
    int got = 0;
    for (int i = 0; i < n; i++)
        if (p[i] != -1) {
            assert(p[p[i]] == i && w[i][p[i]]);
            got += w[i][p[i]];
        }
    assert(got == 2 * dp.back());
    int count = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < i; j++) {
            int common = 0;
            for (int k = 0; k < n; k++)
                common += w[i][k] && w[j][k];
            count += common * (common - 1) / 2;
        }
    assert(count == c.work() * 2);
}
void spanning(int n) {
    cp::SecondMST g(n);
    int m = pick(11);
    for (int i = 0; i < m; i++)
        g.add(pick(n), pick(n), pick(8) - 4);
    vector<int> costs;
    for (int s = 0; s < (1 << m); s++)
        if (__builtin_popcount(s) == n - 1) {
            vector<int> p(n);
            iota(p.begin(), p.end(), 0);
            int cost = 0;
            for (int i = 0; i < m; i++)
                if (s >> i & 1) {
                    auto [u, v, w] = g.edges[i];
                    cost += w;
                    int a = p[u], b = p[v];
                    for (int &x : p)
                        if (x == a)
                            x = b;
                }
            if (count(p.begin(), p.end(), p[0]) == n)
                costs.push_back(cost);
        }
    auto ans = g.work();
    assert(bool(ans) == !costs.empty());
    if (!ans)
        return;
    sort(costs.begin(), costs.end());
    assert(ans->cost == costs[0]);
    assert(ans->alternative.value_or(999) == (costs.size() > 1 ? costs[1] : 999));
    auto it = upper_bound(costs.begin(), costs.end(), costs[0]);
    assert(ans->strict.value_or(999) == (it != costs.end() ? *it : 999));
}
void coloring(int n) {
    cp::BipartiteEdgeColoring g;
    vector<pair<int, int>> edges;
    vector<int> deg(n * 2);
    for (int i = pick(25); i; i--) {
        int u = pick(n), v = pick(n);
        edges.emplace_back(u, v);
        ++deg[u];
        ++deg[v + n];
        g.add_edge(u, v);
    }
    auto a = g.build();
    assert((int)a.size() == *max_element(deg.begin(), deg.end()));
    set<int> seen;
    for (auto &bucket : a) {
        set<int> used;
        for (int i : bucket) {
            assert(seen.insert(i).second);
            auto [u, v] = edges.at(i);
            assert(used.insert(u).second && used.insert(v + n).second);
        }
    }
    assert(seen.size() == edges.size());
}
struct Paint {
    using S = string;
    using F = char;
    static string identity() { return ""; }
    static string merge(string a, string b) { return a + b; }
    static string apply(char f, string, int len) { return string(len, f); }
    static char compose(char f, char) { return f; }
};
void extras() {
    cp::LazyHLD<Paint> h(4);
    h.add(0, 1);
    h.add(0, 2);
    h.add(2, 3);
    h.work({"a", "b", "c", "d"});
    assert(h.prod_path(1, 3) == "bacd" && h.prod_path(3, 1) == "dcab");
    h.apply_path(3, 1, 'x');
    h.apply_subtree(2, 'z');
    assert(h.prod_path(1, 3) == "xxzz" && h.prod_path(3, 1) == "zzxx");
    cp::DistanceHistogram line(900);
    for (int i = 1; i < 900; i++)
        line.add(i - 1, i);
    auto cnt = line.work();
    for (int i = 1; i < 900; i++)
        assert(cnt[i] == 900 - i);
    vector<int> poly(150, 50000);
    auto values = cp::DistanceHistogram::square(poly);
    for (int i = 0; i < 299; i++)
        assert(values[i] == 2500000000LL * min(i + 1, 299 - i));
    for (int it = 0; it < 300; it++) {
        int n = 2 + pick(9);
        cp::ShortestDAG g(n);
        for (int i = pick(40); i > 0; i--)
            g.arc(pick(n), pick(n), 1 + pick(8));
        long long d = g.work(0, n - 1);
        auto test = [&](int u, int idx) {
            cp::Graph a(n);
            for (int i = 0; i < (int)g.edges.size(); i++) {
                auto e = g.edges[i];
                if (e.u != u && e.v != u && idx != i)
                    a.arc(e.u, e.v, e.w);
            }
            return a.dijkstra(0).dist[n - 1] > d;
        };
        for (int i = 0; i < n; i++)
            assert(test(i, -1) == g.mandatory[i]);
        for (int i = 0; i < (int)g.edges.size(); i++)
            assert(test(-1, i) == g.mandatory_edge[i]);
    }
}

int main() {
    extras();
    lifecycle();
    for (int i = 0; i < 300; i++) {
        weighted(1 + pick(9));
        spanning(1 + pick(6));
        coloring(1 + pick(8));
        trees(2 + pick(80));
    }
}
