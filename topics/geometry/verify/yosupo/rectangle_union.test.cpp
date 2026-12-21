#define PROBLEM "https://judge.yosupo.jp/problem/area_of_union_of_rectangles"
// 按左下、右上读入整数矩形。面积用 128 位累加，在题目范围内可转为 long long 输出。
#include "../../../../include/geometry/rectangle_union.hpp"
int main() {
    int n;
    std::cin >> n;
    std::vector<geo::Box<long long>> p(n);
    for (auto &[a, b, c, d] : p)
        std::cin >> a >> b >> c >> d;
    std::cout << static_cast<long long>(geo::rectangle_union(p).area) << '\n';
}
