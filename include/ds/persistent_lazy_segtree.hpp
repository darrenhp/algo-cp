#pragma once
#include "detail/segment_boundary.hpp"
#include "monoid.hpp"
#include <cassert>
#include <deque>
#include <numeric>
#include <vector>

// 构造时指定坐标范围，区间 [l,r) 左闭右开，坐标无需从 0 开始。
namespace cp {
// 与 LazySegTree<A> 共用作用规则。稀疏构造额外要求 A::initial(l,r)。
// 版本从 0 开始，查询不改写共享节点。所有区间都使用 [l,r)。
template <class T = long long> class PersistentLazySegTree;

template <class A>
    requires requires {
        typename A::S;
        typename A::F;
    }
class PersistentLazySegTree<A> {
    using I = long long;
    using S = typename A::S;
    using F = typename A::F;
    struct Node {
        int left, right;
        S value;
        [[no_unique_address]] F tag;
    };
    // after 在当前节点的标记之后执行。两条复制路径的祖先标记彼此独立。
    struct View {
        int p;
        F after;
    };
    I lo, hi;
    std::deque<Node> pool{{0, 0, A::e(), A::id()}};
    std::vector<int> roots{0};
    int save(Node u) {
        pool.push_back(u);
        return node_count();
    }
    int version(int p) {
        roots.push_back(p);
        return versions() - 1;
    }
    S value(int p, I l, I r) const {
        if constexpr (requires { A::initial(l, r); }) {
            if (!p) return A::initial(l, r);
        }
        return pool[p].value;
    }
    int join(int a, int b, I l, I m, I r) {
        if (!a && !b) return 0;
        return save({a, b, A::op(value(a, l, m), value(b, m, r)), A::id()});
    }
    int build(const std::vector<S> &v, I l, I r) {
        if (r - l == 1) return save({0, 0, v[l], A::id()});
        I m = std::midpoint(l, r);
        return join(build(v, l, m), build(v, m, r), l, m, r);
    }
    View child(View v, bool right) const {
        const auto &u = pool[v.p];
        return {right ? u.right : u.left, A::composition(v.after, u.tag)};
    }
    int materialize(View v, I l, I r) {
        if constexpr (requires { v.after == A::id(); }) {
            if (v.after == A::id()) return v.p;
        }
        auto u = pool[v.p];
        u.value = A::mapping(v.after, value(v.p, l, r));
        u.tag = A::composition(v.after, u.tag);
        return save(u);
    }
    // 区间内取 src，区间外取 dst。写单点时 src 是新叶，不再向下走。
    template <bool Point = false> int splice(View dst, View src, I l, I r, I x, I y) {
        if (y <= l || r <= x) return materialize(dst, l, r);
        if (x <= l && r <= y) {
            if constexpr (Point) return src.p;
            return materialize(src, l, r);
        }
        I m = std::midpoint(l, r);
        int a = splice<Point>(child(dst, false), Point ? src : child(src, false), l, m, x, y);
        int b = splice<Point>(child(dst, true), Point ? src : child(src, true), m, r, x, y);
        return join(a, b, l, m, r);
    }
    S read(View v, I l, I r, I x, I y) const {
        if (y <= l || r <= x) return A::e();
        if (x <= l && r <= y) return A::mapping(v.after, value(v.p, l, r));
        I m = std::midpoint(l, r);
        return A::op(read(child(v, false), l, m, x, y), read(child(v, true), m, r, x, y));
    }
    int edit(int dst, View src, I l, I r) {
        check(l, r);
        int p = roots.at(dst);
        return version(l == r ? p : splice({p, A::id()}, src, lo, hi, l, r));
    }
    void check(I l, I r) const { assert(lo <= l && l <= r && r <= hi); }

    template<bool Left> I boundary(int v, I x, auto pred) const {
        return detail::segment_boundary<Left>(lo, hi, x, View{roots.at(v), A::id()}, A::e(),
            A::op, pred, [&](View u, I l, I r) { return A::mapping(u.after, value(u.p, l, r)); },
            [&](View u, bool right) { return child(u, right); });
    }

  public:
    // 在构造范围内求满足 pred(prod(l,r)) 的最大 r 或最小 l。空积为真，扩展后只能由真变假。
    // O(log U)，不分配节点，左搜仍按从左到右的顺序合并。
    I max_right(int v, I l, auto pred) const { return boundary<false>(v, l, pred); }
    I min_left(int v, I r, auto pred) const { return boundary<true>(v, r, pred); }
    explicit PersistentLazySegTree(const std::vector<S> &v) : lo(0), hi(v.size()) {
        if (hi) roots[0] = build(v, 0, hi);
    }
    PersistentLazySegTree(I l, I r)
        requires requires { A::initial(l, r); }
        : lo(l), hi(r) {
        assert(l <= r);
    }
    int versions() const { return int(roots.size()); }
    int node_count() const { return int(pool.size()) - 1; }
    int fork(int v) { return version(roots.at(v)); }
    int apply(int v, I l, I r, F f) {
        if constexpr (requires { f == A::id(); }) {
            if (f == A::id()) {
                check(l, r);
                return fork(v);
            }
        }
        return edit(v, {roots.at(v), f}, l, r);
    }
    int copy_range(int dst, int src, I l, I r) {
        if (roots.at(dst) == roots.at(src)) {
            check(l, r);
            return fork(dst);
        }
        return edit(dst, {roots.at(src), A::id()}, l, r);
    }
    int set(int v, I i, S x) {
        assert(lo <= i && i < hi);
        int p = roots.at(v);
        int q = save({0, 0, x, A::id()});
        return version(splice<true>({p, A::id()}, {q, A::id()}, lo, hi, i, i + 1));
    }
    S prod(int v, I l, I r) const {
        check(l, r);
        int p = roots.at(v);
        return l == r ? A::e() : read({p, A::id()}, lo, hi, l, r);
    }
    S get(int v, I i) const {
        assert(lo <= i && i < hi);
        return prod(v, i, i + 1);
    }
};

// 版本 0 为全零数组。保留原有区间加与求和接口。
// cp::PersistentLazySegTree<> t(5);
// int a = t.add(0, 0, 5, 5), b = t.add(a, 1, 4, -2);
// assert(t.sum(a, 0, 5) == 25 && t.sum(b, 0, 5) == 19);
template <class T> class PersistentLazySegTree {
    struct Add {
        struct S {
            T sum;
            int len;
        };
        using F = T;
        static S e() { return {}; }
        static S initial(long long l, long long r) { return {T{}, int(r - l)}; }
        static S op(S a, S b) { return {a.sum + b.sum, a.len + b.len}; }
        static F id() { return {}; }
        static F composition(F f, F g) { return f + g; }
        static S mapping(F f, S s) { return {s.sum + f * s.len, s.len}; }
    };
    PersistentLazySegTree<Add> t;

  public:
    explicit PersistentLazySegTree(int n) : t(0, n) {}
    int add(int v, int l, int r, T d) { return t.apply(v, l, r, d); }
    // 版本和下标从 0 开始，查 [l,r) 的和满足谓词时可扩展到的最远边界。
    int max_right(int v, int l, auto pred) const {
        return t.max_right(v, l, [&](auto s) { return pred(s.sum); });
    }
    int min_left(int v, int r, auto pred) const {
        return t.min_left(v, r, [&](auto s) { return pred(s.sum); });
    }
    T sum(int v, int l, int r) const { return t.prod(v, l, r).sum; }
    int copy_range(int dst, int src, int l, int r) { return t.copy_range(dst, src, l, r); }
    int node_count() const { return t.node_count(); }
};

// 无区间标记的稀疏版本。空子树表示单位元，空标记不占独立存储。
template <class M> using PersistentDynamicSegTree = PersistentLazySegTree<detail::PlainAction<M>>;
}
