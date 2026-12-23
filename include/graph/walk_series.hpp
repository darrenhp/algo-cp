#pragma once
#include <algorithm>
#include <cassert>
#include <utility>
#include <tuple>
#include <vector>
#include "../comb/recurrence.hpp"

// 环、树与稀疏图的游走生成函数 · n 点 m 条弧，O(n(n+m)) 时间，O(n+m) 空间
// 从 0 步开始，顶点从 0 编号。有向弧允许自环和平行边，无向边需双向添加。cycle 在每点加左右各一步和权为 stay 的原地一步。使用域元素，适合中小图。
namespace cp {
template <class M = mint> struct WalkSeries {
    int n;
    std::vector<std::tuple<int, int, M>> edges;
    explicit WalkSeries(int n) : n(n) { assert(n > 0); }
    void add(int u, int v, M w = 1) {
        assert(0 <= u && u < n && 0 <= v && v < n);
        edges.emplace_back(u, v, w);
    }
    std::pair<FPS<M>, FPS<M>> solve(int s, int t) const {
        assert(0 <= s && s < n && 0 <= t && t < n);
        FPS<M> a, cur(n);
        cur[s] = 1;
        for (int i = 0; i < 2 * n; ++i) {
            a.push_back(cur[t]);
            FPS<M> next(n);
            for (auto [u, v, w] : edges)
                next[v] += cur[u] * w;
            cur.swap(next);
        }
        auto c = Recurrence<M>::infer(a);
        FPS<M> q{1};
        for (auto z : c)
            q.push_back(-z);
        return {(a * q).pre(std::max(1, c.len())), q};
    }
    static auto cycle(int n, int s, int t, M stay = 0) {
        WalkSeries g(n);
        for (int i = 0; i < n; ++i) {
            int j = (i + 1) % n;
            g.add(i, j);
            g.add(j, i);
            if (stay != 0)
                g.add(i, i, stay);
        }
        return g.solve(s, t);
    }
};
} // namespace cp
