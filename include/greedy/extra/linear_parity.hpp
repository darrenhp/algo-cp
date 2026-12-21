#pragma once
#include <algorithm>
#include <chrono>
#include <numeric>
#include <random>
#include <utility>
#include <vector>
#include "../../linear/matrix.hpp"

// 线性拟阵奇偶问题 · 随机化，约 O(mr²+r³)
// 把每对向量编码为斜对称矩阵的低秩贡献，通过秩和逆矩阵更新筛出最大可选组。
// 使用大素数域，存在随机误差。每对向量长度相同，返回按输入顺序的选择标记。
// 参考并致谢 hitonanode/cplib-cpp/combinatorial_opt/linear_matroid_parity.hpp
namespace cp {
template <class ModInt>
std::vector<bool>
linear_matroid_parity(std::vector<std::pair<std::vector<ModInt>, std::vector<ModInt>>> bcs,
                      long long seed = std::chrono::steady_clock::now().time_since_epoch().count()) {
    if (bcs.empty())
        return {};
    const int r = bcs[0].first.size(), r2 = (r + 1) / 2;
    int m = bcs.size();
    for (auto &v : bcs)
        v.first.resize(r2 * 2), v.second.resize(r2 * 2);

    std::mt19937 mt(seed);
    std::uniform_int_distribution<int> d(0, ModInt::mod() - 1);

    std::vector<ModInt> x(m);

    Matrix<ModInt> Yinv(0, 0);
    int rankY = -1;
    if (r == 0)
        return std::vector<bool>(m, false);
    while (rankY < r2 * 2) {
        Yinv = Matrix<ModInt>(r2 * 2, r2 * 2);

        auto add_i = [&](int i) {
            x[i] = d(mt);
            const auto &b = bcs[i].first, &c = bcs[i].second;
            for (int j = 0; j < r2 * 2; j++) {
                for (int k = 0; k < r2 * 2; k++)
                    Yinv[j][k] += x[i] * (b[j] * c[k] - c[j] * b[k]);
            }
        };
        for (int i = 0; i < m; ++i)
            add_i(i);

        int num_add_vec = (r2 * 2 - Yinv.rank()) / 2;

        bcs.resize(m + num_add_vec,
                   std::make_pair(std::vector<ModInt>(r2 * 2), std::vector<ModInt>(r2 * 2)));
        x.resize(bcs.size());
        for (int i = m; i < int(bcs.size()); ++i) {
            for (auto &x : bcs[i].first)
                x = d(mt);
            for (auto &x : bcs[i].second)
                x = d(mt);
        }

        for (int i = m; i < int(bcs.size()); i++)
            add_i(i);
        if (auto v = Yinv.inverse()) {
            Yinv = std::move(*v);
            rankY = r2 * 2;
        }
    }

    std::vector<bool> ret(bcs.size(), 1);

    auto try_erase_i = [&](int i) {
        auto b = bcs[i].first, c = bcs[i].second;
        b.resize(r2 * 2, 0), c.resize(r2 * 2, 0);
        std::vector<ModInt> Yib = Yinv * b, Yic = Yinv * c;
        ModInt bYic = std::inner_product(b.begin(), b.end(), Yic.begin(), ModInt());
        ModInt a00 = bYic * x[i] + 1;
        if (a00 == ModInt())
            return;
        ret[i] = 0;
        const ModInt f = x[i] / a00;
        for (int j = 0; j < r2 * 2; ++j) {
            for (int k = 0; k < r2 * 2; ++k) {
                Yinv[j][k] -= f * (Yib[j] * Yic[k] - Yic[j] * Yib[k]);
            }
        }
    };

    for (int i = m; i < int(bcs.size()); ++i)
        try_erase_i(i);
    for (int i = 0; i < m; i++)
        try_erase_i(i);
    ret.resize(m);
    return ret;
}

template <class ModInt>
int linear_matroid_parity_size(
    const std::vector<std::pair<std::vector<ModInt>, std::vector<ModInt>>> &bcs,
    long long seed = std::chrono::steady_clock::now().time_since_epoch().count()) {

    if (bcs.empty())
        return 0;

    std::mt19937 mt(seed);
    std::uniform_int_distribution<int> d(0, ModInt::mod() - 1);

    const int r = bcs[0].first.size();
    Matrix<ModInt> mat(r, r);
    for (const auto &bc : bcs) {
        const auto &b = bc.first, &c = bc.second;
        ModInt x = d(mt);
        for (int i = 0; i < r; ++i) {
            for (int j = 0; j < r; ++j)
                mat[i][j] += x * (b[i] * c[j] - b[j] * c[i]);
        }
    }
    return mat.rank() / 2;
}
} // namespace cp
