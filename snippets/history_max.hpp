#pragma once
#include <algorithm>
#include <cassert>
#include <limits>
#include <vector>

// CUT begin
namespace cp {

// 历史最大值线段树 · O(log n) · CP DS
// 非空 [l,r)，历史包括初值。所有中间值和标记增量须在 long long 内。
// cp::HistoryMax h({1,-5});
// h.add(0,2,9);
// h.add(0,2,-7);
// h.assign(0,2,0);
// assert(h.history(1,2)==4 && h.max(0,2)==0);
class HistoryMax {
    using T = long long;
    static constexpr T neg = std::numeric_limits<T>::lowest();
    // 到第一次覆盖前，峰值随输入平移。第一次覆盖后，峰值与输入无关。
    struct Tag {
        bool fixed = false;
        T last = 0, peak = 0, absolute = neg;
        void append(Tag b) {
            absolute = std::max(absolute, b.absolute);
            if (fixed)
                absolute = std::max(absolute, last + b.peak);
            else
                peak = std::max(peak, last + b.peak);
            last = b.fixed ? b.last : last + b.last;
            fixed |= b.fixed;
        }
    };
    struct Node {
        T cur = neg, hist = neg;
        Tag lazy;
    };
    int n;
    std::vector<Node> t;
    void apply(int p, Tag f) {
        auto &u = t[p];
        u.hist = std::max({u.hist, u.cur + f.peak, f.absolute});
        u.cur = f.fixed ? f.last : u.cur + f.last;
        u.lazy.append(f);
    }
    void pull(int p) {
        t[p].cur = std::max(t[p * 2].cur, t[p * 2 + 1].cur);
        t[p].hist = std::max(t[p * 2].hist, t[p * 2 + 1].hist);
    }
    void build(int p, int l, int r, const std::vector<T> &v) {
        if (r - l == 1) {
            t[p].cur = t[p].hist = v[l];
            return;
        }
        int m = (l + r) / 2;
        build(p * 2, l, m, v);
        build(p * 2 + 1, m, r, v);
        pull(p);
    }
    T visit(int p, int l, int r, int a, int b, Tag f, bool history) {
        if (b <= l || r <= a) return neg;
        if (a <= l && r <= b) {
            apply(p, f);
            return history ? t[p].hist : t[p].cur;
        }
        apply(2 * p, t[p].lazy);
        apply(2 * p + 1, t[p].lazy);
        t[p].lazy = {};
        int m = (l + r) / 2;
        T ans = std::max(visit(p * 2, l, m, a, b, f, history),
                         visit(p * 2 + 1, m, r, a, b, f, history));
        pull(p);
        return ans;
    }
    T run(int l, int r, Tag f, bool history = false) {
        assert(0 <= l && l < r && r <= n);
        return visit(1, 0, n, l, r, f, history);
    }

  public:
    explicit HistoryMax(const std::vector<T> &v) : n(v.size()), t(n * 4) {
        if (n) build(1, 0, n, v);
    }
    void add(int l, int r, T x) { run(l, r, {false, x, std::max(0LL, x), neg}); }
    void assign(int l, int r, T x) { run(l, r, {true, x, 0, x}); }
    T max(int l, int r) { return run(l, r, {}); }
    T history(int l, int r) { return run(l, r, {}, true); }
};

} // namespace cp
