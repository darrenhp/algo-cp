#pragma once
#include <stdexcept>
#include <utility>
#include <vector>
#include "../fps.hpp"

// 部分分式分解 · 逐因子多项式求逆
// 传入两两互素的正次数因子，允许把重因子的幂整体传入。返回 {多项式部分,各分子}，顺序与输入一致。
namespace cp {
template <class M>
std::pair<FPS<M>, std::vector<FPS<M>>> partial_fractions(const FPS<M> &p, const std::vector<FPS<M>> &d) {
    using F = FPS<M>;
    F all{1};
    for (auto &x : d) {
        if (x.deg() < 1)
            throw std::invalid_argument("分母因子必须为正次数");
        all *= x;
    }
    auto [q, r] = p.divmod(all);
    std::vector<F> out;
    for (auto &x : d) {
        auto inv = all.divmod(x).first.inv_mod(x);
        if (!inv)
            throw std::invalid_argument("分母因子不互素");
        out.push_back((r * (*inv)).divmod(x).second);
    }
    return {q, out};
}
} // namespace cp
