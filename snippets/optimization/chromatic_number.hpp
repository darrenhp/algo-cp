#ifndef CPG_EI_GRAPH_OTHERS_CHROMATIC_NUMBER_HPP
#define CPG_EI_GRAPH_OTHERS_CHROMATIC_NUMBER_HPP
// Adapted from ei1333/library/graph/others/chromatic-number.hpp (Unlicense)
#include <bit>
#include <cassert>
#include <cstdint>
#include <numeric>
#include <utility>
#include <vector>
namespace cp {
// Exact chromatic number of a simple undirected graph given its adjacency matrix.
template <typename Matrix> int chromatic_number(const Matrix &g) {
    int n = g.size();
    if (!n) return 0;
    assert(n <= 30);
    std::vector<int> adj(n);
    for (int u = 0; u < n; ++u)
        for (int v = 0; v < n; ++v) if (g[u][v]) adj[u] |= 1 << v;

    // Count independent sets of each induced subgraph, including the empty set.
    int total = 1 << n;
    std::vector<int> ind(total), cnt(total + 1);
    ind[0] = 1;
    for (int s = 1; s < total; ++s) {
        int u = std::countr_zero(unsigned(s)), rest = s & (s - 1);
        ind[s] = ind[rest] + ind[rest & ~adj[u]];
    }
    // Group equal bases in the inclusion-exclusion sum for ordered k-covers.
    for (int s = 0; s < total; ++s) cnt[ind[s]] += std::popcount(unsigned(s)) % 2 ? -1 : 1;
    std::vector<std::pair<int, int>> hist;
    for (int i = 1; i <= ind.back(); ++i) if (cnt[i]) hist.emplace_back(i, cnt[i]);

    // Each cover count is at most ind.back()^k. A product of pairwise coprime
    // moduli larger than this bound makes the simultaneous zero test exact.
    int bits = std::bit_width(unsigned(ind.back() - 1)), best = n;
    std::vector<int> used;
    for (int mod = 2147483647; 30 * int(used.size()) < bits * (best - 1); mod -= 2) {
        bool coprime = true;
        for (int m : used) if (std::gcd(m, mod) != 1) coprime = false;
        if (!coprime) continue;
        assert(mod > (1 << 30));
        used.push_back(mod);
        auto powers = hist;
        for (int k = 1; k < best; ++k) {
            std::int64_t sum = 0;
            for (auto &[base, term] : powers) {
                term = std::int64_t(term) * base % mod;
                sum += term;
            }
            if (sum % mod) best = k;
        }
    }
    return best;
}
} // namespace cp
#endif
