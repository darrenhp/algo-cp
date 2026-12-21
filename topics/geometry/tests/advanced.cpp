// 随机比较凸包查询、卡壳、半平面交与暴力算法，并用稠密 Prim 核对曼哈顿最小生成树。
#include "../../../include/geometry/geometry.hpp"
#include <random>
using namespace geo;
using V = Polygon<long long>;
using F = Polygon<Real>;
void close_to(Real a, Real b) {
    if (std::abs(a - b) > 1e-7L) {
        std::cerr << a << " vs " << b << std::endl;
        std::abort();
    }
}
int main() {
    std::mt19937 rng(451);
    auto point = [&]() { return IPoint{int(rng() % 31) - 15, int(rng() % 31) - 15}; };
    for (int it = 0; it < 2000; ++it) {
        V a(3 + rng() % 20), b(4 + rng() % 10);
        for (auto &p : a)
            p = point();
        for (auto &p : b)
            p = point();
        auto h = convex_hull(a), g = convex_hull(b);
        auto [i, j] = furthest_pair_indices(a);
        assert(i != j && (a[i] - a[j]).norm2() == diameter2(h));
        KDTree<long long> tree(a);
        auto nearest = manhattan_nearest(a);
        std::vector<long long> d(a.size(), 100000);
        d[0] = 0;
        long long cost = 0;
        for (int k = 0; k < int(a.size()); ++k) {
            int u = std::min_element(d.begin(), d.end()) - d.begin();
            cost += d[u];
            d[u] = 1000000;
            for (int t = 0; t < int(a.size()); ++t)
                if (d[t] < 1000000)
                    d[t] = std::min(d[t], manhattan(a[t], a[u]));
            int v = tree.nearest(a[k], k);
            for (int t = 0; t < int(a.size()); ++t)
                if (t != k) {
                    assert(manhattan(a[k], a[nearest[k]]) <= manhattan(a[k], a[t]));
                    assert((a[k] - a[v]).norm2() <= (a[k] - a[t]).norm2());
                }
        }
        for (auto e : manhattan_mst(a))
            cost -= std::get<0>(e);
        assert(!cost);
        if (h.size() < 3 || g.size() < 3)
            continue;
        F p(h.begin(), h.end()), q(g.begin(), g.end());
        close_to(area(convex_intersection_linear(p, q)), area(convex_intersection(p, q)));
        close_to(convex_union_area({p, q}), area(p) + area(q) - area(convex_intersection(p, q)));
        auto planes = polygon_to_halfplanes(p);
        auto extra = polygon_to_halfplanes(q);
        planes.insert(planes.end(), extra.begin(), extra.end());
        auto region = halfplane_region(planes);
        assert(region.type != RegionType::Unbounded);
        close_to(area(region.vertices), area(convex_intersection(p, q)));
        if (region.witness)
            for (auto l : planes)
                assert((l.b - l.a).det(*region.witness - l.a) > -1e-7);
        ConvexPolygon<long long> cp(h);
        for (auto x : b) {
            for (auto y : h)
                assert(h[cp.support(x)].dot(x) >= y.dot(x));
            if (cp.locate(x) == Location::Outside) {
                auto [s, t] = cp.tangents(x);
                for (auto y : h)
                    assert(orient(x, h[s], y) * orient(x, h[s], h[t]) >= 0 &&
                           orient(x, h[t], y) * orient(x, h[t], h[s]) >= 0);
            }
            if (x != a[0]) {
                Line<long long> l{x, a[0]};
                F hits;
                for (size_t k = 0; k < h.size(); ++k)
                    for (auto z : intersection(l, Segment<long long>{h[k], h[(k + 1) % h.size()]}))
                        if (std::none_of(hits.begin(), hits.end(),
                                         [&](auto v) { return near(v, z); }))
                            hits.push_back(z);
                auto result = cp.intersect(l);
                assert(hits.size() == result.size());
                for (auto y : hits)
                    assert(std::any_of(result.begin(), result.end(),
                                       [&](auto z) { return near(y, z); }));
            }
        }
        auto boxes = bounding_boxes(h);
        Real w = INFINITY, ar = INFINITY, per = INFINITY;
        for (size_t t = 0; t < p.size(); ++t) {
            auto u = (p[(t + 1) % p.size()] - p[t]).normalized();
            Real x = 0, y = 0, z = 0;
            for (auto a : p) {
                auto v = a - p[t];
                x = std::min(x, u.dot(v));
                y = std::max(y, u.dot(v));
                z = std::max(z, u.det(v));
            }
            w = std::min(w, z);
            ar = std::min(ar, (y - x) * z);
            per = std::min(per, 2 * (y - x + z));
        }
        close_to(boxes.width, w);
        close_to(area(boxes.min_area), ar);
        close_to(perimeter(boxes.min_perimeter), per);
    }
    F square{{0, 0}, {4, 0}, {4, 4}, {0, 4}};
    close_to(maximum_incircle(square).r, 2);
    close_to(polygon_union_area({square, square}), 16);
    close_to(shortest_path(visibility_graph(square, {0, 0}, {4, 4})), std::sqrt(32.L));
    auto rect = rectangle_union({{0, 0, 2, 2}, {1, 0, 3, 2}}, 2);
    assert(rect.area == 6 && rect.perimeter == 10 && rect.at_least[2] == 2);
    Circle c{{}, 1}, e{{1, 0}, 1};
    auto coverage = circle_coverage({c, e, c});
    close_to(coverage[1], 2 * pi - overlap_area(c, e));
    close_to(coverage[2], pi);
    close_to(coverage[3], overlap_area(c, e));
    close_to(overlap_area(c, square), pi / 4);
    assert(common_tangents(c, Circle{{3, 0}, 1})->size() == 4);
    assert(maximum_circle_cover({{0, 0}, {2, 0}, {1, 1}}, 1) == 3);
    assert(triangulate(F{{0, 0}, {4, 0}, {2, 1}, {4, 4}, {0, 4}}).size() == 3);
}
