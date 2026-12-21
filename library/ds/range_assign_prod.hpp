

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
#include <iterator>
#include <map>
#include <vector>

// CUT begin
namespace cp {
// 任意幺半群的区间覆盖与有序聚合。每段只在左端点存整段的积。
// struct M {
//     using S = int;
//     static int op(int a, int b) { return a + b; }
//     static int e() { return 0; }
// };
// cp::RangeAssignProd<M> s({1, 2, 3});
// s.assign(0, 2, 4);
// assert(s.prod(0, 3) == 11);
template <class M> class RangeAssignProd {
    using S = typename M::S;
    int n;
    std::map<int, S> cuts;
    SegTree<M> tree;
    static S power(S x, int k) {
        S ans = M::e();
        for (; k; k >>= 1) {
            if (k & 1) ans = M::op(ans, x);
            if (k > 1) x = M::op(x, x);
        }
        return ans;
    }
    // 保留未覆盖的左右碎片。哨兵 n 只用于定位右端点。
    auto split(int i) {
        auto r = cuts.lower_bound(i);
        if (r->first == i) return r;
        auto l = std::prev(r);
        tree.set(l->first, power(l->second, i - l->first));
        tree.set(i, power(l->second, r->first - i));
        return cuts.emplace_hint(r, i, l->second);
    }

  public:
    explicit RangeAssignProd(const std::vector<S> &a) : n(a.size()), tree(a) {
        for (int i = 0; i < n; i++) {
            cuts.emplace_hint(cuts.end(), i, a[i]);
        }
        cuts.emplace_hint(cuts.end(), n, M::e());
    }
    void assign(int l, int r, S x) {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return;
        auto a = split(l), b = split(r);
        for (auto i = std::next(a); i != b;) {
            tree.set(i->first, M::e());
            i = cuts.erase(i);
        }
        a->second = x;
        tree.set(l, power(x, r - l));
    }
    S prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return M::e();
        auto a = cuts.upper_bound(l), b = std::prev(cuts.lower_bound(r));
        if (a->first >= r) return power(std::prev(a)->second, r - l);
        S x = power(std::prev(a)->second, a->first - l), y = power(b->second, r - b->first);
        return M::op(M::op(x, tree.prod(a->first, b->first)), y);
    }
};
} // namespace cp
