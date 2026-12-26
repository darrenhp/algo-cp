#pragma once
#include <cassert>
#include <functional>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

// 带权有向图博弈。一方最小化到达终点的代价，另一方最大化。
namespace cp {

struct WeightedGraphGame {
    static constexpr long long INF = std::numeric_limits<long long>::max() / 4;
    struct Edge { int to; long long w; };

    int n;
    std::vector<std::vector<Edge>> adj, radj;

    // 建立编号为 [0,n) 的带权局面图，双方每走一条边就交换行动权。
    explicit WeightedGraphGame(int n_ = 0) : n(n_), adj(n_), radj(n_) {}

    // 加入从 u 到 v 的合法走法，代价 w 必须非负。
    void add_edge(int u, int v, long long w) {
        assert(0 <= u && u < n && 0 <= v && v < n && w >= 0);
        adj[u].push_back({v, w});
        radj[v].push_back({u, w});
    }

    // 求轮流选边直到无出边时的最优总代价。dp[2*v] 为最小化方先走，dp[2*v+1] 为最大化方先走。
    // 两种先手都按同一规则计分，最小化方无法保证结束或总代价达到 INF 时返回 INF。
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
                    dp[s] = 0;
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
                long long cand = e.w >= INF - d ? INF : d + e.w;
                // 最小化方找到一个可结束的后继即可松弛，最大化方要等所有后继的值都确定。
                if (pt == 0) {
                    if (cand < dp[ps]) {
                        dp[ps] = cand;
                        pq.push({cand, ps});
                    }
                } else {
                    if (cand > dp[ps]) dp[ps] = cand;
                    if (--rem_out[ps] == 0 && dp[ps] < INF) pq.push({dp[ps], ps});
                }
            }
        }
        // 未出队的最大化局面可能只处理了一部分后继，暂存的最大值不能作为答案。
        for (int s = 0; s < S; ++s) if (!fixed[s]) dp[s] = INF;
        return dp;
    }

    // 读取最小化方从点 v 先走时能保证的最小总代价，无有限保证时返回 INF。
    static long long min_val(const std::vector<long long> &dp, int v) noexcept { return dp[(v << 1) | 0]; }
    // 读取最大化方从点 v 先走时的代价，无有限保证时返回 INF。
    static long long max_val(const std::vector<long long> &dp, int v) noexcept { return dp[(v << 1) | 1]; }
};

}
