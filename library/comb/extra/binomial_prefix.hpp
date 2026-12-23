#pragma once
#include "../modint.hpp"
#include "../../ds/mo.hpp"
// 莫队与带权二项式前缀和 · O(N√q + q log q)
// 每组按 {n,k} 传入，k 为包含的上界，负数返回 0。0≤n≤N 且 N 小于质数模数。所有询问共用权重 x，按输入顺序返回。
namespace cp {
template <class M = mint>
std::vector<M> binomial_prefix(const std::vector<std::pair<int, int>> &qs, M x = 1) {
    std::vector<M> ans(qs.size());
    std::vector<int> id;
    MosAlgorithm mo;
    int N = 0;
    for (int i = 0; i < int(qs.size()); ++i) {
        auto [n, k] = qs[i];
        assert(0 <= n && n < M::mod());
        if (k < 0)
            continue;
        k = std::min(n, k);
        if (x == M(-1)) {
            ans[i] = n == 0 ? M(1) : M::C(n - 1, k) * (k % 2 ? -1 : 1);
            continue;
        }
        mo.add_range(k, n);
        id.push_back(i);
        N = std::max(n, N);
    }
    if (id.empty())
        return ans;
    std::vector<M> pw(N + 2, 1);
    for (int i = 1; i <= N + 1; i++)
        pw[i] = pw[i - 1] * x;
    int n = 0, k = 0;
    M sum = 1, f = x + 1, inv = f.inv();
    auto shift = [&](int l, int r) {
        while (n < r) {
            sum = f * sum - M::C(n, k) * pw[k + 1];
            ++n;
        }
        while (k > l) {
            sum -= M::C(n, k) * pw[k];
            --k;
        }
        while (n > r) {
            --n;
            sum = (sum + M::C(n, k) * pw[k + 1]) * inv;
        }
        while (k < l) {
            ++k;
            sum += M::C(n, k) * pw[k];
        }
    };
    auto noop = [](int) {};
    mo.run(noop, noop, [&](int i) {
        auto [l, r] = mo.ranges[i];
        shift(l, r);
        ans[id[i]] = sum;
    });
    return ans;
}
} // namespace cp
