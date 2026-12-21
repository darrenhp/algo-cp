// 基础几何边界用例与随机对拍。用枚举点对、点集两两求和及枚举边界圆验证优化算法。
#include "../../../include/geometry/geometry.hpp"
using namespace geo;
using S = Segment<long long>;
using V = Polygon<long long>;
int main() {
    IPoint o{}, x{4, 0}, y{0, 4}, z{4, 4};
    assert(orient(o, {5000000000LL, 0}, {0, 5000000000LL}) == 1);
    assert(intersection(S{o, z}, S{x, y}) == Polygon<Real>({{2, 2}}));
    assert(intersection(S{x, o}, S{{1, 0}, {5, 0}}) == Polygon<Real>({{1, 0}, {4, 0}}));
    assert(intersection(S{o, o}, S{o, x}).size() == 1);
    assert(!intersects(S{o, o}, S{x, y}));
    assert(distance(S{o, x}, S{y, z}) == 4);
    assert(near(reflection(Line<long long>{o, x}, y), {0, -4}));
    assert(!intersection(Line<long long>{o, x}, Line<long long>{y, z}));
    V p{o, x, z, y};
    assert(area2(p) == 32 && near(*centroid(p), {2, 2}));
    auto cut = convex_cut(p, Line<long long>{o, z});
    assert(area(cut) == 8);
    Polygon<Real> square(p.begin(), p.end());
    auto part = convex_intersection(square, {{2, 2}, {6, 2}, {6, 6}, {2, 6}});
    assert(area(part) == 4 && near(*centroid(part), {3, 3}));
    auto edge = convex_intersection(square, {{4, 0}, {5, 0}, {5, 4}, {4, 4}});
    assert(edge.size() == 2 && area(edge) == 0);
    assert(convex_hull(V{o, x, o, {1, 0}}, true) == V({o, {1, 0}, x}));
    assert(!closest_pair(V{o}));
    assert(!minimum_enclosing_circle({}));
    assert(!circumcircle({0, 0}, {0, 1}, {0, 2}));
    assert(near(incircle({0, 0}, {3, 0}, {0, 4})->center, {1, 1}));
    Circle c{{}, 2};
    assert(!intersection(c, c));
    assert(intersection(c, Circle{{4, 0}, 2})->size() == 1);
    assert(intersection(c, Circle{{1, 0}, 2})->size() == 2);
    assert(intersection(c, Line<Real>{{0, 0}, {1, 0}}).size() == 2);
    assert(near(tangent_points(c, {2, 0})[0], {2, 0}));
    assert(std::abs(overlap_area(c, c) - 4 * std::acos(-1.L)) < eps);
    std::mt19937 rng(123);
    auto random_point = [&]() { return IPoint{int(rng() % 15) - 7, int(rng() % 15) - 7}; };
    for (int it = 0; it < 3000; ++it) {
        V a(2 + rng() % 15), b(1 + rng() % 10), sums;
        for (auto &u : a)
            u = random_point();
        for (auto &v : b)
            v = random_point();
        for (auto u : a)
            for (auto v : b)
                sums.push_back(u + v);
        auto h = convex_hull(a);
        assert(minkowski_sum(h, convex_hull(b)) == convex_hull(sums));
        for (auto q : b)
            assert(locate_convex(h, q) == locate(h, q));
        Wide<long long> low = 1000, high = 0;
        for (size_t i = 0; i < a.size(); ++i) {
            assert(locate_convex(h, a[i]) != Location::Outside);
            for (size_t j = 0; j < i; ++j) {
                auto d = (a[i] - a[j]).norm2();
                low = std::min(low, d);
                high = std::max(high, d);
            }
        }
        auto [u, v] = *closest_pair(a);
        assert((u - v).norm2() == low && diameter2(h) == high);
        Polygon<Real> f(a.begin(), a.end());
        auto disk = *minimum_enclosing_circle(f);
        for (auto q : f)
            assert(contains(disk, q));
        if (it < 300) {
            auto check = [&](Circle t) {
                if (t.r >= disk.r - eps)
                    return;
                for (auto q : f)
                    if (!contains(t, q))
                        return;
                assert(false);
            };
            for (auto i : f)
                for (auto j : f) {
                    check({(i + j) / 2, distance(i, j) / 2});
                    for (auto k : f)
                        if (auto t = circumcircle(i, j, k))
                            check(*t);
                }
        }
    }
}
