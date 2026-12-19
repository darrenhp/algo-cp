#ifndef CPG_REACHABILITY
#define CPG_REACHABILITY
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>
namespace cp::detail {
using ReachQueries = std::vector<std::pair<int, int>>;
// Deduplicate query endpoints. Reverse propagation reads successors, so no reverse graph is needed.
template <class Adj>
std::vector<int> dag_batch(const Adj &g, const std::vector<int> &order,
                           const ReachQueries &queries) {
    int n = order.size(), q = queries.size();
    std::vector<int> rank(n), ans(q), left(n, -1), right(n, -1);
    for (int i = 0; i < n; i++) rank[order[i]] = i;
    int a = 0, b = 0;
    for (int i = 0; i < q; i++) {
        auto [u, v] = queries[i];
        assert(0 <= u && u < n && 0 <= v && v < n);
        if (rank[u] >= rank[v]) {
            ans[i] = u == v;
            continue;
        }
        if (left[u] < 0) left[u] = a++;
        if (right[v] < 0) right[v] = b++;
    }
    bool rev = b < a;
    int k = std::min(a, b);
    if (!k) return ans;
    std::vector<int> head(k, -1), next(q);
    for (int i = 0; i < q; i++) {
        auto [u, v] = queries[i];
        if (rank[u] >= rank[v]) continue;
        int j = rev ? right[v] : left[u];
        next[i] = head[j];
        head[j] = i;
    }
    std::vector<std::uint64_t> bits(n);
    for (int l = 0; l < k; l += 64) {
        int r = std::min(l + 64, k);
        std::fill(bits.begin(), bits.end(), 0);
        for (int j = l; j < r; j++) {
            auto [u, v] = queries[head[j]];
            bits[rev ? v : u] = std::uint64_t(1) << (j - l);
        }
        if (rev) {
            for (int i = n - 1; i >= 0; i--) {
                int u = order[i];
                for (int v : g[u]) bits[u] |= bits[v];
            }
        } else {
            for (int u : order)
                if (bits[u])
                    for (int v : g[u]) bits[v] |= bits[u];
        }
        for (int j = l; j < r; j++)
            for (int i = head[j]; i != -1; i = next[i]) {
                auto [u, v] = queries[i];
                ans[i] = (bits[rev ? u : v] >> (j - l)) & 1;
            }
    }
    return ans;
}
} // namespace cp::detail
#endif
