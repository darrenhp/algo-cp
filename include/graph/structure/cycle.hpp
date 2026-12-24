#pragma once
#include "../core/graph.hpp"

namespace cp {
// 环上顶点、边均按行走顺序排列。第 i 条边从第 i 个点通向下一个点，末边回到起点。
struct GraphCycle {
    std::vector<int> vertices, edges;
};
// 有向图用 arc 加边，无向图用 add 加边。O(n+m)，无环返回空，支持重边、自环。
// 只跳过沿原边原路返回的情况。无向图的另一条平行边可以闭合成二元环。
inline GraphCycle find_cycle(const Graph &g) {
    std::vector<int> next(g.n), at(g.n, -1), parent(g.n, -1), path;
    for (int s = 0; s < g.n; ++s) {
        if (at[s] != -1)
            continue;
        at[s] = 0;
        path.push_back(s);
        while (!path.empty()) {
            int u = path.back();
            if (next[u] == int(g[u].size())) {
                at[u] = -2;
                path.pop_back();
                continue;
            }
            auto [v, id, w] = g[u][next[u]++];
            if (parent[u] == id || at[v] == -2)
                continue;
            if (at[v] >= 0) {
                GraphCycle c;
                c.vertices.assign(path.begin() + at[v], path.end());
                for (int i = at[v] + 1; i < int(path.size()); ++i)
                    c.edges.push_back(parent[path[i]]);
                c.edges.push_back(id);
                return c;
            }
            parent[v] = id;
            at[v] = path.size();
            path.push_back(v);
        }
    }
    return {};
}

// 无向连通单环图分解，O(n+m)。环的顺序同时决定各棵挂树的编号，根的局部编号为 0。
// vertices[t][i] 反查原顶点。parent_edge 保存原边号，环上根的父亲和父边均为 −1。
struct UnicyclicGraph {
    GraphCycle cycle;
    std::vector<int> tree_id, local, parent, parent_edge;
    std::vector<std::vector<int>> vertices;
    std::vector<Graph> forest;
    explicit UnicyclicGraph(const Graph &g)
        : cycle(find_cycle(g)), tree_id(g.n, -1), local(g.n), parent(g.n, -1), parent_edge(g.n, -1) {
        assert(!g.directed_count && int(g.edges.size()) == g.n && !cycle.vertices.empty());
        for (int root : cycle.vertices) {
            tree_id[root] = vertices.size();
            vertices.push_back({root});
        }
        int seen = 0;
        for (auto &q : vertices) {
            for (int i = 0; i < int(q.size()); ++i) {
                int u = q[i];
                for (auto [v, id, w] : g[u])
                    if (tree_id[v] < 0) {
                        tree_id[v] = tree_id[u];
                        local[v] = q.size();
                        parent[v] = u;
                        parent_edge[v] = id;
                        q.push_back(v);
                    }
            }
            seen += q.size();
            auto &t = forest.emplace_back(int(q.size()));
            for (int v : q)
                if (parent[v] >= 0)
                    t.add(local[parent[v]], local[v], g.edges[parent_edge[v]].w);
        }
        assert(seen == g.n);
    }
};
} // namespace cp
