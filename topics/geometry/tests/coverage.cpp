// 用单位方格枚举矩形覆盖次数和边界长度，并检查各层圆覆盖面积之和等于各圆面积之和。
#include "../../../include/geometry/geometry.hpp"
#include <random>
using namespace geo;
int main() {
    std::mt19937 rng(97531);
    for (int trial = 0; trial < 1000; ++trial) {
        std::vector<Box<long long>> boxes;
        int grid[10][10] = {};
        int n = 1 + rng() % 10;
        std::vector<Polygon<Real>> polys;
        std::vector<Circle> circles;
        Real disks = 0;
        for (int i = 0; i < n; ++i) {
            int x = rng() % 8, y = rng() % 8, r = x + 1 + rng() % (8 - x),
                t = y + 1 + rng() % (8 - y);
            boxes.push_back({x, y, r, t});
            for (int a = x; a < r; ++a)
                for (int b = y; b < t; ++b)
                    ++grid[a + 1][b + 1];
            polys.push_back(
                {{Real(x), Real(y)}, {Real(r), Real(y)}, {Real(r), Real(t)}, {Real(x), Real(t)}});
            circles.push_back({{Real(x), Real(y)}, Real(r - x)});
            disks += pi * (r - x) * (r - x);
        }
        auto coverage = circle_coverage(circles);
        Real total = 0;
        for (int k = 1; k <= n; ++k) {
            total += coverage[k];
            assert(coverage[k] >= -1e-7);
            if (k > 1)
                assert(coverage[k - 1] + 1e-7 >= coverage[k]);
        }
        assert(std::abs(disks - total) < 1e-7);
        auto result = rectangle_union(boxes, n);
        int perimeter = 0;
        for (int a = 1; a <= 8; ++a)
            for (int b = 1; b <= 8; ++b)
                if (grid[a][b]) {
                    perimeter +=
                        !grid[a - 1][b] + !grid[a + 1][b] + !grid[a][b - 1] + !grid[a][b + 1];
                    for (int k = 1; k <= grid[a][b]; ++k)
                        --result.at_least[k];
                }
        assert(result.perimeter == perimeter);
        for (auto v : result.at_least)
            assert(v == 0);
        assert(std::abs(result.area - convex_union_area(polys)) < 1e-7);
        if (trial < 100)
            assert(std::abs(result.area - polygon_union_area(polys)) < 1e-7);
    }
}
