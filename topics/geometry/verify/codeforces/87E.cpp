// 三个祭坛的重心为 q 等价于 3q 落在三个城市的闵可夫斯基和内，边界也有效。
#include "../../../../include/geometry/minkowski_sum.hpp"
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    geo::Polygon<long long> sum;
    for (int city = 0; city < 3; ++city) {
        int n;
        std::cin >> n;
        geo::Polygon<long long> p(n);
        for (auto &v : p)
            std::cin >> v;
        if (!city)
            sum = std::move(p);
        else
            sum = geo::minkowski_sum(std::move(sum), std::move(p));
    }
    int m;
    std::cin >> m;
    while (m--) {
        geo::IPoint q;
        std::cin >> q;
        std::cout << (geo::locate_convex(sum, q * 3) == geo::Location::Outside ? "NO\n" : "YES\n");
    }
}
