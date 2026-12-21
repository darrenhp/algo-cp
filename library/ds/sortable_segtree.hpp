

#include <bit>
#include <cassert>
#include <functional>
#include <ranges>
#include <utility>
#include <vector>

// CUT begin
namespace cp {

// 线段树与树上二分 · O(log n) · hitonanode/cplib-cpp/segmenttree/acl_segtree.hpp
// prod 查 [l,r)。谓词在单位元上为真，扩展区间时只能从真变假。
// cp::SegTree<M> 可直接使用具有 S、op、e 的幺半群。
// cp::segtree<int, [](int a, int b) { return (a > b ? a : b); },
//             []() {
//                 return -1;
//             }>
//     s(std::vector<int>{2, 7, 3});
// s.set(0, 1);
// assert(s.max_right(0, [](int v) { return v <= 3; }) == 1);

#ifndef CP_DS_SEGTREE_HPP
#define CP_DS_SEGTREE_HPP 1

template <class S, auto op, auto e> struct segtree {
    static_assert(std::is_convertible_v<decltype(op), std::function<S(S, S)>>,
                  "op must work as S(S, S)");
    static_assert(std::is_convertible_v<decltype(e), std::function<S()>>, "e must work as S()");

  public:
    segtree() : segtree(0) {}
    explicit segtree(int n) : segtree(std::vector<S>(n, e())) {}
    explicit segtree(const std::vector<S> &v) : _n(int(v.size())) {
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

    template <bool (*f)(S)> int max_right(int l) const {
        return max_right(l, [](S x) { return f(x); });
    }
    template <class F> int max_right(int l, F f) const {
        assert(0 <= l && l <= _n);
        assert(f(e()));
        if (l == _n) return _n;
        l += size;
        S sm = e();
        do {
            while (l % 2 == 0)
                l >>= 1;
            if (!f(op(sm, d[l]))) {
                while (l < size) {
                    l = (2 * l);
                    if (f(op(sm, d[l]))) {
                        sm = op(sm, d[l]);
                        l++;
                    }
                }
                return l - size;
            }
            sm = op(sm, d[l]);
            l++;
        } while ((l & -l) != l);
        return _n;
    }

    template <bool (*f)(S)> int min_left(int r) const {
        return min_left(r, [](S x) { return f(x); });
    }
    template <class F> int min_left(int r, F f) const {
        assert(0 <= r && r <= _n);
        assert(f(e()));
        if (r == 0) return 0;
        r += size;
        S sm = e();
        do {
            r--;
            while (r > 1 && (r % 2))
                r >>= 1;
            if (!f(op(d[r], sm))) {
                while (r < size) {
                    r = (2 * r + 1);
                    if (f(op(d[r], sm))) {
                        sm = op(d[r], sm);
                        r--;
                    }
                }
                return r + 1 - size;
            }
            sm = op(d[r], sm);
        } while ((r & -r) != r);
        return 0;
    }

  private:
    int _n, size, log;
    std::vector<S> d;

    void update(int k) { d[k] = op(d[2 * k], d[2 * k + 1]); }
};

#endif // CP_DS_SEGTREE_HPP

// Reference: https://atcoder.github.io/ac-library/production/document_ja/segtree.html
/* usage:
struct S {
    long long su;
    int nb;
};
S e() { return {0, 0}; }
S op(S l, S r) { return {l.su + r.su, l.nb + r.nb}; }
vector<S> seginit(100000, e());
cp::segtree<S, op, e> segtree(seginit);
*/
/*
MIT License

Copyright (c) 2019 Ryotaro Sato

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

template <class M> using SegTree = segtree<typename M::S, M::op, M::e>;

// 按输入顺序逐个生成叶节点，支持单遍输入和没有 size() 的视图。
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

} // namespace cp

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
// cp::SortableSegTree<M> t(keys, values);
// t.sort(l, r);
// t.sort(l, r, true);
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
    SegTree<M> tree;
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
        tree.set(a->first, agg(x, rev));
        tree.set(i, agg(y, rev));
        return runs.emplace_hint(b, i, Run{y, rev});
    }

  public:
    SortableSegTree(const std::vector<Key> &keys, const std::vector<S> &values,
                    std::uint64_t seed = std::random_device{}())
        : n(keys.size()), tree(values) {
        assert(keys.size() == values.size());
        std::mt19937_64 rng(seed);
        nodes.reserve(n);
        for (int i = 0; i < n; ++i) {
            const auto &v = values[i];
            nodes.push_back({keys[i], v, v, v, rng()});
            runs.emplace_hint(runs.end(), i, Run{i, false});
        }
        runs.emplace_hint(runs.end(), n, Run{-1, false});
    }
    void sort(int l, int r, bool desc = false) {
        assert(0 <= l && l <= r && r <= n);
        if (r - l <= 1) return;
        auto a = cut(l), b = cut(r);
        int p = a->second.root;
        for (auto it = std::next(a); it != b;) {
            p = unite(p, it->second.root);
            tree.set(it->first, M::e());
            it = runs.erase(it);
        }
        a->second = {p, desc};
        tree.set(l, agg(p, desc));
    }
    void set(int i, Key key, S val) {
        assert(0 <= i && i < n);
        auto it = cut(i);
        cut(i + 1);
        auto &u = nodes[it->second.root];
        u.key = key;
        u.value = u.up = u.down = val;
        tree.set(i, val);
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
        return tree.prod(l, r);
    }
};
} // namespace cp
