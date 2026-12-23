#pragma once
#include <cassert>
#include <vector>
#include "../fps.hpp"

// 等比缩放连乘与前后缀积之和 · 缩放连乘 O(n log n + log k)，分界求和 O(D log² D)
// scaled_product 保留输入精度 n，常数项须为 1，k 非负。split_products 两列等长，枚举分界点 0 到长度，左侧 [0,i) 取 f，右侧 [i,n) 取 g。D 为所有输入长度之和。使用支持变换的质数模。
namespace cp {
template <class M> FPS<M> scaled_product(const FPS<M> &f, M r, long long k) {
    assert(f.len() && f[0] == 1 && k >= 0);
    auto p = f.log(f.len());
    M a = 1, b = 1, t = r.pow(k);
    for (int i = 1; i < f.len(); ++i) {
        a *= r;
        b *= t;
        p[i] *= a == 1 ? M(k) : (b - 1) / (a - 1);
    }
    return p.exp(f.len());
}
template <class M> FPS<M> split_products(const std::vector<FPS<M>> &f, const std::vector<FPS<M>> &g) {
    assert(f.size() == g.size());
    if (f.empty())
        return {1};
    struct Block {
        FPS<M> left, right, mixed;
    };
    auto solve = [&](auto &&self, int l, int r) -> Block {
        if (r - l == 1)
            return {f[l], g[l], g[l]};
        int m = (l + r) / 2;
        auto a = self(self, l, m), b = self(self, m, r);
        return {a.left * b.left, a.right * b.right, a.left * b.mixed + a.mixed * b.right};
    };
    auto a = solve(solve, 0, f.size());
    return a.mixed + a.left;
}
} // namespace cp
