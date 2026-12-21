#pragma once
#include <utility>
#include <vector>

// Pfaffian 与带符号匹配 · O(n³)
// 斜对称矩阵同步交换行列，再按两个顶点为一组进行消元。
// 使用域上的斜对称矩阵，奇数阶为零。
// 参考并致谢 hitonanode/cplib-cpp/linear_algebra_matrix/pfaffian.hpp
namespace cp {
template <class T> T pfaffian(const std::vector<std::vector<T>> &M) {
    const int n = M.size();
    if (n % 2)
        return T{};

    auto mat = M;
    T res{1};

    for (int s = 0; s < n; s += 2) {
        {
            int t = s + 1;
            while (t < n and mat[s][t] == T{})
                ++t;
            if (t == n)
                return T{};

            if (t != s + 1) {
                for (int i = s; i < n; ++i)
                    std::swap(mat[s + 1][i], mat[t][i]);
                for (int i = s; i < n; ++i)
                    std::swap(mat[i][s + 1], mat[i][t]);
                res = -res;
            }
        }

        res *= mat[s][s + 1];

        const T w = mat[s][s + 1].inv();

        for (int i = s + 1; i < n; ++i)
            mat[s][i] *= w;
        for (int i = s + 1; i < n; ++i)
            mat[i][s] *= w;

        for (int i = s + 2; i < n; ++i) {
            for (int j = s + 2; j < n; ++j) {

                mat[i][j] += mat[s + 1][i] * mat[s][j] - mat[s][i] * mat[s + 1][j];
            }
        }
    }

    return res;
}
} // namespace cp
