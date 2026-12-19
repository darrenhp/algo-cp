#pragma once
#include <cassert>
#include <limits>
#include <utility>

// CUT begin
namespace cp {
// M::op(left,right) 按区间从左到右合并；M::e() 表示空段。
// using M=cp::AffineMonoid<>;
// assert(M::op({2,1},{3,4})(5)==37);
template <class T> struct SumMonoid {
    using S = T;
    static S op(S a, S b) { return a + b; }
    static S e() { return S{}; }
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
} // namespace cp
