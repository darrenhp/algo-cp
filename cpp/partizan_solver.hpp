#pragma once
#include "dyadic_rational.hpp"
#include <algorithm>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace cpgame {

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
            std::sort(v.begin(), v.end());
            v.erase(std::unique(v.begin(), v.end()), v.end());
            int m = 0;
            for (int x : v) {
                if (x == m) ++m;
                else if (x > m) break;
            }
            return m;
        };

        int lm = mex(lb), rm = mex(rb);
        if (xl < xr) {
            return {true, NumberAndStar(D::simplest(xl, xr, lm == 0, rm == 0), 0)};
        }
        if (xl == xr && lm == rm) {
            return {true, NumberAndStar(xl, lm)};
        }
        return {false, NumberAndStar(0, 0)};
    }
};

template <class State, class GetOptions>
std::map<State, NumberAndStar> solve_partizan_game(
    const std::vector<State> &states, GetOptions get_options) {
    std::map<State, NumberAndStar> mp;
    bool ok = true;

    auto dfs = [&](auto &self, const State &s) -> NumberAndStar {
        if (!ok) return {};
        if (auto it = mp.find(s); it != mp.end()) return it->second;
        auto [l_states, r_states] = get_options(s);
        std::vector<NumberAndStar> l_vals, r_vals;
        l_vals.reserve(l_states.size());
        r_vals.reserve(r_states.size());
        for (const auto &t : l_states) l_vals.push_back(self(self, t));
        for (const auto &t : r_states) r_vals.push_back(self(self, t));
        auto [valid, val] = NumberAndStar::from_options(l_vals, r_vals);
        if (!ok || !valid) {
            ok = false;
            return {};
        }
        return mp[s] = val;
    };

    for (const auto &s : states) dfs(dfs, s);
    if (!ok) mp.clear();
    return mp;
}

} // namespace cpgame
