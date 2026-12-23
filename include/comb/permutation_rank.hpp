#pragma once
#include <cassert>
#include <numeric>
#include <utility>
#include <stdexcept>
#include <vector>
#include "../ds/fenwick.hpp"

namespace cp {
// 排列值与排名从 0 开始。树状数组维护未用数字，时间 O(n log n)，空间 O(n)。
struct PermutationRank {
    using P = std::vector<int>;
    // c[i] 为右侧比 p[i] 小的数的个数，范围 [0,n-i)。
    static P lehmer_code(const P &p) {
        int n = p.size();
        Fenwick<int> f(n);
        P c(n);
        for (int i = n - 1; i >= 0; --i) {
            assert(0 <= p[i] && p[i] < n);
            c[i] = f.sum(p[i]);
            f.add(p[i], 1);
        }
        return c;
    }
    static P from_lehmer(P c) {
        int n = c.size();
        Fenwick<int> f(P(n, 1));
        for (int i = 0; i < n; ++i) {
            assert(0 <= c[i] && c[i] < n - i);
            c[i] = f.kth(c[i]);
            f.add(c[i], -1);
        }
        return c;
    }
    // 逆序对数等于还原为升序所需的最少相邻交换次数。
    static long long inversions(const P &p) {
        auto c = lehmer_code(p);
        return std::accumulate(c.begin(), c.end(), 0LL);
    }
    // 使用有符号 64 位存储完整排名，仅支持 n≤20。
    static long long rank(const P &p) {
        int n = p.size();
        assert(n <= 20);
        long long r = 0;
        for (int x : lehmer_code(p))
            r = r * n-- + x;
        return r;
    }
    static P unrank(int n, long long r) {
        if (n < 0 || n > 20 || r < 0)
            throw std::out_of_range("permutation rank");
        P c(n);
        for (int i = 1; i <= n; ++i) {
            c[n - i] = r % i;
            r /= i;
        }
        if (r)
            throw std::out_of_range("permutation rank");
        return from_lehmer(std::move(c));
    }
    // 字典序向后跳 k 个排列，无需计算 n!，越界返回 {false,{}}。
    static std::pair<bool, P> advance(const P &p, unsigned long long k) {
        auto c = lehmer_code(p);
        for (int d = 1; d <= int(p.size()) && k; ++d) {
            int &x = c[p.size() - d];
            long long y = k % d + x;
            k = k / d + y / d;
            x = y % d;
        }
        if (k)
            return {false, {}};
        return {true, from_lehmer(std::move(c))};
    }
};
} // namespace cp
