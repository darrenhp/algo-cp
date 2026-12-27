#pragma once
#include "detail/prod_runs.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <functional>
#include <ranges>
#include <utility>
#include <vector>

// 下标从 0 开始，区间 [l,r) 左闭右开。
namespace cp {

// 通用懒线段树 · O(log n)
// 参考并致谢 hitonanode/cplib-cpp/segmenttree/acl_lazysegtree.hpp
// prod 和 apply 用 [l,r)。composition(f,g) 先执行 g 再执行 f，id 返回恒等标记。二分谓词对初值成立且随扩展单调。
// cp::LazySegTree<A> 可直接传入含 S、F、op、e、mapping、composition、id 的作用规则。
// struct S {
// long long sum, len;
// };
// using Tree = cp::LazySegTreeBase<S, [](S a, S b) { return S{a.sum + b.sum, a.len + b.len}; },
// []() {
// return 0LL;
// }>;
// Tree t(std::vector<S>(4, {0, 1}));
// t.apply(1, 4, 3);
// assert(t.prod(0, 3).sum == 6);
// assert(t.max_right(0, [](S x) { return x.sum <= 4; }) == 2);
// assert(t.min_left(4, [](S x) { return x.sum <= 4; }) == 3);
#ifndef CP_DS_LAZYSEGTREE_HPP
#define CP_DS_LAZYSEGTREE_HPP 1

template <class S, auto op, auto e, class F, auto mapping, auto composition, auto id>
struct LazySegTreeBase {
    static_assert(std::is_convertible_v<decltype(op), std::function<S(S, S)>>,
                  "op must work as S(S, S)");
    static_assert(std::is_convertible_v<decltype(e), std::function<S()>>, "e must work as S()");
    static_assert(std::is_convertible_v<decltype(mapping), std::function<S(F, S)>>,
                  "mapping must work as S(F, S)");
    static_assert(std::is_convertible_v<decltype(composition), std::function<F(F, F)>>,
                  "composition must work as F(F, F)");
    static_assert(std::is_convertible_v<decltype(id), std::function<F()>>, "id must work as F()");

  public:
    LazySegTreeBase() : LazySegTreeBase(0) {}
    explicit LazySegTreeBase(int n) : LazySegTreeBase(std::vector<S>(n, e())) {}
    explicit LazySegTreeBase(const std::vector<S> &v) : _n(int(v.size())) {
        size = (int)std::bit_ceil((unsigned int)(_n));
        log = std::countr_zero((unsigned int)size);
        d = std::vector<S>(2 * size, e());
        lz = std::vector<F>(size, id());
        for (int i = 0; i < _n; i++)
            d[size + i] = v[i];
        for (int i = size - 1; i >= 1; i--) {
            update(i);
        }
    }

    void set(int p, S x) {
        assert(0 <= p && p < _n);
        p += size;
        for (int i = log; i >= 1; i--)
            push(p >> i);
        d[p] = x;
        for (int i = 1; i <= log; i++)
            update(p >> i);
    }

    S get(int p) {
        assert(0 <= p && p < _n);
        p += size;
        for (int i = log; i >= 1; i--)
            push(p >> i);
        return d[p];
    }

    S prod(int l, int r) {
        assert(0 <= l && l <= r && r <= _n);
        if (l == r) return e();

        l += size;
        r += size;

        for (int i = log; i >= 1; i--) {
            if (((l >> i) << i) != l) push(l >> i);
            if (((r >> i) << i) != r) push((r - 1) >> i);
        }

        S sml = e(), smr = e();
        while (l < r) {
            if (l & 1) sml = op(sml, d[l++]);
            if (r & 1) smr = op(d[--r], smr);
            l >>= 1;
            r >>= 1;
        }

        return op(sml, smr);
    }

    S all_prod() const { return d[1]; }

    void apply(int p, F f) {
        assert(0 <= p && p < _n);
        p += size;
        for (int i = log; i >= 1; i--)
            push(p >> i);
        all_apply(p, f);
        for (int i = 1; i <= log; i++)
            update(p >> i);
    }
    void apply(int l, int r, F f) {
        assert(0 <= l && l <= r && r <= _n);
        if (l == r) return;

        l += size;
        r += size;

        for (int i = log; i >= 1; i--) {
            if (((l >> i) << i) != l) push(l >> i);
            if (((r >> i) << i) != r) push((r - 1) >> i);
        }

        {
            int l2 = l, r2 = r;
            while (l < r) {
                if (l & 1) all_apply(l++, f);
                if (r & 1) all_apply(--r, f);
                l >>= 1;
                r >>= 1;
            }
            l = l2;
            r = r2;
        }

        for (int i = 1; i <= log; i++) {
            if (((l >> i) << i) != l) update(l >> i);
            if (((r >> i) << i) != r) update((r - 1) >> i);
        }
    }

    // 固定 l，求使 g(op(init,prod(l,r))) 成立的最大 r∈[l,n]。
    // 初值 init 默认为单位元，g(init) 须为真，扩展时只能由真变假。
    template <bool (*g)(S)> int max_right(int l, S init = e()) {
        return max_right(l, g, std::move(init));
    }
    template <class G> int max_right(int l, G g, S init = e()) {
        assert(0 <= l && l <= _n);
        assert(g(init));
        if (l == _n) return _n;
        l += size;
        for (int i = log; i >= 1; i--)
            push(l >> i);
        do {
            while (l % 2 == 0)
                l >>= 1;
            S next = op(init, d[l]);
            if (!g(next)) {
                while (l < size) {
                    push(l);
                    l = (2 * l);
                    next = op(init, d[l]);
                    if (g(next)) {
                        init = std::move(next);
                        l++;
                    }
                }
                return l - size;
            }
            init = std::move(next);
            l++;
        } while ((l & -l) != l);
        return _n;
    }

    // 固定 r，求使 g(op(prod(l,r),init)) 成立的最小 l∈[0,r]。
    // 初值 init 默认为单位元，g(init) 须为真，扩展时只能由真变假。
    template <bool (*g)(S)> int min_left(int r, S init = e()) {
        return min_left(r, g, std::move(init));
    }
    template <class G> int min_left(int r, G g, S init = e()) {
        assert(0 <= r && r <= _n);
        assert(g(init));
        if (r == 0) return 0;
        r += size;
        for (int i = log; i >= 1; i--)
            push((r - 1) >> i);
        do {
            r--;
            while (r > 1 && (r % 2))
                r >>= 1;
            S next = op(d[r], init);
            if (!g(next)) {
                while (r < size) {
                    push(r);
                    r = (2 * r + 1);
                    next = op(d[r], init);
                    if (g(next)) {
                        init = std::move(next);
                        r--;
                    }
                }
                return r + 1 - size;
            }
            init = std::move(next);
        } while ((r & -r) != r);
        return 0;
    }

    // 返回 {value,from,to}，闭区间包含两端。proj 默认取整个聚合值，也可用成员指针。
    // 固定 l，按 r 递增合并 [from,to] 中 proj(prod(l,r)) 相同的端点，允许 from=l。
    template <class Proj = std::identity>
    auto right_runs(int l, int from, int to, Proj proj = {}) {
        return detail::prod_runs<false>(*this, _n, l, from, to, std::move(proj));
    }
    // 默认枚举非空段 r∈[l+1,n]。值改变后不能再变回，如 GCD、最值、按位与或。k 段 O(k log n)。
    template <class Proj = std::identity> auto right_runs(int l, Proj proj = {}) {
        return right_runs(l, l + 1, _n, std::move(proj));
    }
    // 固定 r，按 l 递减合并 [from,to] 中 proj(prod(l,r)) 相同的端点，允许 to=r。
    template <class Proj = std::identity>
    auto left_runs(int r, int from, int to, Proj proj = {}) {
        return detail::prod_runs<true>(*this, _n, r, from, to, std::move(proj));
    }
    // 默认枚举非空段 l∈[0,r-1]。同样要求值不回返，返回的每段仍满足 from<=to。
    template <class Proj = std::identity> auto left_runs(int r, Proj proj = {}) {
        return left_runs(r, 0, r - 1, std::move(proj));
    }

  protected:
    int _n, size, log;
    std::vector<S> d;
    std::vector<F> lz;

    void update(int k) { d[k] = op(d[2 * k], d[2 * k + 1]); }
    virtual void all_apply(int k, F f) {
        d[k] = mapping(f, d[k]);
        if (k < size) lz[k] = composition(f, lz[k]);
    }
    void push(int k) {
        all_apply(2 * k, lz[k]);
        all_apply(2 * k + 1, lz[k]);
        lz[k] = id();
    }
};

#endif // CP_DS_LAZYSEGTREE_HPP

template <class A>
using LazySegTree =
    LazySegTreeBase<typename A::S, A::op, A::e, typename A::F, A::mapping, A::composition, A::id>;

// 按输入顺序逐个生成叶节点，支持单遍输入和没有 size() 的视图。
template <class M, std::ranges::input_range Range, class Leaf>
LazySegTree<M> make_lazy_segtree(Range &&a, Leaf leaf) {
    std::vector<typename M::S> v;
    if constexpr (std::ranges::sized_range<Range>) v.reserve(std::ranges::size(a));
    for (auto &&x : a)
        v.push_back(std::invoke(leaf, std::forward<decltype(x)>(x)));
    return LazySegTree<M>(v);
}
template <class M, std::ranges::input_range Range> LazySegTree<M> make_lazy_segtree(Range &&a) {
    return make_lazy_segtree<M>(std::forward<Range>(a), M::leaf);
}

}
