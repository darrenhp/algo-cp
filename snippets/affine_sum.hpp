#pragma once
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 区间仿射与求和 · O(log n) · CP DS
// apply(l,r,a,b) 作用于 [l,r)，默认模数 998244353，可通过模板参数指定其他模数。
// cp::AffineSum<> s({1,2,3});
// s.apply(0,3,1,3);
// s.apply(1,3,2,0);
// assert(s.sum(0,2)==14);
template <int MOD = 998244353> class AffineSum {
    using T = long long;
    struct Node {
        T s = 0, a = 1, b = 0;
    };
    int n;
    std::vector<Node> t;
    static T norm(T x) { return (x % MOD + MOD) % MOD; }
    void tag(int p, int len, T a, T b) {
        auto &u = t[p];
        u.s = (u.s * a + b * len) % MOD;
        u.a = u.a * a % MOD;
        u.b = (u.b * a + b) % MOD;
    }
    void pull(int p) { t[p].s = (t[p * 2].s + t[p * 2 + 1].s) % MOD; }
    void build(int p, int l, int r, const std::vector<T> &v) {
        if (r - l == 1) {
            t[p].s = norm(v[l]);
            return;
        }
        int m = (l + r) / 2;
        build(p * 2, l, m, v);
        build(p * 2 + 1, m, r, v);
        pull(p);
    }
    // 恒等变换用于纯查询
    T visit(int p, int l, int r, int x, int y, T a, T b) {
        if (y <= l || r <= x) return 0;
        if (x <= l && r <= y) {
            tag(p, r - l, a, b);
            return t[p].s;
        }
        int m = (l + r) / 2;
        auto &u = t[p];
        tag(p * 2, m - l, u.a, u.b);
        tag(p * 2 + 1, r - m, u.a, u.b);
        u.a = 1;
        u.b = 0;
        T s = visit(p * 2, l, m, x, y, a, b) + visit(p * 2 + 1, m, r, x, y, a, b);
        pull(p);
        return s % MOD;
    }

  public:
    explicit AffineSum(const std::vector<T> &v) : n(v.size()), t(4 * n) {
        static_assert(MOD > 1);
        if (n) build(1, 0, n, v);
    }
    void apply(int l, int r, T a, T b) {
        assert(0 <= l && l <= r && r <= n);
        if (l < r) visit(1, 0, n, l, r, norm(a), norm(b));
    }
    T sum(int l, int r) {
        assert(0 <= l && l <= r && r <= n);
        return l == r ? 0 : visit(1, 0, n, l, r, 1, 0);
    }
};

} // namespace cp
