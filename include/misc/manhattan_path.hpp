#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdlib>
#include <utility>
#include <vector>

// 指定步长的曼哈顿路径 · O(n)
// 步长非负，允许零步和重复经过。返回含起终点的 n+1 个点，无解为空。坐标与步长总和的绝对值均建议不超过 10¹⁸。
namespace cp {
inline std::vector<std::pair<long long, long long>> manhattan_path(std::pair<long long, long long> s,
                                                                   std::pair<long long, long long> t,
                                                                   const std::vector<long long> &d) {
    using I = long long;
    using P = std::pair<I, I>;
    int n = d.size();
    std::vector<I> lo(n + 1), hi(n + 1);
    for (int i = n - 1; i >= 0; --i) {
        assert(d[i] >= 0);
        hi[i] = hi[i + 1] + d[i];
        lo[i] = std::max({hi[i] % 2, lo[i + 1] - d[i], d[i] - hi[i + 1]});
    }
    auto dist = [&](P a) { return std::abs(a.first - t.first) + std::abs(a.second - t.second); };
    I r = dist(s);
    if (r < lo[0] || r > hi[0] || (hi[0] - r) % 2)
        return {};
    std::vector<P> path{s};
    auto square = [](P p, I radius) {
        auto [x, y] = p;
        I u = x + y, v = x - y;
        std::array<std::array<I, 4>, 4> e;
        for (int j = 0; j < 4; ++j) {
            auto &z = e[j];
            z = {u - radius, v - radius, u + radius, v + radius};
            z[j] = z[(j + 2) % 4];
        }
        return e;
    };
    for (int i = 0; i < n; ++i) {
        I next = std::max(lo[i + 1], std::abs(r - d[i]));
        auto a = square(path.back(), d[i]), b = square(t, next);
        bool found = false;
        for (auto x : a)
            for (auto y : b)
                if (!found) {
                    I u = std::max(x[0], y[0]), v = std::max(x[1], y[1]);
                    if (u <= std::min(x[2], y[2]) && v <= std::min(x[3], y[3]) && (u - v) % 2 == 0) {
                        path.emplace_back((u + v) / 2, (u - v) / 2);
                        found = true;
                    }
                }
        if (!found)
            return {};
        r = next;
    }
    return path;
}
} // namespace cp
