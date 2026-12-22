#pragma once
#include <algorithm>
#include <cassert>
#include <iterator>
#include <list>
#include <numeric>
#include <ranges>
#include <utility>
#include <vector>

// 双极定向与 st 编号 · O(n+m)
// 顶点从 0 开始，s 与 t 不同。返回顶点排列，无解返回空。按排列从前向后定向即得唯一源汇的 DAG。
namespace cp {
inline std::vector<int> st_numbering(int n, const std::vector<std::pair<int, int>> &edges, int s,
                                     int t) {
    assert(0 <= s && s < n && 0 <= t && t < n && s != t);
    std::vector<std::vector<int>> g(n);
    g[s].push_back(t);
    for (auto [u, v] : edges)
        if (u != v) {
            g.at(u).push_back(v);
            g.at(v).push_back(u);
        }
    if (g[t].empty())
        return {};
    std::vector<int> par(n, -1), tin(n, -1), lo(n), order{s}, next(n), stack{s};
    lo[s] = tin[s] = 0;
    while (!stack.empty()) {
        int u = stack.back();
        if (next[u] == int(g[u].size())) {
            stack.pop_back();
            if (u != s)
                lo[par[u]] = std::min(lo[par[u]], lo[u]);
            continue;
        }
        int v = g[u][next[u]++];
        if (v == par[u])
            continue;
        if (tin[v] >= 0) {
            lo[u] = std::min(lo[u], tin[v]);
            continue;
        }
        par[v] = u;
        lo[v] = tin[v] = int(order.size());
        order.push_back(v);
        stack.push_back(v);
    }
    if (int(order.size()) != n)
        return {};
    std::list<int> a{s, t};
    std::vector<std::list<int>::iterator> it(n);
    it[s] = a.begin();
    it[t] = std::next(a.begin());
    std::vector<int> sign(n, -1);
    for (int i = 2; i < n; ++i) {
        int v = order[i], p = par[v];
        int dir = sign[order[lo[v]]];
        it[v] = a.insert(dir < 0 ? it[p] : std::next(it[p]), v);
        sign[p] = -dir;
    }
    std::vector<int> ans(a.begin(), a.end()), rank(n);
    for (int i = 0; i < n; ++i)
        rank[ans[i]] = i;
    if (ans.front() != s || ans.back() != t)
        return {};
    std::vector<bool> left(n), right(n);
    for (auto [u, v] : edges)
        if (u != v) {
            if (rank[u] > rank[v])
                std::swap(u, v);
            right[u] = left[v] = true;
        }
    for (int i = 0; i < n; ++i)
        if ((i != s && !left[i]) || (i != t && !right[i]))
            return {};
    return ans;
}
} // namespace cp
