

#include <bit>
#include <cassert>
#include <limits>
#include <string>
#include <type_traits>

namespace cp {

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
        int d = std::countr_zero(frac);
        return from_parts(integ, frac ^ (Uint(1) << (d - 1)));
    }

    DyadicRational left_child() const noexcept {
        if (frac == 0) {
            if (integ <= 0) return DyadicRational(integ - 1);
            return from_parts(integ - 1, Uint(1) << (FracLen - 1));
        }
        int d = std::countr_zero(frac);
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
        int k = (std::numeric_limits<Uint>::digits - 1) - std::countl_zero(static_cast<Uint>(fl ^ fr));
        fr &= ~((Uint(1) << k) - 1);
        return from_parts(l.integ, fr);
    }
};

} // namespace cp

#include <algorithm>
#include <map>
#include <ranges>
#include <string>
#include <utility>
#include <vector>

namespace cp {

// Partisan game values of the form (a + *b), where a is a DyadicRational and *b is a nimber.
// Covers all-small / number-plus-star games (e.g., Hackenbush, Push, Cherries).
struct NumberAndStar {
    using D = DyadicRational<long long>;
    D a;
    int b;

    constexpr NumberAndStar(D a_ = 0, int b_ = 0) noexcept : a(a_), b(b_) {}

    NumberAndStar &operator+=(const NumberAndStar &rhs) noexcept {
        a += rhs.a;
        b ^= rhs.b;
        return *this;
    }
    NumberAndStar &operator-=(const NumberAndStar &rhs) noexcept {
        a -= rhs.a;
        b ^= rhs.b;
        return *this;
    }
    NumberAndStar operator+(const NumberAndStar &rhs) const noexcept { return NumberAndStar(*this) += rhs; }
    NumberAndStar operator-(const NumberAndStar &rhs) const noexcept { return NumberAndStar(*this) -= rhs; }
    NumberAndStar operator-() const noexcept { return NumberAndStar(-a, b); }
    bool operator==(const NumberAndStar &rhs) const noexcept { return a == rhs.a && b == rhs.b; }

    // Outcome class under normal play:
    // returns {left_wins_when_left_starts, right_wins_when_right_starts}
    std::pair<bool, bool> outcome() const noexcept {
        if (a > D(0)) return {true, false};  // Class L (Left wins regardless of turn)
        if (a < D(0)) return {false, true};  // Class R (Right wins regardless of turn)
        if (b == 0) return {false, false};   // Class P (Second player wins)
        return {true, true};                 // Class N (First player wins)
    }

    std::string to_string() const {
        if (b == 0) return a.to_string();
        if (a == D(0)) return "*" + std::to_string(b);
        return a.to_string() + " + *" + std::to_string(b);
    }

    static std::pair<bool, NumberAndStar> from_options(
        const std::vector<NumberAndStar> &left_ops,
        const std::vector<NumberAndStar> &right_ops) {
        D xl = D::neg_inf(), xr = D::inf();
        std::vector<int> lb, rb;
        for (const auto &t : left_ops) {
            if (t.a > xl) {
                xl = t.a;
                lb.clear();
            }
            if (t.a == xl) lb.push_back(t.b);
        }
        for (const auto &t : right_ops) {
            if (t.a < xr) {
                xr = t.a;
                rb.clear();
            }
            if (t.a == xr) rb.push_back(t.b);
        }

        auto mex = [](std::vector<int> &v) {
            std::ranges::sort(v);
            v.erase(std::ranges::unique(v).begin(), v.end());
            int m = 0;
            for (int x : v) {
                if (x == m) ++m;
                else if (x > m) break;
            }
            return m;
        };

        int lm = mex(lb), rm = mex(rb);
        if (xl < xr) return {true, NumberAndStar(D::simplest(xl, xr, lm == 0, rm == 0), 0)};
        if (xl == xr && lm == rm) return {true, NumberAndStar(xl, lm)};
        return {false, NumberAndStar(0, 0)};
    }
};

template <class State, class GetOptions>
std::map<State, NumberAndStar> solve_partizan_game(
    const std::vector<State> &states, GetOptions get_options) {
    std::map<State, NumberAndStar> mp;
    bool ok = true;

    auto dfs = [&](this auto &&self, const State &s) -> NumberAndStar {
        if (!ok) return {};
        if (auto it = mp.find(s); it != mp.end()) return it->second;
        auto [l_states, r_states] = get_options(s);
        auto l_vals = l_states | std::views::transform([&](const State &t) { return self(t); })
                               | std::ranges::to<std::vector>();
        auto r_vals = r_states | std::views::transform([&](const State &t) { return self(t); })
                               | std::ranges::to<std::vector>();
        auto [valid, val] = NumberAndStar::from_options(l_vals, r_vals);
        if (!ok || !valid) {
            ok = false;
            return {};
        }
        return mp[s] = val;
    };

    for (const auto &s : states) dfs(s);
    if (!ok) mp.clear();
    return mp;
}

} // namespace cp
