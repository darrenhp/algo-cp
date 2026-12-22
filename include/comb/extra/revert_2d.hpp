#pragma once
#include "../composition.hpp"
#include <vector>
#include <bit>
#include <stdexcept>

// 二元形式幂级数复合逆 · O(n) 次一元复合逆，另需 O(n² log n) 时间
// 输入 n×n 方阵，常数行为零，一次行为非零常数，第 i 行的 y 次数不超过 i。返回模 xⁿ、yⁿ 的矩阵，n≥2。模数须支持所需 NTT 长度。
namespace cp {
template <class M> std::vector<std::vector<M>> revert_2d(std::vector<std::vector<M>> f) {
    int n = f.size();
    if (n < 2)
        throw std::invalid_argument("revert_2d");
    int w = std::bit_ceil(2u * n - 2);
    for (int i = 0; i < n; ++i) {
        auto &row = f[i];
        if (int(row.size()) != n)
            throw std::invalid_argument("revert_2d");
        for (int j = i < 2 ? i : i + 1; j < n; ++j)
            if (row[j])
                throw std::invalid_argument("revert_2d");
        row.resize(w);
        NTT<M>::transform(row);
    }
    FPS<M> a(n);
    for (int j = 0; j < w; ++j) {
        for (int i = 0; i < n; ++i)
            a[i] = f[i][j];
        auto b = Composition<M>::revert(a, n);
        for (int i = 0; i < n; ++i)
            f[i][j] = b[i];
    }
    for (auto &row : f) {
        NTT<M>::transform(row, true);
        row.resize(n);
    }
    return f;
}
} // namespace cp
