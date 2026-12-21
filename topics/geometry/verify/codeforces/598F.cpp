// 输入至多两位小数。坐标统一扩大 100 倍，顶点穿越、共线和相切均用整数判断。
#include "../../../../include/geometry/line_section.hpp"
#include <iomanip>

int main() {
    auto read = []() {
        geo::Point p;
        std::cin >> p;
        return geo::IPoint{std::llround(100 * p.x), std::llround(100 * p.y)};
    };
    int n, m;
    std::cin >> n >> m;
    geo::Polygon<long long> p(n);
    for (auto &q : p)
        q = read();
    std::cout << std::fixed << std::setprecision(12);
    while (m--) {
        geo::Line<long long> line{read(), read()};
        std::cout << geo::intersection_length(p, line) / 100 << '\n';
    }
}
