#pragma once
#include <cassert>
#include <numeric>
#include <utility>
#include <vector>
#include "floor_sum.hpp"
#include "../comb/sieve.hpp"

// 限分母既约分数排名与选择 · 预处理 O(N)，排名 O(√N log N)，选择 O(√N log³ N)
// N≥1。count(a,b) 统计 [0,a/b) 内的个数，0≤a≤b，b>0。k 从 0 开始，第 0 项为 0/1，不含 1/1，越界返回 {−1,−1}。
namespace cp {
class FareyIndex {
    int n;
    std::vector<int> mu;

  public:
    explicit FareyIndex(int bound) : n(bound), mu(Sieve(n).mobius()) {
        assert(n >= 1);
        for (int i = 1; i <= n; ++i)
            mu[i] += mu[i - 1];
    }
    long long count(long long a, long long b) const {
        assert(0 <= a && a <= b && b > 0);
        if (!a)
            return 0;
        __int128 ans = 1;
        for (long long l = 1, r; l <= n; l = r + 1) {
            int q = n / l;
            r = n / q;
            ans += (mu[r] - mu[l - 1]) * floor_sum(q, b, a, a - 1);
        }
        return ans;
    }
    std::pair<int, int> kth(long long k) const {
        if (k < 0 || k >= count(1, 1))
            return {-1, -1};
        long long a = 0, b = 1, c = 1, d = 1;
        while (b + d <= n) {
            bool left = count(a + c, b + d) <= k;
            if (!left) {
                std::swap(a, c);
                std::swap(b, d);
            }
            long long lo = 1, hi = (n - b) / d;
            while (lo < hi) {
                long long t = (lo + hi + 1) / 2;
                if ((count(a + t * c, b + t * d) <= k) == left)
                    lo = t;
                else
                    hi = t - 1;
            }
            a += lo * c;
            b += lo * d;
            if (!left) {
                std::swap(a, c);
                std::swap(b, d);
            }
        }
        return {int(a), int(b)};
    }
};
} // namespace cp
