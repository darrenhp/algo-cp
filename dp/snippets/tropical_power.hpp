#ifndef CP_DP_TROPICAL_POWER_HPP
#define CP_DP_TROPICAL_POWER_HPP
#include <cassert>
#include <functional>
#include <vector>

// 热带矩阵与固定步数路径 · n³ log k
// 必须恰好走 k 条边，边权可为负。
namespace cp {
template <class T, class Better = std::less<>>
std::vector<std::vector<T>> tropical_power(std::vector<std::vector<T>> a, long long k, T inf,
                                           Better better = {}) {
    assert(k >= 0);
    int n = a.size();
    for (const auto &row : a) assert(int(row.size()) == n);
    using Matrix = std::vector<std::vector<T>>;
    Matrix identity(n, std::vector<T>(n, inf));
    auto mul = [&](const Matrix &x, const Matrix &y) {
        Matrix z(n, std::vector<T>(n, inf));
        for (int i = 0; i < n; ++i)
            for (int t = 0; t < n; ++t)
                if (x[i][t] != inf)
                    for (int j = 0; j < n; ++j)
                        if (y[t][j] != inf) {
                            T v = x[i][t] + y[t][j];
                            if (z[i][j] == inf || better(v, z[i][j])) z[i][j] = v;
                        }
        return z;
    };
    for (int i = 0; i < n; ++i) identity[i][i] = T{};
    while (k) {
        if (k & 1) identity = mul(identity, a);
        k >>= 1;
        if (k) a = mul(a, a);
    }
    return identity;
}
}
#endif
