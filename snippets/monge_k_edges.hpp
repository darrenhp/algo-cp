#ifndef CP_DP_ALIENS_HPP
#define CP_DP_ALIENS_HPP
#include <cassert>
#include <utility>

namespace cp {
// F is integer discrete convex on consecutive counts, k feasible.
// solve(p) = {min_x F(x)+p*x, smallest minimizing x}.
// [lo,hi] contains a supporting penalty at k and solve(hi).second <= k.
template <class Solve>
auto aliens_search(int k, long long lo, long long hi, Solve &&solve) {
    assert(lo <= hi);
    auto best = solve(hi);
    assert(best.second <= k);
    while (lo < hi) {
        long long mid = lo + (__int128(hi) - lo) / 2;
        auto cur = solve(mid);
        if (cur.second <= k) hi = mid, best = cur;
        else lo = mid + 1;
    }
    using T = decltype(best.first - lo * k);
    return std::make_pair(T(best.first - __int128(lo) * k), lo); // {F(k), supporting penalty}
}

template <class Solve>
long long aliens(int k, long long lo, long long hi, Solve &&solve) {
    return aliens_search(k, lo, hi, solve).first;
}
} // namespace cp
#endif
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
#ifndef CP_DP_MONGE_K_EDGES_HPP
#define CP_DP_MONGE_K_EDGES_HPP
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

namespace cp {
// Exactly k edges from 0 to n in a complete integer Monge DAG.
// [lo,hi] must contain a supporting penalty. Costs and penalized DP fit long long.
// O(n log(hi-lo+2)) time, O(n) space, including optional reconstruction.
template <class Cost>
long long monge_k_edges(int n, int k, Cost &&cost, long long lo, long long hi,
                        std::vector<int> *cuts = nullptr) {
    assert(1 <= k && k <= n);
    std::vector<std::pair<long long, int>> dp(n + 1);
    std::vector<int> parent;
    auto solve = [&](long long p, int sign = 1) {
        auto value = [&](int j, int i) {
            auto w = __int128(dp[j].first) + cost(j, i) + p;
            return std::make_pair(static_cast<long long>(w), dp[j].second + sign);
        };
        larsch(n, value, [&](int i, int j) {
            dp[i] = value(j, i);
            if (!parent.empty()) parent[i] = j;
        });
        return dp[n];
    };
    auto result = aliens_search(k, lo, hi, solve);
    if (!cuts) return result.first;
    parent.resize(n + 1);
    auto path = [&](int sign) {
        solve(result.second, sign);
        std::vector<int> v{n};
        while (v.back()) v.push_back(parent[v.back()]);
        std::reverse(v.begin(), v.end());
        return v;
    };
    // A and B are penalized optima with the fewest and most edges.
    // Swap tails where B's edge nests in A's. Monge keeps both paths optimal.
    auto a = path(1);
    if (int(a.size()) != k + 1) {
        auto b = path(-1);
        int d = int(b.size()) - 1 - k, i = 0;
        assert(d >= 0 && int(a.size()) <= k);
        while (a[i + 1] < b[i + d + 1]) ++i;
        a.resize(i + 1);
        a.insert(a.end(), b.begin() + i + d + 1, b.end());
    }
    *cuts = std::move(a);
    return result.first;
}
} // namespace cp
#endif
