// 用小凸包穷举验证卡壳和动态规划，额外检查平行边、重复最优解、退化输入。
#include "../../../include/geometry/geometry.hpp"
using namespace geo;
using V = Polygon<long long>;
void verify(const V &h) {
    int n = h.size();
    std::vector<Wide<long long>> best(n + 1);
    // 枚举所有顶点子集，求每个选点数的最优值。
    for (int mask = 0; mask < (1 << n); ++mask) {
        V sub;
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1)
                sub.push_back(h[i]);
        best[sub.size()] = std::max(best[sub.size()], area2(sub));
    }
    for (int k = 2; k <= n + 1; ++k) {
        auto r = maximum_area_polygon(h, k);
        if (k < 3 || k > n) {
            assert(!r);
            continue;
        }
        assert(r && r->area2 == best[k] && int(r->indices.size()) == k);
        V sub;
        for (int i : r->indices)
            sub.push_back(h.at(i));
        assert(area2(sub) == best[k]);
    }
    if (n < 3)
        return;
    // 逐点检查回调给出的自定义方向支撑点。
    V dirs{{1, 2}, {-2, 3}, {-1, -1}, {1, 0}};
    int calls = 0;
    multi_calipers(h, dirs, [&](int i, const auto &ids) {
        ++calls;
        auto e = h[(i + 1) % n] - h[i];
        for (size_t k = 0; k < dirs.size(); ++k) {
            auto u = e * dirs[k];
            for (auto p : h)
                assert(u.dot(h[ids[k]]) >= u.dot(p));
        }
    });
    assert(calls == n);
    auto box = minimum_area_parallelogram(h);
    assert(box.size() == 4 && area2(box) > 0);
    for (auto p : h)
        for (int i = 0; i < 4; ++i)
            assert((box[(i + 1) % 4] - box[i]).det(Point(p) - box[i]) >= -1e-7);
    // 逐边扫描所有点求支撑带，独立核对面积和对踵点集合。
    Real minimum = INFINITY;
    std::set<std::pair<int, int>> expected;
    for (int i = 0; i < n; ++i) {
        auto u = h[(i + 1) % n] - h[i];
        Real w = 0;
        for (auto p : h)
            w = std::max(w, Real(u.det(p - h[i])));
        for (int j = 0; j < n; ++j)
            if (u.det(h[j] - h[i]) == w) {
                expected.insert(std::minmax(i, j));
                expected.insert(std::minmax((i + 1) % n, j));
            }
        for (int j = 0; j < i; ++j) {
            auto v = h[(j + 1) % n] - h[j];
            Real z = 0;
            for (auto p : h)
                z = std::max(z, Real(v.det(p - h[j])));
            if (u.det(v))
                minimum = std::min(minimum, w * z / std::abs(Real(u.det(v))));
        }
    }
    assert(std::abs(area(box) - minimum) < 1e-7);
    for (auto pair : antipodal_pairs(h))
        assert(expected.erase(pair));
    assert(expected.empty());
}
void check_tangents(const V &a, const V &b) {
    auto lines = common_tangents(a, b);
    assert(lines.size() == 4);
    int inner = 0;
    for (auto [i, j, in] : lines) {
        int x = 0, y = 0;
        for (auto p : a) {
            int d = orient(a[i], b[j], p);
            assert(d * x >= 0);
            if (d)
                x = d;
        }
        for (auto p : b) {
            int d = orient(a[i], b[j], p);
            assert(d * y >= 0);
            if (d)
                y = d;
        }
        assert(in == (x * y < 0));
        inner += in;
    }
    assert(inner == 2);
}
int main() {
    verify({});
    verify({{0, 0}});
    verify({{0, 0}, {1, 1}});
    V square{{0, 0}, {2, 0}, {2, 2}, {0, 2}};
    verify(square);
    check_tangents(square, {{4, 0}, {6, 0}, {6, 2}, {4, 2}});
    std::mt19937 rng(727);
    for (int t = 0; t < 2000; ++t) {
        V p, q;
        for (int i = 0; i < 14; ++i) {
            p.emplace_back(rng() % 30, rng() % 30);
            q.emplace_back(40 + rng() % 30, rng() % 30);
        }
        auto a = convex_hull(p), b = convex_hull(q);
        verify(a);
        if (a.size() >= 3 && b.size() >= 3)
            check_tangents(a, b);
    }
}
