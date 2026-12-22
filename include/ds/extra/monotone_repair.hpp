#pragma once
#include <cassert>
#include <set>
#include <vector>
#include "../fenwick.hpp"

// 区间加与单调性修复 · 区间加 O(log n)，修复均摊 O(log n)
// 下标从 0 开始，区间 [l,r)。默认修成非降，第二模板参数为 false 时修成非升。修复不改变区间外的值，T 为有符号数，差分与累加须不溢出。
namespace cp {
template <class T = long long, bool Increasing = true> class MonotoneRepair {
    int n;
    std::vector<T> d;
    Fenwick<T> bit;
    std::set<int> nz, bad;
    static T sign(T x) { return Increasing ? x : -x; }
    void change(int i, T x) {
        if (i == n || x == 0)
            return;
        bit.add(i, x);
        d[i] += x;
        if (d[i] != 0)
            nz.insert(i);
        else
            nz.erase(i);
        if (d[i] < 0)
            bad.insert(i);
        else
            bad.erase(i);
    }

  public:
    explicit MonotoneRepair(const std::vector<T> &a) : n(a.size()), d(n), bit(n) {
        for (int i = 0; i < n; ++i)
            change(i, sign(a[i] - (i ? a[i - 1] : T{})));
    }
    T get(int i) const {
        assert(0 <= i && i < n);
        return sign(bit.sum(i + 1));
    }
    void add(int l, int r, T x) {
        assert(0 <= l && l <= r && r <= n);
        if (l == r)
            return;
        change(l, sign(x));
        change(r, -sign(x));
    }
    void repair(int l, int r) {
        assert(0 <= l && l <= r && r <= n);
        if (l == r)
            return;
        while (true) {
            auto it = bad.upper_bound(l);
            if (it == bad.end() || *it >= r)
                break;
            int i = *it;
            auto jt = nz.upper_bound(i);
            int j = jt == nz.end() || *jt > r ? r : *jt;
            T x = d[i];
            change(i, -x);
            change(j, x);
        }
    }
};
} // namespace cp
