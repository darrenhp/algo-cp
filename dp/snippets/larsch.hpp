#ifndef CP_DP_LARSCH_HPP
#define CP_DP_LARSCH_HPP
#include <numeric>
#include <vector>

namespace cp {
// For i=1..n, minimize value(j,i) over 0 <= j < i, then commit(i,j).
// Leftmost ties. The triangular matrix must be totally monotone.
// Column j is queried only after commit(j,...); column 0 starts ready.
template <class Value, class Commit>
void larsch(int n, Value &&value, Commit &&commit) {
    struct Level {
        int size, bound = 0;
        std::vector<int> col, parent;
    };
    std::vector<Level> levels;
    for (int m = n; m; m /= 2) levels.push_back({m, 0, {}, {}});
    if (!n) return;
    auto &root = levels[0].col;
    root.resize(n);
    std::iota(root.begin(), root.end(), 0);
    // At depth d, local row r represents endpoint (r+1)*2^d.
    auto query = [&](auto &self, int d, int r) -> int {
        auto &s = levels[d];
        auto better = [&](int x, int y, int row) {
            int i = (row + 1) << d;
            return value(x, i) < value(y, i);
        };
        int j = s.bound;
        if (r & 1) return better(s.col[r], s.col[j], r) ? r : j;
        int end = r;
        if (r + 1 < s.size) {
            auto &t = levels[d + 1];
            // Odd rows see two new columns per step. Freeze answered positions.
            for (int k = r ? r - 1 : 0; k <= r; ++k) {
                while (int(t.col.size()) > r / 2 &&
                       better(s.col[k], t.col.back(), 2 * int(t.col.size()) - 1)) {
                    t.col.pop_back();
                    t.parent.pop_back();
                }
                if (int(t.col.size()) < t.size) {
                    t.col.push_back(s.col[k]);
                    t.parent.push_back(k);
                }
            }
            int idx = self(self, d + 1, r / 2);
            s.bound = end = t.parent[idx];
        }
        for (int k = j + 1; k <= end; ++k)
            if (better(s.col[k], s.col[j], r)) j = k;
        return j;
    };
    for (int i = 1; i <= n; ++i) commit(i, query(query, 0, i - 1));
}

// dp[0]=0. Optionally export the predecessor at each endpoint.
template <class T, class Cost>
std::vector<T> larsch_dp(int n, Cost &&cost, std::vector<int> *parent = nullptr) {
    std::vector<T> dp(n + 1);
    if (parent) parent->assign(n + 1, -1);
    auto value = [&](int j, int i) { return dp[j] + cost(j, i); };
    larsch(n, value, [&](int i, int j) {
        dp[i] = value(j, i);
        if (parent) (*parent)[i] = j;
    });
    return dp;
}
} // namespace cp
#endif
