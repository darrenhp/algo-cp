#include "snippets/tree/hld.hpp"
#include "snippets/tree/lazy_hld.hpp"
#include "seed.hpp"
#include "snippets/core/graph.hpp"
#include "snippets/tree/edge_decomposition.hpp"
#include "snippets/tree/long_chain.hpp"
#include "snippets/tree/tree_mo.hpp"
#include <random>
#include <sstream>
using namespace std;
using namespace cp;
mt19937 gen(test_seed(100910707));
int pick(int n) {
    return gen() % n;
}
void test(int n) {
    Graph g(n);
    for (int v = 1; v < n; v++) g.add(v, pick(v), pick(21) - 10);
    int r = pick(n);
    auto h = g.tree<HLD>(r);
    auto t = g.tree<LongChain>(r);
    auto e = g.tree<EdgeDecomposition>(r);
    TreeMo::Queries qs;
    vector<vector<long long>> dist(n, vector<long long>(n));
    vector<vector<int>> hops(n, vector<int>(n));
    for (int u = 0; u < n; u++) {
        auto dfs = [&](auto &&self, int v, int p) -> void {
            qs.emplace_back(u, v);
            for (auto [w, id, c] : g[v])
                if (w != p) {
                    dist[u][w] = dist[u][v] + c;
                    hops[u][w] = hops[u][v] + 1;
                    self(self, w, v);
                }
        };
        dfs(dfs, u, -1);
    }
    shuffle(qs.begin(), qs.end(), gen);
    qs.push_back(qs.front());
    for (int it = 0; it < 2; it++) {
        if (it) {
            r = pick(n);
            t.work(r);
            h.work(r);
            e.work(r);
        }
        auto ans = t.dominant_depths();
        for (int v = 0; v < n; v++) {
            vector<int> cnt(n);
            for (int j = -1; j <= n; j++) assert(t.up(v, j) == h.up(v, j));
            auto [l, z] = t.subtree(v);
            assert(z - l == h.sz[v]);
            for (int u = 0; u < n; u++) {
                bool desc = hops[r][v] + hops[v][u] == hops[r][u];
                assert(t.is_ancestor(v, u) == desc && h.is_ancestor(v, u) == desc);
                if (desc) cnt[hops[v][u]]++;
            }
            assert(ans[v] == max_element(cnt.begin(), cnt.end()) - cnt.begin());
        }
        vector<vector<int>> seen(n, vector<int>(n));
        e.for_each_split([&](const auto &a, const auto &b) {
            for (auto x : a)
                for (auto y : b) {
                    int u = x.v, v = y.v;
                    assert(u != v && dist[u][v] == x.dist + y.dist &&
                           hops[u][v] == x.hops + y.hops);
                    ++seen[min(u, v)][max(u, v)];
                }
        });
        for (int v = 0; v < n; v++)
            for (int u = 0; u < v; u++) assert(seen[u][v] == 1);
        for (bool edges : {false, true}) {
            vector<int> active(n), done(qs.size());
            TreeMo::solve(
                h, qs,
                [&](int u) {
                    assert(!active[u] && (!edges || u != r));
                    active[u] = 1;
                },
                [&](int u) {
                    assert(active[u]);
                    active[u] = 0;
                },
                [&](int i) {
                    assert(!done[i]++);
                    auto [u, v] = qs[i];
                    for (int x = 0; x < n; x++) {
                        bool path = hops[u][x] + hops[x][v] == hops[u][v];
                        bool expected =
                            path && (!edges || (x != r && hops[u][h.par[x]] + hops[h.par[x]][v] ==
                                                              hops[u][v]));
                        assert(active[x] == expected);
                    }
                },
                edges);
            assert(count(done.begin(), done.end(), 1) == (int)qs.size() &&
                   count(active.begin(), active.end(), 1) == 0);
        }
    }
}
struct AssignText {
    using S = string;
    using F = char;
    static S identity() { return {}; }
    static S merge(const S &a, const S &b) { return a + b; }
    static S apply(F f, const S &, int n) { return string(n, f); }
    static F compose(F f, F) { return f; }
};

void rooted_queries(int n, bool edges) {
    TreeSum a(n, edges);
    LazyHLD<RangeAddSum> b(n, edges);
    LazyHLD<AssignText> c(n, edges);
    vector<long long> values(n);
    vector<string> letters(n);
    for (int u = 0; u < n; ++u) {
        values[u] = pick(10);
        letters[u] = char('a' + u);
        if (!u) continue;
        int v = pick(u);
        a.add(u, v);
        b.add(u, v);
        c.add(u, v);
    }
    int base = pick(n);
    a.work(values, base);
    b.work(values, base);
    c.work(letters, base);
    for (int root = 0; root < n; ++root) {
        vector<int> par(n, -1), order{root};
        for (int i = 0; i < n; ++i) {
            int u = order[i];
            for (int v : a.g[u]) if (v != par[u]) {
                par[v] = u;
                order.push_back(v);
            }
        }
        for (int u = 0; u < n; ++u) {
            vector<bool> inside(n), ancestors(n);
            for (int v : order) inside[v] = v == u || (v != root && inside[par[v]]);
            for (int v = u; v >= 0; v = par[v]) ancestors[v] = true;
            for (int v = 0; v < n; ++v) {
                int w = v;
                while (!ancestors[w]) w = par[w];
                assert(a.lca(u, v, root) == w);
            }
            int delta = pick(13) - 6;
            char tag = char('A' + pick(26));
            a.apply_subtree(u, root, delta);
            b.apply_subtree(u, root, delta);
            if (pick(2)) tag = 0;
            else c.apply_subtree(u, root, tag);
            long long sum = 0;
            string text;
            for (int v : a.rev) {
                if (!inside[v] || (edges && (v == base || !inside[a.par[v]]))) continue;
                values[v] += delta;
                sum += values[v];
                if (tag) letters[v] = tag;
                text += letters[v];
            }
            assert(a.prod_subtree(u, root) == sum && b.prod_subtree(u, root) == sum);
            assert(c.prod_subtree(u, root) == text);
            if (root == base) assert(a.prod_subtree(u) == sum && c.prod_subtree(u) == text);
        }
    }
}
int main() {
    for (int n = 1; n <= 20; ++n) {
        rooted_queries(n, true);
        rooted_queries(n, false);
    }
    for (int i = 0; i < 400; i++) test(1 + pick(32));
    LongChain t(200000);
    for (int i = 1; i < t.n; i++) t.add(i - 1, i);
    t.work();
    for (int k = 0; k <= t.n; k++) assert(t.up(t.n - 1, k) == t.n - 1 - k);
    t.reset(2);
    istringstream in("0 1");
    t.read_tree(in, 0);
    t.work(1);
    assert(t.up(0, 1) == 1);
}
