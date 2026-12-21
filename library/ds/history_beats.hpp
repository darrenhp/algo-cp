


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
#include <bit>
#include <cassert>
#include <functional>
#include <limits>
#include <type_traits>
#include <vector>

// CUT begin
namespace cp {

// 吉司机线段树 · 均摊 O(log² n) · hitonanode/cplib-cpp/segmenttree/trees/range-chmin-chmax-add-range-sum.hpp
// 使用 [l,r)，INF 要超过所有实际极值且为偏移预留空间。时间界为均摊。
// using B = cp::RangeChminChmaxAddRangeSum<long long, (1LL << 60)>;
// B::segtree s(std::vector<B::S>{B::Gen(9), B::Gen(6), B::Gen(1)});
// s.apply(0, 3, B::Chmin(6));
// s.apply(0, 2, B::Add(1));
// assert(s.prod(0, 3).sum == 15);

template <class S, auto op, auto e, class F, auto mapping, auto composition, auto id>
class segtree_beats : public cp::lazy_segtree<S, op, e, F, mapping, composition, id> {
    using Base = cp::lazy_segtree<S, op, e, F, mapping, composition, id>;

  public:
    using Base::lazy_segtree;

  private:
    void all_apply(int k, F f) override {
        // 依赖当前节点的操作先转成可合成的标记。失败时只向下传原始操作。
        F tag = f;
        if constexpr (requires { f.prepare(Base::d[k]); }) tag = f.prepare(Base::d[k]);
        S next = mapping(tag, Base::d[k]);
        if (!next.fail) {
            Base::d[k] = next;
            if (k < Base::size) Base::lz[k] = composition(tag, Base::lz[k]);
            return;
        }
        assert(k < Base::size);
        Base::push(k);
        all_apply(2 * k, f);
        all_apply(2 * k + 1, f);
        Base::update(k);
    }
};

// 规则与 LazySegTree 相同，额外要求 S::fail。失败时整段下传，再用 op 重建。
template <class A>
using Beats =
    segtree_beats<typename A::S, A::op, A::e, typename A::F, A::mapping, A::composition, A::id>;

template <class A, class T> Beats<A> make_beats(const std::vector<T> &values) {
    std::vector<typename A::S> leaves;
    leaves.reserve(values.size());
    for (const auto &x : values)
        leaves.push_back(A::leaf(x));
    return Beats<A>(leaves);
}

template <typename Num, Num INF> struct RangeChminChmaxAddRangeSum {
    static_assert(std::is_signed<Num>::value, "Num must be signed");

    struct S {
        Num lo, hi, lo2, hi2, sum;
        unsigned sz, nlo, nhi;
        bool fail;
        S() : lo(INF), hi(-INF), lo2(INF), hi2(-INF), sum(0), sz(0), nlo(0), nhi(0), fail(0) {}
        S(Num x, unsigned sz_)
            : lo(x), hi(x), lo2(INF), hi2(-INF), sum(x * sz_), sz(sz_), nlo(sz_), nhi(sz_),
              fail(0) {}

        template <class OStream> friend OStream &operator<<(OStream &os, const S s) {
            return os << "[(" << s.lo << "x" << s.nlo << ", " << s.lo2 << ", " << s.hi2 << ", "
                      << s.hi << "x" << s.nhi << "), sz=" << s.sz << ", sum=" << s.sum << "]";
        }
    };

  private:
    static Num second_lowest(Num a, Num a2, Num c, Num c2) noexcept {
        assert(a <= a2); // a < a2 or a == a2 == INF
        assert(c <= c2); // c < c2 or c == c2 == -INF
        return a == c ? std::min(a2, c2) : a2 <= c ? a2 : c2 <= a ? c2 : std::max(a, c);
    }

    static Num second_highest(Num a, Num a2, Num b, Num b2) noexcept {
        assert(a >= a2); // a > a2 or a == a2 == -INF
        assert(b >= b2); // b > b2 or b == b2 == INF
        return a == b ? std::max(a2, b2) : a2 >= b ? a2 : b2 >= a ? b2 : std::min(a, b);
    }

  public:
    static S e() { return S(); }

    static S op(S l, S r) {
        if (l.lo > l.hi) return r;
        if (r.lo > r.hi) return l;
        S ret;
        ret.lo = std::min(l.lo, r.lo);
        ret.hi = std::max(l.hi, r.hi);
        ret.lo2 = second_lowest(l.lo, l.lo2, r.lo, r.lo2);
        ret.hi2 = second_highest(l.hi, l.hi2, r.hi, r.hi2);
        ret.sum = l.sum + r.sum;
        ret.sz = l.sz + r.sz;
        ret.nlo = l.nlo * (l.lo <= r.lo) + r.nlo * (r.lo <= l.lo);
        ret.nhi = l.nhi * (l.hi >= r.hi) + r.nhi * (r.hi >= l.hi);
        return ret;
    }

    struct F {
        Num lb, ub, bias;
        F() : lb(-INF), ub(INF), bias(0) {}
        F(Num chmax_, Num chmin_, Num add) : lb(chmax_), ub(chmin_), bias(add) {}
    };

    static F composition(F fnew, F fold) {
        F ret;
        ret.lb = std::max(std::min(fold.lb + fold.bias, fnew.ub), fnew.lb) - fold.bias;
        ret.ub = std::min(std::max(fold.ub + fold.bias, fnew.lb), fnew.ub) - fold.bias;
        ret.bias = fold.bias + fnew.bias;
        return ret;
    }

    static F id() { return F(); }

    static S mapping(F f, S x) {
        if (x.sz == 0) return e();

        // f の作用後 x の要素が 1 種類だけになるケース
        if (x.lo == x.hi or f.lb == f.ub or f.lb >= x.hi or f.ub <= x.lo) {
            return S(std::min(std::max(x.lo, f.lb), f.ub) + f.bias, x.sz);
        }

        // 2 種類 -> 1 種類
        if (x.lo2 == x.hi) {
            x.lo = x.hi2 = std::max(x.lo, f.lb) + f.bias;
            x.hi = x.lo2 = std::min(x.hi, f.ub) + f.bias;
            x.sum = x.lo * x.nlo + x.hi * x.nhi;
            return x;
        }

        // lo と lo2, hi と hi2 が潰れないケース
        if (f.lb < x.lo2 and f.ub > x.hi2) {
            Num nxt_lo = std::max(x.lo, f.lb), nxt_hi = std::min(x.hi, f.ub);
            x.sum += (nxt_lo - x.lo) * x.nlo - (x.hi - nxt_hi) * x.nhi + f.bias * x.sz;
            x.lo = nxt_lo + f.bias;
            x.hi = nxt_hi + f.bias;
            x.lo2 += f.bias;
            x.hi2 += f.bias;
            return x;
        }

        x.fail = 1;
        return x;
    }

  public:
    static F Chmin(Num x) noexcept { return F(-INF, x, Num(0)); }
    static F Chmax(Num x) noexcept { return F(x, INF, Num(0)); }
    static F Add(Num x) noexcept { return F(-INF, INF, x); };

    static S Gen(Num x, unsigned sz = 1) noexcept { return S(x, sz); }

    static S leaf(Num x) { return Gen(x); }
    static F chmin(Num x) { return Chmin(x); }
    static F chmax(Num x) { return Chmax(x); }
    static F add(Num x) { return Add(x); }
    using segtree = Beats<RangeChminChmaxAddRangeSum>;
};

template <class T = long long, T INF = std::numeric_limits<T>::max() / 4>
using ClampAddAction = RangeChminChmaxAddRangeSum<T, INF>;
/* Usage:
using RCCARS = RangeChminChmaxAddRangeSum<long long, (1LL << 60)>;

vector<RCCARS::S> init;
for (long long a : A) init.push_back(RCCARS::Gen(a));

RCCARS::segtree segtree(init);

segtree.apply(l, r, RCCARS::Chmin(b));
segtree.apply(l, r, RCCARS::Chmax(b));
segtree.apply(l, r, RCCARS::Add(b));

long long ret = segtree.prod(l, r).sum;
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

} // namespace cp


namespace cp {
// 区间加、取 min 与历史最大值。要求所有和、差与累积增量均在 long long 内。
struct HistoryBeatsAction {
    using T = long long;
    static constexpr T low = std::numeric_limits<T>::lowest();
    struct S {
        T sum = 0, hi = low, second = low, hist = low;
        int len = 0, cnt = 0;
        bool fail = false;
    };
    static S e() { return {}; }
    static S leaf(T x) { return {x, x, low, x, 1, 1}; }
    static S op(S a, S b) {
        T h = std::max(a.hi, b.hi);
        return {a.sum + b.sum,
                h,
                std::max(a.hi == h ? a.second : a.hi, b.hi == h ? b.second : b.hi),
                std::max(a.hist, b.hist),
                a.len + b.len,
                (a.hi == h ? a.cnt : 0) + (b.hi == h ? b.cnt : 0)};
    }
    struct Shift {
        T delta = 0, peak = 0;
        void append(Shift t) {
            peak = std::max(peak, delta + t.peak);
            delta += t.delta;
        }
    };
    struct F {
        Shift top, rest;
        T key = 0;
        bool cap = false;
        // 原始 chmin 的 key 是上界。成功后 key 记录操作前的最大值，供子节点辨认分组。
        F prepare(S s) const {
            if (cap) {
                if (s.hi <= key) return {};
                if (s.cnt < s.len && s.second >= key) return *this;
                return {{key - s.hi, 0}, {}, s.hi};
            }
            if (s.hi != key) return {rest, rest, s.hi};
            return *this;
        }
    };
    static F id() { return {}; }
    static F add(T x) {
        Shift a{x, std::max(T(0), x)};
        return {a, a};
    }
    static F chmin(T x) { return {{}, {}, x, true}; }
    static F composition(F f, F g) {
        // 只有两组增量不同的标记需要保留分界。回推到旧标记执行前的最大值。
        if (f.top.delta != f.rest.delta) g.key = f.key - g.top.delta;
        g.top.append(f.top);
        g.rest.append(f.rest);
        return g;
    }
    static S mapping(F f, S s) {
        if (f.cap) {
            s.fail = true;
            return s;
        }
        if (!s.len) return s;
        // 最大值组始终严格领先，段内峰值只需看该组。
        s.hist = std::max(s.hist, s.hi + f.top.peak);
        s.sum += f.top.delta * s.cnt + f.rest.delta * (s.len - s.cnt);
        s.hi += f.top.delta;
        if (s.cnt < s.len) s.second += f.rest.delta;
        return s;
    }
};

// cp::HistoryBeats t({9, 7, 3});
// t.add(0, 3, 4);
// t.chmin(0, 3, 11);
// assert(t.max(0, 3) == 11 && t.history(0, 1) == 13);
class HistoryBeats {
    using A = HistoryBeatsAction;
    using T = long long;
    Beats<A> t;

  public:
    explicit HistoryBeats(const std::vector<T> &a) : t(make_beats<A>(a)) {}
    void add(int l, int r, T x) { t.apply(l, r, A::add(x)); }
    void chmin(int l, int r, T x) { t.apply(l, r, A::chmin(x)); }
    T sum(int l, int r) { return t.prod(l, r).sum; }
    T max(int l, int r) {
        assert(l < r);
        return t.prod(l, r).hi;
    }
    T history(int l, int r) {
        assert(l < r);
        return t.prod(l, r).hist;
    }
};
} // namespace cp
