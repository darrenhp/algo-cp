#pragma once
// 多边形顶点沿边界依次给出，末尾不重复首点。除凸裁剪外，各接口均可用于凹简单多边形。
#include "line.hpp"
namespace geo {
enum class Location { Outside, Boundary, Inside };
// 有符号二倍面积，逆时针为正。以首点为原点做三角形面积的代数和。
template <class T> Wide<T> area2(const Polygon<T> &p) {
    Wide<T> sum = 0;
    for (size_t i = 1; i + 1 < p.size(); ++i)
        sum += (p[i] - p[0]).det(p[i + 1] - p[0]);
    return sum;
}
template <class T> Real area(const Polygon<T> &p) { return std::abs(Real(area2(p))) / 2; }
// 按有向面积加权求均匀薄片的重心，面积为零时返回空。
template <class T> std::optional<Point> centroid(const Polygon<T> &p) {
    auto s = area2(p);
    if (!sign(s))
        return {};
    Point g;
    for (size_t i = 1; i + 1 < p.size(); ++i) {
        auto a = p[i] - p[0], b = p[i + 1] - p[0];
        g = g + (Point(a) + Point(b)) * a.det(b);
    }
    return Point(p[0]) + g / (3.L * s);
}
// 射线法 O(n)。先判断边界，再用左闭右开的纵坐标区间避免顶点被重复计数。
template <class T> Location locate(const Polygon<T> &p, Point2d<T> q) {
    bool in = false;
    for (size_t i = 0; i < p.size(); ++i) {
        auto a = p[i], b = p[(i + 1) % p.size()];
        if (contains(Segment<T>{a, b}, q))
            return Location::Boundary;
        if (a.y > b.y)
            std::swap(a, b);
        if (a.y <= q.y && q.y < b.y && orient(a, b, q) > 0)
            in = !in;
    }
    return in ? Location::Inside : Location::Outside;
}
// O(n) 保留凸多边形在有向直线 l 左侧及线上的部分。结果可以是空集、点或线段。
template <class T> Polygon<Real> convex_cut(const Polygon<T> &p, Line<T> l) {
    Polygon<Real> out;
    for (size_t i = 0; i < p.size(); ++i) {
        auto a = p[i], b = p[(i + 1) % p.size()];
        int x = orient(l.a, l.b, a), y = orient(l.a, l.b, b);
        if (x >= 0)
            out.push_back(Point(a));
        if (x * y < 0) {
            auto q = intersection(l, Line<T>{a, b});
            if (q && (out.empty() || !near(out.back(), *q)))
                out.push_back(*q);
        }
    }
    if (out.size() > 1 && near(out.front(), out.back()))
        out.pop_back();
    return out;
}

// 按 clip 的每条边依次裁剪 region。clip 须逆时针且面积非零。
// 若两者都是正面积凸多边形，可用 halfplane.hpp 中的 convex_intersection_linear 加速。
inline Polygon<Real> convex_intersection(Polygon<Real> region, const Polygon<Real> &clip) {
    assert(area2(clip) > 0);
    for (size_t i = 0; i < clip.size() && !region.empty(); ++i) {
        region = convex_cut(region, Line<Real>{clip[i], clip[(i + 1) % clip.size()]});
    }
    return region;
}
} // namespace geo
