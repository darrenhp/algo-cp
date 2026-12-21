#define PROBLEM "https://judge.yosupo.jp/problem/sort_points_by_argument"
// 按极角从小到大输出向量，负 x 轴排在最后。
#include "../../../../include/geometry/point2d.hpp"
int main() {
    int n;
    std::cin >> n;
    geo::Polygon<long long> p(n);
    for (auto &q : p)
        std::cin >> q;
    geo::sort_by_argument(p);
    for (auto q : p)
        std::cout << q << '\n';
}
