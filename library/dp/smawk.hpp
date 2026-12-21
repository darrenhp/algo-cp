#ifndef CP_DP_SMAWK_HPP
#define CP_DP_SMAWK_HPP
#include <cassert>
#include <numeric>
#include <vector>

namespace cp {
// Every submatrix must have nondecreasing leftmost row minima.
// better(i,x,y) compares column x against y, always with x > y.
template <class Better>
std::vector<int> smawk_argmin(int n, int m, Better &&better) {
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
                if (!better(i, j, s.back())) break;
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
                if (better(i, s[p], j)) j = s[p];
            }
            ans[i] = j;
        }
    };
    solve(solve, rows, cols);
    return ans;
}

template <class Cost>
std::vector<int> smawk(int n, int m, Cost &&cost) {
    return smawk_argmin(n, m, [&](int i, int x, int y) { return cost(i, x) < cost(i, y); });
}
} // namespace cp
#endif
