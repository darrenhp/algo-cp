#pragma once
#include "detail/segment_boundary.hpp"
#include <cassert>
#include <numeric>
#include <vector>

// 构造时指定坐标范围，区间 [l,r) 左闭右开，坐标无需从 0 开始。
namespace cp {

// 通用动态开点线段树 · O(log U) · CP DS
// 构造和 prod 都用左闭右开区间。q 次修改至多分配 O(q log U) 个节点。
// cp::DynamicSegTree<int, [](int a, int b) { return a + b; },
// []() {
// return 0;
// }>
// t(-1000000000000LL, 1000000000000LL);
// t.set(-4, 7);
// t.set(9, 3);
// assert(t.prod(-4, 9) == 7 && t.get(9) == 3);
template <class T, auto op, auto e> class DynamicSegTree {
    using I = long long;
    struct Node {
        int left = 0, right = 0;
        T val = e();
    };
    std::vector<Node> pool = {{}};
    I lo, hi;
    int root = 0;
    int put(int p, I l, I r, I x, T val) {
        if (!p) {
            p = pool.size();
            pool.emplace_back();
        }
        if (l + 1 == r) {
            pool[p].val = val;
            return p;
        }
        I m = std::midpoint(l, r);
        if (x < m)
            pool[p].left = put(pool[p].left, l, m, x, val);
        else
            pool[p].right = put(pool[p].right, m, r, x, val);
        pool[p].val = op(pool[pool[p].left].val, pool[pool[p].right].val);
        return p;
    }
    T fold(int p, I l, I r, I x, I y) const {
        if (!p || y <= l || r <= x) return e();
        if (x <= l && r <= y) return pool[p].val;
        I m = std::midpoint(l, r);
        return op(fold(pool[p].left, l, m, x, y), fold(pool[p].right, m, r, x, y));
    }

    template<bool Left> I boundary(I x, auto pred) const {
        return detail::segment_boundary<Left>(lo, hi, x, root, e(), op, pred,
            [&](int p, I, I) { return pool[p].val; },
            [&](int p, bool right) { return right ? pool[p].right : pool[p].left; });
    }

  public:
    // 在构造范围内求满足 pred(prod(l,r)) 的最大 r 或最小 l。空积为真，扩展后只能由真变假。
    // O(log U)，不分配节点，左搜仍按从左到右的顺序合并。
    I max_right(I l, auto pred) const { return boundary<false>(l, pred); }
    I min_left(I r, auto pred) const { return boundary<true>(r, pred); }
    DynamicSegTree(I l, I r) : lo(l), hi(r) { assert(l < r); }
    void set(I x, T v) {
        assert(lo <= x && x < hi);
        root = put(root, lo, hi, x, v);
    }
    T prod(I l, I r) const {
        assert(lo <= l && l <= r && r <= hi);
        return fold(root, lo, hi, l, r);
    }
    T get(I x) const {
        assert(lo <= x && x < hi);
        return prod(x, x + 1);
    }
};

}
