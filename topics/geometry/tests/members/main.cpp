// 混合多个模块，检查与单头文件编译单元链接时无重复定义。
#include "../../../../include/geometry/linear.hpp"
#include "../../../../include/geometry/triangle_centers.hpp"
#include "../../../../include/geometry/convex_polygon.hpp"
void point_methods();
void line_methods();
void circle_methods();
void space_methods();
int main() {
    point_methods();
    line_methods();
    circle_methods();
    space_methods();
    using namespace geo;
    const IPoint o{}, x{3, 0}, y{0, 4};
    const Triangle<long long> t{o, x, y};
    assert(t.incircle()->r == 1 && t.circumcircle()->r == 2.5);
    assert(t.locate(o) == Location::Boundary && near(t.orthocenter(), {}));
    assert(near(t.fermat_point(), fermat_point(Triangle<Real>{{}, {3, 0}, {0, 4}})));
    const ConvexPolygon<long long> h({o, x, y});
    assert(h.area() == 6 && h.area2() == 12 && h.diameter2() == 25 &&
           near(*h.centroid(), t.centroid()));
    const Ray<long long> r{o, x}, q{x, y};
    const Segment<long long> s{x, y};
    assert(r.contains(x) && r.intersects(q) && r.intersects(s) && r.intersection(s).size() == 1);
    assert(r.distance(q) == 0 && r.distance(s) == 0 && r.distance(y) == 4);
}
