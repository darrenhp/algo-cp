// 用原浮点逐段判定法核对整数扫描法。两种算法分别处理闭边界。
#include "../../../include/geometry/geometry.hpp"
#include <random>

int main() {
    using namespace geo;
    std::mt19937 rng(598);
    for (int trial = 0; trial < 1000; ++trial) {
        // 上下两条 x 单调链，允许共线、凹角和很窄的交段。
        Polygon<long long> p;
        for (int i = 0; i < 10; ++i)
            p.emplace_back(i, int(rng() % 6));
        for (int i = 9; i >= 0; --i)
            p.emplace_back(i, 6 + int(rng() % 6));
        if (trial % 2)
            std::reverse(p.begin(), p.end());
        Polygon<Real> f(p.begin(), p.end());
        auto a = p[rng() % p.size()], b = p[rng() % p.size()];
        if (a == b)
            ++b.y;
        for (auto l : {Line<long long>{a, b}, Line<long long>{b, a},
                       Line<long long>{p[0], p[1]}}) {
            Real fast = intersection_length(p, l);
            Real slow = intersection_length(f, Line<Real>{Point(l.a), Point(l.b)});
            assert(std::abs(fast - slow) < 1e-8L);
        }
    }

    // 放大后的坐标达到 10^7。直线几乎平行于边，且只在一个顶点处接触。
    const long long m = 10000000;
    Polygon<long long> p{{-m, -m}, {m, m - 1}, {m, m}, {-m, m}};
    assert(intersection_length(p, Line<long long>{{-m, -m}, {m, m - 2}}) == 0);
}
