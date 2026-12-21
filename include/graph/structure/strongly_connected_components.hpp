#ifndef CPG_GRAPH_STRONGLY_CONNECTED_COMPONENTS_HPP
#define CPG_GRAPH_STRONGLY_CONNECTED_COMPONENTS_HPP
// 参考并致谢 hitonanode/cplib-cpp/graph/strongly_connected_components.hpp
#include "../detail/arc_input.hpp"
#include "../detail/condensation.hpp"
#include <algorithm>
#include <cassert>
#include <utility>
#include <vector>

// 顶点和分量从 0 开始，work() 后 cmp 按拓扑序编号，静态求解 O(n+m)。
namespace cp {
struct SCC : detail::SCCIndex {
    using SCCIndex::SCCIndex;
    void reset(int n) { *this = SCC(n); }
    Condensation condense() {
        if (scc_num < 0) work();
        return Condensation(to, scc_num, cmp);
    }
    // 输入顶点默认从 1 开始，传 base = 0 可直接读入从 0 开始的数据。
    void read_arcs(int m, bool weighted = false, int base = 1, std::istream &in = std::cin) {
        detail::read_arcs<long long>(*this, m, weighted, base, in);
    }

    std::vector<int> detect_cycle() {
        work();
        for (int u = 0; u < V; ++u)
            for (int v : to[u]) if (same(u, v)) {
                if (u == v) return {u};
                std::vector<int> p(V, -1), q{v};
                p[v] = v;
                for (int i = 0; i < (int)q.size() && p[u] < 0; i++) {
                    for (int w : to[q[i]]) if (same(u, w) && p[w] < 0) {
                        p[w] = q[i];
                        q.push_back(w);
                    }
                }
                std::vector<int> cycle{u};
                while (cycle.back() != v) cycle.push_back(p[cycle.back()]);
                std::ranges::reverse(cycle);
                return cycle;
            }
        return {};
    }

    SCC topological_graph() {
        if (scc_num < 0) work();
        SCC newgraph(scc_num);
        for (int s = 0; s < V; s++)
            for (auto t : to[s]) {
                if (cmp[s] != cmp[t]) newgraph.add_edge(cmp[s], cmp[t]);
            }
        return newgraph;
    }

    // 参考并致谢 hitonanode/cplib-cpp/graph/incremental_scc.hpp
    // 离线求每条非自环边首次成环的时刻，按插入顺序从 0 编号，自环和无解返回 m。
    static std::vector<int> incremental(const std::vector<std::pair<int, int>> &edges) {
        struct Edge { int time, u, v; };
        int m = edges.size(), n = 0;
        std::vector<int> ans(m, m);
        std::vector<Edge> initial;
        for (int i = 0; i < m; ++i) {
            auto [u, v] = edges[i];
            assert(u >= 0 && v >= 0);
            if (u == v) continue;
            n = std::max({n, u + 1, v + 1});
            initial.push_back({i, u, v});
        }
        std::vector<int> id(n, -1);
        // 二分答案区间 [l,r)，仅给本层出现的点编号，总时间 O(n + m log m)。
        auto solve = [&](auto &self, int l, int r, std::vector<Edge> batch) -> void {
            if (batch.empty()) return;
            if (l + 1 == r) {
                for (auto e : batch) ans[e.time] = l;
                return;
            }
            int mid = l + (r - l) / 2;
            std::vector<Edge> left, right;
            {
                int count = 0;
                for (auto [t, u, v] : batch) {
                    if (id[u] < 0) id[u] = count++;
                    if (id[v] < 0) id[v] = count++;
                }
                detail::SCCIndex g(count);
                for (auto [t, u, v] : batch)
                    if (t < mid) g.arc(id[u], id[v]);
                g.work();
                // 已成环的边去左半段找更早时刻，右半段只保留缩点后的端点。
                for (auto [t, u, v] : batch) {
                    int a = g[id[u]], b = g[id[v]];
                    if (t < mid && a == b) left.push_back({t, id[u], id[v]});
                    else right.push_back({t, a, b});
                }
                for (auto [t, u, v] : batch) id[u] = id[v] = -1;
            }
            std::vector<Edge>().swap(batch);
            self(self, l, mid, std::move(left));
            self(self, mid, r, std::move(right));
        };
        solve(solve, 0, m + 1, std::move(initial));
        return ans;
    }
};
}
#endif
