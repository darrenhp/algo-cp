#ifndef CPG_RANGE_ADD_SUM
#define CPG_RANGE_ADD_SUM
#include <algorithm>
#include <climits>
namespace cp {
struct RangeAddSum {
    using S = long long;
    using F = long long;
    static S identity() { return 0; }
    static S merge(S a, S b) { return a + b; }
    static S apply(F f, S a, int len) { return a + f * len; }
    static F compose(F newer, F older) { return newer + older; }
};
struct RangeAssignSum : RangeAddSum {
    static S apply(F f, S, int len) { return f * len; }
    static F compose(F newer, F) { return newer; }
};
namespace detail {
template <class Ops> auto path_initial() {
    if constexpr (requires { Ops::initial(); })
        return Ops::initial();
    else
        return Ops::identity();
}
template <class Ops> auto path_value(typename Ops::S x) {
    if constexpr (requires { Ops::normalize(x); })
        return Ops::normalize(x);
    else
        return x;
}
template <bool Maximum, bool Assign> struct RangeExtremum {
    using S = long long;
    using F = S;
    static S initial() { return 0; }
    static S identity() { return Maximum ? LLONG_MIN : LLONG_MAX; }
    static S merge(S x, S y) { return Maximum ? std::max(x, y) : std::min(x, y); }
    static S apply(F f, S x, int) { return Assign ? f : x + f; }
    static F compose(F newer, F older) { return Assign ? newer : older + newer; }
};
} // namespace detail
using RangeAddMax = detail::RangeExtremum<true, false>;
using RangeAddMin = detail::RangeExtremum<false, false>;
using RangeAssignMax = detail::RangeExtremum<true, true>;
using RangeAssignMin = detail::RangeExtremum<false, true>;
template <int Mod = 998244353> struct RangeAffineSum {
    static_assert(Mod > 0);
    using S = long long;
    static S normalize(S x) {
        x %= Mod;
        return x < 0 ? x + Mod : x;
    }
    struct F {
        S mul, add;
        F(S a, S b) : mul(normalize(a)), add(normalize(b)) {}
    };
    static S identity() { return 0; }
    static S merge(S a, S b) { return (a + b) % Mod; }
    static S apply(F f, S x, int len) { return (f.mul * x + f.add * len) % Mod; }
    static F compose(F f, F g) { return {f.mul * g.mul, f.mul * g.add + f.add}; }
};
} // namespace cp
#endif
