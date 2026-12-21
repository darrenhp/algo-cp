#ifndef CPG_MST_COUNT
#define CPG_MST_COUNT
#include "../detail/mst_layers.hpp"
#include "matrix_tree.hpp"
// 最小生成树计数 · O(n + m log(m+2) + Σ k³)（固定素数）
// 统计最小权生成树的边集数量，对指定素数取模。
// 顶点从 0 开始编号。
namespace cp {
template <int P = 998244353> struct MSTCount : detail::MSTInput {
    using MSTInput::MSTInput;
    template <class E> static W solve(int n, const std::vector<E> &edges) {
        W ans = 1;
        bool connected = detail::mst_layers(n, edges, [&](int k, const auto &layer) {
            if (layer.size() == 1 || !ans) return;
            UnionFind uf(k);
            for (auto [u, v, id] : layer) uf.unite(u, v);
            std::vector<std::vector<int>> groups(k);
            std::vector<int> index(k), size(k);
            for (int i = 0; i < k; i++) index[i] = size[uf.find(i)]++;
            for (int i = 0; i < (int)layer.size(); i++) groups[uf.find(layer[i].u)].push_back(i);
            for (int r = 0; r < k; r++) if ((int)groups[r].size() >= size[r] && size[r]) {
                MatrixTree<P> t(size[r]);
                for (int i : groups[r]) {
                    auto [u, v, id] = layer[i];
                    t.add(index[u], index[v]);
                }
                ans = ans * t.work() % P;
            }
        });
        return connected ? ans : 0;
    }
    W work() const { return solve(n, edges); }
};
}
#endif
