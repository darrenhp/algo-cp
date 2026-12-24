#pragma once
#include "detail/segment_boundary.hpp"
#include <cassert>
#include <deque>
#include <numeric>

// 构造时指定坐标范围，区间 [l,r) 左闭右开，坐标无需从 0 开始。
namespace cp {
// 与 LazySegTree<A> 共用作用，initial(l,r) 返回未修改的非空区间。查询不分配节点。
// cp::DynamicLazySegTree<cp::AffineSumAction<>> t(0, 1000000000000LL);
// t.apply(1, 4, {1, 7});
// assert(t.prod(0, 3).sum == 14);
template <class A, auto initial = A::initial> class DynamicLazySegTree {
    using I = long long;
    using S = typename A::S;
    using F = typename A::F;
    struct Node {
        S value;
        F tag = A::id();
        int ls = 0, rs = 0;
    };
    I lo, hi;
    std::deque<Node> nodes;
    int make(I l, I r) {
        nodes.push_back({initial(l, r)});
        return int(nodes.size()) - 1;
    }
    void cover(int p, F f) {
        auto &u = nodes[p];
        u.value = A::mapping(f, u.value);
        u.tag = A::composition(f, u.tag);
    }
    template<bool Point = false, class X>
    void update(int p, I l, I r, I a, I b, X f) {
        if (a <= l && r <= b) {
            if constexpr (Point) nodes[p] = Node{f};
            else cover(p, f);
            return;
        }
        I m = std::midpoint(l, r);
        auto &u = nodes[p];
        // deque 尾部追加不影响已有节点引用。两个孩子同时创建。
        if (!u.ls) {
            u.ls = make(l, m);
            u.rs = make(m, r);
        }
        cover(u.ls, u.tag);
        cover(u.rs, u.tag);
        u.tag = A::id();
        if (a < m) update<Point>(u.ls, l, m, a, b, f);
        if (b > m) update<Point>(u.rs, m, r, a, b, f);
        u.value = A::op(nodes[u.ls].value, nodes[u.rs].value);
    }
    S query(int p, I l, I r, I a, I b, F carry) const {
        const auto &u = nodes[p];
        if (l == a && r == b) return A::mapping(carry, u.value);
        carry = A::composition(carry, u.tag);
        if (!u.ls) return A::mapping(carry, initial(a, b));
        I m = std::midpoint(l, r);
        if (b <= m) return query(u.ls, l, m, a, b, carry);
        if (a >= m) return query(u.rs, m, r, a, b, carry);
        return A::op(query(u.ls, l, m, a, m, carry), query(u.rs, m, r, m, b, carry));
    }

    template<bool Left> I boundary(I x, auto pred) const {
        struct View { int p; F after; };
        return detail::segment_boundary<Left>(lo, hi, x, View{0, A::id()}, A::e(), A::op, pred,
            [&](View v, I l, I r) {
                return A::mapping(v.after, v.p < 0 ? initial(l, r) : nodes[v.p].value);
            },
            [&](View v, bool right) {
                if (v.p < 0) return v;
                const auto &u = nodes[v.p];
                int p = right ? u.rs : u.ls;
                return View{p ? p : -1, A::composition(v.after, u.tag)};
            });
    }

  public:
    // 在构造范围内求满足 pred(prod(l,r)) 的最大 r 或最小 l。空积为真，扩展后只能由真变假。
    // O(log U)，不分配节点，左搜仍按从左到右的顺序合并。
    I max_right(I l, auto pred) const { return boundary<false>(l, pred); }
    I min_left(I r, auto pred) const { return boundary<true>(r, pred); }
    DynamicLazySegTree(I l, I r) : lo(l), hi(r) {
        assert(l <= r);
        if (l < r) make(l, r);
    }
    // 覆盖坐标 i 的叶子，原有的区间标记不再作用于新值。
    void set(I i, S x) {
        assert(lo <= i && i < hi);
        update<true>(0, lo, hi, i, i+1, x);
    }
    void apply(I l, I r, F f) {
        assert(lo <= l && l <= r && r <= hi);
        if (l < r) update(0, lo, hi, l, r, f);
    }
    S prod(I l, I r) const {
        assert(lo <= l && l <= r && r <= hi);
        return l == r ? A::e() : query(0, lo, hi, l, r, A::id());
    }
    S get(I x) const {
        assert(lo <= x && x < hi);
        return prod(x, x + 1);
    }
    S all_prod() const { return nodes.empty() ? A::e() : nodes.front().value; }
    int node_count() const { return int(nodes.size()); }
};
}
