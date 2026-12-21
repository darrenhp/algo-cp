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

namespace cp {
// M::op(left,right) 按区间从左到右合并；M::e() 表示空段。
// using M = cp::AffineMonoid<>;
// assert(M::op({2, 1}, {3, 4})(5) == 37);
template <class T> struct SumMonoid {
    using S = T;
    static S op(S a, S b) { return a + b; }
    static S e() { return S{}; }
};
template <class T> struct XorMonoid {
    using S = T;
    static S e() { return T{}; }
    static S op(S a, S b) { return a ^ b; }
};
template <class T> struct MinMaxMonoid {
    using S = std::pair<T, T>;
    static S leaf(T x) { return {x, x}; }
    static S e() { return {std::numeric_limits<T>::max(), std::numeric_limits<T>::lowest()}; }
    static S op(S a, S b) { return {std::min(a.first, b.first), std::max(a.second, b.second)}; }
};
template <class T> struct MaxMonoid {
    using S = T;
    static S op(S a, S b) { return a < b ? b : a; }
    static S e() { return std::numeric_limits<S>::lowest(); }
};
template <class T> struct MinMonoid {
    using S = T;
    static S op(S a, S b) { return a < b ? a : b; }
    static S e() { return std::numeric_limits<S>::max(); }
};
// 非负整数，空段为 0。
template <class T> struct GcdMonoid {
    using S = T;
    static S e() { return 0; }
    static S op(S a, S b) { return std::gcd(a, b); }
};
// 非空最大子段和。空段只用作合并单位元。
template <class T = long long> struct MaxSubarrayMonoid {
    struct S {
        T sum, pref, suff, best;
        bool empty;
    };
    static S e() { return {0, 0, 0, 0, true}; }
    static S leaf(T x) { return {x, x, x, x, false}; }
    static S op(S a, S b) {
        if (a.empty) return b;
        if (b.empty) return a;
        return {a.sum + b.sum, std::max(a.pref, a.sum + b.pref), std::max(b.suff, b.sum + a.suff),
                std::max({a.best, b.best, a.suff + b.pref}), false};
    }
};
template <int Mod = 998244353> struct AffineMonoid {
    static_assert(Mod > 1);
    // 系数及输入均为 [0,Mod) 内的整数。
    struct S {
        int a = 1, b = 0;
        int operator()(int x) const { return (1LL * a * x + b) % Mod; }
        bool operator==(const S &) const = default;
    };
    static S e() { return {}; }
    static S op(S f, S g) { return {int(1LL * g.a * f.a % Mod), g(f.b)}; }
};
template <class M> struct ReverseMonoid {
    using S = typename M::S;
    static S e() { return M::e(); }
    static S op(S a, S b) { return M::op(b, a); }
};
template <class L, class R> struct ProductMonoid {
    using S = std::pair<typename L::S, typename R::S>;
    static S e() { return {L::e(), R::e()}; }
    static S op(S a, S b) { return {L::op(a.first, b.first), R::op(a.second, b.second)}; }
};
// Unmatched parentheses after canceling every adjacent () pair.
struct BracketMonoid {
    struct S {
        int open, close;
        bool balanced() const { return open == 0 && close == 0; }
    };
    static S e() { return {}; }
    static S leaf(char c) {
        assert(c == '(' || c == ')');
        return {c == '(', c == ')'};
    }
    static S op(S l, S r) {
        int pairs = std::min(l.open, r.close);
        return {l.open + r.open - pairs, l.close + r.close - pairs};
    }
};

// 只需要聚合的容器共用空标记。
namespace detail {
template <class M> struct PlainAction {
    using S = typename M::S;
    struct F {
        bool operator==(const F &) const = default;
    };
    static S e() { return M::e(); }
    static S op(S a, S b) { return M::op(a, b); }
    static S initial(long long, long long) { return M::e(); }
    static F id() { return {}; }
    static F composition(F, F) { return {}; }
    static S mapping(F, S x) { return x; }
};
} // namespace detail

} // namespace cp

namespace cp {

// 差分树同时维护和与最大公约数，区间加与区间 GCD 均 O(log n)。
// cp::RangeAddGCD t({6, 9, 15});
// t.add(1, 3, 3);
// assert(t.gcd(0, 3) == 6);
class RangeAddGCD {
    using I = long long;
    using M = ProductMonoid<SumMonoid<I>, GcdMonoid<I>>;
    int n;
    SegTree<M> t;
    static M::S leaf(I x) { return {x, std::gcd(x, 0LL)}; }
    void update(int i, I d) { t.set(i, leaf(t.get(i).first + d)); }

  public:
    explicit RangeAddGCD(const std::vector<I> &a)
        : n(a.size()), t(make_segtree<M>(a, [prev = 0LL](I x) mutable {
              I delta = x - prev;
              prev = x;
              return leaf(delta);
          })) {}
    void add(int l, int r, I d) {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return;
        update(l, d);
        if (r < n) update(r, -d);
    }
    I get(int i) const {
        assert(0 <= i && i < n);
        return t.prod(0, i + 1).first;
    }
    I gcd(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        if (l == r) return 0;
        return std::gcd(get(l), t.prod(l + 1, r).second);
    }
};

} // namespace cp
