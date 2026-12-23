#pragma once
#include <cassert>
#include <utility>
#include <vector>
#include <tuple>
#include <algorithm>
#include <limits>
#include "mincostflow_nonegativeloop.hpp"

// 延长最短路的最小费用与方案 · 一次最小费用流，另加 O(nm+n) 势函数恢复
// 顶点从 0 开始，s≠t，长度、价格与目标均为非负整数。solve 返回 {总价,按添加顺序的最终边长}。价格总和小于 long long 上限，费用中间值须在 __int128 内。
namespace cp {
class LengthenShortestPath {
    using I = long long;
    using W = __int128;
    int n;
    std::vector<std::tuple<int, int, I, I>> edges;

  public:
    explicit LengthenShortestPath(int n) : n(n) {}
    void add(int u, int v, I len, I price) {
        assert(0 <= u && u < n && 0 <= v && v < n && len >= 0 && price >= 0);
        edges.emplace_back(u, v, len, price);
    }
    std::pair<W, std::vector<I>> solve(int s, int t, I target) const {
        assert(s != t && target >= 0);
        MinCostFlow<I, W> g(n);
        I cap = 0;
        for (auto [u, v, len, price] : edges) {
            g.add_edge(u, v, price, len);
            cap += price;
        }
        // 多送一单位保证直达边有正流量，保留反向约束；正向约束显式加入。
        g.add_edge(s, t, cap + 1, target);
        auto [sent, cost] = g.flow(s, t, cap + 1);
        auto all = g.edges();
        std::vector<W> d(n);
        for (int i = 1; i < n; ++i) {
            bool changed = false;
            auto relax = [&](int u, int v, W w) {
                if (d[v] > d[u] + w) {
                    d[v] = d[u] + w;
                    changed = true;
                }
            };
            for (auto e : all) {
                if (e.flow < e.cap)
                    relax(e.from, e.to, e.cost);
                if (e.flow)
                    relax(e.to, e.from, -e.cost);
            }
            relax(s, t, target);
            if (!changed)
                break;
        }
        std::vector<I> length;
        for (auto [u, v, len, price] : edges)
            length.push_back(std::max<W>(len, d[v] - d[u]));
        return {W(sent) * target - cost, length};
    }
};
} // namespace cp
