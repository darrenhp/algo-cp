#pragma once
#include "dyadic_rational.hpp"
#include <algorithm>
#include <map>
#include <ranges>
#include <string>
#include <utility>
#include <vector>

// 非对称博弈求解。分别枚举左右玩家可走的后继。
namespace cp {

struct NumberAndStar {
    using D = DyadicRational<long long>;
    D a;
    int b;

    // 用二进有理数 a 和尼姆数 *b 表示局面 a+*b，默认是零局面。
    constexpr NumberAndStar(D a_ = 0, int b_ = 0) noexcept : a(a_), b(b_) {}

    // 原地合并独立子局面，数值相加，尼姆部分异或。
    NumberAndStar &operator+=(const NumberAndStar &rhs) noexcept {
        a += rhs.a;
        b ^= rhs.b;
        return *this;
    }
    // 从总局面扣去 rhs，尼姆部分的加法逆元就是自身。
    NumberAndStar &operator-=(const NumberAndStar &rhs) noexcept {
        a -= rhs.a;
        b ^= rhs.b;
        return *this;
    }
    // 求两个独立局面之和，保留两个原操作数。
    NumberAndStar operator+(const NumberAndStar &rhs) const noexcept { return NumberAndStar(*this) += rhs; }
    // 求当前局面与对方局面取负后的组合值。
    NumberAndStar operator-(const NumberAndStar &rhs) const noexcept { return NumberAndStar(*this) -= rhs; }
    // 交换左右玩家，数值取反，尼姆部分不变。
    NumberAndStar operator-() const noexcept { return NumberAndStar(-a, b); }
    // 判断两个局面的数值部分和尼姆部分是否都相同。
    bool operator==(const NumberAndStar &rhs) const noexcept { return a == rhs.a && b == rhs.b; }

    // 返回 {左方先走能否赢, 右方先走能否赢}，两个分量分别假设对应玩家先手。
    std::pair<bool, bool> outcome() const noexcept {
        if (a > D(0)) return {true, false};
        if (a < D(0)) return {false, true};
        if (b == 0) return {false, false};
        return {true, true};
    }

    // 用整数、分数或 a + *b 的形式显示局面，省略为零的分量。
    std::string to_string() const {
        if (b == 0) return a.to_string();
        if (a == D(0)) return "*" + std::to_string(b);
        return a.to_string() + " + *" + std::to_string(b);
    }

    // 根据双方可走的后继尝试求出 a+*b。返回 {是否成功, 局面值}，失败时第二项只是占位。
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

        // 求最优边界上尚未出现的最小非负尼姆值，原地排序去重。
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

// 对无环的非对称游戏求所有可达状态的值。get_options 返回左右后继，有局面无法归约为 a+*b 时返回空表。
template <class State, class GetOptions>
std::map<State, NumberAndStar> solve_partizan_game(
    const std::vector<State> &states, GetOptions get_options) {
    std::map<State, NumberAndStar> mp;
    bool ok = true;

    // 记忆化求当前局面，左右后继都能归约后才记录结果。
    auto dfs = [&](this auto &&self, const State &s) -> NumberAndStar {
        if (!ok) return {};
        if (auto it = mp.find(s); it != mp.end()) return it->second;
        auto [l_states, r_states] = get_options(s);
        // 收集左方可选后继的博弈值。
        auto l_vals = l_states | std::views::transform([&](const State &t) { return self(t); })
                               | std::ranges::to<std::vector>();
        // 收集右方可选后继的博弈值。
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

}
