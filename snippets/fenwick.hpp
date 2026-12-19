#pragma once
#include <bit>
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 树状数组与前缀二分 · O(log n) · CP DS
// 下标和 k 从 0 开始，sum(l,r) 查 [l,r)。kth 要求频数非负，越界返回 n。
// cp::Fenwick<long long> f(4);
// f.add(1,2);
// f.add(3,1);
// assert(f.sum(1,3)==2 && f.kth(2)==3 && f.kth(3)==4);
template <class T> struct Fenwick {
    int n;
    std::vector<T> bit;
    explicit Fenwick(int n) : n(n), bit(n + 1) { assert(n >= 0); }
    explicit Fenwick(const std::vector<T> &a) : Fenwick(a.size()) {
        for (int i = 1; i <= n; i++) {
            bit[i] += a[i - 1];
            if (i + (i & -i) <= n) bit[i + (i & -i)] += bit[i];
        }
    }
    void add(int i, T x) {
        assert(0 <= i && i < n);
        for (++i; i <= n; i += i & -i) bit[i] += x;
    }
    T sum(int r) const {
        assert(0 <= r && r <= n);
        T s{};
        for (; r; r -= r & -r) s += bit[r];
        return s;
    }
    T sum(int l, int r) const {
        assert(l <= r);
        return sum(r) - sum(l);
    }
    int kth(T k) const {
        if (k < T{}) return n;
        int p = 0;
        // 跳过累计频数不超过 k 的最长前缀
        for (int d = std::bit_floor(unsigned(n)); d; d >>= 1)
            if (p + d <= n && bit[p + d] <= k) p += d, k -= bit[p];
        return p;
    }
};

} // namespace cp
