#pragma once
// 增量凸包、支持删除的凸包、凸包分层和凸多边形三角剖分 DP。
// geo::DynamicHull<long long> ds; ds.insert({1,2}); ds.insert({2,3});
// ds.erase({1,2}); auto h = ds.hull();  // 删除后首次取凸包时重建
#include "convex_hull.hpp"
#include <set>
#include <map>
namespace geo {

// 仅插入时分别维护上下严格凸链。被新点淘汰的顶点不会再次出现，插入均摊 O(log n)。
template <class T> class IncrementalHull {
    using P = Point2d<T>;
    std::set<P> chains[2];
    static void add(std::set<P> &c, P p, int s) {
        auto [it, fresh] = c.insert(p);
        if (!fresh)
            return;
        // 若中间点破坏当前链的转向或与邻点共线，它不再是严格凸包顶点。
        auto bad = [&](auto i) {
            return i != c.begin() && std::next(i) != c.end() &&
                   orient(*std::prev(i), *i, *std::next(i)) * s <= 0;
        };
        if (bad(it)) {
            c.erase(it);
            return;
        }
        while (it != c.begin() && bad(std::prev(it)))
            c.erase(std::prev(it));
        while (std::next(it) != c.end() && bad(std::next(it)))
            c.erase(std::next(it));
    }

  public:
    void insert(P p) {
        add(chains[0], p, 1);
        add(chains[1], p, -1);
    }
    Polygon<T> hull() const {
        auto &l = chains[0];
        auto &r = chains[1];
        Polygon<T> out(l.begin(), l.end());
        if (r.size() > 2)
            out.insert(out.end(), std::next(r.rbegin()), std::prev(r.rend()));
        return out;
    }
};
// 保留所有输入点及其重复次数。删除后首次查询 O(n log n)，无删除时输出 O(h)。
template <class T> class DynamicHull {
    using P = Point2d<T>;
    std::multiset<P> points;
    IncrementalHull<T> current;
    bool dirty = false;

  public:
    void insert(P p) {
        points.insert(p);
        if (!dirty)
            current.insert(p);
    }
    // 只删除一个副本，若点不存在则返回 false。
    bool erase(P p) {
        auto i = points.find(p);
        if (i == points.end())
            return false;
        points.erase(i);
        dirty = true;
        return true;
    }
    Polygon<T> hull() {
        if (dirty) {
            current = {};
            for (auto p : points)
                current.insert(p);
            dirty = false;
        }
        return current.hull();
    }
};
// 逐层剥离边界上所有点，按原始下标返回从 1 开始的层号。重复点在同一层。
template <class T> std::vector<int> convex_layers(const Polygon<T> &p) {
    std::map<Point2d<T>, std::vector<int>> live;
    std::vector<int> layer(p.size());
    for (size_t i = 0; i < p.size(); ++i)
        live[p[i]].push_back(i);
    for (int k = 1; !live.empty(); ++k) {
        Polygon<T> q;
        for (auto &e : live)
            q.push_back(e.first);
        for (auto a : convex_hull(q, true)) {
            for (int i : live[a])
                layer[i] = k;
            live.erase(a);
        }
    }
    return layer;
}
// 最小代价三角剖分。cost(a,b,c) 接收三个顶点，总代价为各三角形代价之和。
// 按区间长度递增，枚举与边 (i,j) 构成三角形的第三点 k。O(n³) 时间，O(n²) 空间。
template <class T, class Cost> Real convex_triangulation_dp(const Polygon<T> &p, Cost cost) {
    int n = p.size();
    if (n < 3)
        return 0;
    std::vector<std::vector<Real>> dp(n, std::vector<Real>(n));
    for (int len = 2; len < n; ++len)
        for (int i = 0; i + len < n; ++i) {
            int j = i + len;
            dp[i][j] = INFINITY;
            for (int k = i + 1; k < j; ++k)
                dp[i][j] = std::min(dp[i][j], dp[i][k] + dp[k][j] + cost(p[i], p[k], p[j]));
        }
    return dp[0][n - 1];
}

} // namespace geo
