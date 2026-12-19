#include "snippets/optimization/chromatic_number.hpp"
#include "seed.hpp"
#include "snippets/optimization/color_forest.hpp"
#include "snippets/optimization/euler_count.hpp"
#include "snippets/optimization/lgv.hpp"
#include "snippets/optimization/matrix_tree.hpp"
#include "snippets/structure/cactus.hpp"
#include "snippets/structure/dominator.hpp"
#include <random>
using namespace std;
mt19937 rng(test_seed(16002100));
int pick(int n) {
    return rng() % n;
}

void cactus() {
    int n = 1 + pick(8);
    cp::Cactus g(n);
    vector<vector<pair<int, int>>> adj(n);
    auto add = [&](int u, int v) {
        int w = pick(9);
        g.add(u, v, w);
        adj[u].emplace_back(v, w);
        adj[v].emplace_back(u, w);
    };
    for (int v = 1; v < n; v++) add(pick(v), v);
    if (n > 1)
        for (int i = pick(5); i; i--) {
            int u = pick(n);
            add(u, (u + 1 + pick(n - 1)) % n);
        }
    bool valid = true;
    vector<vector<int>> ways(n, vector<int>(n)), dist(n, vector<int>(n, INT_MAX));
    for (int s = 0; s < n; s++) {
        auto dfs = [&](auto &&self, int u, int mask, int d) -> void {
            ways[s][u]++;
            dist[s][u] = min(dist[s][u], d);
            for (auto [v, w] : adj[u])
                if (!(mask >> v & 1)) self(self, v, mask | (1 << v), d + w);
        };
        dfs(dfs, s, 1 << s, 0);
        for (auto [v, w] : adj[s])
            if (ways[s][v] > 2) valid = false;
    }
    for (int root : {0, pick(n)}) {
        assert(g.work(root) == valid);
        if (valid)
            for (int u = 0; u < n; u++)
                for (int v = 0; v < n; v++) {
                    assert(g.dist(u, v) == dist[u][v]);
                    assert((1 << g.cycles(u, v)) == ways[u][v]);
                }
    }
}
void forests() {
    int n = 1 + pick(6), m = pick(10), colors = 1 + pick(4);
    cp::ColorForest g(n, colors);
    cp::MatrixTree<7> t(n);
    vector<int> lim(colors), roots;
    for (int i = 0; i < colors; i++) g.set_limit(i, lim[i] = pick(3));
    for (int i = 0; i < n; i++)
        if (pick(2)) roots.push_back(i);
    struct E {
        int u, v, c, w;
    };
    vector<E> es;
    for (int i = 0; i < m; i++) {
        int u = pick(n), v = pick(n), c = pick(colors), w = pick(11) - 5;
        es.push_back({u, v, c, w});
        g.add(u, v, c, w);
        t.arc(u, v, w);
    }
    int sum = 0;
    auto eval = [&](int mask, bool count) {
        vector<int> part(n), deg(n), quota = lim;
        iota(part.begin(), part.end(), 0);
        for (int u : roots) deg[u]++;
        bool ok = true;
        int total = 0, prod = 1;
        for (int i = 0; i < m; i++)
            if (mask >> i & 1) {
                auto [u, v, c, w] = es[i];
                if (part[u] == part[v]) return pair{1, 0};
                int old = part[u];
                for (int &x : part)
                    if (x == old) x = part[v];
                ok &= --quota[c] >= 0;
                deg[u]++;
                total += w;
                prod = prod * w % 7;
            }
        if (count && all_of(deg.begin(), deg.end(), [](int x) { return x == 1; }))
            sum = (sum + prod + 7) % 7;
        return ok ? pair{-__builtin_popcount(mask), total} : pair{1, 0};
    };
    pair<int, int> best{1, 0};
    for (int mask = 0; mask < (1 << m); mask++) best = min(best, eval(mask, true));
    assert(t.forest(roots) == sum);
    auto r = g.work();
    int mask = 0;
    for (int id : r.ids) {
        assert(!(mask >> id & 1));
        mask |= 1 << id;
    }
    assert(eval(mask, false) == best && r.cost == best.second && r.components == n + best.first);
}
void directed() {
    int n = 1 + pick(6), m = pick(9);
    cp::EulerCount<5> e(n);
    cp::Dominator g(n);
    vector<pair<int, int>> arcs;
    for (int i = 0; i < m; i++) {
        int u = pick(n), v = pick(n);
        arcs.emplace_back(u, v);
        g.arc(u, v);
        e.arc(u, v);
    }
    int s = pick(n);
    auto a = g.index(s);
    for (int skip = 0; skip < n; skip++) {
        vector<int> reach(n);
        reach[s] = s != skip;
        for (int i = 0; i < n; i++)
            for (auto [u, v] : arcs)
                if (v != skip && reach[u]) reach[v] = 1;
        for (int v = 0; v < n; v++) {
            auto chain = a.mandatory(v);
            bool expected = a.idom[v] >= 0 && !reach[v];
            assert(a.dominates(skip, v) == expected);
            assert((find(chain.begin(), chain.end(), skip) != chain.end()) == expected);
        }
    }
    vector<int> ways(n);
    auto dfs = [&](auto &&self, int u, int mask) -> void {
        if (mask == (1 << m) - 1) ways[u]++;
        for (int i = 0; i < m; i++)
            if (!(mask >> i & 1) && arcs[i].first == u) self(self, arcs[i].second, mask | (1 << i));
    };
    dfs(dfs, s, 0);
    for (int t = 0; t < n; t++) assert(e.trail(s, t) == ways[t] % 5);
}
void chromatic(int n, unsigned mask) {
    vector<vector<int>> g(n, vector<int>(n));
    int edge = 0;
    for (int u = 0; u < n; ++u)
        for (int v = 0; v < u; ++v) g[u][v] = g[v][u] = mask >> edge++ & 1;
    vector<int> color(n);
    int best = n;
    auto search = [&](auto &&self, int u, int used) -> void {
        if (used >= best) return;
        if (u == n) {
            best = used;
            return;
        }
        for (int c = 0; c <= used; ++c) {
            bool ok = true;
            for (int v = 0; v < u; ++v) if (g[u][v] && color[v] == c) ok = false;
            if (!ok) continue;
            color[u] = c;
            self(self, u + 1, max(used, c + 1));
        }
    };
    search(search, 0, 0);
    assert(cp::chromatic_number(g) == best);
}
int main() {
    chromatic(0, 0);
    for (int i = 0; i < 200; ++i) chromatic(1 + pick(8), rng());
    vector<vector<int>> clique(16, vector<int>(16));
    for (int u = 0; u < 8; ++u)
        for (int v = 0; v < 8; ++v) clique[u][v] = u != v;
    assert(cp::chromatic_number(clique) == 8);
    for (int it = 0; it < 800; it++) {
        cactus();
        forests();
        directed();
    }
    cp::LGV<7> p(4);
    p.arc(0, 3);
    p.arc(1, 2);
    assert(p.matrix({0, 1}, {2, 3})[1][0] == 1 && p.work({0, 1}, {2, 3}) == 6);
    p.arc(0, 2);
    p.arc(1, 3);
    assert(p.work({0, 1}, {2, 3}) == 0);
    cp::Cactus g(2);
    assert(!g.work());
    g.add(0, 1, LLONG_MAX);
    g.add(0, 1, LLONG_MAX);
    assert(g.work() && g.dist(0, 1) == LLONG_MAX);
    g.add(0, 0);
    assert(!g.work());
    g.reset(200000);
    for (int i = 1; i < 200000; i++) g.add(i - 1, i);
    assert(g.work() && g.dist(0, 199999) == 199999);
}
