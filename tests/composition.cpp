#include "seed.hpp"
#include "snippets/core/graph.hpp"
#include "snippets/flow/maxflow.hpp"
#include "snippets/flow/maxflow_pushrelabel.hpp"
#include "snippets/flow/scaling_dinic.hpp"
#include "snippets/paths/shortest_path.hpp"
#include "snippets/structure/lowlink.hpp"
#include "snippets/structure/strongly_connected_components.hpp"
#include "snippets/tree/hld.hpp"
#include "snippets/tree/lazy_hld.hpp"
#include <numeric>
#include <random>
#include <string>
using namespace cp;
using namespace std;

template <class Flow> long long send(const Graph &g) {
    auto f = g.directed<Flow>();
    long long ans = f.flow(0, g.n - 1);
    auto cut = f.min_cut(0);
    assert(cut[0] && !cut[g.n - 1]);
    vector<long long> balance(g.n);
    long long capacity = 0;
    auto edges = f.edges();
    assert(edges.size() == g.edges.size());
    for (int i = 0; i < (int)edges.size(); ++i) {
        auto [u, v, w] = g.edges[i];
        auto e = edges[i];
        assert(e.from == u && e.to == v && e.cap == w && e.flow >= 0 && e.flow <= w);
        if (cut[u] && !cut[v]) capacity += w;
        balance[u] += e.flow;
        balance[v] -= e.flow;
    }
    assert(capacity == ans && balance[0] == ans && balance.back() == -ans);
    for (int i = 1; i + 1 < g.n; i++) assert(!balance[i]);
    assert(f.flow(0, g.n - 1) == 0);
    f.clear_flow();
    for (auto e : f.edges()) assert(e.flow == 0);
    long long limit = ans / 2;
    assert(f.flow(0, g.n - 1, limit) == limit);
    assert(f.flow(0, g.n - 1) == ans - limit);
    f.reset(2);
    f.arc(0, 1, 17);
    assert(f.flow(0, 1) == 17);
    return ans;
}
void check_graph(mt19937 &rng) {
    for (int trial = 0; trial < 400; ++trial) {
        int n = 2 + rng() % 7;
        Graph g(n);
        for (int m = rng() % 36; m; --m) {
            int u = rng() % n, v = rng() % n;
            g.arc(u, v, rng() % 12);
        }
        long long best = LLONG_MAX;
        for (int mask = 1; mask < (1 << (n - 1)); mask += 2) {
            long long cut = 0;
            for (auto [u, v, w] : g.edges)
                if ((mask >> u & 1) && !(mask >> v & 1)) cut += w;
            best = min(best, cut);
        }
        assert(send<Dinic<>>(g) == best);
        assert(send<PushRelabel<>>(g) == best);
        assert(send<DinicCapacityScaling<>>(g) == best);
        auto s = g.directed<SCC>();
        s.work();
        auto sp = g.directed<ShortestPath<>>();
        for (int i = 0; i < n; ++i) {
            sp.work(i);
            auto dist = g.dijkstra(i);
            for (int j = 0; j < n; ++j) {
                assert(!s.same(i, j) || dist.reachable(j));
                if (dist.reachable(j)) assert(sp.dist[j] == dist.dist[j]);
            }
        }
    }
    Graph g(3);
    g.add(0, 1);
    g.add(0, 1);
    g.add(1, 2);
    auto l = g.undirected<Lowlink>();
    l.work();
    assert(!l.is_bridge[0] && !l.is_bridge[1] && l.is_bridge[2]);
}

struct Paint {
    using S = string;
    using F = char;
    static S identity() { return {}; }
    static S merge(const S &a, const S &b) { return a + b; }
    static S apply(F f, const S &, int n) { return S(n, f); }
    static F compose(F f, F) { return f; }
};
struct Affine {
    using S = long long;
    using F = pair<S, S>;
    static S identity() { return 0; }
    static S merge(S a, S b) { return a + b; }
    static S apply(F f, S a, int n) { return f.first * a + f.second * n; }
    static F compose(F f, F g) { return {f.first * g.first, f.first * g.second + f.second}; }
};
void check_trees(mt19937 &rng) {
    for (int trial = 0; trial < 160; ++trial) {
        int n = 1 + rng() % 30, root = rng() % n;
        bool edges = trial % 2;
        Graph g(n);
        TreeSum a(n, edges);
        LazyHLD<RangeAddSum> b(n, edges);
        LazyHLD<Paint> text(n, edges);
        LazyHLD<Affine> affine(n, edges);
        vector<long long> x(n);
        vector<string> y(n);
        for (int i = 0; i < n; ++i) {
            x[i] = rng() % 20;
            y[i] = char('a' + i % 26);
            if (!i) continue;
            int p = rng() % i;
            g.add(p, i);
            a.add(p, i);
            b.add(p, i);
            text.add(p, i);
            affine.add(p, i);
        }
        a.work(x, root);
        b.work(x, root);
        text.work(y, root);
        affine.work(x, root);
        if (edges) {
            x[root] = 0;
            y[root] = "";
        }
        auto z = x;
        // A BFS from the requested root supplies a separate parent oracle.
        vector<int> par(n, -1), q{root};
        for (int i = 0; i < n; ++i)
            for (auto e : g[q[i]])
                if (e.to != par[q[i]]) {
                    par[e.to] = q[i];
                    q.push_back(e.to);
                }
        auto ancestors = [&](int u) {
            vector<int> p;
            while (u != -1) {
                p.push_back(u);
                u = par[u];
            }
            return p;
        };
        for (int step = 0; step < 120; ++step) {
            int u = rng() % n, v = rng() % n;
            auto p = ancestors(u), r = ancestors(v);
            int w = -1;
            while (!p.empty() && !r.empty() && p.back() == r.back()) {
                w = p.back();
                p.pop_back();
                r.pop_back();
            }
            if (!edges) p.push_back(w);
            p.insert(p.end(), r.rbegin(), r.rend());
            vector<int> sub;
            for (int i = 0; i < n; ++i) {
                auto chain = ancestors(i);
                if ((!edges || i != u) && find(chain.begin(), chain.end(), u) != chain.end())
                    sub.push_back(i);
            }
            long long d = int(rng() % 21) - 10;
            char c = 'a' + rng() % 26;
            Affine::F f = {int(rng() % 3) - 1, d};
            if (step % 3 == 0) {
                a.apply_path(u, v, d);
                b.apply_path(u, v, d);
                text.apply_path(u, v, c);
                affine.apply_path(u, v, f);
            } else if (step % 3 == 1) {
                a.apply_subtree(u, d);
                b.apply_subtree(u, d);
                text.apply_subtree(u, c);
                affine.apply_subtree(u, f);
            } else if (!edges || u != root) {
                a.set(u, d);
                b.set(u, d);
                text.set(u, string(1, c));
                affine.set(u, d);
                x[u] = z[u] = d;
                y[u] = c;
            }
            if (step % 3 != 2)
                for (int i : (step % 3 == 0 ? p : sub)) {
                    x[i] += d;
                    y[i] = c;
                    z[i] = Affine::apply(f, z[i], 1);
                }
            string word;
            long long sum = 0, total = 0, subsum = 0;
            for (int i : p) {
                word += y[i];
                sum += x[i];
                total += z[i];
            }
            for (int i : sub) subsum += x[i];
            assert(a.get(v) == x[v] && b.get(v) == x[v]);
            assert(a.prod_path(u, v) == sum && b.prod_path(u, v) == sum);
            assert(a.prod_subtree(u) == subsum && b.prod_subtree(u) == subsum);
            assert(affine.prod_path(u, v) == total && text.prod_path(u, v) == word);
        }
    }
}
int main() {
    mt19937 rng(test_seed(51423));
    check_graph(rng);
    check_trees(rng);
}
