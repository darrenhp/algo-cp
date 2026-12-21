#pragma once
#include <cassert>
#include <numeric>
#include <vector>

// CUT begin
namespace cp {

// 通用动态开点线段树 · O(log U) · CP DS
// 构造和 prod 都用左闭右开区间。q 次修改至多分配 O(q log U) 个节点。
// cp::DynamicSegTree<int, [](int a, int b) { return a + b; },
//                    []() {
//                        return 0;
//                    }>
//     t(-1000000000000LL, 1000000000000LL);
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

  public:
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

} // namespace cp
