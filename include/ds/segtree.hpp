#pragma once
#include "detail/prod_runs.hpp"
#include <bit>
#include <cassert>
#include <functional>
#include <ranges>
#include <utility>
#include <vector>

// 下标从 0 开始，区间 [l,r) 左闭右开。
namespace cp {

// 线段树与树上二分 · O(log n)
// 参考并致谢 hitonanode/cplib-cpp/segmenttree/acl_segtree.hpp
// prod 查 [l,r)。谓词在初值上为真，扩展区间时只能从真变假。
// cp::SegTree<M> 可直接使用具有 S、op、e 的幺半群。
// cp::SegTreeBase<int, [](int a, int b) { return (a > b ? a : b); },
// []() {
// return -1;
// }>
// s(std::vector<int>{2, 7, 3});
// s.set(0, 1);
// assert(s.max_right(0, [](int v) { return v <= 3; }) == 1);

#ifndef CP_DS_SEGTREE_HPP
#define CP_DS_SEGTREE_HPP 1

template <class S, auto op, auto e> struct SegTreeBase {
    static_assert(std::is_convertible_v<decltype(op), std::function<S(S, S)>>,
                  "op must work as S(S, S)");
    static_assert(std::is_convertible_v<decltype(e), std::function<S()>>, "e must work as S()");

  public:
    SegTreeBase() : SegTreeBase(0) {}
    explicit SegTreeBase(int n) : SegTreeBase(std::vector<S>(n, e())) {}
    explicit SegTreeBase(const std::vector<S> &v) : _n(int(v.size())) {
        size = (int)std::bit_ceil((unsigned int)(_n));
        log = std::countr_zero((unsigned int)size);
        d = std::vector<S>(2 * size, e());
        for (int i = 0; i < _n; i++)
            d[size + i] = v[i];
        for (int i = size - 1; i >= 1; i--) {
            update(i);
        }
    }

    void set(int p, S x) {
        assert(0 <= p && p < _n);
        p += size;
        d[p] = x;
        for (int i = 1; i <= log; i++)
            update(p >> i);
    }

    S get(int p) const {
        assert(0 <= p && p < _n);
        return d[p + size];
    }

    S prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= _n);
        S sml = e(), smr = e();
        l += size;
        r += size;

        while (l < r) {
            if (l & 1) sml = op(sml, d[l++]);
            if (r & 1) smr = op(d[--r], smr);
            l >>= 1;
            r >>= 1;
        }
        return op(sml, smr);
    }

    S all_prod() const { return d[1]; }

    // 固定 l，求使 f(op(init,prod(l,r))) 成立的最大 r∈[l,n]。
    // 初值 init 默认为单位元，f(init) 须为真，扩展时只能由真变假。
    template <bool (*f)(S)> int max_right(int l, S init = e()) const {
        return max_right(l, f, std::move(init));
    }
    template <class F> int max_right(int l, F f, S init = e()) const {
        assert(0 <= l && l <= _n);
        assert(f(init));
        if (l == _n) return _n;
        l += size;
        do {
            while (l % 2 == 0)
                l >>= 1;
            S next = op(init, d[l]);
            if (!f(next)) {
                while (l < size) {
                    l = (2 * l);
                    next = op(init, d[l]);
                    if (f(next)) {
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

    // 固定 r，求使 f(op(prod(l,r),init)) 成立的最小 l∈[0,r]。
    // 初值 init 默认为单位元，f(init) 须为真，扩展时只能由真变假。
    template <bool (*f)(S)> int min_left(int r, S init = e()) const {
        return min_left(r, f, std::move(init));
    }
    template <class F> int min_left(int r, F f, S init = e()) const {
        assert(0 <= r && r <= _n);
        assert(f(init));
        if (r == 0) return 0;
        r += size;
        do {
            r--;
            while (r > 1 && (r % 2))
                r >>= 1;
            S next = op(d[r], init);
            if (!f(next)) {
                while (r < size) {
                    r = (2 * r + 1);
                    next = op(d[r], init);
                    if (f(next)) {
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
    auto right_runs(int l, int from, int to, Proj proj = {}) const {
        return detail::prod_runs<false>(*this, _n, l, from, to, std::move(proj));
    }
    // 默认枚举非空段 r∈[l+1,n]。值改变后不能再变回，如 GCD、最值、按位与或。k 段 O(k log n)。
    template <class Proj = std::identity> auto right_runs(int l, Proj proj = {}) const {
        return right_runs(l, l + 1, _n, std::move(proj));
    }
    // 固定 r，按 l 递减合并 [from,to] 中 proj(prod(l,r)) 相同的端点，允许 to=r。
    template <class Proj = std::identity>
    auto left_runs(int r, int from, int to, Proj proj = {}) const {
        return detail::prod_runs<true>(*this, _n, r, from, to, std::move(proj));
    }
    // 默认枚举非空段 l∈[0,r-1]。同样要求值不回返，返回的每段仍满足 from<=to。
    template <class Proj = std::identity> auto left_runs(int r, Proj proj = {}) const {
        return left_runs(r, 0, r - 1, std::move(proj));
    }

  private:
    int _n, size, log;
    std::vector<S> d;

    void update(int k) { d[k] = op(d[2 * k], d[2 * k + 1]); }
};

#endif // CP_DS_SEGTREE_HPP

// 参考 https://atcoder.github.io/ac-library/production/document_ja/segtree.html
/* 用法示例
struct S {
    long long su;
    int nb;
};
S e() { return {0, 0}; }
S op(S l, S r) { return {l.su + r.su, l.nb + r.nb}; }
vector<S> seginit(100000, e());
cp::SegTreeBase<S, op, e> SegTreeBase(seginit);
*/

template <class M> using SegTree = SegTreeBase<typename M::S, M::op, M::e>;

// 已有 vector<M::S> 时直接用 SegTree<M> tree(a)。需要转换时才逐个生成叶节点。
// 例如引入 monoid.hpp 后，vector<int> a{5, 2, 9, 1} 可按以下方式建树。
// auto t = cp::make_segtree<cp::MinMaxMonoid<int>>(a); // 每个 x 转为 {x, x}
// auto [mn, mx] = t.prod(1, 3); // 查询下标 1 和 2，返回 2 和 9
// auto sq = cp::make_segtree<cp::SumMonoid<long long>>(a, [](int x) { return 1LL*x*x; });
template <class M, std::ranges::input_range Range, class Leaf>
SegTree<M> make_segtree(Range &&a, Leaf leaf) {
    std::vector<typename M::S> v;
    if constexpr (std::ranges::sized_range<Range>) v.reserve(std::ranges::size(a));
    for (auto &&x : a)
        v.push_back(std::invoke(leaf, std::forward<decltype(x)>(x)));
    return SegTree<M>(v);
}
template <class M, std::ranges::input_range Range> SegTree<M> make_segtree(Range &&a) {
    return make_segtree<M>(std::forward<Range>(a), M::leaf);
}

}
