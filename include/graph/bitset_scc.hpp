#pragma once
#include <bitset>
#include <cassert>
#include <vector>

// 位集加速的强连通分量 · 稠密图位运算加速
// 邻接矩阵与未访问集合按位与，寻找下一条可用边，再对反图做第二遍遍历。
// 点从 0 开始，输入原图和转置图，模板参数是顶点上限。
// 参考并致谢 hitonanode/cplib-cpp/graph/strongly_connected_components_bitset.hpp
namespace cp {
template <int VMAX> struct BitsetSCC {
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
    int V;
    const std::vector<std::bitset<VMAX>> &e, &einv;
    std::vector<int> vs, cmp;
    std::bitset<VMAX> unvisited;
    int scc_num;
    std::vector<int> _st;

    void _dfs(int head) {
        _st = {head};
        unvisited.reset(head);
        while (!_st.empty()) {
            int now = _st.back();
            unvisited.reset(now);
            int nxt = find_first(unvisited & e[now]);
            if (nxt < V) {
                unvisited.reset(nxt);
                _st.push_back(nxt);
            } else {
                _st.pop_back();
                vs.push_back(now);
            }
        }
    }

    void _rdfs(int head, int k) {
        _st = {head};
        unvisited.reset(head);
        while (!_st.empty()) {
            int now = _st.back();
            _st.pop_back();
            cmp[now] = k;
            while (true) {
                int nxt = find_first(unvisited & einv[now]);
                if (nxt >= V)
                    break;
                _st.push_back(nxt);
                unvisited.reset(nxt);
            }
        }
    }

    BitsetSCC(const std::vector<std::bitset<VMAX>> &edge, const std::vector<std::bitset<VMAX>> &edge_inv)
        : V(edge.size()), e(edge), einv(edge_inv), cmp(edge.size()), scc_num(0) {
        assert(V <= VMAX && edge_inv.size() == edge.size());
        unvisited.set();
        for (int i = 0; i < V; i++)
            if (unvisited[i])
                _dfs(i);
        unvisited.set();
        for (int i = (int)vs.size() - 1; i >= 0; i--)
            if (unvisited[vs[i]]) {
                _rdfs(vs[i], scc_num++);
            }
    }
};
} // namespace cp
