#pragma once
#include "../ntt.hpp"
#include <cassert>
#include <algorithm>
// 超长卷积与三角区域卷积 · 分块 O(⌈n/B⌉⌈m/B⌉ B log B)，三角区域 O(N log² N)
// 返回第 k 项为 i+j=k 的累计值。triangular_convolution 的 strict=true 改用 i<j。块长必须为正，块内卷积仍受底层长度限制。
namespace cp {
template <class M>
std::vector<M> block_convolution(const std::vector<M> &a, const std::vector<M> &b, int block = 1 << 21) {
    assert(block > 0);
    if (a.empty() || b.empty())
        return {};
    std::vector<M> c(a.size() + b.size() - 1);
    for (std::size_t i = 0; i < a.size(); i += block)
        for (std::size_t j = 0; j < b.size(); j += block) {
            auto d = NTT<M>::multiply({a.begin() + i, a.begin() + std::min(a.size(), i + block)},
                                      {b.begin() + j, b.begin() + std::min(b.size(), j + block)});
            for (std::size_t k = 0; k < d.size(); ++k)
                c[i + j + k] += d[k];
        }
    return c;
}
template <class M>
std::vector<M> triangular_convolution(const std::vector<M> &a, const std::vector<M> &b,
                                      bool strict = false) {
    if (a.empty() || b.empty())
        return {};
    std::vector<M> c(a.size() + b.size() - 1);
    auto go = [&](auto &&self, int l, int r) -> void {
        if (l >= int(a.size()))
            return;
        if (l + 1 == r) {
            if (!strict)
                c[2 * l] += a[l] * b[l];
            return;
        }
        int m = (l + r) / 2;
        auto d = NTT<M>::multiply({a.begin() + l, a.begin() + std::min(int(a.size()), m)},
                                  {b.begin() + m, b.begin() + r});
        for (int k = 0; k < int(d.size()); k++)
            c[l + m + k] += d[k];
        self(self, l, m);
        self(self, m, r);
    };
    go(go, 0, b.size());
    return c;
}
} // namespace cp
