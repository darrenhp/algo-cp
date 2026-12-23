#pragma once
#include "../ntt.hpp"
#include <cassert>
#include <algorithm>
#include "../../linear/kronecker.hpp"
// 多维循环卷积 · O(N ∑ log(dᵢ+1))
// 第 0 维变化最快，维长为正且整除质数模数减一，输入长度等于维长乘积。单轴卷积须在 NTT 模板的长度限制内。
namespace cp {
template <class M>
std::vector<M> cyclic_tensor(const std::vector<int> &dims, std::vector<M> a, std::vector<M> b) {
    assert(a.size() == b.size());
    using V = std::vector<M>;
    auto transform = [&](V &v, bool inverse) {
        int prev = -1;
        V factor, kernel;
        axis_transform(v, dims, [&](int k, V &line) {
            int n = dims[k];
            if (n == 1)
                return;
            if (k != prev) {
                prev = k;
                assert((M::mod() - 1) % n == 0);
                M w = M::primitive_root().pow((M::mod() - 1) / n);
                if (inverse)
                    w = w.inv();
                M iw = w.inv(), u = 1, t = 1;
                factor.assign(n, 1);
                kernel.assign(2 * n - 1, 1);
                // ij = C(i+j,2) − C(i,2) − C(j,2)。
                for (int i = 1; i < n; i++) {
                    factor[i] = factor[i - 1] * u;
                    u *= iw;
                }
                for (int i = 1; i < 2 * n - 1; i++) {
                    kernel[i] = kernel[i - 1] * t;
                    t *= w;
                }
            }
            for (int i = 0; i < n; ++i)
                line[i] *= factor[i];
            std::ranges::reverse(line);
            auto values = NTT<M>::middle_product(line, kernel);
            for (int i = 0; i < n; i++)
                line[i] = values[i] * factor[i];
        });
    };
    transform(a, false);
    transform(b, false);
    M scale = M(a.size()).inv();
    for (std::size_t i = 0; i < a.size(); i++)
        a[i] *= b[i] * scale;
    transform(a, true);
    return a;
}
} // namespace cp
