#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/problems/CGL_7_H"
// 以原点为圆心，按多边形边界顺序累加圆盘交面积。
#define ERROR 1e-7
#include "../../../../include/geometry/circle_union.hpp"
#include <iomanip>
int main() {
    int n;
    geo::Real r;
    std::cin >> n >> r;
    geo::Polygon<geo::Real> p(n);
    for (auto &q : p)
        std::cin >> q;
    std::cout << std::fixed << std::setprecision(14) << geo::overlap_area({{}, r}, p) << '\n';
}
