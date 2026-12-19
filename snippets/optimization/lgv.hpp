#ifndef CPG_LGV
#define CPG_LGV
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
#include <vector>
namespace cp {
// Signed sum of vertex-disjoint path systems on a DAG, modulo prime P.
template <int P = 998244353> struct LGV {
    using W = long long;
    int n;
    std::vector<std::vector<int>> g;
    void reset(int vertices) { *this = LGV(vertices); }
    explicit LGV(int n) : n(n), g(n) {}
    void arc(int u, int v) { g[u].push_back(v); }
    detail::CountMatrix matrix(const std::vector<int> &from, const std::vector<int> &to) const {
        assert(from.size() == to.size());
        int k = from.size();
        std::vector<int> deg(n), ord;
        for (auto &a : g)
            for (int v : a) deg[v]++;
        for (int u = 0; u < n; u++) if (!deg[u]) ord.push_back(u);
        for (int i = 0; i < (int)ord.size(); i++)
            for (int v : g[ord[i]]) if (!--deg[v]) ord.push_back(v);
        assert((int)ord.size() == n);
        std::vector<std::vector<W>> a(k, std::vector<W>(k));
        for (int i = 0; i < k; i++) {
            std::vector<W> dp(n);
            dp[from[i]] = 1;
            for (int u : ord)
                for (int v : g[u]) dp[v] = (dp[v] + dp[u]) % P;
            for (int j = 0; j < k; j++) a[i][j] = dp[to[j]];
        }
        return a;
    }
    W work(const std::vector<int> &from, const std::vector<int> &to) const {
        return detail::determinant<P>(matrix(from, to));
    }
};
} // namespace cp
#endif
