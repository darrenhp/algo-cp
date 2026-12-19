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
