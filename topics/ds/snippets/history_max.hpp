#pragma once
#include "lazy_segtree.hpp"
#include <algorithm>
#include <cassert>
#include <limits>
#include <vector>

// CUT begin
namespace cp {

// 历史最大值线段树 · O(log n) · CP DS
// 非空 [l,r)，历史包括初值。所有中间值和标记增量须在 long long 内。
// cp::HistoryMax h({1, -5});
// h.add(0, 2, 9);
// h.add(0, 2, -7);
// h.assign(0, 2, 0);
// assert(h.history(1, 2) == 4 && h.max(0, 2) == 0);
struct HistoryMaxAction {
    using T = long long;
    static constexpr T neg = std::numeric_limits<T>::lowest();
    // 到第一次覆盖前，峰值随输入平移。第一次覆盖后，峰值与输入无关。
    struct F {
        bool fixed = false;
        T last = 0, peak = 0, absolute = neg;
        void append(F b) {
            absolute = std::max(absolute, b.absolute);
            if (fixed)
                absolute = std::max(absolute, last + b.peak);
            else
                peak = std::max(peak, last + b.peak);
            last = b.fixed ? b.last : last + b.last;
            fixed |= b.fixed;
        }
    };
    struct S {
        T cur = neg, hist = neg;
        bool empty = true;
    };
    static S leaf(T x) { return {x, x, false}; }
    static S e() { return {}; }
    static S op(S a, S b) {
        return {std::max(a.cur, b.cur), std::max(a.hist, b.hist), a.empty && b.empty};
    }
    static F id() { return {}; }
    static F add(T x) { return {false, x, std::max(0LL, x), neg}; }
    static F assign(T x) { return {true, x, 0, x}; }
    static F composition(F f, F g) {
        g.append(f);
        return g;
    }
    static S mapping(F f, S u) {
        if (u.empty) return u;
        u.hist = std::max({u.hist, u.cur + f.peak, f.absolute});
        u.cur = f.fixed ? f.last : u.cur + f.last;
        return u;
    }
};

class HistoryMax {
    using T = long long;
    using A = HistoryMaxAction;
    LazySegTree<A> t;

  public:
    explicit HistoryMax(const std::vector<T> &v) : t(make_lazy_segtree<A>(v)) {}
    void add(int l, int r, T x) { t.apply(l, r, A::add(x)); }
    void assign(int l, int r, T x) { t.apply(l, r, A::assign(x)); }
    T max(int l, int r) {
        assert(l < r);
        return t.prod(l, r).cur;
    }
    T history(int l, int r) {
        assert(l < r);
        return t.prod(l, r).hist;
    }
};

} // namespace cp
