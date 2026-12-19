#pragma once
#include <cassert>
#include <optional>
#include <utility>

// CUT begin
namespace cp {
// composition(newer,older) 先旧后新。用足够宽的 T 避免中间值溢出。
// using A=cp::AffineSumAction<long long>;
// assert(A::mapping(A::composition(A::add(2),A::assign(4)),A::leaf(1)).sum==6);
template <class T = long long> struct AffineSumAction {
    struct S {
        T sum;
        long long len;
    };
    struct F {
        T a, b;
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
} // namespace cp
