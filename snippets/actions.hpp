#pragma once
#include <cassert>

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
