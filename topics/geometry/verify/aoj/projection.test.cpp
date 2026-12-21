#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/problems/CGL_1_A"
// 固定一条直线，依次输出查询点在直线上的垂足。
#define ERROR 1e-8
#include "../../../../include/geometry/line.hpp"
#include <iomanip>
int main() {
    geo::Line<geo::Real> l;
    int q;
    std::cin >> l.a >> l.b >> q;
    std::cout << std::fixed << std::setprecision(15);
    while (q--) {
        geo::Point p;
        std::cin >> p;
        std::cout << geo::projection(l, p) << '\n';
    }
}
