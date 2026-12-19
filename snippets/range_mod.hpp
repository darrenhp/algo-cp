#pragma once
#include <algorithm>
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 非负数组，区间取模、区间和与单点赋值。每次真正取模至少将该数减半。
// cp::RangeModulo t({9,4,12});
// t.mod(0,2,5);
// assert(t.sum(0,3)==20);
class RangeModulo {
    using I = long long;
    struct Node {
        I sum = 0, mx = 0;
    };
    int n;
    std::vector<Node> t;
    void pull(int p) {
        auto a = t[p * 2], b = t[p * 2 + 1];
        t[p] = {a.sum + b.sum, std::max(a.mx, b.mx)};
    }
    void build(int p, int l, int r, const std::vector<I> &v) {
        if (r - l == 1) {
            assert(v[l] >= 0);
            t[p] = {v[l], v[l]};
            return;
        }
        int m = (l + r) / 2;
        build(2 * p, l, m, v);
        build(2 * p + 1, m, r, v);
        pull(p);
    }
    void reduce(int p, int l, int r, int a, int b, I x) {
        if (r <= a || b <= l || t[p].mx < x) return;
        if (r - l == 1) {
            I v = t[p].mx % x;
            t[p] = {v, v};
            return;
        }
        int m = (l + r) / 2;
        reduce(2 * p, l, m, a, b, x);
        reduce(2 * p + 1, m, r, a, b, x);
        pull(p);
    }
    I query(int p, int l, int r, int a, int b) const {
        if (r <= a || b <= l) return 0;
        if (a <= l && r <= b) return t[p].sum;
        int m = (l + r) / 2;
        return query(2 * p, l, m, a, b) + query(2 * p + 1, m, r, a, b);
    }

  public:
    explicit RangeModulo(const std::vector<I> &v) : n(v.size()), t(4 * n) {
        if (n) build(1, 0, n, v);
    }
    void set(int i, I x) {
        assert(0 <= i && i < n && x >= 0);
        int l = 0, r = n, p = 1;
        while (r - l > 1) {
            int m = (l + r) / 2;
            if (i < m)
                p *= 2, r = m;
            else
                p = p * 2 + 1, l = m;
        }
        t[p] = {x, x};
        while (p >>= 1) pull(p);
    }
    void mod(int l, int r, I x) {
        assert(0 <= l && l <= r && r <= n && x > 0);
        if (l < r) reduce(1, 0, n, l, r, x);
    }
    I sum(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        return l == r ? 0 : query(1, 0, n, l, r);
    }
};

} // namespace cp
