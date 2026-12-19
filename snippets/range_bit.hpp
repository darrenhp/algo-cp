#pragma once
#include "fenwick.hpp"
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 双树状数组 · O(log n) · CP DS
// 从 0 开始，区间 [l,r)。乘积与累加均须落在 T 内。
// cp::RangeBIT<long long> t(5);
// t.add(1, 5, 3);
// t.add(2, 4, -1);
// assert(t.sum(0, 5) == 10);
template <class T> class RangeBIT {
    int n;
    Fenwick<T> d, w;
    void change(int p, T x) {
        if (p == n) return;
        d.add(p, x);
        w.add(p, p * x);
    }

  public:
    explicit RangeBIT(int n) : n(n), d(n), w(n) {}
    void add(int l, int r, T x) {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return;
        change(l, x);
        change(r, -x);
    }
    T sum(int r) const {
        assert(0 <= r && r <= n);
        return r * d.sum(r) - w.sum(r);
    }
    T sum(int l, int r) const {
        assert(l <= r);
        return sum(r) - sum(l);
    }
};

} // namespace cp
