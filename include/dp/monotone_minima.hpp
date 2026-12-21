#ifndef CP_DP_MONOTONE_MINIMA_HPP
#define CP_DP_MONOTONE_MINIMA_HPP
#include <cassert>
#include <optional>
#include <type_traits>
#include <vector>

// 分治优化与决策单调性 · kn log n
// 分成 k 个非空段，上一层完全已知。
// 行、列下标均从 0 开始。
namespace cp {
template <class Better>
std::vector<int> monotone_argmin(int rows, int cols, Better &&better) {
    assert(cols > 0 || !rows);
    std::vector<int> opt(rows);
    auto solve = [&](auto &self, int l, int r, int a, int b) -> void {
        if (l >= r) return;
        int i = l + (r - l) / 2, j = a;
        for (int k = a + 1; k <= b; ++k)
            if (better(i, k, j)) j = k;
        opt[i] = j;
        self(self, l, i, a, j);
        self(self, i + 1, r, j, b);
    };
    solve(solve, 0, rows, 0, cols - 1);
    return opt;
}

template <class Cost>
std::vector<int> monotone_minima(int rows, int cols, Cost &&cost) {
    std::optional<std::decay_t<decltype(cost(0, 0))>> best;
    int row = -1;
    return monotone_argmin(rows, cols, [&](int i, int x, int y) {
        if (row != i) row = i, best.emplace(cost(i, y));
        auto v = cost(i, x);
        if (!(v < *best)) return false;
        best.emplace(v);
        return true;
    });
}
}
#endif
