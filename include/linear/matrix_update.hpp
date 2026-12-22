#pragma once
#include <cassert>
#include <utility>
#include <vector>
#include "matrix.hpp"

// 伴随矩阵与低秩修改 · 伴随 O(n³)，更新 O(n²k+nk²+k³)
// 使用精确域。行列从 0 开始。低秩更新 A ← A + UV，U 为 n×k，V 为 k×n。初始矩阵可逆，更新后奇异则返回 false 并保留原状态。
namespace cp {
template <class T> Matrix<T> adjugate(const Matrix<T> &a) {
    int n = a.n;
    assert(a.m == n);
    if (!n)
        return a;
    Matrix<T> b(n, 2 * n), ans(n, n);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j)
            b[i][j] = a[i][j];
        b[i][n + i] = 1;
    }
    auto [p, d] = b.reduce(n);
    if (int(p.size()) == n) {
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                ans[i][j] = d * b[i][n + j];
        return ans;
    }
    if (int(p.size()) < n - 1)
        return ans;
    int col = 0, row = 0;
    while (col < n - 1 && p[col] == col)
        ++col;
    while (b[n - 1][n + row] == T{})
        ++row;
    Matrix<T> minor(n - 1, n - 1);
    for (int i = 0; i < n - 1; ++i)
        for (int j = 0; j < n - 1; ++j)
            minor[i][j] = a[i + (i >= row)][j + (j >= col)];
    T scale = minor.determinant() / b[n - 1][n + row];
    if ((row + col) & 1)
        scale = -scale;
    for (int i = 0; i < n; ++i) {
        T v = i == col ? T(1) : -b[i - (i > col)][col];
        for (int j = 0; j < n; ++j)
            ans[i][j] = scale * v * b[n - 1][n + j];
    }
    return ans;
}
template <class T> class LowRankUpdate {
    Matrix<T> inv;
    T d;

  public:
    explicit LowRankUpdate(const Matrix<T> &a) : inv(a.inverse().value()), d(a.determinant()) {}
    T det() const { return d; }
    const Matrix<T> &inverse() const { return inv; }
    bool update(const Matrix<T> &u, const Matrix<T> &v) {
        assert(u.n == inv.n && v.m == inv.n && u.m == v.n);
        auto x = inv * u, y = v * inv, z = v * x;
        for (int i = 0; i < z.n; ++i)
            z[i][i] += T(1);
        auto b = z.inverse();
        if (!b)
            return false;
        auto delta = x * (*b) * y;
        for (int i = 0; i < inv.n; ++i)
            for (int j = 0; j < inv.n; ++j)
                inv[i][j] -= delta[i][j];
        d *= z.determinant();
        return true;
    }
};
} // namespace cp
