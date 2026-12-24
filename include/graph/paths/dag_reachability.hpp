#ifndef CPG_EI_GRAPH_OTHERS_TOPOLOGICAL_SORT_HPP
#define CPG_EI_GRAPH_OTHERS_TOPOLOGICAL_SORT_HPP
#include "../detail/adj_graph.hpp"
#include "../detail/condensation.hpp"
#include <cassert>
// 参考并致谢 ei1333/library/graph/others/topological-sort.hpp
#include <stack>
#include <queue>
#include <functional>
#include <vector>
// 有向图批量可达性 · O(n+m+q+(k+e)⌈d/64⌉)
// 自动缩点并合并重复端点，按原询问顺序返回答案。
// 顶点从 0 开始编号。
namespace cp {

// 顶点从 0 开始。有环时返回已取出的前缀，长度小于 n。字典序最小模式多花 O(n log n)。
template <typename T> std::vector<int> topological_sort(const AdjGraph<T> &g, bool lex_min = false) {
    const int N = (int)g.size();
    std::vector<int> deg(N);
    for (int i = 0; i < N; i++) {
        for (auto &to : g[i])
            ++deg[to];
    }
    auto run = [&](auto st) {
        for (int i = 0; i < N; i++) {
            if (deg[i] == 0)
                st.emplace(i);
        }
        std::vector<int> ord;
        while (!st.empty()) {
            auto p = st.top();
            st.pop();
            ord.emplace_back(p);
            for (auto &to : g[p]) {
                if (--deg[to] == 0)
                    st.emplace(to);
            }
        }
        return ord;
    };
    if (lex_min)
        return run(std::priority_queue<int, std::vector<int>, std::greater<int>>{});
    return run(std::stack<int>{});
}
} // namespace cp
#endif
#ifndef CPG_EI_GRAPH_OTHERS_OFFLINE_DAG_REACHABILITY_HPP
#define CPG_EI_GRAPH_OTHERS_OFFLINE_DAG_REACHABILITY_HPP
// 参考并致谢 ei1333/library/graph/others/offline-dag-reachability.hpp
#include <algorithm>
#include <cstdint>
#include <bit>
#include <utility>
#include <vector>
namespace cp {

template <class T>
std::vector<int> offline_dag_reachability(const AdjGraph<T> &g, const detail::ReachQueries &qs) {
    auto order = topological_sort(g);
    assert(order.size() == g.size());
    return detail::dag_batch(g, order, qs);
}
template <class T> std::vector<int> offline_reachability(const AdjGraph<T> &g, detail::ReachQueries qs) {
    return Condensation::solve(g).reachable(std::move(qs));
}

// 任意有向图，每个顶点可达的不同原顶点数（含自身）。缩点后 k 个点、m 条边，传播 O((k+m)⌈n/64⌉)。
template <class T> std::vector<int> count_reachable(const AdjGraph<T> &g) {
    auto c = Condensation::solve(g);
    int n = g.size(), k = c.count();
    std::vector<int> count(k), ans(n);
    std::vector<std::uint64_t> bits(k);
    // 每位代表一个原顶点。同一分量可能占多位，合并时按位去重。
    for (int l = 0, r; l < n; l = r) {
        r = l + std::min(64, n - l);
        std::ranges::fill(bits, 0);
        for (int i = l; i < r; ++i)
            bits[c[i]] |= std::uint64_t{1} << (i - l);
        for (int u = k - 1; u >= 0; --u) {
            for (int v : c.dag()[u])
                bits[u] |= bits[v];
            count[u] += std::popcount(bits[u]);
        }
    }
    for (int u = 0; u < n; ++u)
        ans[u] = count[c[u]];
    return ans;
}
// DAG 单源最短路，允许负边，O(n+m)。源点从 0 开始，不可达为 inf，有环返回空数组。
// inf 严格大于所有有限距离，路径加法须在 T 范围内。
template <class T> std::vector<T> dag_shortest_path(const AdjGraph<T> &g, int source, T inf) {
    assert(0 <= source && source < int(g.size()));
    auto order = topological_sort(g);
    if (order.size() != g.size())
        return {};
    std::vector<T> d(g.size(), inf);
    d[source] = 0;
    for (int u : order)
        if (d[u] != inf)
            for (const auto &e : g[u])
                d[e.to] = std::min<T>(d[e.to], d[u] + e.cost);
    return d;
}
} // namespace cp
#endif
