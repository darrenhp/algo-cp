// 逐条加入线段。题目排除共线，只需扣掉已经出现过的整数交点。
// 同一个格点可能有多条旧线段经过，在当前线段内只扣一次。
#include "../../../../include/geometry/exact.hpp"
#include "../../../../include/geometry/simple_polygon.hpp"
#include <set>
int main() {
    int n;
    std::cin >> n;
    std::vector<geo::Segment<long long>> s(n);
    long long ans = 0;
    for (int i = 0; i < n; ++i) {
        auto &a = s[i];
        std::cin >> a.a >> a.b;
        ans += geo::lattice_points(a.a, a.b);
        std::set<geo::IPoint> seen;
        for (int j = 0; j < i; ++j) {
            auto b = s[j];
            if (!geo::intersects(a, b))
                continue;
            auto p = geo::exact_intersection({a.a, a.b}, {b.a, b.b});
            if (p && p->x.den == 1 && p->y.den == 1)
                seen.emplace(static_cast<long long>(p->x.num), static_cast<long long>(p->y.num));
        }
        ans -= static_cast<long long>(seen.size());
    }
    std::cout << ans << '\n';
}
