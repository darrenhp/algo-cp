#ifndef CP_DP_MONOTONE_MINIMA_HPP
#define CP_DP_MONOTONE_MINIMA_HPP
#include <cassert>
#include <optional>
#include <type_traits>
#include <vector>

namespace cp {
// Leftmost row minima must be nondecreasing. All indices start at zero.
// better(i,x,y) compares column x against y, always with x > y.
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

// Cache the winning value so a moving interval visits each column only once per row.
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
} // namespace cp
#endif
