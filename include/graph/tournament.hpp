#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <numeric>
#include <vector>

namespace cp {
// 竞赛图。每对不同顶点恰加一条有向边，编号 [0,n)。建图 O(n²)。
class Tournament {
    std::vector<std::vector<bool>> win;
    std::vector<int> deg;

  public:
    explicit Tournament(int n) : win(n, std::vector<bool>(n)), deg(n) {}
    void add(int u, int v) {
        assert(u != v && !win.at(u).at(v) && !win[v][u]);
        win[u][v] = true;
        ++deg[v];
    }
    // 仅需合法竞赛图的入度，O(n log n)。分量编号从 0 开始，跨分量边从小指向大。
    static std::vector<int> components(const std::vector<int> &indegree) {
        int n = indegree.size();
        std::vector<int> p(n), id(n);
        std::iota(p.begin(), p.end(), 0);
        std::ranges::sort(p, {}, [&](int i) { return indegree[i]; });
        // 前 i 个点的入度和减去内部边数即外部入边数。为零时恰好结束一个分量。
        long long cut = 0;
        int c = 0;
        for (int i = 0; i < n; ++i) {
            id[p[i]] = c;
            cut += indegree[p[i]] - i;
            assert(cut >= 0);
            if (!cut)
                ++c;
        }
        assert(cut == 0);
        return id;
    }
    std::vector<int> components() const { return components(deg); }
    // 逐点插到第一个能击败的顶点前，返回一条有向哈密顿路径。O(n²)。
    std::vector<int> path() const {
        std::vector<int> p;
        for (int u = 0; u < int(deg.size()); ++u) {
            auto it = std::ranges::find_if(p, [&](int v) { return win[u][v]; });
            p.insert(it, u);
        }
        return p;
    }
    // 返回 u→v→w→u，无环时返回三个 -1。路径上跨度最短的反向边必构成三角形。
    std::array<int, 3> triangle() const {
        auto p = path();
        int n = p.size();
        for (int d = 2; d < n; ++d)
            for (int i = 0; i + d < n; ++i)
                if (win[p[i + d]][p[i]])
                    return {p[i], p[i + 1], p[i + d]};
        return {-1, -1, -1};
    }
};
} // namespace cp
