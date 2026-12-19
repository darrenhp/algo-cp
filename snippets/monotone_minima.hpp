#pragma once
#include <cassert>
#include <vector>

namespace cp {
// Leftmost row minima must be nondecreasing. All indices start at zero.
template <class Cost>
std::vector<int> monotone_minima(int rows, int cols, Cost cost) {
    assert(cols > 0 || !rows);
    std::vector<int> opt(rows);
    auto solve = [&](auto &self, int l, int r, int a, int b) -> void {
        if (l >= r) return;
        int i = (l + r) / 2, j = a;
        auto best = cost(i, a);
        for (int k = a + 1; k <= b; ++k) {
            auto x = cost(i, k);
            if (x < best) best = x, j = k;
        }
        opt[i] = j;
        self(self, l, i, a, j);
        self(self, i + 1, r, j, b);
    };
    solve(solve, 0, rows, 0, cols - 1);
    return opt;
}
} // namespace cp
