#ifndef CPG_EI_GRAPH_GRAPH_TEMPLATE_HPP
#define CPG_EI_GRAPH_GRAPH_TEMPLATE_HPP
// Adapted from ei1333/library/graph/graph-template.hpp (Unlicense)
#include <cstddef>
#include <iostream>
#include <vector>
namespace cp {
template <typename T = int> struct Edge {
    int from, to;
    T cost;
    int idx;

    Edge() = default;

    Edge(int from, int to, T cost = 1, int idx = -1) : from(from), to(to), cost(cost), idx(idx) {}

    operator int() const { return to; }
};

template <typename T = int> struct AdjGraph {
    std::vector<std::vector<Edge<T>>> g;
    int es = 0;

    AdjGraph() = default;

    void reset(int vertices) { *this = AdjGraph(vertices); }
    explicit AdjGraph(int n) : g(n), es(0) {}

    std::size_t size() const { return g.size(); }

    void add_directed_edge(int from, int to, T cost = 1) {
        g[from].emplace_back(from, to, cost, es++);
    }

    void add_edge(int from, int to, T cost = 1) {
        g[from].emplace_back(from, to, cost, es);
        g[to].emplace_back(to, from, cost, es++);
    }

    void add(int u, int v, T w = 1) { add_edge(u, v, w); }
    void arc(int u, int v, T w = 1) { add_directed_edge(u, v, w); }

    inline std::vector<Edge<T>> &operator[](const int &k) { return g[k]; }

    inline const std::vector<Edge<T>> &operator[](const int &k) const { return g[k]; }
};

template <typename T = int> using Edges = std::vector<Edge<T>>;
} // namespace cp
#endif
#ifndef CPG_EI_STRUCTURE_UNION_FIND_UNION_FIND_HPP
#define CPG_EI_STRUCTURE_UNION_FIND_UNION_FIND_HPP
// Adapted from ei1333/library/structure/union-find/union-find.hpp (Unlicense)
#include <algorithm>
#include <cstddef>
#include <utility>
#include <vector>
namespace cp {
struct UnionFind {
    std::vector<int> data;

    UnionFind() = default;

    explicit UnionFind(std::size_t sz) : data(sz, -1) {}

    bool unite(int x, int y) {
        x = find(x), y = find(y);
        if (x == y) return false;
        if (data[x] > data[y]) std::swap(x, y);
        data[x] += data[y];
        data[y] = x;
        return true;
    }

    int find(int k) {
        if (data[k] < 0) return (k);
        return data[k] = find(data[k]);
    }

    int size(int k) { return -data[find(k)]; }

    bool same(int x, int y) { return find(x) == find(y); }

    std::vector<std::vector<int>> groups() {
        int n = (int)data.size();
        std::vector<std::vector<int>> ret(n);
        for (int i = 0; i < n; i++) {
            ret[find(i)].emplace_back(i);
        }
        ret.erase(std::remove_if(ret.begin(), ret.end(),
                                 [&](const std::vector<int> &v) { return v.empty(); }),
                  ret.end());
        return ret;
    }
};
} // namespace cp
#endif
#include <cassert>
#ifndef CPG_EI_GRAPH_TREE_OFFLINE_LCA_HPP
#define CPG_EI_GRAPH_TREE_OFFLINE_LCA_HPP
// Adapted from ei1333/library/graph/tree/offline-lca.hpp (Unlicense)
#include <utility>
#include <vector>
namespace cp {
/**
 * @brief Offline LCA(オフライン最小共通祖先)
 **/
template <typename T>
std::vector<int> offline_lca(const AdjGraph<T> &g, std::vector<std::pair<int, int>> &qs,
                             int root = 0) {
    int n = (int)g.size();
    UnionFind uf(n);
    std::vector<int> st(n), mark(n), ptr(n), ans(qs.size(), -1);
    int top = 0;
    st[top] = root;
    for (auto &[l, r] : qs) mark[l]++, mark[r]++;
    std::vector<std::vector<std::pair<int, int>>> q(n);
    for (int i = 0; i < n; i++) {
        q[i].reserve(mark[i]);
        mark[i] = -1;
        ptr[i] = (int)g[i].size();
    }
    for (int i = 0; i < qs.size(); i++) {
        q[qs[i].first].emplace_back(qs[i].second, i);
        q[qs[i].second].emplace_back(qs[i].first, i);
    }
    auto run = [&](int u) -> bool {
        while (ptr[u]) {
            int v = g[u][--ptr[u]];
            if (mark[v] == -1) {
                st[++top] = v;
                return true;
            }
        }
        return false;
    };
    while (~top) {
        int u = st[top];
        if (mark[u] == -1) {
            mark[u] = u;
        } else {
            uf.unite(u, g[u][ptr[u]]);
            mark[uf.find(u)] = u;
        }
        if (not run(u)) {
            for (auto &[v, i] : q[u]) {
                if (~mark[v] and ans[i] == -1) {
                    ans[i] = mark[uf.find(v)];
                }
            }
            --top;
        }
    }
    return ans;
}
} // namespace cp
#endif
