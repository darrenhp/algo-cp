#pragma once
#include <algorithm>
#include <array>
#include <numeric>
#include <tuple>
#include <utility>
#include <vector>
#include "../fenwick.hpp"

// 二维系数离线查询 · O((n+q)(log(n+q)+AB log(n+2)))
// A、B 为正整数，域中 1 到 max(A,B)-1 必须可逆。指数允许为负，两个坐标均含右端点。按输入顺序返回。
namespace cp {
template <int A, int B, class M>
std::vector<M> coefficient_query_2d(const std::vector<std::tuple<long long, long long, M>> &points,
                                    const std::vector<std::pair<long long, long long>> &queries) {
    static_assert(A > 0 && B > 0);
    using V = std::array<M, A * B>;
    constexpr auto add = [](V a, const V &b) {
        for (int i = 0; i < A * B; ++i)
            a[i] += b[i];
        return a;
    };
    std::vector<long long> ys;
    std::vector<std::tuple<long long, int, int>> events;
    for (int i = 0; i < int(points.size()); ++i) {
        auto [x, y, c] = points[i];
        ys.push_back(y);
        events.emplace_back(x, 0, i);
    }
    for (int i = 0; i < int(queries.size()); ++i)
        events.emplace_back(queries[i].first, 1, i);
    std::ranges::sort(events);
    std::ranges::sort(ys);
    ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
    FenwickMonoid<V, add, []() { return V{}; }> bit(ys.size());
    std::vector<M> ans(queries.size());
    std::array<M, std::max(A, B)> inv{};
    for (int i = 1; i < int(inv.size()); ++i)
        inv[i] = M(1) / M(i);
    auto weights = [&](M x, M y) {
        V a{};
        M u = 1;
        for (int i = 0; i < A; ++i) {
            if (i)
                u *= (x - M(i - 1)) * inv[i];
            M v = 1;
            for (int j = 0; j < B; ++j) {
                if (j)
                    v *= (y - M(j - 1)) * inv[j];
                a[i * B + j] = u * v;
            }
        }
        return a;
    };
    for (auto [x, type, i] : events)
        if (!type) {
            auto [p, y, c] = points[i];
            auto v = weights(-M(p), -M(y));
            for (auto &t : v)
                t *= c;
            bit.apply(std::lower_bound(ys.begin(), ys.end(), y) - ys.begin(), v);
        } else {
            auto y = queries[i].second;
            auto v = bit.prefix(std::upper_bound(ys.begin(), ys.end(), y) - ys.begin());
            auto w = weights(M(x) + M(A - 1), M(y) + M(B - 1));
            for (int j = 0; j < A * B; ++j)
                ans[i] += w[j] * v[A * B - 1 - j];
        }
    return ans;
}
} // namespace cp
