#pragma once
#include <cassert>
#include <cmath>
#include <utility>
#include <vector>

// 固定策略后，非终止状态的期望满足 (I − P)x = b。
// 每列选取绝对值最大的主元。方阵奇异时返回 false，不把自由变量当作已解出的值。
namespace cp {
// 求方阵方程组 Mx=b 的唯一解。主元绝对值不超过 eps 时返回 {false, 空向量}。
inline std::pair<bool, std::vector<double>> solve_square_linear(
    std::vector<std::vector<double>> M, std::vector<double> b, double eps = 1e-11) {
    int n = static_cast<int>(M.size());
    if (n == 0) return {true, {}};
    assert(static_cast<int>(b.size()) == n);
    for (int col = 0; col < n; ++col) {
        int piv = col;
        for (int row = col + 1; row < n; ++row) {
            if (std::abs(M[row][col]) > std::abs(M[piv][col])) piv = row;
        }
        if (std::abs(M[piv][col]) <= eps) return {false, {}};
        std::swap(M[col], M[piv]);
        std::swap(b[col], b[piv]);
        double inv = 1.0 / M[col][col];
        for (int j = col; j < n; ++j) M[col][j] *= inv;
        b[col] *= inv;
        for (int row = 0; row < n; ++row) if (row != col && std::abs(M[row][col]) > 1e-15) {
            double f = M[row][col];
            for (int j = col; j < n; ++j) M[row][j] -= f * M[col][j];
            b[row] -= f * b[col];
        }
    }
    return {true, std::move(b)};
}

// 已知存在唯一解时可直接调用。奇异系统返回空向量。
inline std::vector<double> solve_linear_system(std::vector<std::vector<double>> a,
                                               std::vector<double> b) {
    return solve_square_linear(std::move(a), std::move(b), 1e-12).second;
}
}
