#pragma once
// 凸包下标、最远点对与旋转卡壳。以下示例假设 p 是至少含两个点的散点集。
// auto h = geo::convex_hull(p);
// auto [i, j] = geo::furthest_pair_indices(p);  // 原数组下标
// auto box = geo::bounding_boxes(h);
// auto a = geo::area(box.min_area);             // 最小外接矩形面积
#include "minkowski_sum.hpp"
#include "closest_pair.hpp"
#include "rotating_calipers.hpp"
#include <map>
namespace geo {

// 返回与 convex_hull 顺序一致的原始下标，重复坐标取第一次出现的位置。
template <class T> std::vector<int> convex_hull_indices(const Polygon<T> &p, bool keep = false) {
    std::map<Point2d<T>, int> index;
    for (int i = 0; i < int(p.size()); ++i)
        index.emplace(p[i], i);
    std::vector<int> ids;
    for (auto q : convex_hull(p, keep))
        ids.push_back(index.at(q));
    return ids;
}
// 按字典序从小到大返回严格下凸链，upper 为 true 时改取上凸链。
template <class T> Polygon<T> hull_chain(Polygon<T> p, bool upper = false) {
    std::sort(p.begin(), p.end());
    p.erase(std::unique(p.begin(), p.end()), p.end());
    Polygon<T> h;
    for (auto q : p) {
        while (h.size() > 1 && orient(h[h.size() - 2], h.back(), q) * (upper ? -1 : 1) <= 0)
            h.pop_back();
        h.push_back(q);
    }
    return h;
}
// 将点对映射回输入。两点重合时选用两个不同下标，要求输入中有足够的副本。
template <class T>
std::pair<int, int> pair_indices(const Polygon<T> &p, std::pair<Point2d<T>, Point2d<T>> pair) {
    int a = std::find(p.begin(), p.end(), pair.first) - p.begin();
    int b = std::find(p.begin() + (pair.first == pair.second ? a + 1 : 0), p.end(), pair.second) -
            p.begin();
    return {a, b};
}
// 散点最近点对的下标，O(n log n)，要求至少两个点。
template <class T> std::pair<int, int> closest_pair_indices(const Polygon<T> &p) {
    assert(p.size() >= 2);
    return pair_indices(p, *closest_pair(p));
}
// 非空严格逆时针凸包的最远点对，O(n)。散点请先求凸包。
template <class T> std::pair<Point2d<T>, Point2d<T>> furthest_pair(const Polygon<T> &h) {
    int n = h.size();
    assert(n);
    auto ans = std::make_pair(h.front(), h.back());
    auto best = (ans.first - ans.second).norm2();
    rotating_calipers(h, [&](int i, int j) {
        int k = (i + 1) % n;
        for (int t : {i, k})
            if (auto d = (h[t] - h[j]).norm2(); d > best) {
                best = d;
                ans = {h[t], h[j]};
            }
    });
    return ans;
}
// 接收散点，内部求凸包后将最远点对映射回原数组，O(n log n)。
template <class T> std::pair<int, int> furthest_pair_indices(const Polygon<T> &p) {
    assert(p.size() >= 2);
    return pair_indices(p, furthest_pair(convex_hull(p)));
}
// width 为凸包最小宽度。另两个字段分别存面积、周长最小的矩形的四个顶点。
struct BoundingBoxes {
    Real width;
    Polygon<Real> min_area, min_perimeter;
};
// 在非空严格逆时针凸包上同时求三种最优值，O(n)。点或线段返回宽度 0 的退化矩形。
template <class T> BoundingBoxes bounding_boxes(const Polygon<T> &h) {
    int n = h.size();
    assert(n);
    if (n < 3) {
        Polygon<Real> box{Point(h.front()), Point(h.back()), Point(h.back()), Point(h.front())};
        return {0, box, box};
    }
    BoundingBoxes ans{INFINITY, {}, {}};
    Real area_best = INFINITY, sum_best = INFINITY;
    multi_calipers(h, {{-1, 0}, {1, 0}, {0, 1}}, [&](int i, const auto &ids) {
        auto e = h[(i + 1) % n] - h[i];
        // 以 h[i] 为原点，矩形在边方向的投影为 [x,y]，在左法向的投影为 [0,z]。
        Real x = e.dot(h[ids[0]] - h[i]) / e.norm(), y = e.dot(h[ids[1]] - h[i]) / e.norm();
        Real z = e.det(h[ids[2]] - h[i]) / e.norm();
        ans.width = std::min(ans.width, z);
        auto u = e.normalized(), v = u.rot90(), o = Point(h[i]);
        auto box = [&]() {
            return Polygon<Real>{o + u * x, o + u * y, o + u * y + v * z, o + u * x + v * z};
        };
        if ((y - x) * z < area_best) {
            area_best = (y - x) * z;
            ans.min_area = box();
        }
        if (y - x + z < sum_best) {
            sum_best = y - x + z;
            ans.min_perimeter = box();
        }
    });
    return ans;
}
// 两个非空严格凸包的最近、最远距离。将距离问题转化为原点到 A + (-B) 的距离。
// 原点在差集内时最小距离为 0。两凸包都非退化时为 O(n+m)。
template <class T> std::pair<Real, Real> convex_distances(const Polygon<T> &a, Polygon<T> b) {
    assert(!a.empty() && !b.empty());
    for (auto &x : b)
        x = -x;
    auto h = minkowski_sum(a, b);
    Real lo = INFINITY, hi = 0;
    for (size_t i = 0; i < h.size(); ++i) {
        lo = std::min(lo, distance(Segment<T>{h[i], h[(i + 1) % h.size()]}, Point2d<T>{}));
        hi = std::max(hi, h[i].norm());
    }
    return {locate_convex(h, Point2d<T>{}) == Location::Outside ? lo : 0, hi};
}

} // namespace geo
