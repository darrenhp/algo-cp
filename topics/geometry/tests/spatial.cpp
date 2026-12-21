// 用立方体和随机点云检查三维凸包与覆盖球，另验平面图、动态凸包、剖分及扫描线。
#include "../../../include/geometry/geometry.hpp"
using namespace geo;
using F = Polygon<Real>;
void check(Real x, Real y) { assert(std::abs(x - y) < 1e-7); }
int main() {
    std::vector<Vec3> cube;
    for (int i = 0; i < 8; ++i)
        cube.push_back({Real(i & 1), Real(i >> 1 & 1), Real(i >> 2 & 1)});
    auto hull = convex_hull3d(cube);
    auto s = polyhedron(cube, hull);
    check(s.volume, 1);
    check(s.area, 6);
    check(distance(s.centroid, {.5, .5, .5}), 0);
    auto ball = minimum_enclosing_sphere(cube).value();
    check(ball.r, std::sqrt(.75));
    Vec3 o{}, x{1, 0, 0}, y{0, 1, 0}, z{0, 0, 1};
    check(distance(rotate(x, z, pi / 2), y), 0);
    check(distance(Line3d{o, x}, Line3d{z, z + y}), 1);
    check(distance(ray_triangle(z, -z, {o, x, y}).value(), o), 0);
    check(overlap_volume({o, 1}, {x, 1}), 5 * pi / 12);
    assert(convex_hull3d({o, x, y, x + y}).empty());
    auto l = intersection(Plane{x, x}, Plane{y, y}).value();
    check(distance(l, x + y), 0);
    F square{{0, 0}, {1, 0}, {1, 1}, {0, 1}};
    check(enclosing_ellipse(square)->area(), pi / 2);
    assert(near(geometric_median(square), {.5, .5}));
    assert(delaunay(square).size() == 2);
    auto cells = voronoi(square, square);
    for (auto &p : cells)
        check(area(p), .25);
    assert(euclidean_mst(square).size() == 3);
    auto arr = arrangement({{{0, 0}, {1, 0}},
                            {{1, 0}, {1, 1}},
                            {{1, 1}, {0, 1}},
                            {{0, 1}, {0, 0}},
                            {{0, 0}, {1, 1}},
                            {{0, 1}, {1, 0}}});
    assert(arr.vertices.size() == 5 && arr.walks.size() == 5 && arr.locate_face({.1, .5}) >= 0);
    auto q = *exact_intersection({{0, 0}, {1, 1}}, {{1, 0}, {0, 1}});
    assert(q.x == Rational(1, 2) && q.y == q.x);
    assert(incircle_sign({0, 0}, {4, 0}, {0, 4}, {1, 1}) == 1);
    assert(orient(RationalPoint{{0}, {0}}, RationalPoint{{1}, {0}}, q) == 1);
    std::mt19937 rng(99);
    for (int test = 0; test < 4000; ++test) {
        auto val = [&]() { return int(rng() % 15) - 7; };
        auto pt = [&]() { return IPoint{val(), val()}; };
        std::vector<Segment<long long>> seg;
        bool ok = false;
        DynamicHull<long long> dh;
        Polygon<long long> points;
        int n = 2 + rng() % 15;
        for (int i = 0; i < n; ++i) {
            Segment<long long> a{pt(), pt()};
            for (auto b : seg)
                ok |= intersects(a, b);
            seg.push_back(a);
            points.push_back(a.a);
            dh.insert(a.a);
            assert(dh.hull() == convex_hull(points));
        }
        assert((any_intersection(seg).first != -1) == ok);
        dh.erase(points.back());
        points.pop_back();
        assert(dh.hull() == convex_hull(points));
        std::sort(points.begin(), points.end());
        points.erase(std::unique(points.begin(), points.end()), points.end());
        size_t swaps = 0;
        rotating_swaps(points, [&](auto &, int, int) { ++swaps; });
        assert(2 * swaps == points.size() * (points.size() - 1));
        F sites(points.begin(), points.end());
        Real area_sum = 0;
        for (auto [i, j, k] : delaunay(sites)) {
            auto disk = circumcircle(sites[i], sites[j], sites[k]).value();
            for (auto a : sites)
                assert(distance(a, disk.center) >= disk.r - 1e-7);
            area_sum += area(F{sites[i], sites[j], sites[k]});
        }
        check(area_sum, area(convex_hull(sites)));
        std::vector<Vec3> cloud;
        for (int i = 0; i < n; ++i)
            cloud.push_back({Real(val()), Real(val()), Real(val())});
        auto enclosing = minimum_enclosing_sphere(cloud).value();
        for (auto a : cloud)
            assert(contains(enclosing, a));
        for (auto [a, b, c] : convex_hull3d(cloud))
            for (auto v : cloud)
                assert((cloud[b] - cloud[a]).triple(cloud[c] - cloud[a], v - cloud[a]) <= 0);
    }
}
