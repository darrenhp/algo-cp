#pragma once
#include <algorithm>
// 仿射截断与双向调整费用 · 合并 O(1)
// op(f,g) 先 f 后 g，截断区间两端包含。有限参数、中间值和累计费用绝对值须小于 2¹¹⁰。费用版先截断再平移，平移不计费用。
namespace cp {
struct AffineClampMonoid {
    using I = __int128;
    static constexpr I inf = I(1) << 110;
    struct S {
        I a = 1, b = 0, lo = -inf, hi = inf;
        I operator()(I x) const {
            if (!a)
                return std::clamp(b, lo, hi);
            if (x == inf || x == -inf)
                return (x > 0) == (a > 0) ? hi : lo;
            return std::clamp(a * x + b, lo, hi);
        }
    };
    static S e() { return {}; }
    static S op(S f, S g) {
        I x = g(f.lo), y = g(f.hi);
        return {g.a * f.a, g.a * f.b + g.b, std::min(x, y), std::max(x, y)};
    }
};
struct ClampCostMonoid {
    using I = __int128;
    static constexpr I inf = I(1) << 110;
    struct Result {
        I value, up, down;
    };
    struct S {
        I lo = -inf, hi = inf, shift = 0, up = 0, down = 0;
        Result operator()(I x) const {
            return {std::clamp(x, lo, hi) + shift, up + std::max<I>(0, lo - x),
                    down + std::max<I>(0, x - hi)};
        }
    };
    static S e() { return {}; }
    static S op(S f, S g) {
        // 将第二次的拐点移回输入轴。两区间不交时，间隙成为固定费用。
        I l = g.lo == -inf ? -inf : g.lo - f.shift, r = g.hi == inf ? inf : g.hi - f.shift;
        I a = std::clamp(l, f.lo, f.hi), b = std::clamp(r, f.lo, f.hi);
        return {a, b, f.shift + g.shift + std::max<I>(0, l - f.hi) - std::max<I>(0, f.lo - r),
                f.up + g.up + std::max<I>(0, l - f.hi), f.down + g.down + std::max<I>(0, f.lo - r)};
    }
};
} // namespace cp
