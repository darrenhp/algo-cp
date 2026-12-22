#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <vector>
#include <utility>

// 经过指定点集的最短简单路径 · O(n·2ⁿ) 时间，O(2ⁿ) 空间
// 顶点从 0 开始，1 ≤ n ≤ 24。输入无权无向简单图。s=t 时求至少三条边的简单环并重复起点。无解返回空。适合小图，复杂度取决于总点数。
namespace cp {
inline std::vector<int> required_path(int n, const std::vector<std::pair<int, int>> &edges, int s, int t,
                                      const std::vector<int> &need) {
    assert(1 <= n && n <= 24 && 0 <= s && s < n && 0 <= t && t < n);
    std::vector<unsigned> g(n);
    for (auto [a, b] : edges) {
        g[a] |= 1u << b;
        g[b] |= 1u << a;
    }
    unsigned start = 1u << s, all = start | (1u << t), best = 0, last = 0;
    for (int v : need)
        all |= 1u << v;
    std::vector<unsigned> end(1u << n);
    end[start] = start;
    for (unsigned mask = start; mask < end.size(); ++mask) {
        if (!(mask & start) || (best && std::popcount(mask) >= std::popcount(best)))
            continue;
        for (unsigned x = mask ^ start; x; x &= x - 1) {
            unsigned bit = x & -x;
            if (end[mask ^ bit] & g[std::countr_zero(bit)])
                end[mask] |= bit;
        }
        if ((mask & all) != all)
            continue;
        auto can = end[mask] & (s == t ? g[s] : 1u << t);
        if (!can || (s == t && std::popcount(mask) < 3))
            continue;
        best = mask;
        last = std::countr_zero(can);
    }
    if (!best)
        return {};
    std::vector<int> ans;
    if (s == t)
        ans.push_back(s);
    while (best != start) {
        ans.push_back(last);
        best ^= 1u << last;
        last = std::countr_zero(end[best] & g[last]);
    }
    ans.push_back(s);
    std::ranges::reverse(ans);
    return ans;
}
} // namespace cp
