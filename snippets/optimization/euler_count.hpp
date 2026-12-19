#ifndef CPG_EULER_COUNT
#define CPG_EULER_COUNT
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
#include <algorithm>
#include <cassert>
namespace cp {
// Directed matrix tree + BEST. Arcs are distinguishable, P is prime.
template <int P = 998244353> struct EulerCount {
    static constexpr bool directed_only = true;
    using W = long long;
    int n;
    std::vector<std::vector<W>> lap;
    std::vector<int> in, out;
    void reset(int vertices) { *this = EulerCount(vertices); }
    explicit EulerCount(int n) : n(n), lap(n, std::vector<W>(n)), in(n), out(n) {}
    void arc(int u, int v) { add(u, v); }
    void add(int u, int v) {
        ++in[v];
        ++out[u];
        ++lap[u][u];
        --lap[u][v];
    }
    // Number of trees oriented toward root. Optionally ignore isolated vertices.
    W trees(int root, bool skip_isolated = false) const {
        std::vector<int> vs;
        for (int i = 0; i < n; i++)
            if (i != root && (!skip_isolated || in[i] || out[i])) vs.push_back(i);
        return detail::principal_minor<P>(lap, vs);
    }
    // Count linear edge sequences. For s != t the last-exit tree is rooted at t.
    W trail(int s, int t) const {
        if (s == t) return work(s, false);
        for (int v = 0; v < n; v++) if (out[v] - in[v] != (v == s) - (v == t)) return 0;
        return arrangements(t) * std::max(1, out[t]) % P;
    }
    // One representative per cyclic rotation, or all choices of first edge at root.
    W work(int root, bool fixed_first = true) const {
        if (in != out) return 0;
        if (!out[root]) return std::all_of(out.begin(), out.end(), [](int d) { return d == 0; });
        W ans = arrangements(root);
        return fixed_first ? ans : ans * out[root] % P;
    }

  private:
    W arrangements(int root) const {
        W ans = trees(root, true);
        for (int d : out)
            for (int i = 2; i < d; i++) ans = ans * i % P;
        return ans;
    }
};
} // namespace cp
#endif
