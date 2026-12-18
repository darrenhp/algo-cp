#include <cassert>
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
#ifndef CPG_EI_GRAPH_TREE_CENTROID_HPP
#define CPG_EI_GRAPH_TREE_CENTROID_HPP
// Adapted from ei1333/library/graph/tree/centroid.hpp (Unlicense)
#include <algorithm>
#include <stack>
#include <utility>
#include <vector>
namespace cp {
/**
 * @brief Centroid(木の重心)
 *
 */
template <typename T> std::vector<int> centroid(const AdjGraph<T> &g) {
    const int N = (int)g.size();

    std::stack<std::pair<int, int>> st;
    st.emplace(0, -1);
    std::vector<int> sz(N), par(N);
    while (!st.empty()) {
        auto p = st.top();
        if (sz[p.first] == 0) {
            sz[p.first] = 1;
            for (auto &to : g[p.first])
                if (to != p.second)
                    st.emplace(to, p.first);
        } else {
            for (auto &to : g[p.first])
                if (to != p.second)
                    sz[p.first] += sz[to];
            par[p.first] = p.second;
            st.pop();
        }
    }

    std::vector<int> ret;
    int size = N;
    for (int i = 0; i < N; i++) {
        int val = N - sz[i];
        for (auto &to : g[i])
            if (to != par[i])
                val = std::max(val, sz[to]);
        if (val < size)
            size = val, ret.clear();
        if (val == size)
            ret.emplace_back(i);
    }

    return ret;
}
} // namespace cp
#endif
#ifndef CPG_EI_GRAPH_TREE_TREE_ISOMORPHISM_HPP
#define CPG_EI_GRAPH_TREE_TREE_ISOMORPHISM_HPP
// Adapted from ei1333/library/graph/tree/tree-isomorphism.hpp (Unlicense)
#include <algorithm>
#include <cassert>
#include <iterator>
#include <map>
#include <stack>
#include <utility>
#include <vector>
namespace cp {
/**
 * @brief Tree-Isomorphism(木の同型性判定)
 */
template <typename T> bool tree_isomorphism(const AdjGraph<T> &a, const AdjGraph<T> &b) {
    if (a.size() != b.size())
        return false;

    const int N = (int)a.size();
    using pvi = std::pair<std::vector<int>, std::vector<int>>;

    auto get_uku = [&](const AdjGraph<T> &t, int e) {
        std::stack<std::pair<int, int>> st;
        st.emplace(e, -1);
        std::vector<int> dep(N, -1), par(N);
        while (!st.empty()) {
            auto p = st.top();
            if (dep[p.first] == -1) {
                dep[p.first] = p.second == -1 ? 0 : dep[p.second] + 1;
                for (auto &to : t[p.first])
                    if (to != p.second)
                        st.emplace(to, p.first);
            } else {
                par[p.first] = p.second;
                st.pop();
            }
        }
        return std::make_pair(dep, par);
    };

    auto solve = [&](const pvi &latte, const pvi &malta) {
        int d = *std::max_element(std::begin(latte.first), std::end(latte.first));
        if (d != *std::max_element(std::begin(malta.first), std::end(malta.first)))
            return false;

        std::vector<std::vector<int>> latte_d(d + 1), malta_d(d + 1), latte_key(N), malta_key(N);

        for (int i = 0; i < N; i++)
            latte_d[latte.first[i]].emplace_back(i);
        for (int i = 0; i < N; i++)
            malta_d[malta.first[i]].emplace_back(i);

        for (int i = d; i >= 0; i--) {
            std::map<std::vector<int>, int> ord;
            for (auto &idx : latte_d[i]) {
                std::sort(std::begin(latte_key[idx]), std::end(latte_key[idx]));
                ord[latte_key[idx]]++;
            }
            for (auto &idx : malta_d[i]) {
                std::sort(std::begin(malta_key[idx]), std::end(malta_key[idx]));
                if (--ord[malta_key[idx]] < 0)
                    return false;
            }
            if (i == 0)
                return ord.size() == 1;

            int ptr = 0;
            for (auto &p : ord) {
                if (p.second != 0)
                    return false;
                p.second = ptr++;
            }
            for (auto &idx : latte_d[i]) {
                latte_key[latte.second[idx]].emplace_back(ord[latte_key[idx]]);
            }
            for (auto &idx : malta_d[i]) {
                malta_key[malta.second[idx]].emplace_back(ord[malta_key[idx]]);
            }
        }
        assert(0);
    };
    auto p = centroid(a), q = centroid(b);
    if (p.size() != q.size())
        return false;
    auto a1 = get_uku(a, p[0]);
    auto b1 = get_uku(b, q[0]);
    if (solve(a1, b1))
        return true;
    if (p.size() == 1)
        return false;
    auto a2 = get_uku(a, p[1]);
    return solve(a2, b1);
}
} // namespace cp
#endif
