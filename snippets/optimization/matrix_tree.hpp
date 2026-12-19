#ifndef CPG_MATRIX_TREE
#define CPG_MATRIX_TREE
#ifndef CPG_DETERMINANT
#define CPG_DETERMINANT
#include <utility>
#include <vector>
namespace cp::detail {
using CountMatrix = std::vector<std::vector<long long>>;
// P is prime. Keep all entries normalized before products, including negative Laplacians.
template <int P> long long determinant(CountMatrix a) {
    static_assert(P >= 2);
    int n = a.size();
    for (auto &row : a)
        for (auto &x : row) x = (x % P + P) % P;
    long long ans = 1;
    for (int i = 0; i < n; i++) {
        int k = i;
        while (k < n && !a[k][i]) k++;
        if (k == n) return 0;
        if (i != k) {
            a[i].swap(a[k]);
            ans = P - ans;
        }
        long long x = a[i][i], inv = 1;
        ans = ans * x % P;
        for (int b = P - 2; b; b >>= 1, x = x * x % P) if (b & 1) inv = inv * x % P;
        for (int r = i + 1; r < n; r++) if (a[r][i]) {
            long long f = a[r][i] * inv % P;
            for (int j = i + 1; j < n; j++) a[r][j] = (a[r][j] + P - f * a[i][j] % P) % P;
        }
    }
    return ans;
}
template <int P> long long principal_minor(const CountMatrix &a, const std::vector<int> &keep) {
    CountMatrix b;
    b.reserve(keep.size());
    for (int i : keep) {
        auto &row = b.emplace_back();
        row.reserve(keep.size());
        for (int j : keep) row.push_back(a[i][j]);
    }
    return determinant<P>(std::move(b));
}
} // namespace cp::detail
#endif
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
