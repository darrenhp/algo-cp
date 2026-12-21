#ifndef CPG_SCC_INDEX
#define CPG_SCC_INDEX
#include <cassert>
#include <vector>
// 强连通分量的编号与端点访问。
namespace cp::detail {
template <class E> int endpoint(const E &e) {
    if constexpr (requires { e.to; })
        return e.to;
    else
        return e;
}
// 参考并致谢 hitonanode/cplib-cpp/graph/strongly_connected_components.hpp
template <class Adj>
int scc_ids(const Adj &to, const std::vector<std::vector<int>> &from, std::vector<int> &cmp,
            std::vector<int> &vs, std::vector<int> &used) {
    int V = to.size(), scc_num;
    used.assign(V, false);
    vs.clear();
    std::vector<int> next(V), stack;
    for (int u = 0; u < V; u++) if (!used[u]) {
        stack.push_back(u);
        used[u] = true;
        while (!stack.empty()) {
            int v = stack.back();
            if (next[v] == (int)to[v].size()) {
                vs.push_back(v);
                stack.pop_back();
            } else {
                int w = endpoint(to[v][next[v]++]);
                if (!used[w]) {
                    used[w] = true;
                    stack.push_back(w);
                }
            }
        }
    }
    cmp.assign(V, -1);
    scc_num = 0;
    for (auto it = vs.rbegin(); it != vs.rend(); ++it) if (cmp[*it] == -1) {
        cmp[*it] = scc_num;
        stack.push_back(*it);
        while (!stack.empty()) {
            int v = stack.back();
            stack.pop_back();
            for (int w : from[v]) if (cmp[w] == -1) {
                cmp[w] = scc_num;
                stack.push_back(w);
            }
        }
        ++scc_num;
    }
    return scc_num;
}

struct SCCIndex {
    int V;
    std::vector<std::vector<int>> to, from;
    std::vector<int> used;
    std::vector<int> vs, cmp;
    int scc_num = -1;

    SCCIndex(int V = 0) : V(V), to(V), from(V), cmp(V) {}

    void arc(int u, int v, long long = 1) { add_edge(u, v); }
    int work() { return FindStronglyConnectedComponents(); }
    bool same(int u, int v) const {
        assert(scc_num >= 0);
        return cmp[u] == cmp[v];
    }

    void add_edge(int from_, int to_) {
        assert(from_ >= 0 and from_ < V and to_ >= 0 and to_ < V);
        scc_num = -1;
        to[from_].push_back(to_);
        from[to_].push_back(from_);
    }

    int FindStronglyConnectedComponents() {
        return scc_num = detail::scc_ids(to, from, cmp, vs, used);
    }
    int operator[](int v) const {
        assert(scc_num >= 0);
        return cmp[v];
    }
};
}
#endif
