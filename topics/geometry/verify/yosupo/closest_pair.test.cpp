#define PROBLEM "https://judge.yosupo.jp/problem/closest_pair"
// 分治求最近点对，输出两个不同的原始下标，允许坐标重合。
#include "../../../../include/geometry/calipers.hpp"
int main() {
    int t;
    std::cin >> t;
    while (t--) {
        int n;
        std::cin >> n;
        geo::Polygon<long long> p(n);
        for (auto &a : p)
            std::cin >> a;
        auto [a, b] = geo::closest_pair_indices(p);
        std::cout << a << " " << b << '\n';
    }
}
