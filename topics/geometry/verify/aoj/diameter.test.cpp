#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/problems/CGL_4_B"
// 先求严格凸包以去掉共线中间点，再用卡壳求直径平方并开方。
#define ERROR 1e-7
#include "../../../../include/geometry/convex_hull.hpp"
#include <iomanip>
int main() {
    int n;
    std::cin >> n;
    geo::Polygon<geo::Real> p(n);
    for (auto &q : p)
        std::cin >> q;
    std::cout << std::fixed << std::setprecision(14)
              << std::sqrt(geo::diameter2(geo::convex_hull(p))) << '\n';
}
