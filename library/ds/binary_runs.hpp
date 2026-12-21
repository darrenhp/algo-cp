

#include <algorithm>
#include <bit>
#include <cassert>
#include <functional>
#include <ranges>
#include <utility>
#include <vector>

// CUT begin
namespace cp {

// 通用懒线段树 · O(log n) · hitonanode/cplib-cpp/segmenttree/acl_lazysegtree.hpp
// prod 和 apply 用 [l,r)。composition(f,g) 先执行 g 再执行 f，id 返回恒等标记。二分谓词对 e() 成立且随扩展单调。
// cp::LazySegTree<A> 可直接传入含 S、F、op、e、mapping、composition、id 的作用规则。
// struct S {
//     long long sum, len;
// };
// using Tree = cp::lazy_segtree<S, [](S a, S b) { return S{a.sum + b.sum, a.len + b.len}; },
//                               []() { return S{0, 0}; }, long long,
//                               [](long long d, S x) { return S{x.sum + d * x.len, x.len}; },
//                               [](long long f, long long g) { return f + g; },
//                               []() {
//                                   return 0LL;
//                               }>;
// Tree t(std::vector<S>(4, {0, 1}));
// t.apply(1, 4, 3);
// assert(t.prod(0, 3).sum == 6);
// assert(t.max_right(0, [](S x) { return x.sum <= 4; }) == 2);
// assert(t.min_left(4, [](S x) { return x.sum <= 4; }) == 3);
#ifndef CP_DS_LAZYSEGTREE_HPP
#define CP_DS_LAZYSEGTREE_HPP 1

template <class S, auto op, auto e, class F, auto mapping, auto composition, auto id>
struct lazy_segtree {
    static_assert(std::is_convertible_v<decltype(op), std::function<S(S, S)>>,
                  "op must work as S(S, S)");
    static_assert(std::is_convertible_v<decltype(e), std::function<S()>>, "e must work as S()");
    static_assert(std::is_convertible_v<decltype(mapping), std::function<S(F, S)>>,
                  "mapping must work as S(F, S)");
    static_assert(std::is_convertible_v<decltype(composition), std::function<F(F, F)>>,
                  "composition must work as F(F, F)");
    static_assert(std::is_convertible_v<decltype(id), std::function<F()>>, "id must work as F()");

  public:
    lazy_segtree() : lazy_segtree(0) {}
    explicit lazy_segtree(int n) : lazy_segtree(std::vector<S>(n, e())) {}
    explicit lazy_segtree(const std::vector<S> &v) : _n(int(v.size())) {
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

    S all_prod() { return d[1]; }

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

    template <bool (*g)(S)> int max_right(int l) {
        return max_right(l, [](S x) { return g(x); });
    }
    template <class G> int max_right(int l, G g) {
        assert(0 <= l && l <= _n);
        assert(g(e()));
        if (l == _n) return _n;
        l += size;
        for (int i = log; i >= 1; i--)
            push(l >> i);
        S sm = e();
        do {
            while (l % 2 == 0)
                l >>= 1;
            if (!g(op(sm, d[l]))) {
                while (l < size) {
                    push(l);
                    l = (2 * l);
                    if (g(op(sm, d[l]))) {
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

    template <bool (*g)(S)> int min_left(int r) {
        return min_left(r, [](S x) { return g(x); });
    }
    template <class G> int min_left(int r, G g) {
        assert(0 <= r && r <= _n);
        assert(g(e()));
        if (r == 0) return 0;
        r += size;
        for (int i = log; i >= 1; i--)
            push((r - 1) >> i);
        S sm = e();
        do {
            r--;
            while (r > 1 && (r % 2))
                r >>= 1;
            if (!g(op(d[r], sm))) {
                while (r < size) {
                    push(r);
                    r = (2 * r + 1);
                    if (g(op(d[r], sm))) {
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

template <class A>
using LazySegTree =
    lazy_segtree<typename A::S, A::op, A::e, typename A::F, A::mapping, A::composition, A::id>;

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

} // namespace cp

#include <algorithm>
#include <cassert>
#include <string>
#include <vector>

// CUT begin
namespace cp {

// 二进制区间覆盖、翻转、最长同色段和计数，均为 O(log n)。
// cp::BinaryRuns t("00110");
// t.flip(0, 2);
// assert(t.longest(0, 5) == 4);
struct BinaryRunsAction {
    struct S {
        int len = 0, ones = 0, pre[2] = {}, suf[2] = {}, best[2] = {};
    };
    // 标记存储 0 和 1 各自被映射到的值
    struct F {
        int to[2] = {0, 1};
    };
    static S e() { return {}; }
    static F id() { return {}; }
    static F composition(F f, F g) { return {{f.to[g.to[0]], f.to[g.to[1]]}}; }
    static S leaf(char c) {
        int bit = c - '0';
        assert(bit == 0 || bit == 1);
        return mapping({{bit, bit}}, S{1});
    }
    static S op(const S &a, const S &b) {
        S c;
        c.len = a.len + b.len;
        c.ones = a.ones + b.ones;
        for (int i : {0, 1}) {
            c.pre[i] = a.pre[i] + (a.pre[i] == a.len ? b.pre[i] : 0);
            c.suf[i] = b.suf[i] + (b.suf[i] == b.len ? a.suf[i] : 0);
            c.best[i] = std::max({a.best[i], b.best[i], a.suf[i] + b.pre[i]});
        }
        return c;
    }
    static S mapping(F f, S v) {
        if (f.to[0] == f.to[1]) {
            int bit = f.to[0], len = v.len;
            v = {};
            v.len = len;
            v.ones = bit * len;
            v.pre[bit] = v.suf[bit] = v.best[bit] = len;
        } else if (f.to[0]) {
            v.ones = v.len - v.ones;
            std::swap(v.pre[0], v.pre[1]);
            std::swap(v.suf[0], v.suf[1]);
            std::swap(v.best[0], v.best[1]);
        }
        return v;
    }
};

class BinaryRuns {
    using A = BinaryRunsAction;
    LazySegTree<A> t;

  public:
    explicit BinaryRuns(const std::string &s) : t(make_lazy_segtree<A>(s)) {}
    void assign(int l, int r, int bit) {
        assert(bit == 0 || bit == 1);
        t.apply(l, r, {{bit, bit}});
    }
    void flip(int l, int r) { t.apply(l, r, {{1, 0}}); }
    int count(int l, int r) { return t.prod(l, r).ones; }
    int longest(int l, int r, int bit = 1) {
        assert(bit == 0 || bit == 1);
        return t.prod(l, r).best[bit];
    }
};
} // namespace cp
