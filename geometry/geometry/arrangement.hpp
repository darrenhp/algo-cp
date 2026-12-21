#pragma once
// 将线段交点作为顶点拆边，构造平面图的半边与边界游走。两两求交，适合中小规模。
// auto g = geo::arrangement(segments);
// int id = g.locate_face(q);  // id >= 0 时用 g.walks[id] 访问对应边界
#include "polygon.hpp"
#include <set>
#include <map>
namespace geo {

struct Arrangement {
    // 每条无向边有两条半边。twin 指反向半边，next 沿左侧区域的边界前进。
    struct HalfEdge {
        int from, to, twin, next, walk;
    };
    Polygon<Real> vertices;
    std::vector<HalfEdge> edges;
    std::vector<Polygon<Real>> walks;
    // 返回包含 p 的面积最小的正向边界编号，外部返回 -1。非连通图的多个边界不会自动合并成一个带孔面。
    int locate_face(Point p) const {
        int best = -1;
        for (int i = 0; i < int(walks.size()); ++i)
            if (area2(walks[i]) > 0 && locate(walks[i], p) != Location::Outside &&
                (best < 0 || area(walks[i]) < area(walks[best])))
                best = i;
        return best;
    }
};
inline Arrangement arrangement(const std::vector<Segment<Real>> &s) {
    Arrangement g;
    std::vector<std::vector<int>> adj;
    std::multimap<Real, int> by_x;
    // 先按横坐标缩小搜索范围，再按距离容差合并同一交点。
    auto vertex = [&](Point p) {
        for (auto it = by_x.lower_bound(p.x - eps); it != by_x.end() && it->first <= p.x + eps;
             ++it)
            if (near(g.vertices[it->second], p))
                return it->second;
        int k = g.vertices.size();
        g.vertices.push_back(p);
        adj.emplace_back();
        by_x.emplace(p.x, k);
        return k;
    };
    std::set<std::pair<int, int>> used;
    for (auto e : s) {
        Polygon<Real> points{e.a, e.b};
        for (auto f : s)
            for (auto p : intersection(e, f))
                points.push_back(p);
        std::sort(points.begin(), points.end(),
                  [&](Point a, Point b) { return (a - e.a).norm2() < (b - e.a).norm2(); });
        int a = vertex(e.a);
        for (auto p : points) {
            int b = vertex(p);
            if (a != b && used.emplace(std::min(a, b), std::max(a, b)).second) {
                int i = g.edges.size();
                adj[a].push_back(i);
                adj[b].push_back(i + 1);
                g.edges.push_back({a, b, i + 1, -1, -1});
                g.edges.push_back({b, a, i, -1, -1});
            }
            a = b;
        }
    }
    // 出边按极角排序。沿入边到达顶点后，取其反向边的顺时针相邻边以保持区域在左侧。
    for (auto &ids : adj) {
        auto dir = [&](int i) {
            auto e = g.edges[i];
            return g.vertices[e.to] - g.vertices[e.from];
        };
        std::sort(ids.begin(), ids.end(),
                  [&](int i, int j) { return argument_less(dir(i), dir(j)); });
        for (size_t k = 0; k < ids.size(); ++k)
            g.edges[ids[k] ^ 1].next = ids[(k + ids.size() - 1) % ids.size()];
    }
    for (int i = 0; i < int(g.edges.size()); ++i)
        if (g.edges[i].walk < 0) {
            Polygon<Real> walk;
            for (int j = i; g.edges[j].walk < 0; j = g.edges[j].next) {
                g.edges[j].walk = g.walks.size();
                walk.push_back(g.vertices[g.edges[j].from]);
            }
            g.walks.push_back(walk);
        }
    return g;
}

} // namespace geo
