#ifndef CPG_SECOND_MST
#define CPG_SECOND_MST
#include "../detail/mst_exchange.hpp"
// 严格次小生成树 · O(m log m + n log n)
// 区分边集不同的次优生成树与权值严格更大的生成树。
// 顶点从 0 开始编号。
namespace cp {
struct SecondMST : detail::MSTInput {
    using MSTInput::MSTInput;
    struct Result {
        W cost;
        std::optional<W> alternative, strict;
        std::vector<int> ids;
    };
    template <class E> static std::optional<Result> solve(int n, const std::vector<E> &edges) {
        detail::MSTExchange t(n, edges);
        if (t.up.empty()) return std::nullopt;
        Result ans{t.cost, {}, {}, std::move(t.ids)};
        std::optional<__int128> alt, strict;
        auto relax = [](auto &best, __int128 w) {
            if (!best || w < *best) best = w;
        };
        for (int i : t.order) if (!t.used[i]) {
            auto [u, v, w] = edges[i];
            if (u == v) continue;
            auto [a, b] = t.path(u, v);
            relax(alt, t.exchange(i, a));
            int drop = w == edges[a].w ? b : a;
            if (drop >= 0) relax(strict, t.exchange(i, drop));
        }
        if (alt) ans.alternative = detail::mst_cost(*alt);
        if (strict) ans.strict = detail::mst_cost(*strict);
        return ans;
    }
    auto work() const { return solve(n, edges); }
};
}
#endif
