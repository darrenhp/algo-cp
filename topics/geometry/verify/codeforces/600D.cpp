// 两圆交面积。包含、外切和内切都交给库处理。
#include "../../../../include/geometry/circle.hpp"
#include <iomanip>
int main() {
    geo::Circle a, b;
    std::cin >> a.center >> a.r >> b.center >> b.r;
    std::cout << std::setprecision(16) << geo::overlap_area(a, b) << '\n';
}
