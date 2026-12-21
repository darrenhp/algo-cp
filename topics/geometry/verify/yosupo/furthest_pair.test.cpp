#define PROBLEM "https://judge.yosupo.jp/problem/furthest_pair"
// 凸包配合旋转卡壳求最远点对，输出原始点集中的下标。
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
        auto [a, b] = geo::furthest_pair_indices(p);
        std::cout << a << " " << b << '\n';
    }
}
