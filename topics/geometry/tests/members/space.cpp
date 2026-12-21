// 三维接口与二维接口分开编译，再链接到同一测试程序。
#include "../../../../include/geometry/space.hpp"
void space_methods() {
    using namespace geo;
    const Vec3 o{}, x{1, 0, 0}, y{0, 1, 0}, z{0, 0, 1};
    const Line3d l{o, x}, m{z, z + y};
    const Plane xy{o, z}, yz{o, x};
    const Sphere ball{o, 1}, other{x, 1};
    const Triangle3d t{o, x, y};
    assert(l.distance(m) == 1 && l.distance(y) == 1 && l.projection(y).norm() == 0);
    assert(l.closest_points(m).first.norm() == 0);
    assert(xy.projection(z).norm() == 0 && xy.reflection(z).z == -1 && xy.distance(z) == 1);
    assert(xy.intersection(yz) && yz.intersection(l));
    assert(t.area() == 0.5 && t.ray_triangle(z, -z));
    assert(ball.volume() == volume(ball) && ball.contains(x) && ball.intersection(xy));
    assert(ball.intersection(other) && ball.overlap_volume(other) == overlap_volume(ball, other));
}
