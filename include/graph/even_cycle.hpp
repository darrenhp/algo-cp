#pragma once
#include <algorithm>
#include <utility>
#include <vector>

// 寻找并还原无向偶环 · O(n+m)
// 顶点和边号从 0 开始，返回 {顶点序列,边号序列}，首尾顶点重复。忽略自环，两条重边构成长度 2 的环，无解时两序列为空。
namespace cp {
inline std::pair<std::vector<int>, std::vector<int>>
even_cycle(int n, const std::vector<std::pair<int, int>> &edges) {
    std::vector<std::vector<std::pair<int, int>>> g(n);
    for (int i = 0; i < int(edges.size()); ++i) {
        auto [a, b] = edges[i];
        if (a != b) {
            g[a].emplace_back(b, i);
            g[b].emplace_back(a, i);
        }
    }
    std::vector<int> par(n, -1), pe(n, -1), dep(n), cur(n), owner(n, -1), vs, es;
    auto push = [&](int u, int e) {
        vs.push_back(u);
        es.push_back(e);
    };
    // 从 u 到 v，沿 DFS 树上的唯一路径追加边。
    auto link = [&](int u, int v) {
        std::vector<int> right;
        while (dep[u] > dep[v]) {
            push(par[u], pe[u]);
            u = par[u];
        }
        while (dep[v] > dep[u]) {
            right.push_back(v);
            v = par[v];
        }
        while (u != v) {
            push(par[u], pe[u]);
            u = par[u];
            right.push_back(v);
            v = par[v];
        }
        for (auto i = right.rbegin(); i != right.rend(); ++i)
            push(*i, pe[*i]);
    };
    for (int root = 0; root < n; ++root)
        if (par[root] < 0) {
            par[root] = root;
            std::vector<int> st{root};
            while (!st.empty()) {
                int u = st.back();
                if (cur[u] == int(g[u].size())) {
                    st.pop_back();
                    continue;
                }
                auto [v, e] = g[u][cur[u]++];
                if (e == pe[u])
                    continue;
                if (par[v] < 0) {
                    par[v] = u;
                    dep[v] = dep[u] + 1;
                    pe[v] = e;
                    st.push_back(v);
                    continue;
                }
                if (dep[v] >= dep[u])
                    continue;
                if ((dep[u] - dep[v]) % 2) {
                    vs.push_back(u);
                    push(v, e);
                    link(v, u);
                    return {vs, es};
                }
                for (int w = u; w != v; w = par[w]) {
                    if (owner[w] < 0) {
                        owner[w] = e;
                        continue;
                    }
                    int f = owner[w];
                    auto [a, b] = edges[f];
                    if (dep[a] < dep[b])
                        std::swap(a, b);
                    vs.push_back(u);
                    push(v, e);
                    link(v, b);
                    push(a, f);
                    link(a, u);
                    return {vs, es};
                }
            }
        }
    return {};
}
} // namespace cp
