#ifndef CP_DP_DIAMETER_CUTS_HPP
#define CP_DP_DIAMETER_CUTS_HPP
#include <algorithm>
#include <cassert>
#include <vector>

namespace cp {
// Count edge subsets of a tree whose components all have diameter <= k.
// Vertices 0..n-1, parent[0]=-1 and 0 <= parent[i] < i. O(n(k+1)).
template <class T> T diameter_cuts(const std::vector<int> &parent, int k) {
    int n = parent.size();
    if (!n) return T(1);
    assert(k >= 0 && parent[0] == -1);
    k = std::min(k, n - 1);
    using V = std::vector<T>;
    std::vector<V> dp(n, V{T(1)});
    auto prefix = [](V a) {
        for (int i = 1; i < int(a.size()); ++i) a[i] += a[i - 1];
        return a;
    };
    auto sum = [](const V &s, int end) { return end < 0 ? T{} : s[std::min(end, int(s.size()) - 1)]; };
    for (int v = n - 1; v > 0; --v) {
        assert(0 <= parent[v] && parent[v] < v);
        auto &a = dp[parent[v]], &b = dp[v];
        auto x = prefix(a), y = prefix(b);
        V c(std::min(k + 1, std::max(int(a.size()), int(b.size()) + 1)));
        for (int h = 0; h < int(c.size()); ++h) {
            if (h < int(a.size())) {
                c[h] += a[h] * y.back();                           // cut the edge
                c[h] += a[h] * sum(y, std::min(h - 1, k - h - 1)); // keep, old side wins ties
            }
            if (h && h <= int(b.size())) c[h] += b[h - 1] * sum(x, std::min(h - 1, k - h));
        }
        a.swap(c);
        V().swap(b);
    }
    return prefix(dp[0]).back();
}
} // namespace cp
#endif
