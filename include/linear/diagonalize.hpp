#pragma once
#include "matrix.hpp"
// 三角矩阵对角化与特征空间 · O(n³d)，d 为不同特征值数
// 行列从 0 开始。精确域上的上三角或下三角矩阵，失败返回 ok=false。按列排列特征向量，A=P diag(values) inverse。
namespace cp {
template <class T> struct Diagonalization {
    bool ok;
    std::vector<T> values;
    Matrix<T> P, inverse;
};
template <class T> Diagonalization<T> diagonalize_triangular(const Matrix<T> &a) {
    int n = a.n;
    assert(n == a.m);
    Matrix<T> p(n, n);
    std::vector<T> vals;
    for (int i = 0; i < n; i++) {
        T x = a[i][i];
        if (std::ranges::find(vals, x) != vals.end())
            continue;
        auto b = a;
        for (int j = 0; j < n; j++)
            b[j][j] -= x;
        auto piv = b.reduce(n).first;
        std::vector<bool> used(n);
        for (int j : piv)
            used[j] = true;
        for (int j = 0; j < n; j++)
            if (!used[j]) {
                int col = vals.size();
                vals.push_back(x);
                p[j][col] = 1;
                for (int r = 0; r < int(piv.size()); r++)
                    p[piv[r]][col] = -b[r][j];
            }
    }
    if (int(vals.size()) < n)
        return {false, {}, Matrix<T>(0, 0), Matrix<T>(0, 0)};
    auto inv = p.inverse();
    if (!inv)
        return {false, {}, Matrix<T>(0, 0), Matrix<T>(0, 0)};
    return {true, std::move(vals), std::move(p), std::move(*inv)};
}
} // namespace cp
