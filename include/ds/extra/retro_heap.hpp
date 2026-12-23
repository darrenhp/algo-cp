#pragma once
#include "../segtree.hpp"
#include "../lazy_segtree.hpp"
#include "../actions.hpp"
// 部分可追溯优先队列 · 修改 O(log n)，查询 O(1)
// 时间槽 [0,n) 初始为空，每次覆盖原操作，空队列弹出无效。top 要求非空，T 的总和须可表示。
namespace cp {
template <class T = long long> class RetroHeap {
    using A = AddMinCountAction<int>;
    // 虚拟元素的优先级低于任意真实元素，不占用 T 的哨兵值。
    struct Key {
        bool dummy;
        T x;
        int i;
        auto operator<=>(const Key &) const = default;
    };
    struct Choices {
        struct S {
            Key live, dead;
        };
        static S e() { return {{true, T{}, -1}, {false, T{}, -1}}; }
        static S op(S a, S b) {
            if (a.live.i < 0 || (b.live.i >= 0 && b.live < a.live))
                a.live = b.live;
            if (a.dead.i < 0 || (b.dead.i >= 0 && b.dead > a.dead))
                a.dead = b.dead;
            return a;
        }
    };
    int n, count = 0;
    T total{};
    std::vector<int> type;
    std::vector<T> val;
    SegTree<Choices> tree;
    LazySegTree<A> gap;
    static bool positive(A::S s) { return !s.count || s.min > 0; }
    // 0 空，1 弹出，2 已弹出的插入，3 存活的插入。
    void change(int i, int to) {
        int from = type[i];
        auto w = [](int t) { return (t == 2) - (t == 1); };
        if (w(from) != w(to))
            gap.apply(i + 1, 2 * n + 1, w(to) - w(from));
        if (i >= n) {
            if (from == 3) {
                --count;
                total -= val[i];
            }
            if (to == 3) {
                ++count;
                total += val[i];
            }
        }
        type[i] = to;
        auto v = Choices::e();
        if (to >= 2)
            (to == 3 ? v.live : v.dead) = Key{i < n, val[i], i};
        tree.set(i, v);
    }
    int before(int i) { return gap.min_left(i + 1, positive) - 1; }
    int after(int i) { return gap.max_right(i + 1, positive); }

  public:
    explicit RetroHeap(int n)
        : n(n), type(2 * n), val(2 * n), tree(2 * n), gap(std::vector<A::S>(2 * n + 1, A::leaf(0))) {
        for (int i = 0; i < n; i++)
            change(i, 3);
    }
    void set_noop(int t) {
        assert(0 <= t && t < n);
        int i = n + t;
        if (type[i] == 1)
            change(tree.prod(before(i), 2 * n).dead.i, 3);
        else if (type[i] == 2)
            change(tree.prod(0, after(i)).live.i, 2);
        change(i, 0);
    }
    void set_push(int t, T x) {
        set_noop(t);
        int i = n + t, l = before(i);
        val[i] = x;
        change(i, 2);
        change(tree.prod(l, 2 * n).dead.i, 3);
    }
    void set_pop(int t) {
        set_noop(t);
        int i = n + t;
        change(tree.prod(0, after(i)).live.i, 2);
        change(i, 1);
    }
    int size() const { return count; }
    bool empty() const { return count == 0; }
    T sum() const { return total; }
    T top() const {
        assert(count);
        return tree.all_prod().live.x;
    }
};
} // namespace cp
