#ifndef CPG_WEIGHTED_BIPARTITE_MATCHING
#define CPG_WEIGHTED_BIPARTITE_MATCHING
#include "../detail/weighted_pairs.hpp"
#include "../flow/mincostflow_nonegativeloop.hpp"
namespace cp {
// Sparse bipartite matching. Only added edges are allowed, including parallel edges.
struct WeightedBipartiteMatching {
    using W = long long;
    using Result = detail::WeightedPairs;
    WeightedBipartiteMatching(int n, int m) : n(n), m(m) { assert(n >= 0 && m >= 0); }
    void reset(int n, int m) { *this = WeightedBipartiteMatching(n, m); }
    int add(int u, int v, W w) {
        assert(0 <= u && u < n && 0 <= v && v < m);
        edges.push_back({u, v, w});
        return int(edges.size()) - 1;
    }
    // Maximum weight, with no lower bound on cardinality.
    Result work() const { return solve(std::min(n, m), true); }
    // Maximum cardinality first, then maximum weight.
    Result max_cardinality() const { return solve(std::min(n, m), false); }
    std::optional<Result> work(int k) const {
        if (k < 0 || k > std::min(n, m)) return std::nullopt;
        auto g = network();
        auto cost = g.exact(n + m, n + m + 1, k);
        if (!cost) return std::nullopt;
        return recover(g, *cost);
    }
    // Entry k is the best weight using exactly k edges, starting with 0.
    std::vector<W> weights() const {
        auto points = network().slope(n + m, n + m + 1);
        std::vector<W> ans{0};
        for (int i = 1; i < int(points.size()); ++i) {
            auto [l, a] = points[i - 1];
            auto [r, b] = points[i];
            Wide gain = (a - b) / (r - l);
            for (int k = l + 1; k <= r; ++k) ans.push_back(Result::narrow(-a + gain * (k - l)));
        }
        return ans;
    }

  private:
    using Wide = __int128;
    using Flow = MinCostFlow<int, Wide>;
    struct Edge {
        int u, v;
        W w;
    };
    int n, m;
    std::vector<Edge> edges;
    Flow network() const {
        int s = n + m, t = s + 1;
        Flow g(t + 1);
        for (auto [u, v, w] : edges) g.arc(u, n + v, 1, -Wide(w));
        for (int u = 0; u < n; ++u) g.arc(s, u, 1, 0);
        for (int v = 0; v < m; ++v) g.arc(n + v, t, 1, 0);
        return g;
    }
    Result solve(int k, bool optional) const {
        auto g = network();
        int s = n + m, t = s + 1;
        if (optional) g.arc(s, t, k, 0); // Skip any number of pairs at zero cost.
        Wide cost = g.flow(s, t, k).second;
        return recover(g, cost);
    }
    Result recover(Flow &g, Wide cost) const {
        Result r(n, m, -cost);
        for (int i = 0; i < int(edges.size()); ++i) if (g.get_edge(i).flow) {
            r.select(edges[i].u, edges[i].v, i);
        }
        return r;
    }
};
} // namespace cp
#endif
