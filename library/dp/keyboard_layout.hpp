#ifndef CP_DP_KEYBOARD_LAYOUT_HPP
#define CP_DP_KEYBOARD_LAYOUT_HPP
#include <algorithm>
#include <cassert>
#include <string_view>
#include <utility>
#include <vector>

namespace cp {
// Minimum sum of distances of consecutive keystrokes. Contiguous alphabet.
inline std::pair<long long, std::vector<int>> keyboard_layout(std::string_view text, int m,
                                                              char first = 'a') {
    assert(0 <= m && m < 31);
    std::vector<std::vector<int>> w(m, std::vector<int>(m));
    std::vector<int> degree(m);
    for (int i = 1; i < int(text.size()); ++i) {
        int x = text[i - 1] - first, y = text[i] - first;
        assert(0 <= x && x < m && 0 <= y && y < m);
        if (x != y) ++w[x][y], ++w[y][x], ++degree[x], ++degree[y];
    }
    std::vector<int> cut(1 << m), parent(1 << m);
    std::vector<long long> dp(1 << m);
    for (int s = 1; s < (1 << m); ++s) {
        int x = __builtin_ctz(s), rest = s & (s - 1), best = rest;
        cut[s] = cut[rest] + degree[x];
        for (int t = rest; t; t &= t - 1) {
            int y = __builtin_ctz(t), p = s ^ (1 << y);
            cut[s] -= 2 * w[x][y];
            if (dp[p] < dp[best]) best = p;
        }
        dp[s] = dp[best] + cut[s];
        parent[s] = best;
    }
    std::vector<int> order;
    for (int s = (1 << m) - 1; s; s = parent[s]) order.push_back(__builtin_ctz(s ^ parent[s]));
    std::reverse(order.begin(), order.end());
    return {dp.back(), order};
}
} // namespace cp
#endif
