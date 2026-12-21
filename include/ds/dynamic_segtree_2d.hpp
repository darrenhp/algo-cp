#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <deque>
#include <numeric>

// 矩形范围 [l,r) × [d,u)，使用原始坐标。
namespace cp {
// 单点覆盖/合并，矩形聚合。M 必须可交换。x 在指定区间，y 为任意 int。
// cp::DynamicSegTree2D<cp::SumMonoid<long long>> t(-10, 10);
// t.apply(1, -3, 7);
// assert(t.prod(0, 2, -4, 0) == 7);
template <class M> class DynamicSegTree2D {
    using S = typename M::S;
    using I = long long;
    struct Outer {
        int l = 0, r = 0, root = 0;
    };
    // 内层按 y 的最高不同位分叉，只存实际存在的叶子与分叉。
    struct Inner {
        int lo, hi, l, r;
        S val;
    };
    std::deque<Outer> xs{{}, {}};
    std::deque<Inner> ys{{0, 0, 0, 0, M::e()}};
    I lo, hi;
    static int depth(int x, int y) { return std::bit_width(unsigned(x) ^ unsigned(y)); }
    void put(int &p, int y, S val) {
        if (!p) {
            p = ys.size();
            ys.push_back({y, y, 0, 0, val});
            return;
        }
        auto &u = ys[p];
        int h = depth(u.lo, u.hi), d = depth(u.lo, y);
        if (d > h) {
            int a = p, b = 0;
            put(b, y, val);
            if (y < u.lo) std::swap(a, b);
            p = ys.size();
            ys.push_back({ys[a].lo, ys[b].hi, a, b, M::op(ys[a].val, ys[b].val)});
        } else if (!h)
            u.val = val;
        else {
            put(d < h ? u.l : u.r, y, val);
            u.lo = ys[u.l].lo;
            u.hi = ys[u.r].hi;
            u.val = M::op(ys[u.l].val, ys[u.r].val);
        }
    }
    S fold(int p, I a, I b) const {
        if (!p) return M::e();
        const auto &u = ys[p];
        if (b <= u.lo || a > u.hi) return M::e();
        if (a <= u.lo && u.hi < b) return u.val;
        return M::op(fold(u.l, a, b), fold(u.r, a, b));
    }
    S change(int p, I l, I r, I x, int y, S v, bool combine) {
        auto &u = xs[p];
        if (l + 1 == r) {
            if (combine) v = M::op(fold(u.root, y, I(y) + 1), v);
        } else {
            I m = std::midpoint(l, r);
            int &child = x < m ? u.l : u.r;
            if (!child) {
                child = xs.size();
                xs.emplace_back();
            }
            v = change(child, x < m ? l : m, x < m ? m : r, x, y, v, combine);
            int other = x < m ? u.r : u.l;
            if (other) v = M::op(v, fold(xs[other].root, y, I(y) + 1));
        }
        put(u.root, y, v);
        return v;
    }
    S query(int p, I l, I r, I a, I b, I d, I u) const {
        if (!p || b <= l || r <= a) return M::e();
        if (a <= l && r <= b) return fold(xs[p].root, d, u);
        I m = std::midpoint(l, r);
        return M::op(query(xs[p].l, l, m, a, b, d, u), query(xs[p].r, m, r, a, b, d, u));
    }

  public:
    DynamicSegTree2D(I l, I r) : lo(l), hi(r) { assert(l < r); }
    void set(I x, int y, S v) {
        assert(lo <= x && x < hi);
        change(1, lo, hi, x, y, v, false);
    }
    void apply(I x, int y, S v) {
        assert(lo <= x && x < hi);
        change(1, lo, hi, x, y, v, true);
    }
    S prod(I l, I r, I d, I u) const {
        assert(lo <= l && l <= r && r <= hi && d <= u);
        return l == r || d == u ? M::e() : query(1, lo, hi, l, r, d, u);
    }
    S get(I x, int y) const {
        assert(lo <= x && x < hi);
        return prod(x, x + 1, y, I(y) + 1);
    }
};
}
