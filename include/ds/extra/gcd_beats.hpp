#pragma once
#include <algorithm>
#include <cstdint>
#include <numeric>
#include "../beats.hpp"

// 区间赋值与 GCD 更新 · 单次最坏 O(n)，同值段直接更新
// 用段内最小公倍数判断整段能否跳过。同值段直接修改，否则下降到子节点。只需赋值、区间和与最小值时可改用
// AssignSumMinAction。 非负 32 位值，下标从 0 开始，查询 [l,r)。最小公倍数饱和后保守下推。
namespace cp {
// 非负 32 位整数，支持 0。下标从 0 开始，作用于 [l,r)。
struct GcdBeatsAction {
    using U = std::uint32_t;
    using W = std::uint64_t;
    static constexpr W cap = W(1) << 32;
    struct S {
        U max;
        W sum, lcm;
        int len;
        bool same, fail;
    };
    struct F {
        bool assign;
        U x;
    };
    static S e() { return {0, 0, 1, 0, true, false}; }
    static S leaf(U x) { return {x, x, x, 1, true, false}; }
    static F id() { return {false, 0}; }
    static F update(U x) { return {true, x}; }
    static F gcd(U x) { return {false, x}; }
    static S op(S a, S b) {
        if (!a.len)
            return b;
        if (!b.len)
            return a;
        W l = 0;
        if (a.lcm && b.lcm)
            l = a.lcm >= cap || b.lcm >= cap ? cap
                                             : std::min(cap, a.lcm / std::gcd(a.lcm, b.lcm) * b.lcm);
        return {std::max(a.max, b.max),
                a.sum + b.sum,
                l,
                a.len + b.len,
                a.same && b.same && a.max == b.max,
                false};
    }
    static F composition(F f, F g) { return f.assign ? f : F{g.assign, std::gcd(f.x, g.x)}; }
    static S mapping(F f, S s) {
        if (!s.len)
            return s;
        if (!f.assign) {
            if (!f.x || (s.lcm && f.x % s.lcm == 0))
                return s;
            if (!s.same) {
                s.fail = true;
                return s;
            }
            f.x = std::gcd(f.x, s.max);
        }
        return {f.x, W(f.x) * s.len, f.x, s.len, true, false};
    }
};
using GcdBeats = Beats<GcdBeatsAction>;
// 区间赋值，同时维护最小值与和。空区间的 min 无意义。
template <class T> struct AssignSumMinAction {
    struct S {
        T sum, min;
        int len;
    };
    struct F {
        T value;
        bool active = true;
    };
    static S leaf(T v) { return {v, v, 1}; }
    static S e() { return {}; }
    static F id() { return {T{}, false}; }
    static F composition(F a, F b) { return a.active ? a : b; }
    static S op(S a, S b) {
        return !a.len ? b : !b.len ? a : S{a.sum + b.sum, std::min(a.min, b.min), a.len + b.len};
    }
    static S mapping(F f, S s) { return f.active && s.len ? S{f.value * s.len, f.value, s.len} : s; }
};
} // namespace cp
