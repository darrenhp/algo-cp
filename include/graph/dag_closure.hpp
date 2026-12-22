#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>

// 有向无环图传递闭包与约简 · O((n+m)⌈n/64⌉ + m log(m+1))
// 顶点从 0 开始，只统计非空路径，重边合并。若 valid 为假则有环，不能查询。空间 O(n²/64+n+m) 个机器字。
namespace cp {
class DAGClosure {
    std::vector<std::vector<std::uint64_t>> bits;

  public:
    bool valid = false;
    std::vector<std::pair<int, int>> edges;
    explicit DAGClosure(std::vector<std::vector<int>> g) {
        int n = g.size(), w = (n + 63) / 64;
        std::vector<int> deg(n), order, pos(n);
        for (auto &row : g)
            for (int v : row)
                ++deg[v];
        for (int i = 0; i < n; ++i)
            if (!deg[i])
                order.push_back(i);
        for (int i = 0; i < int(order.size()); ++i) {
            int u = order[i];
            pos[u] = i;
            for (int v : g[u])
                if (!--deg[v])
                    order.push_back(v);
        }
        if (int(order.size()) != n)
            return;
        valid = true;
        bits.assign(n, std::vector<std::uint64_t>(w));
        for (int i = n - 1; i >= 0; --i) {
            int u = order[i];
            std::ranges::sort(g[u], {}, [&](int v) { return pos[v]; });
            for (int v : g[u])
                if (!reachable(u, v)) {
                    edges.emplace_back(u, v);
                    bits[u][v / 64] |= std::uint64_t(1) << (v % 64);
                    for (int j = 0; j < w; ++j)
                        bits[u][j] |= bits[v][j];
                }
        }
    }
    bool reachable(int u, int v) const {
        assert(valid);
        return bits[u][v / 64] >> (v % 64) & 1;
    }
};
} // namespace cp
