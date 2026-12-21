#ifndef CP_DP_TERMINAL_CUT_HPP
#define CP_DP_TERMINAL_CUT_HPP
#include <algorithm>
#include <cassert>
#include <vector>

namespace cp {
// Separate all marked vertices. Delete unmarked vertices and/or edges.
// parent[0]=-1, parent[i]<i. edge[i] prices (parent[i],i).
// Negative prices forbid deletion. O(n). Return -1 if impossible.
// Finite total costs must fit a signed long long.
inline long long terminal_cut(const std::vector<int> &parent, const std::vector<int> &marked,
                              const std::vector<long long> &vertex, const std::vector<long long> &edge) {
    using W = __int128;
    constexpr W inf = W(1) << 100;
    int n = parent.size();
    assert(parent.size() == marked.size() && vertex.size() == parent.size() &&
           edge.size() == parent.size());
    if (!n) return 0;
    assert(parent[0] == -1);
    // zero/one count the terminals still reachable at a kept root.
    struct State {
        W zero, one, removed;
    };
    std::vector<State> dp(n);
    for (int i = 0; i < n; ++i)
        dp[i] = {marked[i] ? inf : 0, marked[i] ? 0 : inf, marked[i] || vertex[i] < 0 ? inf : vertex[i]};
    for (int i = n - 1; i > 0; --i) {
        assert(0 <= parent[i] && parent[i] < i);
        auto &a = dp[parent[i]], b = dp[i];
        W closed = std::min(b.zero, b.removed), best = std::min(closed, b.one);
        if (edge[i] >= 0) closed = std::min(closed, b.one + edge[i]);
        a.one = std::min({inf, a.one + closed, a.zero + b.one});
        a.zero = std::min(inf, a.zero + closed);
        a.removed = std::min(inf, a.removed + best);
    }
    auto a = dp[0];
    W ans = std::min({a.zero, a.one, a.removed});
    return ans == inf ? -1 : static_cast<long long>(ans);
}
} // namespace cp
#endif
