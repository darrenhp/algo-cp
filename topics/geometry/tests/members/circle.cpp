// 圆与线段求交无需额外引入反演和公切线模块。
#include "../../../../include/geometry/circle.hpp"
void circle_methods() {
    using namespace geo;
    const Circle c{{}, 2}, other{{4, 0}, 2};
    const Line<Real> l{{-3, 0}, {3, 0}};
    const Segment<Real> s{l.a, l.b};
    assert(c.contains(l.a / 2) && c.relation(l.a) == 1 && c.relation(l) == -1);
    assert(c.relation(other) == CircleRelation::ExternalTouch);
    assert(c.intersection(l) == c.intersection(s) && c.intersection(other)->size() == 1);
    assert(!c.intersection(c) && c.overlap_area(other) == 0);
    assert(c.tangent_points(l.a) == tangent_points(c, l.a));
}
