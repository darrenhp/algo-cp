// 多组点集求严格凸包，按逆时针输出顶点，边上的共线中间点不输出。
#include "../../../include/geometry/convex_hull.hpp"
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::cin >> t;
    while (t--) {
        int n;
        std::cin >> n;
        geo::Polygon<long long> p(n);
        for (auto &q : p)
            std::cin >> q;
        auto h = geo::convex_hull(p);
        std::cout << h.size() << '\n';
        for (auto q : h)
            std::cout << q << '\n';
    }
}
