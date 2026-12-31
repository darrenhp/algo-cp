#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <optional>
#include <utility>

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
// 叶子和命名操作会自动取模。手写标记时将系数规范到 [0,Mod)。
template <int Mod = 998244353> struct ModAffineSumAction {
    static_assert(Mod > 1);
    struct S {
        int sum, len;
    };
    struct F {
        int a, b;
        bool operator==(const F &) const = default;
    };
    static int norm(long long x) {
        x %= Mod;
        return int(x < 0 ? x + Mod : x);
    }
    static S leaf(long long x) { return {norm(x), 1}; }
    static S initial(long long l, long long r) {
        return {0, int((static_cast<unsigned long long>(r) - l) % Mod)};
    }
    static S e() { return {}; }
    static S op(S l, S r) {
        return {int((0LL + l.sum + r.sum) % Mod), int((0LL + l.len + r.len) % Mod)};
    }
    static F id() { return {1, 0}; }
    static F add(long long x) { return {1, norm(x)}; }
    static F multiply(long long x) { return {norm(x), 0}; }
    static F assign(long long x) { return {0, norm(x)}; }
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
    static F add(T x) { return x; }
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
    static F add(T x) { return {1, 0, x}; }
    static F multiply(T x) { return {x, 0, 0}; }
    static F assign(T x) { return {0, 0, x}; }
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
    static F assign(V x) { return x; }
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
// 同时维护区间和、最值及其最左位置。位置相对查询区间左端，从 0 开始，空段无位置。
// 参考并致谢 maspypy/library 的 summin、summax、minidx 和 maxidx 系列。
template <class T = long long> struct RangeStatsAction : AffineSumAction<T> {
    using F = typename AffineSumAction<T>::F;
    struct S {
        T sum, lo, hi;
        long long len, argmin, argmax;
    };
    static S e() { return {}; }
    static S initial(long long l, long long r) { return {{}, {}, {}, r - l, 0, 0}; }
    static S leaf(T x) { return {x, x, x, 1, 0, 0}; }
    static S op(S a, S b) {
        if (!a.len)
            return b;
        if (!b.len)
            return a;
        if (b.lo < a.lo) {
            a.lo = b.lo;
            a.argmin = a.len + b.argmin;
        }
        if (a.hi < b.hi) {
            a.hi = b.hi;
            a.argmax = a.len + b.argmax;
        }
        a.len += b.len;
        a.sum += b.sum;
        return a;
    }
    // T 须支持有序仿射运算，乘负数交换极值，赋值后全段并列。
    static S mapping(F f, S s) {
        if (!s.len)
            return s;
        if (f.a < T{}) {
            std::swap(s.lo, s.hi);
            std::swap(s.argmin, s.argmax);
        }
        if (f.a == T{})
            s.argmin = s.argmax = 0;
        s.lo = s.lo * f.a + f.b;
        s.hi = s.hi * f.a + f.b;
        s.sum = s.sum * f.a + f.b * s.len;
        return s;
    }
};
}
