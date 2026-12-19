#pragma once
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 双树状数组 · O(log n) · CP DS
// 从 0 开始，区间 [l,r)。乘积与累加均须落在 T 内。
// cp::RangeBIT<long long> t(5);
// t.add(1,5,3);
// t.add(2,4,-1);
// assert(t.sum(0,5)==10);
template <class T> class RangeBIT {
    int n;
    std::vector<T> d, w;
    void change(int p, T x) {
        for (int i = p + 1; i <= n; i += i & -i) d[i] += x, w[i] += p * x;
    }

  public:
    explicit RangeBIT(int n) : n(n), d(n + 1), w(n + 1) {}
    void add(int l, int r, T x) {
        assert(0 <= l && l <= r && r <= n);
        change(l, x);
        change(r, -x);
    }
    T sum(int r) const {
        assert(0 <= r && r <= n);
        T s{};
        for (int i = r; i; i -= i & -i) s += r * d[i] - w[i];
        return s;
    }
    T sum(int l, int r) const {
        assert(l <= r);
        return sum(r) - sum(l);
    }
};

} // namespace cp
