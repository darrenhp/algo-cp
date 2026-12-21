// 仅包含 line.hpp，检查原有聚合初始化、结构化绑定和成员重载。
#include "../../../../include/geometry/line.hpp"
void line_methods() {
    using namespace geo;
    const IPoint p{2, 1};
    const Line<long long> l{{0, 0}, {4, 0}}, m{{2, -2}, {2, 2}};
    const Segment<long long> s{l.a, l.b}, t{m.a, m.b};
    auto [a, b] = s;
    assert(s.length() == a.distance(b));
    assert(l.parallel(l) && l.perpendicular(m) && l.distance(m) == 0);
    assert(l.projection(p) == Point(2, 0) && l.reflection(p) == Point(2, -1));
    assert(l.distance(p) == 1 && l.intersects(t) && l.intersection(m) == intersection(l, m));
    assert(l.intersection(s).size() == 2 && !l.intersection(l));
    assert(s.contains(a) && s.distance(p) == 1 && s.intersects(t) && s.distance(t) == 0);
    assert(s.intersection(t) == intersection(s, t));
}
