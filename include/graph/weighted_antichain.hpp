#pragma once
#include <cassert>
#include <limits>
#include <utility>
#include <vector>
#include "flow/maxflow.hpp"
#include "dag_closure.hpp"

// 最大权反链与方案还原 · DAG 闭包、O(n²) 建图和一次最大流
// 顶点从 0 开始，权值非负，权值总和加一须在 long long 内。返回选中点的编号，权值全为 1 即最大反链。
namespace cp {
inline std::vector<int> weighted_antichain(const std::vector<long long> &w,
                                           const std::vector<std::pair<int, int>> &arcs) {
    int n = w.size(), s = n * 2, t = s + 1;
    std::vector<std::vector<int>> g(n);
    for (auto [u, v] : arcs)
        g.at(u).push_back(v);
    DAGClosure r(std::move(g));
    assert(r.valid);
    Dinic<long long> f(t + 1);
    long long inf = 1;
    for (int i = 0; i < n; ++i) {
        assert(w[i] >= 0 && w[i] <= std::numeric_limits<long long>::max() - inf);
        inf += w[i];
        f.add_edge(s, i, w[i]);
        f.add_edge(i + n, t, w[i]);
    }
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            if (r.reachable(i, j))
                f.add_edge(i, j + n, inf);
    f.flow(s, t);
    auto a = f.min_cut(s);
    std::vector<int> ans;
    for (int i = 0; i < n; ++i)
        if (a[i] && !a[i + n])
            ans.push_back(i);
    return ans;
}
} // namespace cp
