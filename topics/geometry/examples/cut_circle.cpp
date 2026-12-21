// 先对整数点集求凸包，再保留有向直线的左侧。
// 裁剪后用浮点顶点求最小覆盖圆，输出剩余面积、圆心和半径，空集输出 EMPTY。
#include "../../../include/geometry/convex_hull.hpp"
#include "../../../include/geometry/minimum_enclosing_circle.hpp"
#include <iomanip>
int main() {
    int n;
    std::cin >> n;
    geo::Polygon<long long> p(n);
    for (auto &q : p)
        std::cin >> q;
    geo::Line<long long> l;
    std::cin >> l.a >> l.b;
    auto region = geo::convex_cut(geo::convex_hull(p), l);
    auto disk = geo::minimum_enclosing_circle(region);
    if (!disk)
        std::cout << "EMPTY\n";
    else
        std::cout << std::fixed << std::setprecision(12) << geo::area(region) << ' ' << disk->center
                  << ' ' << disk->r << '\n';
}
