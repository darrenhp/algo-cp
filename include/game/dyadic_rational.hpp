#pragma once
#include <bit>
#include <cassert>
#include <limits>
#include <string>
#include <type_traits>

// 二进有理数。用整数分子和二的幂表示分母，处理超实数博弈的左右界。
namespace cp {

template <class Int = long long, class Uint = unsigned long long>
struct DyadicRational {
    static_assert(std::is_signed_v<Int>, "Int must be signed");
    static_assert(std::is_unsigned_v<Uint>, "Uint must be unsigned");

    Int integ;
    Uint frac;

    static constexpr int FracLen = std::numeric_limits<Uint>::digits - 1;
    static constexpr Uint denom = Uint(1) << FracLen;

    // 从整数建立精确博弈值，默认取零。
    constexpr DyadicRational(Int x = 0) noexcept : integ(x), frac(0) {}

    // 从整数部分 i 和小数分子 f 构造 i+f/denom，要求 0≤f<denom。
    static constexpr DyadicRational from_parts(Int i, Uint f) noexcept {
        DyadicRational res(i);
        res.frac = f;
        return res;
    }

    // 给没有右侧选项的局面提供有限的上界哨兵。
    static constexpr DyadicRational inf() noexcept {
        return DyadicRational(std::numeric_limits<Int>::max() / 4);
    }
    // 给没有左侧选项的局面提供有限的下界哨兵。
    static constexpr DyadicRational neg_inf() noexcept {
        return DyadicRational(std::numeric_limits<Int>::min() / 4);
    }

    // 转成浮点近似值供展示，精确比较应直接用原类型。
    double to_double() const noexcept { return static_cast<double>(integ) + static_cast<double>(frac) / denom; }

    // 优先输出整数或约分后的分数，分母指数过大时改用浮点近似。
    std::string to_string() const {
        if (frac == 0) return std::to_string(integ);
        int tz = 0;
        Uint f = frac;
        while ((f & 1) == 0) {
            f >>= 1;
            ++tz;
        }
        int p = FracLen - tz;
        if (p < 62) {
            long long num = static_cast<long long>(integ) * (1LL << p) + static_cast<long long>(f);
            return std::to_string(num) + "/" + std::to_string(1LL << p);
        }
        return std::to_string(to_double());
    }

    // 比较两个规范化的二进有理数是否相等。
    constexpr bool operator==(const DyadicRational &r) const noexcept { return integ == r.integ && frac == r.frac; }
    // 判断两个博弈值是否不同。
    constexpr bool operator!=(const DyadicRational &r) const noexcept { return !(*this == r); }
    // 先比较整数部分，再比较小数部分，判断当前值是否更小。
    constexpr bool operator<(const DyadicRational &r) const noexcept {
        return integ != r.integ ? integ < r.integ : frac < r.frac;
    }
    // 判断当前值是否不超过右侧界限。
    constexpr bool operator<=(const DyadicRational &r) const noexcept { return (*this < r) || (*this == r); }
    // 判断当前值是否严格大于给定界限。
    constexpr bool operator>(const DyadicRational &r) const noexcept { return r < *this; }
    // 判断当前值是否达到给定下界。
    constexpr bool operator>=(const DyadicRational &r) const noexcept { return r <= *this; }

    // 求两个博弈值之和，小数部分凑满一个单位时向整数部分进位。
    constexpr DyadicRational operator+(const DyadicRational &r) const noexcept {
        Int i = integ + r.integ;
        Uint f = frac + r.frac;
        if (f >= denom) {
            ++i;
            f -= denom;
        }
        return from_parts(i, f);
    }

    // 求两个博弈值之差，小数部分不足时向整数部分借位。
    constexpr DyadicRational operator-(const DyadicRational &r) const noexcept {
        Int i = integ - r.integ;
        Uint f = frac - r.frac;
        if (frac < r.frac) {
            --i;
            f += denom;
        }
        return from_parts(i, f);
    }

    // 求相反数，表示左右玩家互换后的数值。
    constexpr DyadicRational operator-() const noexcept { return DyadicRational(0) - *this; }
    // 把另一个子局面的数值累加到当前值。
    constexpr DyadicRational &operator+=(const DyadicRational &r) noexcept { return *this = *this + r; }
    // 从当前总值中扣去一个子局面的数值。
    constexpr DyadicRational &operator-=(const DyadicRational &r) noexcept { return *this = *this - r; }

    // 求超实数生成树中更大的直接子节点，小数部分需留有一位精度。
    DyadicRational right_child() const noexcept {
        if (frac == 0) {
            if (integ >= 0) return DyadicRational(integ + 1);
            return from_parts(integ, Uint(1) << (FracLen - 1));
        }
        int d = std::countr_zero(frac);
        return from_parts(integ, frac ^ (Uint(1) << (d - 1)));
    }

    // 求超实数生成树中更小的直接子节点，小数部分需留有一位精度。
    DyadicRational left_child() const noexcept {
        if (frac == 0) {
            if (integ <= 0) return DyadicRational(integ - 1);
            return from_parts(integ - 1, Uint(1) << (FracLen - 1));
        }
        int d = std::countr_zero(frac);
        return from_parts(integ, frac ^ (Uint(3) << (d - 1)));
    }

    // 求左右界之间最简单的可表示二进有理数。默认取开区间 (l,r)，两个标志分别允许取左右端点。
    static DyadicRational simplest(DyadicRational l, DyadicRational r,
                                   bool include_l = false, bool include_r = false) {
        if (include_l && l != neg_inf()) l = l - from_parts(0, 2);
        if (include_r && r != inf()) r = r + from_parts(0, 2);
        assert(l < r);
        if (r.integ < 0) return -simplest(-r, -l);

        Int lo = l.integ + 1;
        Int hi = (r.frac == 0 ? r.integ - 1 : r.integ);
        if (lo <= 0 && 0 <= hi) return DyadicRational(0);
        if (lo <= hi && 0 <= lo) return DyadicRational(lo);
        if (lo <= hi && hi <= 0) return DyadicRational(hi);

        Uint fl = l.frac + 1;
        Uint fr = (r.frac == 0 ? denom - 1 : r.frac - 1);
        if (fl == fr) return from_parts(l.integ, fl);
        int k = (std::numeric_limits<Uint>::digits - 1) - std::countl_zero(static_cast<Uint>(fl ^ fr));
        fr &= ~((Uint(1) << k) - 1);
        return from_parts(l.integ, fr);
    }
};

}
