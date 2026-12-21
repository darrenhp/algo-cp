#pragma once
// 三维增量凸包、多面体性质与最小覆盖球。输入 p 为 std::vector<geo::Vec3>。
// auto faces = geo::convex_hull3d(p);
// if (!faces.empty()) { auto body = geo::polyhedron(p,faces); }  // 面积、体积、重心
#include "space.hpp"
#include <array>
#include <map>
#include <numeric>
#include <random>
namespace geo {

using Face = std::array<int, 3>;
// 返回外向三角面，每个面存三个原始下标。少于四点或全部共面时返回空，最坏 O(n² log n)。
inline std::vector<Face> convex_hull3d(const std::vector<Vec3> &p) {
    int n = p.size();
    if (n < 4)
        return {};
    std::vector<int> order(n);
    std::iota(order.begin(), order.end(), 0);
    for (int i = 1; i <= 3; ++i) {
        // 依次选离首点、已选直线、已选平面最远的点，构成非退化初始四面体。
        auto norm = [&](int j) {
            auto u = p[order[j]] - p[0];
            if (i == 1)
                return u.norm();
            auto v = p[order[1]] - p[0];
            if (i == 2)
                return u.cross(v).norm();
            return std::abs(u.triple(v, p[order[2]] - p[0]));
        };
        for (int j = i + 1; j < n; ++j)
            if (norm(j) > norm(i))
                std::swap(order[i], order[j]);
        if (!sign(norm(i)))
            return {};
    }
    // 初始四面体的重心始终在凸包内部，可用来统一面朝向。
    Vec3 center{};
    for (int i = 0; i < 4; ++i)
        center = center + p[order[i]] / 4;
    auto side = [&](Face f, Vec3 q) {
        auto [a, b, c] = f;
        return (p[b] - p[a]).triple(p[c] - p[a], q - p[a]);
    };
    std::vector<Face> faces;
    for (int i = 0; i < 4; ++i) {
        Face f{order[i], order[(i + 1) % 4], order[(i + 2) % 4]};
        if (side(f, center) > 0)
            std::swap(f[0], f[1]);
        faces.push_back(f);
    }
    for (int i = 4; i < n; ++i) {
        int t = order[i];
        std::vector<Face> keep;
        // 删除新点可见的面。同一内部边的两个相反方向抵消，剩余轮廓边分别与新点连成面。
        std::map<std::pair<int, int>, int> horizon;
        for (auto f : faces) {
            if (sign(side(f, p[t])) <= 0) {
                keep.push_back(f);
                continue;
            }
            for (int j = 0; j < 3; ++j) {
                int a = f[j], b = f[(j + 1) % 3];
                if (!horizon.erase({b, a}))
                    horizon[{a, b}] = 1;
            }
        }
        for (auto &e : horizon)
            keep.push_back({e.first.first, e.first.second, t});
        faces.swap(keep);
    }
    return faces;
}
struct SolidProperties {
    Real area, volume;
    Vec3 centroid;
};
// 要求三角网格闭合、方向一致、体积非零。以 p[0] 为公共顶点分解成有向四面体，再按体积加权求重心。
inline SolidProperties polyhedron(const std::vector<Vec3> &p, const std::vector<Face> &faces) {
    Real s = 0, v = 0;
    Vec3 g{};
    for (auto [i, j, k] : faces) {
        auto a = p[i] - p[0], b = p[j] - p[0], c = p[k] - p[0];
        Real w = a.triple(b, c);
        v += w;
        g = g + (a + b + c) * w;
        s += area(Triangle3d{a, b, c});
    }
    assert(v != 0);
    return {s, std::abs(v) / 6, p[0] + g / (4 * v)};
}
namespace detail {
// 由一至四个边界点构造球。两点取直径，三点取所在平面的外接圆，四点解外接球。
inline std::optional<Sphere> through(const std::vector<Vec3> &p) {
    Vec3 a = p[0], w{};
    if (p.size() == 1)
        return Sphere{a, 0};
    auto u = p[1] - a;
    if (p.size() == 2)
        w = u / 2;
    else {
        auto v = p[2] - a, n = p.size() == 4 ? p[3] - a : u.cross(v);
        Real d = u.triple(v, n);
        if (d == 0)
            return {};
        w = (v.cross(n) * u.norm2() + n.cross(u) * v.norm2() +
             u.cross(v) * (p.size() == 4 ? n.norm2() : 0)) /
            (2 * d);
    }
    return Sphere{a + w, w.norm()};
}
// 边界点退化时，枚举子集并选能覆盖所有边界点的最小球。
inline Sphere boundary_ball(const std::vector<Vec3> &p) {
    if (auto s = through(p))
        return *s;
    Sphere best{{}, INFINITY};
    for (int m = 1; m < (1 << p.size()); ++m) {
        std::vector<Vec3> subset;
        for (size_t j = 0; j < p.size(); ++j)
            if (m >> j & 1)
                subset.push_back(p[j]);
        auto s = through(subset);
        if (s && s->r < best.r &&
            std::all_of(p.begin(), p.end(), [&](Vec3 a) { return contains(*s, a); }))
            best = *s;
    }
    return best;
}
} // namespace detail
// 随机增量法，空集返回空。每遇到球外点就固定它为边界点并重算此前的点，递归至多固定四点。
inline std::optional<Sphere> minimum_enclosing_sphere(std::vector<Vec3> p, unsigned seed = 42) {
    if (p.empty())
        return {};
    std::shuffle(p.begin(), p.end(), std::mt19937(seed));
    std::vector<Vec3> boundary;
    auto solve = [&](auto &&self, int n) -> Sphere {
        Sphere s = boundary.empty() ? Sphere{{}, -1} : detail::boundary_ball(boundary);
        if (boundary.size() == 4)
            return s;
        for (int i = 0; i < n; ++i)
            if (!contains(s, p[i])) {
                boundary.push_back(p[i]);
                s = self(self, i);
                boundary.pop_back();
            }
        return s;
    };
    return solve(solve, p.size());
}

} // namespace geo
