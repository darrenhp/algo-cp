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

namespace cp {
// composition(newer,older) 先旧后新。用足够宽的 T 避免中间值溢出。
// using A = cp::AffineSumAction<long long>;
// assert(A::mapping(A::composition(A::add(2), A::assign(4)), A::leaf(1)).sum == 6);
template <class T = long long> struct AffineSumAction {
    struct S {
        T sum;
        long long len;
    };
    struct F {
        T a, b;
        bool operator==(const F &) const = default;
    };
    // 初始全零，每段长度须能用 long long 表示。
    static S initial(long long l, long long r) { return {T{}, r - l}; }
    static S leaf(T x) { return {x, 1}; }
    static S e() { return {}; }
    static S op(S l, S r) { return {l.sum + r.sum, l.len + r.len}; }
    static F id() { return {1, 0}; }
    static F add(T x) { return {1, x}; }
    static F multiply(T x) { return {x, 0}; }
    static F assign(T x) { return {0, x}; }
    static S mapping(F f, S s) { return {T(f.a * s.sum + f.b * s.len), s.len}; }
    static F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
};
// 规范化到 [0,Mod)，传给 apply 的标记系数使用相同范围。
template <int Mod = 998244353> struct ModAffineSumAction {
    static_assert(Mod > 1);
    struct S {
        int sum, len;
    };
    struct F {
        int a, b;
        bool operator==(const F &) const = default;
    };
    static S leaf(int x) { return {x, 1}; }
    static S initial(long long l, long long r) {
        return {0, int((static_cast<unsigned long long>(r) - l) % Mod)};
    }
    static S e() { return {}; }
    static S op(S l, S r) {
        return {int((0LL + l.sum + r.sum) % Mod), int((0LL + l.len + r.len) % Mod)};
    }
    static F id() { return {1, 0}; }
    static F add(int x) { return {1, x}; }
    static F multiply(int x) { return {x, 0}; }
    static F assign(int x) { return {0, x}; }
    static S mapping(F f, S s) {
        return {int((1LL * f.a * s.sum + 1LL * f.b * s.len) % Mod), s.len};
    }
    static F composition(F f, F g) {
        return {int(1LL * f.a * g.a % Mod), int((1LL * f.a * g.b + f.b) % Mod)};
    }
};
// 区间加、最小值和达到最小值的位置个数。空段以 count==0 标记。
template <class T = long long> struct AddMinCountAction {
    struct S {
        T min;
        long long count;
    };
    using F = T;
    static S e() { return {}; }
    static S initial(long long l, long long r) { return {T{}, r - l}; }
    static S leaf(T x) { return {x, 1}; }
    static S op(S x, S y) {
        if (!x.count) return y;
        if (!y.count) return x;
        if (x.min == y.min) return {x.min, x.count + y.count};
        return x.min < y.min ? x : y;
    }
    static F id() { return T{}; }
    static F composition(F f, F g) { return f + g; }
    static S mapping(F f, S x) {
        if (x.count) x.min += f;
        return x;
    }
};
// a[i] <- mul*a[i]+slope*i+bias，i 是原数组的绝对下标。
template <class T = long long> struct IndexedAffineAction {
    struct S {
        T sum, index_sum, len;
    };
    struct F {
        T mul, slope, bias;
        bool operator==(const F &) const = default;
    };
    static S e() { return {}; }
    static S leaf(long long i, T x) { return {x, T(i), T(1)}; }
    static S initial(long long l, long long r) {
        T len = T(r) - T(l);
        return {T{}, (T(l) + T(r) - 1) * len / 2, len};
    }
    static S op(S x, S y) { return {x.sum + y.sum, x.index_sum + y.index_sum, x.len + y.len}; }
    static F id() { return {1, 0, 0}; }
    static F progression(long long l, T first, T step) { return {1, step, first - step * T(l)}; }
    static F composition(F f, F g) {
        return {f.mul * g.mul, f.mul * g.slope + f.slope, f.mul * g.bias + f.bias};
    }
    static S mapping(F f, S x) {
        x.sum = f.mul * x.sum + f.slope * x.index_sum + f.bias * x.len;
        return x;
    }
};
// 将任意幺半群变成区间覆盖规则。mapping 用二进制幂，O(log len)。
template <class M> struct AssignAction {
    using V = typename M::S;
    struct S {
        V value;
        int len;
    };
    using F = std::optional<V>;
    static S leaf(V x) { return {x, 1}; }
    static S e() { return {M::e(), 0}; }
    static S op(S a, S b) { return {M::op(a.value, b.value), a.len + b.len}; }
    static F id() { return std::nullopt; }
    static F composition(F f, F g) { return f ? f : g; }
    static S mapping(F f, S s) {
        if (!f) return s;
        auto x = *f;
        s.value = M::e();
        for (int k = s.len; k; k >>= 1) {
            if (k & 1) s.value = M::op(s.value, x);
            if (k > 1) x = M::op(x, x);
        }
        return s;
    }
};
// 复用提供 leaf(x)、op、e 且 S 为 (min,max) 的规则。乘以负数时交换端点。
template <class M> struct AffineMinMaxAction {
    using S = typename M::S;
    using T = typename S::first_type;
    struct F {
        T a, b;
    };
    static S leaf(T x) { return M::leaf(x); }
    static S e() { return M::e(); }
    static S initial(long long l, long long r) { return l == r ? e() : leaf(T{}); }
    static S op(S x, S y) { return M::op(x, y); }
    static F id() { return {1, 0}; }
    static F add(T x) { return {1, x}; }
    static F multiply(T x) { return {x, 0}; }
    static F assign(T x) { return {0, x}; }
    static F composition(F f, F g) { return {f.a * g.a, f.a * g.b + f.b}; }
    static S mapping(F f, S s) {
        if (s.first > s.second) return s;
        if (f.a < 0) std::swap(s.first, s.second);
        return {f.a * s.first + f.b, f.a * s.second + f.b};
    }
};
struct FlipInversions {
    struct S {
        long long zeros, ones, inv;
    };
    using F = bool;
    static S initial(long long l, long long r) { return {r - l, 0, 0}; }
    static S leaf(bool x) { return {!x, x, 0}; }
    static S e() { return {}; }
    static S op(S a, S b) {
        return {a.zeros + b.zeros, a.ones + b.ones, a.inv + b.inv + a.ones * b.zeros};
    }
    static F id() { return false; }
    static S mapping(F flip, S s) {
        return flip ? S{s.ones, s.zeros, s.zeros * s.ones - s.inv} : s;
    }
    static F composition(F f, F g) { return f != g; }
};
// 区间按位与、或，维护最值和总和。仅用于 Beats，不能交给普通 LazySegTree。
struct BitwiseBeatsAction {
    using U = std::uint32_t;
    struct S {
        U all, any, lo, hi;
        std::uint64_t sum;
        int len;
        bool fail;
    };
    // keep 中的 1 表示保留原位，其余位由 ones 给出。
    struct F {
        U keep, ones;
    };
    static S e() { return {~U(0), 0, ~U(0), 0, 0, 0, false}; }
    static S leaf(U x) { return {x, x, x, x, x, 1, false}; }
    static S op(S x, S y) {
        return {
            x.all & y.all, x.any | y.any, std::min(x.lo, y.lo), std::max(x.hi, y.hi), x.sum + y.sum,
            x.len + y.len, false};
    }
    static F id() { return {~U(0), 0}; }
    static F bit_and(U mask) { return {mask, 0}; }
    static F bit_or(U mask) { return {~mask, mask}; }
    static F composition(F f, F g) { return {g.keep & f.keep, (g.ones & f.keep) | f.ones}; }
    static S mapping(F f, S x) {
        if (!x.len) return x;
        if ((x.any ^ x.all) & ~f.keep) {
            x.fail = true;
            return x;
        }
        auto apply = [f](U v) {
            return (v & f.keep) | f.ones;
        };
        // 被改动的位在区间内一致，所有值发生相同的平移。
        x.sum -= std::uint64_t(x.all & ~f.keep) * x.len;
        x.sum += std::uint64_t(f.ones) * x.len;
        x.all = apply(x.all);
        x.any = apply(x.any);
        x.lo = apply(x.lo);
        x.hi = apply(x.hi);
        return x;
    }
};

// Reuse affine tags for the first three moments. T must hold intermediate products.
template <class T = long long> struct AffineMomentsAction : AffineSumAction<T> {
    using F = typename AffineSumAction<T>::F;
    struct S { T sum, square, cube; long long len; };
    static S e() { return {}; }
    static S leaf(T x) { return {x, x*x, x*x*x, 1}; }
    static S initial(long long l, long long r) { return {0, 0, 0, r-l}; }
    static S op(S x, S y) {
        return {x.sum+y.sum, x.square+y.square, x.cube+y.cube, x.len+y.len};
    }
    static S mapping(F f, S x) {
        auto [a, b] = f;
        return {a*x.sum + b*x.len,
                a*a*x.square + 2*a*b*x.sum + b*b*x.len,
                a*a*a*x.cube + 3*a*a*b*x.square + 3*a*b*b*x.sum + b*b*b*x.len,
                x.len};
    }
};
} // namespace cp

namespace cp {

// 区间仿射与求和 · O(log n) · CP DS
// apply(l,r,a,b) 作用于 [l,r)，默认模数 998244353，可通过模板参数指定其他模数。
// cp::AffineSum<> s({1, 2, 3});
// s.apply(0, 3, 1, 3);
// s.apply(1, 3, 2, 0);
// assert(s.sum(0, 2) == 14);
template <int MOD = 998244353> class AffineSum {
    using T = long long;
    using A = ModAffineSumAction<MOD>;
    LazySegTree<A> t;
    static int norm(T x) { return int((x % MOD + MOD) % MOD); }

  public:
    explicit AffineSum(const std::vector<T> &v)
        : t(make_lazy_segtree<A>(v, [](T x) { return A::leaf(norm(x)); })) {}
    void apply(int l, int r, T a, T b) { t.apply(l, r, {norm(a), norm(b)}); }
    T sum(int l, int r) { return t.prod(l, r).sum; }
};

} // namespace cp
