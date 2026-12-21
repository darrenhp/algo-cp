#pragma once
#include <cassert>
#include <compare>
#include <cstdint>
#include <deque>
#include <functional>
#include <optional>
#include <random>
#include <type_traits>
#include <utility>
#include <vector>

namespace cp {
namespace detail {
// 两种有序树只在写入时区别对待节点。持久化时只复制发生变化的路径。
template <class T, class Compare, bool Persistent> class OrderedTree {
    struct Node {
        T x;
        std::uint32_t priority;
        int l = -1, r = -1, cnt = 1, size = 1;
    };
    std::conditional_t<Persistent, std::deque<Node>, std::vector<Node>> pool;
    int free_head = -1;
    std::mt19937_64 rng;
    [[no_unique_address]] Compare cmp;
    // 默认一次三路比较。传入严格弱序谓词（如 std::greater<>）时用反向比较区分相等。
    auto compare(const T &a, const T &b) const {
        auto order = cmp(a, b);
        if constexpr (std::is_same_v<decltype(order), bool>)
            return order ? -1 : int(cmp(b, a));
        else
            return order;
    }
    int create(const T &x) {
        if constexpr (!Persistent) {
            if (free_head >= 0) {
                int p = free_head;
                free_head = pool[p].l;
                pool[p] = Node{x, std::uint32_t(rng())};
                return p;
            }
        }
        pool.push_back({x, std::uint32_t(rng())});
        return int(pool.size()) - 1;
    }
    int writable(int p) {
        if constexpr (!Persistent) return p;
        pool.push_back(pool[p]);
        return int(pool.size()) - 1;
    }
    int pull(int p) {
        auto &u = pool[p];
        u.size = u.cnt + size(u.l) + size(u.r);
        return p;
    }
    int join(int a, int b) {
        if (a < 0) return b;
        if (b < 0) return a;
        if (pool[a].priority > pool[b].priority) {
            a = writable(a);
            pool[a].r = join(pool[a].r, b);
            return pull(a);
        }
        b = writable(b);
        pool[b].l = join(a, pool[b].l);
        return pull(b);
    }

  public:
    explicit OrderedTree(std::uint64_t seed, Compare cmp) : rng(seed), cmp(std::move(cmp)) {}
    int nodes() const { return int(pool.size()); }
    int size(int p) const { return p < 0 ? 0 : pool[p].size; }
    int change(int p, const T &x, int delta) {
        if (p < 0) return delta < 0 ? -1 : create(x);
        auto order = compare(x, pool[p].x);
        if (order == 0) {
            if (delta < 0 && pool[p].cnt == 1) {
                int q = join(pool[p].l, pool[p].r);
                if constexpr (!Persistent) {
                    pool[p].l = free_head;
                    free_head = p;
                }
                return q;
            }
            p = writable(p);
            pool[p].cnt += delta;
            return pull(p);
        }
        // 递归可能扩容，返回前只保存编号。
        bool left = order < 0;
        int old = left ? pool[p].l : pool[p].r;
        int q = change(old, x, delta);
        if (Persistent && q == old) return p;
        p = writable(p);
        int &link = left ? pool[p].l : pool[p].r;
        link = q;
        if (q < 0 || pool[q].priority <= pool[p].priority) return pull(p);
        // 只有插入的新节点能越过原父节点。此处 q 属于当前编辑，可直接旋转。
        assert(delta > 0);
        int &inner = left ? pool[q].r : pool[q].l;
        link = inner;
        inner = pull(p);
        return pull(q);
    }
    int rank(int p, const T &x, bool upper = false) const {
        int ans = 0;
        while (p >= 0) {
            const auto &u = pool[p];
            auto order = compare(x, u.x);
            if (order == 0) return ans + size(u.l) + (upper ? u.cnt : 0);
            if (order > 0) {
                ans += size(u.l) + u.cnt;
                p = u.r;
            } else
                p = u.l;
        }
        return ans;
    }
    int count(int p, const T &x) const {
        while (p >= 0) {
            const auto &u = pool[p];
            auto order = compare(x, u.x);
            if (order == 0) return u.cnt;
            p = order < 0 ? u.l : u.r;
        }
        return 0;
    }
    T kth(int p, int k) const {
        assert(0 <= k && k < size(p));
        for (;;) {
            const auto &u = pool[p];
            int l = size(u.l);
            if (k < l)
                p = u.l;
            else if (k < l + u.cnt)
                return u.x;
            else {
                k -= l + u.cnt;
                p = u.r;
            }
        }
    }
    std::optional<T> bound(int p, const T &x, bool upper) const {
        int ans = -1;
        while (p >= 0) {
            const auto &u = pool[p];
            auto order = compare(x, u.x);
            if (!upper && order == 0) return u.x;
            if (order < 0) {
                ans = p;
                p = u.l;
            } else
                p = u.r;
        }
        if (ans < 0) return std::nullopt;
        return pool[ans].x;
    }
};
}

// 相等键共享节点，删完后槽位可复用。k 从 0 开始，顺序由 Compare 决定。
// cp::OrderedTreap<int> t;
// t.insert(4);
// t.insert(1);
// t.insert(1);
// assert(t.rank(4) == 2 && t.count(1) == 2 && t.upper_bound(1) == 4);
template <class T, class Compare = std::compare_three_way> class OrderedTreap {
    detail::OrderedTree<T, Compare, false> tree;
    int root = -1;

  public:
    OrderedTreap() : OrderedTreap(std::random_device{}()) {}
    explicit OrderedTreap(std::uint64_t seed, Compare cmp = {}) : tree(seed, std::move(cmp)) {}
    int size() const { return tree.size(root); }
    int node_count() const { return tree.nodes(); }
    void insert(const T &x) { root = tree.change(root, x, 1); }
    bool erase(const T &x) {
        int before = size();
        root = tree.change(root, x, -1);
        return before != size();
    }
    int rank(const T &x) const { return tree.rank(root, x); }
    int rank_upper(const T &x) const { return tree.rank(root, x, true); }
    int count(const T &x) const { return tree.count(root, x); }
    T kth(int k) const { return tree.kth(root, k); }
    std::optional<T> lower_bound(const T &x) const { return tree.bound(root, x, false); }
    std::optional<T> upper_bound(const T &x) const { return tree.bound(root, x, true); }
};
}
