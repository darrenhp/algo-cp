#pragma once
#include <cassert>
#include <vector>
#include <utility>

// 完全图的路径、环与匹配分解 · O(n²)
// 顶点从 0 开始。walks 偶数阶返回路径，奇数阶返回环且末尾不重复起点。matchings 要求偶数阶，每轮恰好覆盖每个点一次。
namespace cp {
struct CompleteDecomposition {
    static std::vector<std::vector<int>> walks(int n) {
        assert(n >= 1);
        int m = n / 2 * 2;
        std::vector<std::vector<int>> ans;
        for (int i = 0; i < m / 2; ++i) {
            auto &v = ans.emplace_back();
            for (int j = 0; j < m / 2; ++j) {
                v.push_back((i + j) % m);
                v.push_back((i + m - 1 - j) % m);
            }
            if (m < n)
                v.push_back(m);
        }
        return ans;
    }
    static std::vector<std::vector<std::pair<int, int>>> matchings(int n) {
        assert(n >= 2 && n % 2 == 0);
        int m = n - 1;
        std::vector<std::vector<std::pair<int, int>>> ans(m);
        for (int i = 0; i < m; ++i) {
            ans[i].emplace_back(i, m);
            for (int j = 1; j < n / 2; ++j)
                ans[i].emplace_back((i + j) % m, (i + m - j) % m);
        }
        return ans;
    }
    // 偶数阶拆成若干哈密顿环和一组完美匹配。相邻两轮的交替步长为 2，与 n−1 互质。
    static auto cycles_and_matching(int n) {
        auto rounds = matchings(n);
        std::vector<std::vector<int>> cycles;
        for (int i = 0; i + 1 < n - 1; i += 2) {
            std::vector<int> next(n), other(n);
            for (auto [x, y] : rounds[i])
                next[x] = y, next[y] = x;
            for (auto [x, y] : rounds[i + 1])
                other[x] = y, other[y] = x;
            auto &cycle = cycles.emplace_back();
            for (int j = 0, x = n - 1; j < n; ++j) {
                cycle.push_back(x);
                x = (j % 2 ? other : next)[x];
            }
        }
        return std::pair{std::move(cycles), std::move(rounds.back())};
    }
};
} // namespace cp
