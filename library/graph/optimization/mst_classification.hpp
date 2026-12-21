#ifndef CPG_MST_CLASSIFICATION
#define CPG_MST_CLASSIFICATION
#include "../detail/mst_layers.hpp"
#include "../structure/lowlink.hpp"
// 最小生成树边分类 · O(n + m log(m+2))
// 一次求出每条输入边是必选、可选还是不可能入选。
// 顶点从 0 开始编号。
namespace cp {
struct MSTClassification : detail::MSTInput {
    using MSTInput::MSTInput;
    enum Role { Never, Optional, Required };
    template <class E> static std::vector<Role> solve(int n, const std::vector<E> &edges) {
        std::vector<Role> ans(edges.size(), Never);
        detail::mst_layers(n, edges, [&](int k, const auto &layer) {
            if (layer.size() == 1) {
                ans[layer[0].id] = Required;
                return;
            }
            Lowlink g(k);
            for (auto [u, v, id] : layer) g.add(u, v);
            g.work();
            for (int i = 0; i < (int)layer.size(); i++)
                ans[layer[i].id] = g.is_bridge[i] ? Required : Optional;
        });
        return ans;
    }
    auto work() const { return solve(n, edges); }
};
}
#endif
