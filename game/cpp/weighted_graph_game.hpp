#pragma once
#include <cassert>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

namespace cp {

// Weighted Two-Player Graph Game (Min-Max Dijkstra / Retrograde Analysis)
// Useful for weighted pursuit-evasion / ABC261 Ex (Game on Graph):
// - Alice (Min player) minimizes total edge weight until a sink (outdeg == 0).
// - Bob (Max player) maximizes total edge weight, preferring infinite cycles (Draw) if possible.
// solve() returns `dp` of size 2*n indexed by `(v << 1) | turn` (0=Min, 1=Max); INF if cycle forced.
struct WeightedGraphGame {
    static constexpr long long INF = std::numeric_limits<long long>::max() / 4;
    struct Edge { int to; long long w; };

    int n;
    std::vector<std::vector<Edge>> adj, radj;

    explicit WeightedGraphGame(int n_ = 0) : n(n_), adj(n_), radj(n_) {}

    void add_edge(int u, int v, long long w) {
        assert(0 <= u && u < n && 0 <= v && v < n && w >= 0);
        adj[u].push_back({v, w});
        radj[v].push_back({u, w});
    }

    // State id = (v << 1) | turn, where turn = 0 (Min) or 1 (Max)
    std::vector<long long> solve() const {
        const int S = 2 * n;
        std::vector<long long> dp(S, INF);
        std::vector<int> rem_out(S, 0);
        std::vector<bool> fixed(S, false);

        using P = std::pair<long long, int>;
        std::priority_queue<P, std::vector<P>, std::greater<P>> pq;

        for (int v = 0; v < n; ++v) {
            for (int t = 0; t < 2; ++t) {
                int s = (v << 1) | t;
                rem_out[s] = static_cast<int>(adj[v].size());
                if (rem_out[s] == 0) {
                    dp[s] = 0;
                    pq.push({0, s});
                } else if (t == 1) {
                    dp[s] = 0; // Max player takes max over finite finalized transitions
                }
            }
        }

        while (!pq.empty()) {
            auto [d, s] = pq.top();
            pq.pop();
            if (fixed[s]) continue;
            fixed[s] = true;
            dp[s] = d;

            int v = s >> 1;
            int t = s & 1;
            int pt = t ^ 1;
            for (const auto &e : radj[v]) {
                int ps = (e.to << 1) | pt;
                if (fixed[ps]) continue;
                long long cand = d + e.w;
                if (pt == 0) { // Min player: any single finalized transition gives an upper bound
                    if (cand < dp[ps]) {
                        dp[ps] = cand;
                        pq.push({cand, ps});
                    }
                } else { // Max player: must wait for ALL outgoing transitions to be finalized
                    if (cand > dp[ps]) dp[ps] = cand;
                    if (--rem_out[ps] == 0) pq.push({dp[ps], ps});
                }
            }
        }
        return dp;
    }

    static long long min_val(const std::vector<long long> &dp, int v) noexcept { return dp[(v << 1) | 0]; }
    static long long max_val(const std::vector<long long> &dp, int v) noexcept { return dp[(v << 1) | 1]; }
};

} // namespace cp
