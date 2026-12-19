#ifndef CPG_REROOT
#define CPG_REROOT
#ifndef CPG_TREE_INPUT
#define CPG_TREE_INPUT
#include <iostream>
namespace cp::detail {
template <class Tree> void read_tree(Tree &t, int n, std::istream &in, int base) {
    for (int i = 1; i < n; ++i) {
        int u, v;
        if (!(in >> u >> v)) return;
        t.add(u - base, v - base);
    }
}
} // namespace cp::detail
#endif
#include <cassert>
#include <initializer_list>
#include <utility>
#include <vector>
namespace cp {
struct Reroot {
    using W = long long;
    struct Edge {
        int to;
        W w;
    };
    int n;
    std::vector<std::vector<Edge>> g;
    explicit Reroot(int n) : n(n), g(n) {}
    void reset(int vertices) { *this = Reroot(vertices); }
    void read_tree(std::istream &in = std::cin, int base = 1) {
        detail::read_tree(*this, n, in, base);
    }
    void add(int u, int v, W w = 1) {
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    // merge is associative with identity e. finish(acc,u) includes u.
    // lift(value,from,to,weight) sends a finished subtree across one edge.
    template <class T, class Merge, class Finish, class Lift>
    std::vector<T> work(T e, Merge merge, Finish finish, Lift lift, int root = 0) const {
        std::vector<int> par(n, -2), ord{root};
        par[root] = -1;
        for (int i = 0; i < (int)ord.size(); i++) {
            int u = ord[i];
            for (auto [v, w] : g[u]) if (par[v] == -2) {
                par[v] = u;
                ord.push_back(v);
            }
        }
        assert((int)ord.size() == n);
        std::vector<T> down(n, e), up(n, e), ans(n, e), pre;
        for (int i = n - 1; i >= 0; --i) {
            int u = ord[i];
            T a = e;
            for (auto [v, w] : g[u]) if (v != par[u]) a = merge(a, lift(down[v], v, u, w));
            down[u] = finish(a, u);
        }
        for (int u : ord) {
            auto msg = [&](Edge x) {
                return x.to == par[u] ? up[u] : lift(down[x.to], x.to, u, x.w);
            };
            pre.assign(1, e);
            for (auto x : g[u]) pre.push_back(merge(pre.back(), msg(x)));
            ans[u] = finish(pre.back(), u);
            T suf = e;
            for (int i = (int)g[u].size() - 1; i >= 0; --i) {
                auto [v, w] = g[u][i];
                if (v != par[u]) up[v] = lift(finish(merge(pre[i], suf), u), u, v, w);
                suf = merge(msg(g[u][i]), suf);
            }
        }
        return ans;
    }
};
struct TreeDist : Reroot {
    std::vector<W> weight, ans;
    explicit TreeDist(int n) : Reroot(n), weight(n, 1) {}
    void reset(int vertices) { *this = TreeDist(vertices); }
    void set(int u, W w) { setWeight(u, w); }
    void setWeight(int u, W w) { weight[u] = w; }
    const std::vector<W> &work(std::initializer_list<W> a, int r = 0) {
        return work(std::vector<W>(a), r);
    }
    const std::vector<W> &work(const std::vector<W> &a, int r = 0) {
        assert((int)a.size() == n);
        weight = a;
        return work(r);
    }
    // ans[u] = sum_v weight[v] * dist(u,v)
    const std::vector<W> &work(int root = 0) {
        using P = std::pair<W, W>;
        auto a = Reroot::work(
            P{}, [](P a, P b) { return P{a.first + b.first, a.second + b.second}; },
            [&](P a, int u) {
                a.first += weight[u];
                return a;
            },
            [](P a, int, int, W w) {
                a.second += w * a.first;
                return a;
            },
            root);
        ans.resize(n);
        for (int i = 0; i < n; ++i) ans[i] = a[i].second;
        return ans;
    }
};
} // namespace cp
#endif
