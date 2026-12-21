// 仅包含点的头文件，确认没有反向依赖线段和多边形。
#include "../../../../include/geometry/point2d.hpp"
void point_methods() {
    const geo::IPoint a{}, b{3, 0}, c{0, 4};
    assert(b.distance(c) == 5);
    assert(a.orient(b, c) == 1 && a.ccw(b, c) == 1);
    assert(b.angle(c) == geo::angle(b, c));
    assert(c.directed_angle(b) == geo::directed_angle(c, b));
}
