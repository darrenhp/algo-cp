// 固定最近蓝点 b，最优半径等于圆心到 b 的距离。圆内有红点 r 等价于
// 圆心在垂直平分线的 r 侧（含边界）。裁剪后距离是凸函数，最大值在顶点取得。
#include "../../../../include/geometry/convex_hull.hpp"
#include "../../../../include/geometry/halfplane.hpp"
#include "../../../../include/geometry/linear.hpp"
#include <iomanip>

int main() {
    using namespace geo;
    int n, m;
    std::cin >> n >> m;
    Polygon<Real> red(n), blue(m);
    for (auto &p : red)
        std::cin >> p;
    for (auto &p : blue)
        std::cin >> p;
    // 凸包外或边界上的红点存在分离直线，沿外法线可以无限增大半径。
    auto hull = convex_hull(blue);
    for (auto r : red)
        if (locate_convex(hull, r) != Location::Inside) {
            std::cout << "-1\n";
            return 0;
        }

    // 有限解的候选顶点是三个输入点的外心。整数非共线三角形面积至少 1/2，
    // 边长小于 15000，由 R=abc/(4S) 得半径小于 2e12，故窗口不会截掉最优解。
    constexpr Real w = 4e12L;
    const auto window = polygon_to_halfplanes(Polygon<Real>{{-w, -w}, {w, -w}, {w, w}, {-w, w}});
    Real best = 0;
    for (auto b : blue) {
        auto constraints = window;
        for (auto q : blue)
            if (q != b)
                constraints.push_back(perpendicular_bisector(b, q));
        auto cell = halfplane_intersection(std::move(constraints));
        for (auto r : red)
            for (auto c : convex_cut(cell, perpendicular_bisector(r, b)))
                best = std::max(best, distance(c, b));
    }
    std::cout << std::setprecision(16) << best << '\n';
}
