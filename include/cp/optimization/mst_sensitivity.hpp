#ifndef CPG_MST_SENSITIVITY
#define CPG_MST_SENSITIVITY
#include "../detail/mst_exchange.hpp"
#include <algorithm>
namespace cp {
struct MSTSensitivity : detail::MSTInput {
    using MSTInput::MSTInput;
    struct Result {
        W cost;
        std::vector<int> ids;
        std::vector<std::optional<W>> force, ban;
        // For each input edge, the edge to swap with it, or -1 if impossible.
        std::vector<int> partner;
    };
    template <class E> static std::optional<Result> solve(int n, const std::vector<E> &edges) {
        detail::MSTExchange t(n, edges);
        if (t.up.empty()) return std::nullopt;
        Result ans{t.cost, std::move(t.ids), {}, {}, {}};
        ans.force.resize(edges.size());
        ans.ban.resize(edges.size());
        ans.partner.assign(edges.size(), -1);
        for (int i : ans.ids) ans.force[i] = t.cost;
        // Process non-tree edges cheapest first. Contract each tree edge as soon
        // as its cheapest replacement is found, even across subsequent paths.
        std::vector<int> skip(n);
        std::ranges::iota(skip, 0);
        auto find = [&](int u) {
            while (skip[u] != u) u = skip[u] = skip[skip[u]];
            return u;
        };
        for (int i : t.order) if (!t.used[i]) {
            ans.ban[i] = t.cost;
            auto [u, v, w] = edges[i];
            if (u == v) continue;
            int drop = t.path(u, v).a;
            ans.force[i] = detail::mst_cost(t.exchange(i, drop));
            ans.partner[i] = drop;
            u = find(u);
            v = find(v);
            while (u != v) {
                if (t.depth[u] < t.depth[v]) std::swap(u, v);
                int j = t.parent_edge[u];
                ans.ban[j] = detail::mst_cost(t.exchange(i, j));
                ans.partner[j] = i;
                u = skip[u] = find(t.up[0][u]);
            }
        }
        return ans;
    }
    auto work() const { return solve(n, edges); }
};
} // namespace cp
#endif
