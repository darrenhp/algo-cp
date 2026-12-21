#pragma once
#include <bitset>
#include <cassert>
#include <vector>

// 位集加速的强连通分量 · 稠密图位运算加速
// 邻接矩阵与未访问集合按位与，寻找下一条可用边，再对反图做第二遍遍历。
// 点从 0 开始，输入原图，可选传转置图，模板参数是顶点上限。
// 参考并致谢 hitonanode/cplib-cpp/graph/strongly_connected_components_bitset.hpp
namespace cp {
template <int VMAX> class BitsetSCC {
    static int find_first(const std::bitset<VMAX> &bits) {
#ifdef __GLIBCXX__
        return bits._Find_first();
#else
        for (int i = 0; i < VMAX; i++)
            if (bits[i])
                return i;
        return VMAX;
#endif
    }
    using Graph = std::vector<std::bitset<VMAX>>;

    static Graph transpose(const Graph &g) {
        assert(g.size() <= VMAX);
        Graph rev(g.size());
        for (int i = 0; i < int(g.size()); ++i)
            for (int j = 0; j < int(g.size()); ++j)
                if (g[i][j])
                    rev[j].set(i);
        return rev;
    }

  public:
    // cmp[v] 为从 0 开始的分量编号，跨分量边从小编号指向大编号。
    std::vector<int> cmp;
    int scc_num = 0;

    // 只传原图时用 O(n²) 时间构造转置。已有转置时可直接传入。
    explicit BitsetSCC(const Graph &g) : BitsetSCC(g, transpose(g)) {}
    BitsetSCC(const Graph &g, const Graph &rev) : cmp(g.size(), -1) {
        assert(g.size() <= VMAX && rev.size() == g.size());
        int n = g.size();
        std::vector<int> order, stack;
        std::bitset<VMAX> unseen;
        auto visit = [&](const Graph &edges, int root, bool first) {
            stack.push_back(root);
            unseen.reset(root);
            while (!stack.empty()) {
                int u = stack.back();
                int v = find_first(unseen & edges[u]);
                if (v < n) {
                    unseen.reset(v);
                    stack.push_back(v);
                } else {
                    stack.pop_back();
                    if (first)
                        order.push_back(u);
                    else
                        cmp[u] = scc_num;
                }
            }
        };
        unseen.set();
        for (int v = 0; v < n; ++v)
            if (unseen[v])
                visit(g, v, true);
        unseen.set();
        for (int i = n - 1; i >= 0; --i)
            if (unseen[order[i]]) {
                visit(rev, order[i], false);
                ++scc_num;
            }
    }
};
} // namespace cp
