#ifndef CPG_WEIGHTED_BIPARTITE_COVER
#define CPG_WEIGHTED_BIPARTITE_COVER
#include "max_closure.hpp"
namespace cp {
// Each side is independently 0-based, including both returned certificates.
struct WeightedBipartiteCover {
    using W = long long;
    using Sides = std::pair<std::vector<int>, std::vector<int>>;
    struct Result {
        W cost, independent_weight;
        Sides cover, independent;
    };
    int n, m;
    explicit WeightedBipartiteCover(int n, int m) : n(n), m(m) {}
    void reset(int n, int m) { *this = WeightedBipartiteCover(n, m); }
    void add(int u, int v) {
        assert(0 <= u && u < n && 0 <= v && v < m);
        edges.emplace_back(u, v);
    }
    Result work(const std::vector<W> &left, const std::vector<W> &right) const {
        assert((int)left.size() == n && (int)right.size() == m);
        // A selected left vertex is outside the cover and forces all neighbors in.
        MaxClosure g(n + m);
        __int128 a = 0, b = 0;
        for (int i = 0; i < n; i++) {
            assert(left[i] >= 0);
            a += left[i];
            g.weight[i] = left[i];
        }
        for (int i = 0; i < m; i++) {
            assert(right[i] >= 0);
            b += right[i];
            g.weight[n + i] = -right[i];
        }
        for (auto [u, v] : edges) g.imply(u, n + v);
        auto [gain, ids] = g.work();
        assert(a - gain <= LLONG_MAX && b + gain <= LLONG_MAX);
        Result ans{W(a - gain), W(b + gain), {}, {}};
        std::vector<bool> chosen(n + m);
        for (int i : ids) chosen[i] = true;
        for (int i = 0; i < n; i++) (chosen[i] ? ans.independent : ans.cover).first.push_back(i);
        for (int i = 0; i < m; i++)
            (chosen[n + i] ? ans.cover : ans.independent).second.push_back(i);
        return ans;
    }

  private:
    std::vector<std::pair<int, int>> edges;
};
} // namespace cp
#endif
