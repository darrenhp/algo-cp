#pragma once
#include <cassert>
#include <vector>

// Levinson 递推 · O(n²)
// 利用 Toeplitz 矩阵沿对角线取值相同的性质，递推扩充方程组。
// 参数 t[n-1+i-j] 表示第 i 行第 j 列。要求各阶顺序主子式非零，失败返回空向量。
// 参考并致谢 hitonanode/cplib-cpp/linear_algebra_matrix/levinson.hpp
namespace cp {
template <typename T>
std::vector<T> levinson_recursion(const std::vector<T> &toeplitz, const std::vector<T> &y) {
    const int N = y.size();
    assert(int(toeplitz.size()) == N * 2 - 1);
    std::vector<T> x(N);
    std::vector<T> fn(1), en(1);
    if (toeplitz[N - 1] == 0) {
        return {};
    }
    fn[0] = en[0] = toeplitz[N - 1].inv();
    x[0] = fn[0] * y[0];
    for (int n = 1; n < N; n++) {
        T ef = 0, eb = 0;
        for (int i = 0; i < n; i++) {
            ef += fn[i] * toeplitz[N - 1 + n - i];
            eb += en[i] * toeplitz[N - 2 - i];
        }
        if (ef * eb == 1) {
            return {};
        }
        auto nxtfn = fn, nxten = en;
        nxtfn.emplace_back(0), nxten.insert(nxten.begin(), 0);
        for (int i = 0; i < n; i++) {
            nxtfn[i + 1] -= ef * en[i];
            nxten[i] -= eb * fn[i];
        }
        T c = (1 - ef * eb).inv();
        for (int i = 0; i < n + 1; i++) {
            nxtfn[i] *= c, nxten[i] *= c;
        }
        fn = nxtfn, en = nxten;

        T z = y[n];
        for (int i = 0; i < n; i++)
            z -= x[i] * toeplitz[N - 1 + n - i];
        for (int i = 0; i < n + 1; i++)
            x[i] += en[i] * z;
    }
    return x;
}
} // namespace cp
