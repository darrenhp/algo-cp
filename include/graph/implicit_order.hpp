#pragma once
#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>

// 隐式图拓扑排序与强连通分量 · 每轮 O(n) 次回调，额外空间 O(n)
// 顶点从 0 开始。make(rev) 每次返回全新的状态，erase(v) 标记已访问，next(v) 返回未访问邻居或 -1。拓扑接口要求输入已知是 DAG，不检测环。分量按拓扑序从 0 编号。
namespace cp {
namespace detail {
template <class State, class Finish> void implicit_dfs(int root, State &g, Finish finish) {
    std::vector<int> st{root};
    g.erase(root);
    while (!st.empty()) {
        int u = st.back(), v = g.next(u);
        if (v < 0) {
            finish(u);
            st.pop_back();
        } else {
            g.erase(v);
            st.push_back(v);
        }
    }
}
} // namespace detail
template <class Factory> std::vector<int> implicit_toposort(int n, Factory make) {
    auto g = make(false);
    std::vector<int> order;
    std::vector<bool> seen(n);
    for (int i = 0; i < n; ++i)
        if (!seen[i])
            detail::implicit_dfs(i, g, [&](int u) {
                seen[u] = true;
                order.push_back(u);
            });
    std::ranges::reverse(order);
    return order;
}
template <class Factory> std::vector<int> implicit_scc(int n, Factory make) {
    auto order = implicit_toposort(n, make);
    auto g = make(true);
    std::vector<int> id(n, -1);
    int k = 0;
    for (int u : order)
        if (id[u] < 0) {
            detail::implicit_dfs(u, g, [&](int v) { id[v] = k; });
            ++k;
        }
    return id;
}
} // namespace cp
