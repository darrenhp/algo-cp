#ifndef CP_DS_RANGE_SEGTREE_HPP
#define CP_DS_RANGE_SEGTREE_HPP
#include <algorithm>
#include <bit>
#include <cassert>
#include <initializer_list>
#include <limits>
#include <type_traits>
#include <vector>

namespace cp {
// @brief RangeSegTree · Lazy · 单文件懒线段树 · 加乘赋值、和与最值
// 下标从 0 开始，区间 [l,r)，建树 O(n)，单次操作 O(log n)。
// cp::RangeSegTree t(std::vector{1, 2, 3, 4});  // 默认 long long
// t.add(1, 4, 2); t.assign(0, 2, 3); t.mul(2, 4, -1);
// auto [sum, mn, mx] = t.prod(0, 4);  // [3, 3, -5, -6]，得到 {-5, -6, 3}
// 取模求和可用 RangeSegTree<long long, 998244353> 或 RangeSegTree<mint>，此时没有最值。
template <class T = long long, int Mod = 0> class RangeSegTree {
    static_assert(Mod == 0 || (Mod > 1 && std::is_same_v<T, long long>));
    static constexpr bool ordered = Mod == 0 && std::numeric_limits<T>::is_specialized;
    struct Stats {
        T sum{}, min = std::numeric_limits<T>::max(), max = std::numeric_limits<T>::lowest();
    };
    struct Sum { T sum{}; };

  public:
    using Info = std::conditional_t<ordered, Stats, Sum>;

    // 建 n 个值为 x 的元素，或直接传原数组。T 要能容纳区间和、标记及中间乘积。
    explicit RangeSegTree(int n = 0, std::type_identity_t<T> x = {}) { build(n, [&](int) { return x; }); }
    template <class V = T> explicit RangeSegTree(const std::vector<V> &a) {
        build(int(a.size()), [&](int i) { return T(a[i]); });
    }
    explicit RangeSegTree(std::initializer_list<std::type_identity_t<T>> a) {
        build(int(a.size()), [&](int i) { return a.begin()[i]; });
    }
    int size() const { return n; }
    // 对 [l,r) 内的每项执行 x ← a*x+b。赋值用 a=0 表示，赋成 0 也有效。
    void affine(int l, int r, T a, T b) {
        assert(0 <= l && l <= r && r <= n);
        if (l != r) visit<true>(1, 0, base, l, r, {norm(a), norm(b)});
    }
    void add(int l, int r, T x) { affine(l, r, 1, x); }
    void mul(int l, int r, T x) { affine(l, r, x, 0); }
    void assign(int l, int r, T x) { affine(l, r, 0, x); }
    // 单点加、赋值、读取，i 从 0 开始。
    void add(int i, T x) { add(i, i + 1, x); }
    void set(int i, T x) { assign(i, i + 1, x); }
    T get(int i) { return sum(i, i + 1); }
    // 返回 [l,r) 的 {和, 最小值, 最大值}，空段为 {0, 类型最大值, 类型最小值}。取模时只返回 {和}。
    Info prod(int l, int r) {
        assert(0 <= l && l <= r && r <= n);
        return l == r ? Info{} : visit<false>(1, 0, base, l, r, {});
    }
    Info all_prod() const { return d[1]; }
    T sum(int l, int r) { return prod(l, r).sum; }
    T min(int l, int r) requires ordered { return prod(l, r).min; }
    T max(int l, int r) requires ordered { return prod(l, r).max; }

  private:
    struct Tag { T a = 1, b = 0; };
    int n, base;
    std::vector<Info> d;
    std::vector<Tag> lazy;

    static T norm(T x) {
        if constexpr (Mod) {
            x %= Mod;
            if (x < 0) x += Mod;
        }
        return x;
    }
    static Info merge(Info x, Info y) {
        if constexpr (ordered) return {x.sum + y.sum, std::min(x.min, y.min), std::max(x.max, y.max)};
        else return {norm(x.sum + y.sum)};
    }
    void build(int count, auto value) {
        assert(count >= 0);
        n = count;
        base = int(std::bit_ceil(unsigned(n)));
        d.resize(base * 2);
        lazy.resize(base);
        for (int i = 0; i < n; ++i) {
            T x = norm(value(i));
            if constexpr (ordered) d[base + i] = {x, x, x};
            else d[base + i] = {x};
        }
        for (int k = base - 1; k; --k) d[k] = merge(d[2 * k], d[2 * k + 1]);
    }
    // 乘负数时交换最小值与最大值。先做旧标记 g，再做新标记 f。
    void apply(int k, int len, Tag f) {
        auto [a, b] = f;
        Info &s = d[k];
        if constexpr (ordered) {
            if (a < 0) std::swap(s.min, s.max);
            s.min = a * s.min + b;
            s.max = a * s.max + b;
        }
        s.sum = norm(a * s.sum + b * len);
        if (k < base) {
            auto &g = lazy[k];
            g = {norm(a * g.a), norm(a * g.b + b)};
        }
    }
    template <bool Change> Info visit(int k, int lo, int hi, int l, int r, Tag f) {
        if (hi <= l || r <= lo) return {};
        if (l <= lo && hi <= r) {
            if constexpr (Change) apply(k, hi - lo, f);
            return d[k];
        }
        int mid = lo + (hi - lo) / 2;
        if (lazy[k].a != 1 || lazy[k].b != 0) {
            apply(2 * k, mid - lo, lazy[k]);
            apply(2 * k + 1, hi - mid, lazy[k]);
            lazy[k] = {};
        }
        Info x = visit<Change>(2 * k, lo, mid, l, r, f);
        Info y = visit<Change>(2 * k + 1, mid, hi, l, r, f);
        if constexpr (Change) return d[k] = merge(d[2 * k], d[2 * k + 1]);
        else return merge(x, y);
    }
};
}
#endif
