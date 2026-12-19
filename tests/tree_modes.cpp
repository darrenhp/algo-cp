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
int main() {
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
