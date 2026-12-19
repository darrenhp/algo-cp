#pragma once
#include <cassert>
#include <numeric>
#include <vector>

namespace cp {
// Every submatrix must have nondecreasing leftmost row minima.
template <class Cost>
std::vector<int> smawk(int n, int m, Cost cost) {
    assert(m > 0 || !n);
    using V = std::vector<int>;
    V ans(n), rows(n), cols(m);
    std::iota(rows.begin(), rows.end(), 0);
    std::iota(cols.begin(), cols.end(), 0);
    auto solve = [&](auto &self, const V &r, const V &c) -> void {
        if (r.empty()) return;
        V s, odd;
        for (int j : c) {
            while (!s.empty()) {
                int i = r[s.size() - 1];
                if (!(cost(i, j) < cost(i, s.back()))) break;
                s.pop_back();
            }
            if (s.size() < r.size()) s.push_back(j);
        }
        for (int k = 1; k < int(r.size()); k += 2) odd.push_back(r[k]);
        self(self, odd, s);
        int p = 0;
        for (int k = 0; k < int(r.size()); k += 2) {
            int i = r[k], j = s[p];
            int stop = k + 1 < int(r.size()) ? ans[r[k + 1]] : s.back();
            while (s[p] != stop) {
                ++p;
                if (cost(i, s[p]) < cost(i, j)) j = s[p];
            }
            ans[i] = j;
        }
    };
    solve(solve, rows, cols);
    return ans;
}
} // namespace cp
