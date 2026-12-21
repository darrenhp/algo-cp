// 逐项检查返回值约定，覆盖退化输入、方向与符号、下标以及精确计算的溢出异常。
#include "../../../include/geometry/geometry.hpp"
using namespace geo;
int main() {
    static_assert(IPoint{3, 4}.norm2() == 25);
    static_assert(IPoint{1, 2} < IPoint{2, 1});
    IPoint input[]{{0,0}, {0,1}, {1,1}, {1,0}, {0,0}};
    auto filtered = input | std::views::filter([](IPoint p) { return p.x || p.y; });
    assert(convex_hull(filtered).size() == 3 && convex_hull(input).size() == 4);
    auto pair = closest_pair(filtered);
    assert(pair && (pair->first - pair->second).norm2() == 1);
    using P = Polygon<Real>;
    Point o{}, x{1, 0}, y{0, 1}, z{1, 1};
    assert(ccw(o, x, x * 2) == -2 && ccw(o, x, -x) == 2 && ccw(o, x, x / 2) == 0);
    assert(near(z * x / x, z) && near(y * y, -x));
    auto l = line_abc(1, 0, -1);
    assert(near(projection(l, o), x));
    assert(perpendicular(l, Line<Real>{o, x}));
    assert(near(projection(angle_bisector(x, o, y), x), z / 2));
    Ray<Real> r{o, x};
    assert(intersection(r, Segment<Real>{-x, x}).size() == 2);
    assert(!intersects(r, Segment<Real>{-x, -x * 2}));
    assert(!intersects(r, Ray<Real>{-x, -x * 2}));
    assert(intersects(l, r));
    assert(halfplane_region({{o, x}, {y, z}}).type == RegionType::Unbounded);
    assert(halfplane_region({{y, z}, {x, o}}).type == RegionType::Empty);
    P square{o, x, z, y};
    auto h = polygon_to_halfplanes(square);
    h.push_back({y, z});
    assert(halfplane_region(h).vertices.size() == 2);
    assert(is_simple(square) && is_convex(square) && !is_simple(P{o, z, x, y}));
    assert(near(centroid(polygon_kernel(square)).value(), z / 2));
    assert(almost_equal(intersection_length(square, {o, z}), std::sqrt(2.L)));
    assert(almost_equal(convex_union_area({square, square}), 1));
    auto [inside, boundary] = pick({{0, 0}, {2, 0}, {2, 2}, {0, 2}});
    assert(inside == 1 && boundary == 8);
    auto [lo, hi] = convex_distances(square, P{x * 2, x * 3, x * 3 + y, x * 2 + y});
    assert(lo == 1 && almost_equal(hi, std::sqrt(10.L)));
    assert(convex_triangulation_dp(square, [](Point, Point, Point) { return 1; }) == 2);
    assert(convex_layers(P{o, x, z, y, z / 2}) == std::vector<int>({1, 1, 1, 1, 2}));
    auto t = from_sides(5, 4, 3).value();
    assert(heron(3, 4, 5) == 6 && near(orthocenter(t), o));
    assert(almost_equal(nine_point_circle(t).r, 1.25));
    assert(almost_equal(excircle(t.a, t.b, t.c).r, 6));
    assert(congruent(t, t) && similar(t, t));
    assert(almost_equal(barycentric(t, centroid(t))[0], 1.L / 3));
    Triangle<Real> eq{o, x, x.rotate(pi / 3)};
    assert(near(fermat_point(eq), centroid(eq)));
    Circle c{o, 2};
    assert(near(invert(c, invert(c, z)), z));
    assert(std::holds_alternative<Line<Real>>(invert(c, Circle{x, 1})));
    assert(std::holds_alternative<Line<Real>>(apollonius_locus(x, y, 1)));
    auto solutions = apollonius({o, 0}, {x, 0}, {y, 0});
    assert(solutions.size() == 1 && near(solutions[0].center, z / 2));
    assert(near(*intersection(Line<Real>{x, y}, Line<Real>{o, z}), z / 2));
    assert(angular_order(P{x, y, -y, -x}, o) == std::vector<int>({2, 0, 1, 3}));
    assert(!(Measured(1) - Measured(1)).certain_sign());
    bool overflow = false;
    try {
        auto m = std::numeric_limits<long long>::max();
        exact_orient({-m, -m}, {m, -m}, {-m, m});
    } catch (const std::overflow_error &) {
        overflow = true;
    }
    assert(overflow);
}
