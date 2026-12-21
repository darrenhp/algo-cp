#pragma once
#include <cstddef>
#include <vector>
#include "../comb/sets.hpp"

// Hafnian 与完美匹配计数 · 指数时间，子集规模 2^(n/2)
// 逐对消去顶点，以集合卷积合并匹配路径。
// 矩阵对称且对角线为零，空图有一种匹配。空间随点数指数增长。
// 参考并致谢 hitonanode/cplib-cpp/linear_algebra_matrix/hafnian.hpp
namespace cp {
template <class T> T hafnian(const std::vector<std::vector<T>> &mat) {
    const int N = mat.size();
    if (!N)
        return T(1);
    if (N % 2)
        return 0;
    std::vector<std::vector<std::vector<T>>> B(N, std::vector<std::vector<T>>(N));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++)
            B[i][j] = std::vector<T>{mat[i][j]};
    }

    std::vector<T> h{1};
    for (int i = 1; i < N / 2; i++) {
        int r1 = N - i * 2, r2 = r1 + 1;
        auto h_add = Sets<T>::subset(h, B[r2][r1]);
        h.insert(h.end(), h_add.begin(), h_add.end());

        // 最后两个点分别和 j、k 配对，或者互换配对方向。
        for (int j = 0; j < r1; ++j)
            for (int k = 0; k < j; ++k) {
                auto x = Sets<T>::subset(B[r1][j], B[r2][k]);
                auto y = Sets<T>::subset(B[r1][k], B[r2][j]);
                for (size_t u = 0; u < x.size(); ++u)
                    B[j][k].push_back(x[u] + y[u]);
            }
    }
    T ret = 0;
    for (int i = 0; i < int(h.size()); i++)
        ret += h[i] * B[1][0][h.size() - 1 - i];
    return ret;
}
} // namespace cp
