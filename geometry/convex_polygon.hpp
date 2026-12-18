#pragma once
// 严格逆时针凸包的二分查询，要求至少三个点。构造 O(n)，定位、支撑点、交点和切线查询 O(log n)。
// geo::ConvexPolygon<long long> poly(h);
// int i = poly.support({1, 2});  // h[i] 最大化 x + 2y
// if (poly.locate(q) == geo::Location::Outside) { auto [a,b] = poly.tangents(q); }
#include "convex_hull.hpp"
namespace geo {

template <class T> class ConvexPolygon {
    using P = Point2d<T>;
    Polygon<T> h;
    int n, start = 0;
    P edge(int i) const { return h[(i + 1) % n] - h[i]; }
    static bool less_dir(P u, P v) {
        auto second = [](P p) { return p.y < 0 || (p.y == 0 && p.x < 0); };
        return second(u) != second(v) ? second(u) < second(v) : u.det(v) > 0;
    }

  public:
    explicit ConvexPolygon(Polygon<T> p) : h(std::move(p)), n(h.size()) {
        assert(n >= 3);
        for (int i = 1; i < n; ++i)
            if (less_dir(edge(i), edge(start)))
                start = i;
    }
    const Polygon<T> &vertices() const { return h; }
    // 以下统计接口直接读取内部顶点，均为 O(n)，不复制凸包。
    Wide<T> area2() const { return geo::area2(h); }
    Real area() const { return geo::area(h); }
    Wide<T> diameter2() const { return geo::diameter2(h); }
    std::optional<Point> centroid() const { return geo::centroid(h); }
    Location locate(P q) const { return locate_convex(h, q); }
    // 在按极角排列的边向量中二分 d 的左法向，找到点积由增转减的顶点。
    int support(P d) const {
        int l = 0, r = n;
        while (l < r) {
            int m = (l + r) / 2;
            if (less_dir(edge((start + m) % n), d.rot90()))
                l = m + 1;
            else
                r = m;
        }
        return (start + l) % n;
    }
    // 与直线相交，返回零、一或两个点。若整条边重合，返回该边两端。
    Polygon<Real> intersect(Line<T> line) const {
        auto normal = (line.b - line.a).rot90();
        int a = support(normal), b = support(-normal);
        auto side = [&](int i) { return orient(line.a, line.b, h[i % n]); };
        if (side(a) < 0 || side(b) > 0)
            return {};
        for (int i : {a, b})
            if (!side(i)) {
                for (int j : {(i + 1) % n, (i + n - 1) % n})
                    if (!side(j))
                        return {Point(h[i]), Point(h[j])};
                return {Point(h[i])};
            }
        // 沿法向的两个极值点将边界分成两条单调链，各自二分过线的位置。
        auto hit = [&](int l, int r) {
            if (r < l)
                r += n;
            while (r - l > 1) {
                int m = (l + r) / 2;
                if (side(m) == side(l))
                    l = m;
                else
                    r = m;
            }
            return side(r) ? *intersection(line, Line<T>{h[l % n], h[r % n]}) : Point(h[r % n]);
        };
        return {hit(a, b), hit(b, a)};
    }
    // 仅接受严格外点，返回两条切线的接触顶点下标。
    std::pair<int, int> tangents(P q) const {
        assert(locate(q) == Location::Outside);
        auto visible = [&](int i) { return orient(h[i % n], h[(i + 1) % n], q) < 0; };
        // 在以顶点 0 为中心的扇形中找到一条可见边。
        int a = 0;
        if (!visible(0)) {
            if (visible(n - 1))
                a = n - 1;
            else {
                int l = 1, r = n - 1;
                while (r - l > 1) {
                    int m = (l + r) / 2;
                    if (orient(h[0], h[m], q) >= 0)
                        l = m;
                    else
                        r = m;
                }
                a = l;
            }
        }
        int b = support(h[0] - q);
        if (visible(b))
            b = (b + n - 1) % n;
        assert(visible(a) && !visible(b));
        // 可见边在环上构成连续区间，其两端就是切点。
        auto transition = [&](int l, int r) {
            if (r < l)
                r += n;
            while (r - l > 1) {
                int m = (l + r) / 2;
                if (visible(m) == visible(l))
                    l = m;
                else
                    r = m;
            }
            return r % n;
        };
        return {transition(b, a), transition(a, b)};
    }
};

} // namespace geo
