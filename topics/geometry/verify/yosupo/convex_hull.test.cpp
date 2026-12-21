#define PROBLEM "https://judge.yosupo.jp/problem/static_convex_hull"
// 多组散点求凸包。重复点只保留一次，支持点集为空或全部共线。
#include "../../../../include/geometry/convex_hull.hpp"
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
