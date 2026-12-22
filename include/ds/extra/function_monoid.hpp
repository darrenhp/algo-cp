#pragma once
#include <cassert>
#include <concepts>

namespace cp {
// 三种函数复合。op(a,b) 表示先 a 后 b，可直接用于 SegTree 和路径聚合。
// 每个输出位只依赖同一位置的输入位，分别记录全 0 和全 1 的输出。
template <std::unsigned_integral U> struct BitwiseMonoid {
    struct S {
        U zero, one;
        U operator()(U x) const { return U((~x & zero) | (x & one)); }
    };
    static S e() { return {0, U(-1)}; }
    static S op(S a, S b) { return {b(a.zero), b(a.one)}; }
    static S bit_and(U x) { return {0, x}; }
    static S bit_or(U x) { return {x, U(-1)}; }
    static S bit_xor(U x) { return {x, U(~x)}; }
};
// 正 N 边形顶点 [0,N)。{r,false} 旋转到 x+r，{r,true} 反射到 r-x。
template <int N> struct DihedralMonoid {
    static_assert(N > 0);
    struct S {
        int r;
        bool flip;
        int operator()(int x) const {
            auto v = (static_cast<long long>(r) + (flip ? -1LL : 1LL) * x) % N;
            return int(v < 0 ? v + N : v);
        }
    };
    static S e() { return {0, false}; }
    static S op(S a, S b) { return {b(a.r), a.flip != b.flip}; }
    static S inverse(S a) { return {a.flip ? a.r : S{0, true}(a.r), a.flip}; }
};
// x ↦ floor((x+add)/div)。除数为正，负数向下取整。中间加法和乘法都须在 T 范围内。
template <std::signed_integral T = long long> struct AddDivideMonoid {
    struct S {
        T add, div;
        T operator()(T x) const {
            assert(div > 0);
            T v = x + add;
            return v / div - (v % div < 0);
        }
    };
    static S e() { return {0, 1}; }
    static S op(S a, S b) {
        assert(a.div > 0 && b.div > 0);
        return {T(a.add + a.div * b.add), T(a.div * b.div)};
    }
};
} // namespace cp
