#pragma once
#include <cassert>
#include <limits>
#include <string>
#include <type_traits>

namespace cpgame {

// Dyadic Rational: x = integ + frac / 2^FracLen
// Adapted in hitonanode / AtCoder Library style with O(1) bit-based simplest surreal number {l | r}
template <class Int = long long, class Uint = unsigned long long>
struct DyadicRational {
    static_assert(std::is_signed_v<Int>, "Int must be signed");
    static_assert(std::is_unsigned_v<Uint>, "Uint must be unsigned");

    Int integ;
    Uint frac;

    static constexpr int FracLen = std::numeric_limits<Uint>::digits - 1;
    static constexpr Uint denom = Uint(1) << FracLen;

    constexpr DyadicRational(Int x = 0) noexcept : integ(x), frac(0) {}

    static constexpr DyadicRational from_parts(Int i, Uint f) noexcept {
        DyadicRational res(i);
        res.frac = f;
        return res;
    }

    static constexpr DyadicRational inf() noexcept {
        return DyadicRational(std::numeric_limits<Int>::max() / 4);
    }
    static constexpr DyadicRational neg_inf() noexcept {
        return DyadicRational(std::numeric_limits<Int>::min() / 4);
    }

    double to_double() const noexcept { return static_cast<double>(integ) + static_cast<double>(frac) / denom; }

    std::string to_string() const {
        if (frac == 0) return std::to_string(integ);
        int tz = 0;
        Uint f = frac;
        while ((f & 1) == 0) {
            f >>= 1;
            ++tz;
        }
        int p = FracLen - tz;
        // Exact numerator: integ * 2^p + f
        if (p < 62) {
            long long num = static_cast<long long>(integ) * (1LL << p) + static_cast<long long>(f);
            return std::to_string(num) + "/" + std::to_string(1LL << p);
        }
        return std::to_string(to_double());
    }

    constexpr bool operator==(const DyadicRational &r) const noexcept { return integ == r.integ && frac == r.frac; }
    constexpr bool operator!=(const DyadicRational &r) const noexcept { return !(*this == r); }
    constexpr bool operator<(const DyadicRational &r) const noexcept {
        return integ != r.integ ? integ < r.integ : frac < r.frac;
    }
    constexpr bool operator<=(const DyadicRational &r) const noexcept { return (*this < r) || (*this == r); }
    constexpr bool operator>(const DyadicRational &r) const noexcept { return r < *this; }
    constexpr bool operator>=(const DyadicRational &r) const noexcept { return r <= *this; }

    constexpr DyadicRational operator+(const DyadicRational &r) const noexcept {
        Int i = integ + r.integ;
        Uint f = frac + r.frac;
        if (f >= denom) {
            ++i;
            f -= denom;
        }
        return from_parts(i, f);
    }

    constexpr DyadicRational operator-(const DyadicRational &r) const noexcept {
        Int i = integ - r.integ;
        Uint f = frac - r.frac;
        if (frac < r.frac) {
            --i;
            f += denom;
        }
        return from_parts(i, f);
    }

    constexpr DyadicRational operator-() const noexcept { return DyadicRational(0) - *this; }
    constexpr DyadicRational &operator+=(const DyadicRational &r) noexcept { return *this = *this + r; }
    constexpr DyadicRational &operator-=(const DyadicRational &r) noexcept { return *this = *this - r; }

    DyadicRational right_child() const noexcept {
        if (frac == 0) {
            if (integ >= 0) return DyadicRational(integ + 1);
            return from_parts(integ, Uint(1) << (FracLen - 1));
        }
        int d = __builtin_ctzll(static_cast<unsigned long long>(frac));
        return from_parts(integ, frac ^ (Uint(1) << (d - 1)));
    }

    DyadicRational left_child() const noexcept {
        if (frac == 0) {
            if (integ <= 0) return DyadicRational(integ - 1);
            return from_parts(integ - 1, Uint(1) << (FracLen - 1));
        }
        int d = __builtin_ctzll(static_cast<unsigned long long>(frac));
        return from_parts(integ, frac ^ (Uint(3) << (d - 1)));
    }

    // Conway's Simplicity Rule: simplest surreal number strictly between l and r (l < r)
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

        // Both l and r lie in [l.integ, l.integ + 1]
        Uint fl = l.frac + 1;
        Uint fr = (r.frac == 0 ? denom - 1 : r.frac - 1);
        if (fl == fr) return from_parts(l.integ, fl);
        int k = 63 - __builtin_clzll(static_cast<unsigned long long>(fl ^ fr));
        fr &= ~((Uint(1) << k) - 1);
        return from_parts(l.integ, fr);
    }
};

} // namespace cpgame
