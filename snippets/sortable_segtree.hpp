#pragma once
#include <cassert>
#include <cstdint>
#include <iterator>
#include <map>
#include <random>
#include <utility>
#include <vector>

// CUT begin
namespace cp {
// 每个有序段是一棵按 (key,初始编号) 排序的 Treap。降序时整对反向。
// 使用 cp::SortableSegTree<M> t(keys,values); t.sort(l,r); t.sort(l,r,true);
// prod(l,r) 按当前位置从左到右合并。set(i,key,value) 保留该元素的初始编号。
template <class M, class Key = int> class SortableSegTree {
    using S = typename M::S;
    struct Node {
        Key key;
        S value, up, down;
        std::uint64_t priority;
        int size = 1, l = -1, r = -1;
    };
    struct Run {
        int root;
        bool desc;
    };
    int n;
    std::vector<Node> nodes;
    std::map<int, Run> runs;
    std::vector<S> tree;
    int size(int p) const { return p < 0 ? 0 : nodes[p].size; }
    S agg(int p, bool desc) const {
        if (p < 0) return M::e();
        return desc ? nodes[p].down : nodes[p].up;
    }
    int pull(int p) {
        auto &u = nodes[p];
        u.size = 1 + size(u.l) + size(u.r);
        u.up = M::op(M::op(agg(u.l, false), u.value), agg(u.r, false));
        u.down = M::op(M::op(agg(u.r, true), u.value), agg(u.l, true));
        return p;
    }
    // 按中序中落到左侧的节点切开。既支持按秩切，也支持按键切。
    template <class Left> std::pair<int, int> split(int p, Left left, int offset = 0) {
        if (p < 0) return {-1, -1};
        auto &u = nodes[p];
        int rank = offset + size(u.l);
        if (left(p, rank)) {
            auto [a, b] = split(u.r, left, rank + 1);
            u.r = a;
            return {pull(p), b};
        }
        auto [a, b] = split(u.l, left, offset);
        u.l = b;
        return {a, pull(p)};
    }
    int unite(int a, int b) {
        if (a < 0 || b < 0) return a < 0 ? b : a;
        if (nodes[a].priority < nodes[b].priority) std::swap(a, b);
        auto &u = nodes[a];
        auto [x, y] = split(b, [&](int p, int) {
            const auto &k = nodes[p].key;
            return k < u.key || (!(u.key < k) && p < a);
        });
        u.l = unite(u.l, x);
        u.r = unite(u.r, y);
        return pull(a);
    }
    void put(int i, S s) {
        tree[i += n] = s;
        while (i >>= 1) tree[i] = M::op(tree[2 * i], tree[2 * i + 1]);
    }
    auto cut(int i) {
        auto b = runs.lower_bound(i);
        if (i == n || b->first == i) return b;
        auto a = std::prev(b);
        auto &[p, rev] = a->second;
        int k = i - a->first;
        if (rev) k = size(p) - k;
        auto [x, y] = split(p, [k](int, int rank) { return rank < k; });
        if (rev) std::swap(x, y);
        p = x;
        put(a->first, agg(x, rev));
        put(i, agg(y, rev));
        return runs.emplace_hint(b, i, Run{y, rev});
    }

  public:
    SortableSegTree(const std::vector<Key> &keys, const std::vector<S> &values,
                    std::uint64_t seed = std::random_device{}())
        : n(keys.size()), tree(2 * n, M::e()) {
        assert(keys.size() == values.size());
        std::mt19937_64 rng(seed);
        nodes.reserve(n);
        for (int i = 0; i < n; ++i) {
            const auto &v = values[i];
            nodes.push_back({keys[i], v, v, v, rng()});
            runs.emplace_hint(runs.end(), i, Run{i, false});
            tree[n + i] = v;
        }
        runs.emplace_hint(runs.end(), n, Run{-1, false});
        for (int i = n - 1; i > 0; i--) tree[i] = M::op(tree[2 * i], tree[2 * i + 1]);
    }
    void sort(int l, int r, bool desc = false) {
        assert(0 <= l && l <= r && r <= n);
        if (r - l <= 1) return;
        auto a = cut(l), b = cut(r);
        int p = a->second.root;
        for (auto it = std::next(a); it != b;) {
            p = unite(p, it->second.root);
            put(it->first, M::e());
            it = runs.erase(it);
        }
        a->second = {p, desc};
        put(l, agg(p, desc));
    }
    void set(int i, Key key, S val) {
        assert(0 <= i && i < n);
        auto it = cut(i);
        cut(i + 1);
        auto &u = nodes[it->second.root];
        u.key = key;
        u.value = u.up = u.down = val;
        put(i, val);
    }
    std::pair<Key, S> get(int i) const {
        assert(0 <= i && i < n);
        auto it = std::prev(runs.upper_bound(i));
        auto [p, rev] = it->second;
        int k = i - it->first;
        if (rev) k = size(p) - 1 - k;
        while (true) {
            const auto &u = nodes[p];
            int left = size(u.l);
            if (k == left) return {u.key, u.value};
            if (k < left)
                p = u.l;
            else {
                k -= left + 1;
                p = u.r;
            }
        }
    }
    S prod(int l, int r) {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return M::e();
        cut(l);
        cut(r);
        S a = M::e(), b = M::e();
        for (l += n, r += n; l < r; l >>= 1, r >>= 1) {
            if (l & 1) a = M::op(a, tree[l++]);
            if (r & 1) b = M::op(tree[--r], b);
        }
        return M::op(a, b);
    }
};
} // namespace cp
