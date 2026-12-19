#pragma once
#include <algorithm>
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 动态最大子段和 · O(log n) · CP DS
// best(l,r) 要求非空 [l,r)。答案允许为负，区间和需在 long long 内。
// cp::MaxSubarray s({-4,-1,2,3});
// assert(s.best(0,2)==-1);
// s.set(1,4);
// assert(s.best(0,4)==9);
class MaxSubarray {
    using T = long long;
    struct Node {
        T sum = 0, pref = 0, suff = 0, best = 0;
        bool empty = true;
    };
    static Node join(Node a, Node b) {
        if (a.empty) return b;
        if (b.empty) return a;
        return {a.sum + b.sum, std::max(a.pref, a.sum + b.pref), std::max(b.suff, b.sum + a.suff),
                std::max({a.best, b.best, a.suff + b.pref}), false};
    }
    int n;
    std::vector<Node> t;

  public:
    explicit MaxSubarray(const std::vector<T> &a) : n(a.size()), t(n * 2) {
        for (int i = 0; i < n; ++i) {
            T x = a[i];
            t[i + n] = {x, x, x, x, false};
        }
        for (int p = n - 1; p > 0; --p) t[p] = join(t[2 * p], t[2 * p + 1]);
    }
    void set(int i, T x) {
        assert(0 <= i && i < n);
        i += n;
        t[i] = {x, x, x, x, false};
        while (i >>= 1) t[i] = join(t[i * 2], t[i * 2 + 1]);
    }
    T best(int l, int r) const {
        assert(0 <= l && l < r && r <= n);
        Node a, b;
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) a = join(a, t[l++]);
            if (r & 1) b = join(t[--r], b);
        }
        return join(a, b).best;
    }
};

} // namespace cp
