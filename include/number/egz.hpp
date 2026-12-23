#pragma once
#include <algorithm>
#include <cassert>
#include <numeric>
#include <vector>
#include "modular_subset_sum.hpp"

// EGZ 定理的整除子集构造 · 最坏 O(n²) 时间，O(n) 额外空间
// 输入长度必须为 2n−1，n≥1。允许负数与重复值，返回 n 个互异的 0 基下标，顺序不保证。素数规模大时位集背包仍可能较慢。
namespace cp {
inline std::vector<int> egz(const std::vector<long long> &a) {
    assert(a.size() % 2 == 1);
    int n = a.size() / 2 + 1;
    if (n == 1)
        return {0};
    int p = 2;
    while (p <= n / p && n % p)
        ++p;
    if (p > n / p) {
        std::vector<int> id(a.size());
        std::iota(id.begin(), id.end(), 0);
        auto rem = [&](int i) { return (a[i] % n + n) % n; };
        std::ranges::sort(id, {}, rem);
        for (int i = 0; i < n; ++i)
            if (rem(id[i]) == rem(id[i + n - 1]))
                return std::vector<int>(id.begin() + i, id.begin() + i + n);
        long long target = 0;
        std::vector<long long> d;
        for (int i = 0; i < n; ++i) {
            target -= rem(id[i]);
            if (i < n - 1)
                d.push_back(rem(id[i + n]) - rem(id[i]));
        }
        ModularSubsetSum sums(n, d);
        assert(sums.can(target));
        for (int i : sums.restore(target))
            id[i] = id[i + n];
        id.resize(n);
        return id;
    }
    int q = n / p, next = 0;
    std::vector<int> pool, ans;
    std::vector<std::vector<int>> groups;
    std::vector<long long> avg;
    for (int j = 0; j < 2 * q - 1; ++j) {
        while (int(pool.size()) < 2 * p - 1)
            pool.push_back(next++);
        std::vector<long long> v;
        for (int i : pool)
            v.push_back(a[i]);
        auto &g = groups.emplace_back();
        __int128 sum = 0;
        for (int i : egz(v)) {
            g.push_back(pool[i]);
            sum += v[i];
            pool[i] = -1;
        }
        std::erase(pool, -1);
        avg.push_back(sum / p);
    }
    for (int j : egz(avg))
        ans.insert(ans.end(), groups[j].begin(), groups[j].end());
    return ans;
}
} // namespace cp
