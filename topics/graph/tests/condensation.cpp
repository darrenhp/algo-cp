#include "seed.hpp"
#include "graph/core/graph.hpp"
#include "graph/matching/dulmage_mendelsohn_decomposition.hpp"
#include "graph/paths/dag_reachability.hpp"
#include "graph/structure/strongly_connected_components.hpp"
#include "graph/structure/two_sat.hpp"
#include <random>
#include <set>
using namespace cp;
using namespace std;
mt19937 rng(test_seed(21431684));
int pick(int n) {
    return rng() % n;
}
void directed() {
    int n = 1 + pick(17);
    Graph g(n);
    AdjGraph<> adj(n);
    vector<vector<int>> reach(n, vector<int>(n));
    for (int u = 0; u < n; u++) reach[u][u] = 1;
    for (int i = pick(80); i; i--) {
        int u = pick(n), v = pick(n);
        if (pick(4) == 0) {
            g.add(u, v);
            adj.add(u, v);
            reach[v][u] = 1;
        } else {
            g.arc(u, v);
            adj.arc(u, v);
        }
        reach[u][v] = 1;
    }
    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) reach[i][j] |= reach[i][k] && reach[k][j];
    auto s = g.scc();
    SCC legacy(n);
    for (int u = 0; u < n; u++)
        for (auto e : g[u]) legacy.arc(u, e.to);
    auto snap = legacy.condense();
    assert(snap.dag() == s.dag() && snap.groups() == s.groups());
    int k = s.count();
    vector<int> seen(n), ind(k), source, sink;
    vector<long long> weights(k);
    vector<set<int>> out(k);
    for (int u = 0; u < n; u++) {
        weights[s[u]] += 1000000000LL;
        for (auto e : g[u])
            if (!s.same(u, e.to)) {
                assert(s[u] < s[e.to]);
                out[s[u]].insert(s[e.to]);
                ind[s[e.to]]++;
            }
    }
    for (int c = 0; c < k; c++) {
        if (!ind[c]) source.push_back(c);
        if (out[c].empty()) sink.push_back(c);
        for (int u : s.groups()[c]) assert(s[u] == c && !seen[u]++);
        assert(s.dag()[c].size() == out[c].size());
        for (int v : s.dag()[c]) assert(out[c].erase(v));
    }
    assert(count(seen.begin(), seen.end(), 1) == n);
    assert(s.sum(vector<int>(n, 1000000000)) == weights);
    assert(s.sources() == source && s.sinks() == sink);
    vector<pair<int, int>> qs;
    vector<int> expected;
    for (int u = 0; u < n; u++)
        for (int v = 0; v < n; v++) {
            assert(s.same(u, v) == (reach[u][v] && reach[v][u]));
            qs.emplace_back(u, v);
            expected.push_back(reach[u][v]);
        }
    g.reset(1);
    legacy.reset(1);
    assert(s.reachable(qs) == expected && snap.reachable(qs) == expected);
    assert(offline_reachability(adj, qs) == expected);
}
void batches() {
    int n = 400;
    AdjGraph<> dag(n);
    for (int u = 3; u < n; u++) dag.arc(u, u - 3);
    auto s = Condensation::solve(dag);
    for (bool reverse : {false, true}) {
        vector<pair<int, int>> q;
        vector<int> ans;
        for (int i = 0; i < 4000; i++) {
            int u = pick(reverse ? 400 : 140), v = pick(reverse ? 140 : 400);
            q.emplace_back(u, v);
            ans.push_back(u >= v && (u - v) % 3 == 0);
        }
        assert(offline_dag_reachability(dag, q) == ans && s.reachable(q) == ans);
    }
    SCC g(2);
    g.arc(0, 1);
    auto before = g.condense();
    g.arc(1, 0);
    assert(before.count() == 2 && g.condense().count() == 1);
}
void boolean_constraints() {
    int n = 1 + pick(8);
    TwoSat s(n);
    vector<bool> ok(1 << n, true);
    for (int step = 0; step < 14; step++) {
        int op = pick(6), x = pick(n), y = pick(n);
        bool a = pick(2), b = pick(2);
        vector<int> vars;
        for (int j = pick(n + 3); j; j--) vars.push_back(pick(n));
        if (op == 0) s.clause(x, a, y, b);
        if (op == 1) s.imply(x, a, y, b);
        if (op == 2) s.force(x, a);
        if (op == 3) s.equal(x, y);
        if (op == 4) s.different(x, y);
        if (op == 5) s.at_most_one(vars);
        for (int mask = 0; mask < 1 << n; mask++)
            if (ok[mask]) {
                bool u = mask >> x & 1, v = mask >> y & 1;
                int cnt = 0;
                for (int i : vars) cnt += mask >> i & 1;
                bool rules[] = {u == a || v == b, u != a || v == b, u == a,
                                u == v,           u != v,           cnt <= 1};
                ok[mask] = rules[op];
            }
        bool feasible = count(ok.begin(), ok.end(), true) > 0;
        assert(s.work() == feasible);
        if (feasible) {
            int mask = 0;
            assert(s.conflict == -1 && (int)s.solution.size() == n);
            for (int i = 0; i < n; i++) mask += s.solution[i] << i;
            assert(ok[mask]);
        } else
            assert(s.solution.empty() && s.conflict >= 0 && s.same(s.conflict, s.conflict + n));
    }
}
void consumers() {
    int n = 1 + pick(8), m = pick(25);
    vector<pair<int, int>> edges;
    vector<int> expected(m, m);
    vector<vector<bool>> reach(n, vector<bool>(n));
    for (int i = 0; i < m; i++) {
        int x = pick(n), y = pick(n);
        edges.emplace_back(x, y);
        reach[x][y] = true;
        for (int k = 0; k < n; k++)
            for (int u = 0; u < n; u++)
                for (int v = 0; v < n; v++)
                    if (reach[u][k] && reach[k][v]) reach[u][v] = true;
        for (int j = 0; j <= i; j++) {
            auto [u, v] = edges[j];
            if (u != v && reach[v][u] && expected[j] == m) expected[j] = i;
        }
    }
    assert(SCC::incremental(edges) == expected);
    // Enumerate every matching of a small rectangular graph. An edge is allowed
    // in some optimum iff its endpoints belong to the same DM block.
    edges.clear();
    int l = 1 + pick(4), r = 1 + pick(4);
    for (int u = 0; u < l; u++)
        for (int v = 0; v < r; v++)
            if (pick(2)) edges.emplace_back(u, v);
    int best = 0, allowed = 0;
    auto dfs = [&](auto &&self, int u, int used, int mask) -> void {
        if (u == l) {
            int k = __builtin_popcount(used);
            if (k > best) best = k, allowed = 0;
            if (k == best) allowed |= mask;
            return;
        }
        self(self, u + 1, used, mask);
        for (int i = 0; i < (int)edges.size(); i++) {
            auto [x, y] = edges[i];
            if (x == u && !(used >> y & 1)) self(self, u + 1, used | (1 << y), mask | (1 << i));
        }
    };
    dfs(dfs, 0, 0, 0);
    auto groups = dulmage_mendelsohn(l, r, edges);
    vector<int> a(l, -1), b(r, -1);
    for (int i = 0; i < (int)groups.size(); i++) {
        for (int x : groups[i].first) a.at(x) = i;
        for (int x : groups[i].second) b.at(x) = i;
    }
    assert(!count(a.begin(), a.end(), -1) && !count(b.begin(), b.end(), -1));
    for (int i = 0; i < (int)edges.size(); i++) {
        auto [x, y] = edges[i];
        assert(a[x] <= b[y] && (a[x] == b[y]) == bool(allowed >> i & 1));
    }
}
int main() {
    assert(SCC::incremental({}).empty());
    auto times = SCC::incremental({{0, 0}, {0, 1}, {0, 1}, {1, 0}, {0, 1}, {2, 1}});
    assert(times == vector<int>({6, 3, 3, 3, 4, 6}));
    batches();
    for (int i = 0; i < 500; i++) {
        consumers();
        directed();
        boolean_constraints();
    }
    Graph empty(0);
    assert(empty.scc().count() == 0);
    int n = 100000;
    vector<int> vars(n);
    iota(vars.begin(), vars.end(), 0);
    TwoSat s(n);
    s.at_most_one(vars);
    s.force(n - 1);
    assert(s.work() && count(s.solution.begin(), s.solution.end(), 1) == 1);
    s.force(0);
    assert(!s.work());
}
