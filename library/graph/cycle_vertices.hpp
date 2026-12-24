#pragma once
#include "structure/strongly_connected_components.hpp"

// 所有有向环的公共顶点，时间和空间 O(n+m)。参考并致谢 maspypy/library/graph/all_cycle_common_vertices.hpp。
// 顶点从 0 开始，返回升序编号。无环返回空，允许自环和重边。
namespace cp {
inline std::vector<int> cycle_vertices(int n, const std::vector<std::pair<int, int>> &edges) {
    SCC g(n);
    for (auto [u, v] : edges)
        g.add_edge(u, v);
    auto ring = g.detect_cycle();
    int k = ring.size();
    if (!k)
        return {};
    std::vector<int> pos(n, -1);
    for (int i = 0; i < k; ++i)
        pos[ring[i]] = i;
    auto topo = [&](auto keep) {
        std::vector<int> deg(n), q;
        for (auto [u, v] : edges)
            if (keep(u) && keep(v))
                ++deg[v];
        for (int i = 0; i < n; ++i)
            if (keep(i) && !deg[i])
                q.push_back(i);
        for (int i = 0; i < int(q.size()); ++i)
            for (int v : g.to[q[i]])
                if (keep(v) && !--deg[v])
                    q.push_back(v);
        return q;
    };
    auto order = topo([&](int u) { return pos[u] < 0; });
    if (int(order.size()) != n - k)
        return {}; // 存在与主环不相交的环。
    // 为每个环外点保留一个能到达它的主环起点。
    auto start = pos;
    auto propagate = [&](int u) {
        for (int v : g.to[u])
            if (start[v] < 0)
                start[v] = start[u];
    };
    for (int u : ring)
        propagate(u);
    for (int u : order)
        if (start[u] >= 0)
            propagate(u);

    // 若有公共点 x，将 x 拆为主环的起点和终点，所有绕行路径都只能向前。
    // 所以从同一环外点可达的最远出口与选取的入口无关。终点与入口相同算绕满一圈。
    auto last = pos;
    auto farthest = [&](int u) {
        int s = start[u], best = 0;
        for (int v : g.to[u])
            if (last[v] >= 0) {
                int d = last[v] - s;
                best = std::max(best, d > 0 ? d : d + k);
            }
        return best;
    };
    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        int u = *it;
        if (start[u] >= 0)
            if (int d = farthest(u))
                last[u] = (start[u] + d) % k;
    }
    // 绕过的开区间内不可能有答案。跨越主环末尾时拆成两段差分。
    std::vector<int> diff(k + 1);
    for (int u : ring) {
        int l = pos[u] + 1, r = pos[u] + farthest(u);
        if (r <= l)
            continue;
        ++diff[l];
        if (r > k)
            ++diff[0], r -= k;
        --diff[r];
    }
    for (int i = 1; i < k; ++i)
        diff[i] += diff[i - 1];
    std::vector<int> ans;
    for (int u = 0; u < n; ++u)
        if (pos[u] >= 0 && !diff[pos[u]])
            ans.push_back(u);
    // 若不存在公共点，最远出口的假设可能失效。只需实际删除一个候选再判一次。
    if (!ans.empty() && int(topo([&](int u) { return u != ans.front(); }).size()) != n - 1)
        return {};
    return ans;
}
} // namespace cp
