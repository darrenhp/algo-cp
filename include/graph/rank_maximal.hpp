#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <compare>
#include <tuple>
#include <vector>
#include "matching/linear_sum_assignment.hpp"

// 按偏好等级最大化匹配 · O(R n²(m+n))
// 左侧 n 人右侧 m 人，编号从 0 开始。输入每条边为 (左,右,等级)，等级 [0,R)，0 最优。返回左侧配偶，未匹配为 −1。
namespace cp {
namespace detail {
template <int R> struct PreferenceCost {
    std::array<long long, R> a{};
    PreferenceCost(int x = 0) { assert(x == 0); }
    auto operator<=>(const PreferenceCost &) const = default;
    PreferenceCost &operator+=(const PreferenceCost &b) {
        for (int i = 0; i < R; ++i)
            a[i] += b.a[i];
        return *this;
    }
    PreferenceCost &operator-=(const PreferenceCost &b) {
        for (int i = 0; i < R; ++i)
            a[i] -= b.a[i];
        return *this;
    }
    friend PreferenceCost operator+(PreferenceCost a, const PreferenceCost &b) { return a += b; }
    friend PreferenceCost operator-(PreferenceCost a, const PreferenceCost &b) { return a -= b; }
};
} // namespace detail
template <int R>
std::vector<int> rank_maximal(int n, int m, const std::vector<std::tuple<int, int, int>> &edges) {
    static_assert(R > 0);
    using C = detail::PreferenceCost<R>;
    std::vector<std::vector<int>> a(n, std::vector<int>(m, R));
    for (auto [u, v, k] : edges) {
        assert(0 <= k && k < R);
        auto &x = a.at(u).at(v);
        x = std::min(x, k);
    }
    auto cost = [&](int i, int j) {
        C c;
        if (j < m && a[i][j] < R)
            c.a[a[i][j]] = -1;
        return c;
    };
    auto p = linear_sum_assignment::detail::minimize<C>(n, m + n + 1, cost).mate;
    for (int i = 0; i < n; ++i)
        if (p[i] >= m || a[i][p[i]] == R)
            p[i] = -1;
    return p;
}
} // namespace cp
