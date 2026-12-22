#pragma once
#include <cassert>
#include <vector>
#include "detail/heavy_light.hpp"
#include "../ds/fenwick.hpp"

// 动态点权重心 · 点加 O(log n)，查询 O(log² n)
// 点从 0 开始，修改后点权须非负。构造时传已 work 的 HLD，所有点权初始为零，总权为零时返回根。
namespace cp {
class WeightedCentroid {
    HLD h;
    Fenwick<long long> f;
    long long total = 0;

  public:
    explicit WeightedCentroid(const HLD &tree) : h(tree), f(tree.n) {}
    void add(int u, long long d) {
        int i = h.in.at(u);
        assert(f.sum(i, i + 1) + d >= 0);
        total += d;
        f.add(i, d);
    }
    int get() const {
        if (!total)
            return h.rev[0];
        int v = h.rev[f.kth(total / 2)], l = 0, r = h.dep[v];
        while (l < r) {
            int m = (l + r) / 2;
            auto [a, b] = h.subtree(h.up(v, m));
            if (f.sum(a, b) > total / 2)
                r = m;
            else
                l = m + 1;
        }
        return h.up(v, l);
    }
};
} // namespace cp
