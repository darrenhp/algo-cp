#pragma once
// 简单多边形工具。顶点按边界顺序给出，首尾不重复。格点计数要求整数坐标。
#include "triangle_centers.hpp"
#include "linear.hpp"
#include <numeric>
namespace geo {

// 周长包含最后一点回到首点的边。
template <class T> Real perimeter(const Polygon<T> &p) {
    Real sum = 0;
    for (size_t i = 0; i < p.size(); ++i)
        sum += distance(p[i], p[(i + 1) % p.size()]);
    return sum;
}
// 假设输入简单。strict=true 时不允许连续三点共线。
template <class T> bool is_convex(const Polygon<T> &p, bool strict = false) {
    int s = sign(area2(p));
    if (!s)
        return false;
    for (size_t i = 0; i < p.size(); ++i)
        if (orient(p[i], p[(i + 1) % p.size()], p[(i + 2) % p.size()]) * s < int(strict))
            return false;
    return true;
}
// O(n²) 检查非相邻边相交、相邻边折返和零长度边。
template <class T> bool is_simple(const Polygon<T> &p) {
    int n = p.size();
    if (n < 3)
        return false;
    for (int i = 0; i < n; ++i) {
        auto a = p[i], b = p[(i + 1) % n], c = p[(i + 2) % n];
        if (a == b || (!orient(a, b, c) && (a - b).dot(c - b) > 0))
            return false;
        for (int j = i + 2; j < n; ++j)
            if ((i || j != n - 1) && intersects(Segment<T>{a, b}, Segment<T>{p[j], p[(j + 1) % n]}))
                return false;
    }
    return true;
}
// 线段上的格点数，包含两端。重合端点只算一次。
inline long long lattice_points(IPoint a, IPoint b) { return std::gcd(b.x - a.x, b.y - a.y) + 1; }
// Pick 定理。auto [inside,boundary] = geo::pick(p) 分别给出内部、边界格点数。
inline std::pair<__int128_t, __int128_t> pick(const Polygon<long long> &p) {
    __int128_t b = 0, s = area2(p);
    for (size_t i = 0; i < p.size(); ++i)
        b += lattice_points(p[i], p[(i + 1) % p.size()]) - 1;
    return {((s < 0 ? -s : s) - b + 2) / 2, b};
}
// 耳切法 O(n²)。对无孔简单多边形输出 n-2 个三角形，元素为三个原始下标。
// 可用 for (auto [i,j,k] : geo::triangulate(p)) 依次读取三角形 p[i],p[j],p[k]。
template <class T> std::vector<std::array<int, 3>> triangulate(const Polygon<T> &p) {
    int n = p.size(), s = sign(area2(p));
    assert(s);
    std::vector<int> l(n), r(n), count(n);
    for (int i = 0; i < n; ++i) {
        l[i] = (i + n - 1) % n;
        r[i] = (i + 1) % n;
    }
    auto inside = [&](int i, int j) {
        if (j == i || j == l[i] || j == r[i])
            return false;
        auto a = p[l[i]], b = p[i], c = p[r[i]], q = p[j];
        return orient(a, b, q) * s >= 0 && orient(b, c, q) * s >= 0 && orient(c, a, q) * s >= 0;
    };
    // 缓存每个候选耳内或边界上的其他顶点数。删除耳后仅需重算相邻两项。
    auto update = [&](int i) {
        count[i] = 0;
        for (int j = 0; j < n; ++j)
            if (l[j] >= 0)
                count[i] += inside(i, j);
    };
    for (int i = 0; i < n; ++i)
        update(i);
    std::vector<std::array<int, 3>> out;
    for (int k = n; k > 2; --k) {
        int i = 0;
        while (i < n && (l[i] < 0 || count[i] || orient(p[l[i]], p[i], p[r[i]]) != s))
            ++i;
        if (i == n)
            return {};
        int a = l[i], b = r[i];
        out.push_back({a, i, b});
        for (int j = 0; j < n; ++j)
            if (l[j] >= 0)
                count[j] -= inside(j, i);
        r[a] = b;
        l[b] = a;
        l[i] = -1;
        update(a);
        update(b);
    }
    return out;
}
// 直线与多边形的交段。参数为从 line.a 沿单位方向量取的有向距离，可能为负。
// 按交点切分后用中点测试，包含重合边，不输出孤立接触点。O(n²)。
inline std::vector<std::pair<Real, Real>> line_intervals(const Polygon<Real> &p, Line<Real> line) {
    auto u = (line.b - line.a).normalized();
    std::vector<Real> xs;
    for (size_t i = 0; i < p.size(); ++i)
        for (auto q : intersection(line, Segment<Real>{p[i], p[(i + 1) % p.size()]}))
            xs.push_back((q - line.a).dot(u));
    std::sort(xs.begin(), xs.end());
    std::vector<std::pair<Real, Real>> out;
    for (size_t i = 1; i < xs.size(); ++i) {
        Real a = xs[i - 1], b = xs[i];
        if (a < b && locate(p, line.a + u * ((a + b) / 2)) != Location::Outside)
            out.emplace_back(a, b);
    }
    return out;
}
// 累加所有交段的实际长度。
inline Real intersection_length(const Polygon<Real> &p, Line<Real> line) {
    Real sum = 0;
    for (auto x : line_intervals(p, line))
        sum += x.second - x.first;
    return sum;
}

} // namespace geo
