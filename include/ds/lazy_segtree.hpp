#pragma once
#include "detail/flat_segment_boundary.hpp"
#include "detail/prod_runs.hpp"
#include <bit>
#include <cassert>
#include <functional>
#include <ranges>
#include <type_traits>
#include <utility>
#include <vector>

namespace cp {
// @brief LazySegTree · 通用懒线段树 · 自定义标记、双向二分与等值分段
// 下标从 0 开始，区间 [l,r)，建树 O(n)，单次操作 O(log n)。
// 参考并致谢 hitonanode/cplib-cpp/segmenttree/acl_lazysegtree.hpp
// 只需要区间加、乘、赋值与和、最值时，直接用 range_segtree.hpp 的 RangeSegTree。
// 自定义规则 A 提供 S、F、op、e、mapping、composition、id。composition(f,g) 先执行 g 再执行 f。
// 例如搭配 actions.hpp 使用 cp::LazySegTree<cp::AffineSumAction<>> t(std::vector{1, 2, 3});
// t.add(0, 2, 4); t.assign(2, 3, 0); assert(t.sum(0, 3) == 11);
template <class A> class LazySegTree {
  public:
    using S = typename A::S;
    using F = typename A::F;

    // 按长度构造时优先用 A::initial(i,i+1)，没有该函数时填单位元。
    explicit LazySegTree(int n = 0) {
        build(n, [](int i) {
            if constexpr (requires { A::initial(i, i + 1); }) return A::initial(i, i + 1);
            else return A::e();
        });
    }
    // 指定统一初值。传 A::e() 可构造 n 个尚未启用的空节点。
    template <class V> LazySegTree(int n, const V &x) {
        build(n, [&](int i) { return to_leaf(i, x); });
    }
    // 直接传原数组或节点数组。按需调用 A::leaf(x) 或带绝对下标的 A::leaf(i,x)。
    template <class V = S> explicit LazySegTree(const std::vector<V> &a) {
        build(int(a.size()), [&](int i) { return to_leaf(i, a[i]); });
    }
    int size() const { return n; }

    // 将第 i 项替换为原值或完整节点。get(i) 读取单点节点。
    template <class V = S> void set(int i, const V &x) {
        int p = descend(i);
        d[p] = to_leaf(i, x);
        while ((p >>= 1)) update(p);
    }
    S get(int i) { return d[descend(i)]; }
    // 按从左到右的顺序合并 [l,r)，空区间返回 A::e()。
    S prod(int l, int r) {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return A::e();
        l += base;
        r += base;
        push_range(l, r);
        S a = A::e(), b = A::e();
        for (; l < r; l >>= 1, r >>= 1) {
            if (l & 1) a = A::op(a, d[l++]);
            if (r & 1) b = A::op(d[--r], b);
        }
        return A::op(a, b);
    }
    S all_prod() const { return d[1]; }
    // 将标记 f 作用于单点 i 或区间 [l,r)。
    void apply(int i, F f) {
        int p = descend(i);
        all_apply(p, f);
        while ((p >>= 1)) update(p);
    }
    void apply(int l, int r, F f) {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return;
        l += base;
        r += base;
        push_range(l, r);
        for (int a = l, b = r; a < b; a >>= 1, b >>= 1) {
            if (a & 1) all_apply(a++, f);
            if (b & 1) all_apply(--b, f);
        }
        // 只重算横跨端点的祖先，保留完全覆盖节点刚收到的标记。
        for (int i = 1; i <= log; ++i) {
            if ((l >> i) << i != l) update(l >> i);
            if ((r >> i) << i != r) update((r - 1) >> i);
        }
    }
    // 规则提供相应标记或 sum 字段时，可以省去手动构造标记和拆节点。
    void add(int l, int r, auto x) requires requires { A::add(x); } { apply(l, r, A::add(x)); }
    void mul(int l, int r, auto x) requires requires { A::multiply(x); } { apply(l, r, A::multiply(x)); }
    void assign(int l, int r, auto x) requires requires { A::assign(x); } { apply(l, r, A::assign(x)); }
    auto sum(int l, int r) requires requires(S s) { s.sum; } { return prod(l, r).sum; }

    // 固定 l，求 g(op(init,prod(l,r))) 为真的最大 r∈[l,n]。g(init) 须为真，扩展时只能由真变假。
    template <bool (*g)(S)> int max_right(int l, S init = A::e()) {
        return max_right(l, g, std::move(init));
    }
    template <class G> int max_right(int l, G g, S init = A::e()) {
        return boundary<false>(l, n, g, std::move(init));
    }
    // 固定 r，求 g(op(prod(l,r),init)) 为真的最小 l∈[0,r]，要求同上。
    template <bool (*g)(S)> int min_left(int r, S init = A::e()) {
        return min_left(r, g, std::move(init));
    }
    template <class G> int min_left(int r, G g, S init = A::e()) {
        return boundary<true>(0, r, g, std::move(init));
    }

    // 固定 l，按 r 递增合并 [from,to] 中投影相等的端点，默认 r∈[l+1,n]。
    // 返回 {value,from,to}，含两端。投影值改变后不能变回，k 段 O(k log n)。
    template <class Proj = std::identity>
    auto right_runs(int l, int from, int to, Proj proj = {}) {
        return detail::prod_runs<false>(*this, n, l, from, to, std::move(proj));
    }
    template <class Proj = std::identity> auto right_runs(int l, Proj proj = {}) {
        return right_runs(l, l + 1, n, std::move(proj));
    }
    // 固定 r，按 l 递减合并 [from,to] 中投影相等的端点，默认 l∈[0,r-1]。
    template <class Proj = std::identity>
    auto left_runs(int r, int from, int to, Proj proj = {}) {
        return detail::prod_runs<true>(*this, n, r, from, to, std::move(proj));
    }
    template <class Proj = std::identity> auto left_runs(int r, Proj proj = {}) {
        return left_runs(r, 0, r - 1, std::move(proj));
    }

  protected:
    int n, base, log;
    std::vector<S> d;
    std::vector<F> lz;

    template <class V> static S to_leaf(int i, const V &x) {
        if constexpr (std::is_same_v<S, V>) return x;
        else if constexpr (requires { A::leaf(x); }) return A::leaf(x);
        else if constexpr (requires { A::leaf(i, x); }) return A::leaf(i, x);
        else return x;
    }
    void build(int count, auto leaf) {
        assert(count >= 0);
        n = count;
        base = int(std::bit_ceil(unsigned(n)));
        log = std::countr_zero(unsigned(base));
        d.assign(2 * base, A::e());
        lz.assign(base, A::id());
        for (int i = 0; i < n; ++i) d[base + i] = leaf(i);
        for (int k = base - 1; k; --k) update(k);
    }
    int descend(int i) {
        assert(0 <= i && i < n);
        int p = base + i;
        for (int j = log; j; --j) push(p >> j);
        return p;
    }
    void update(int k) { d[k] = A::op(d[2 * k], d[2 * k + 1]); }
    virtual void all_apply(int k, F f) {
        d[k] = A::mapping(f, d[k]);
        if (k < base) lz[k] = A::composition(f, lz[k]);
    }
    void push(int k) {
        all_apply(2 * k, lz[k]);
        all_apply(2 * k + 1, lz[k]);
        lz[k] = A::id();
    }
    // l、r 为叶层下标，只下推横跨端点的祖先。
    void push_range(int l, int r) {
        for (int i = log; i; --i) {
            if ((l >> i) << i != l) push(l >> i);
            if ((r >> i) << i != r) push((r - 1) >> i);
        }
    }
    template <bool, class Tree, class Proj>
    friend auto detail::prod_runs(Tree &, int, int, int, int, Proj);
    template <bool Left> int boundary(int l, int r, auto &pred, S acc) {
        assert(0 <= l && l <= r && r <= n && pred(acc));
        if (l == r) return l;
        push_range(base + l, base + r);
        return detail::flat_segment_boundary<Left, A::op>(d, l, r, pred, std::move(acc),
                                                          [this](int k) { push(k); });
    }
};

// 已有一组独立函数时，可直接把它们作为模板参数。
namespace detail {
template <class Node, auto Op, auto E, class Tag, auto Map, auto Compose, auto Id> struct LazyOps {
    using S = Node;
    using F = Tag;
    static constexpr auto op = Op;
    static constexpr auto e = E;
    static constexpr auto mapping = Map;
    static constexpr auto composition = Compose;
    static constexpr auto id = Id;
};
}
template <class S, auto op, auto e, class F, auto mapping, auto composition, auto id>
using LazySegTreeBase = LazySegTree<detail::LazyOps<S, op, e, F, mapping, composition, id>>;

// 视图或单遍输入可指定 leaf(x) 或 leaf(i,x)，i 按迭代顺序从 0 编号。普通 vector 直接传给构造函数。
template <class A, std::ranges::input_range Range, class Leaf>
LazySegTree<A> make_lazy_segtree(Range &&a, Leaf leaf) {
    std::vector<typename A::S> v;
    if constexpr (std::ranges::sized_range<Range>) v.reserve(std::ranges::size(a));
    for (auto &&x : a) {
        if constexpr (std::is_invocable_v<Leaf &, decltype(x)>)
            v.push_back(std::invoke(leaf, std::forward<decltype(x)>(x)));
        else v.push_back(std::invoke(leaf, int(v.size()), std::forward<decltype(x)>(x)));
    }
    return LazySegTree<A>(v);
}
template <class A, std::ranges::input_range Range> LazySegTree<A> make_lazy_segtree(Range &&a) {
    return make_lazy_segtree<A>(std::forward<Range>(a), A::leaf);
}
}
