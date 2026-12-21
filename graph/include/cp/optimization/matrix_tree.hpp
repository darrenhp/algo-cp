#ifndef CPG_MATRIX_TREE
#define CPG_MATRIX_TREE
#include "../detail/determinant.hpp"
#include <cassert>
#include <utility>
#include <vector>
namespace cp {
// Weighted spanning tree and rooted forest sums modulo a prime.
template <int P = 998244353> struct MatrixTree {
    using W = long long;
    int n;
    std::vector<std::vector<W>> a;
    void reset(int vertices) { *this = MatrixTree(vertices); }
    explicit MatrixTree(int n) : n(n), a(n, std::vector<W>(n)) {}
    // Directed arcs point toward the root. Reverse input arcs for outward trees.
    void arc(int u, int v, W w = 1) {
        w = (w % P + P) % P;
        a[u][u] = (a[u][u] + w) % P;
        a[u][v] = (a[u][v] + P - w) % P;
    }
    void add(int u, int v, W w = 1) {
        arc(u, v, w);
        arc(v, u, w);
    }
    W work(int root = 0) const { return n ? forest({root}) : 1; }
    // Each component contains exactly one prescribed root.
    W forest(const std::vector<int> &roots) const {
        std::vector<bool> drop(n);
        for (int v : roots) {
            assert(0 <= v && v < n && !drop[v]);
            drop[v] = true;
        }
        std::vector<int> keep;
        for (int i = 0; i < n; i++) if (!drop[i]) keep.push_back(i);
        return detail::principal_minor<P>(a, keep);
    }
};
} // namespace cp
#endif
