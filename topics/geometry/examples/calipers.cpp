// 演示从无序整数点集求凸包、找对踵点、选最大面积四边形，并映射回输入编号。
// 输入 n 和 n 对坐标。首行输出对踵点对数量与最小外接平行四边形面积。
// 次行输出最大面积内接四边形的四个原始下标（从 0 开始），凸包不足四点输出 NONE。
#include "../../../include/geometry/calipers.hpp"
#include "../../../include/geometry/inscribed_polygon.hpp"
#include "../../../include/geometry/support_lines.hpp"
#include <iomanip>

int main() {
    int n;
    if (!(std::cin >> n))
        return 0;
    geo::Polygon<long long> p(n), h;
    for (auto &q : p)
        std::cin >> q;

    auto ids = geo::convex_hull_indices(p);
    for (int i : ids)
        h.push_back(p[i]);

    auto box = geo::minimum_area_parallelogram(h);
    std::cout << geo::antipodal_pairs(h).size() << ' ' << std::fixed << std::setprecision(9)
              << geo::area(box) << '\n';
    auto quad = geo::maximum_area_quadrilateral(h);
    if (!quad) {
        std::cout << "NONE\n";
        return 0;
    }
    for (int j = 0; j < 4; ++j)
        std::cout << ids[quad->indices[j]] << (j == 3 ? '\n' : ' ');
}
