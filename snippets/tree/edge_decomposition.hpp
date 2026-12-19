#ifndef CPG_EDGE_DECOMPOSITION
#define CPG_EDGE_DECOMPOSITION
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
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>
namespace cp {
// Cross pairs occur in exactly one split. Distances from both lists add to the
// original path length. Auxiliary vertices never appear in the callback.
struct EdgeDecomposition {
    using W = long long;
    struct Point {
        int v;
        W dist;
        int hops;
    };
    struct Arc {
        int v, id;
        W w;
    };
    int n;
    explicit EdgeDecomposition(int n) : n(n), g(n) {}
    void reset(int vertices) { *this = EdgeDecomposition(vertices); }
    void read_tree(std::istream &in = std::cin, int base = 1) {
        detail::read_tree(*this, n, in, base);
    }
    int add(int u, int v, W w = 1) {
        g[u].push_back({v, m, w});
        g[v].push_back({u, m, w});
        return m++;
    }
    // Split high degree vertices into a chain of zero-length, zero-hop edges.
    void work(int root = 0) {
        assert(m == n - 1 && 0 <= root && root < n);
        tree.clear();
        tree.resize(n);
        std::vector<int> par(n, -2), q{root};
        par[root] = -1;
        int next = m;
        auto link = [&](int u, int v, int id, W w) {
            tree[u].push_back({v, id, w});
            tree[v].push_back({u, id, w});
        };
        for (int i = 0; i < (int)q.size(); i++) {
            int u = q[i], p = u, left = (int)g[u].size() - (u != root);
            for (auto [v, id, w] : g[u]) if (v != par[u]) {
                assert(par[v] == -2);
                par[v] = u;
                q.push_back(v);
                link(p, v, id, w);
                if (--left > 1) {
                    int child = tree.size();
                    tree.emplace_back();
                    link(p, child, next++, 0);
                    p = child;
                }
            }
        }
        assert((int)q.size() == n);
    }
    template <class F> void for_each_split(F &&visit) const {
        int N = tree.size();
        assert(N >= n);
        std::vector<bool> cut(N);
        std::vector<int> tasks{0}, par(N), sz(N), q;
        std::vector<Point> left, right, stack;
        auto collect = [&](int s, W d, int hops, std::vector<Point> &side) {
            side.clear();
            par[s] = -1;
            stack.push_back({s, d, hops});
            while (!stack.empty()) {
                auto [u, x, h] = stack.back();
                stack.pop_back();
                if (u < n) side.push_back({u, x, h});
                for (auto [v, id, w] : tree[u]) if (!cut[id] && v != par[u]) {
                    par[v] = u;
                    stack.push_back({v, x + w, h + (id < m)});
                }
            }
        };
        while (!tasks.empty()) {
            int r = tasks.back();
            tasks.pop_back();
            q.assign(1, r);
            par[r] = -1;
            for (int i = 0; i < (int)q.size(); i++) {
                int u = q[i];
                sz[u] = 1;
                for (auto [v, id, w] : tree[u]) if (!cut[id] && v != par[u]) {
                    par[v] = u;
                    q.push_back(v);
                }
            }
            int size = q.size(), best = size, a = -1, b = -1;
            if (size < 2) continue;
            for (int i = size - 1; i > 0; i--) {
                int v = q[i], u = par[v];
                sz[u] += sz[v];
                int score = std::max(sz[v], size - sz[v]);
                if (score < best) {
                    best = score;
                    a = u;
                    b = v;
                }
            }
            for (auto [v, id, w] : tree[a]) if (v == b) {
                cut[id] = true;
                collect(a, 0, 0, left);
                collect(b, w, id < m, right);
                if (!left.empty() && !right.empty())
                    visit(std::as_const(left), std::as_const(right));
                if (left.size() > 1) tasks.push_back(a);
                if (right.size() > 1) tasks.push_back(b);
                break;
            }
        }
    }

  private:
    int m = 0;
    std::vector<std::vector<Arc>> g, tree;
};
} // namespace cp
#endif
