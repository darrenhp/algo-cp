#pragma once
// 在严格逆时针凸包 h 中选顶点，最大化内接多边形面积。返回逆时针下标和二倍面积。
// 例如 if (auto t = geo::maximum_area_triangle(h)) std::cout << geo::Real(t->area2)/2;
// 若希望保留整数精度，可直接使用 t->area2 进行比较。
#include "convex_hull.hpp"

namespace geo {
template <class T> struct InscribedPolygon {
    std::vector<int> indices;
    Wide<T> area2;
};
namespace detail {
// 固定首点 i，依次枚举倒数第二个顶点 j。最后一个顶点 k 在剩余弧上单调前进。
// visit(j,k,s) 中 s 是三角形 ijk 的二倍面积，整轮 O(n)。
template <class T, class Visit> void last_triangle(const Polygon<T> &h, int i, Visit visit) {
    int n = h.size();
    for (int j = i + 1, k = i + 2; j + 1 < n; ++j) {
        k = std::max(k, j + 1);
        auto score = [&](int t) { return (h[j] - h[i]).det(h[t] - h[i]); };
        while (k + 1 < n && score(k + 1) > score(k))
            ++k;
        visit(j, k, score(k));
    }
}
} // namespace detail
// O(n²) 枚举第一、第二个顶点，卡壳维护第三个顶点。不足三点返回空。
template <class T> std::optional<InscribedPolygon<T>> maximum_area_triangle(const Polygon<T> &h) {
    std::optional<InscribedPolygon<T>> ans;
    for (int i = 0; i + 2 < int(h.size()); ++i)
        detail::last_triangle(h, i, [&](int j, int k, auto s) {
            if (!ans || s > ans->area2)
                ans = InscribedPolygon<T>{{i, j, k}, s};
        });
    return ans;
}
// O(n²) 枚举对角线 i→j，分别维护两侧面积最大的三角形。不足四点返回空。
template <class T>
std::optional<InscribedPolygon<T>> maximum_area_quadrilateral(const Polygon<T> &h) {
    std::optional<InscribedPolygon<T>> ans;
    for (int i = 0; i + 3 < int(h.size()); ++i) {
        int t = i + 1;
        detail::last_triangle(h, i, [&](int j, int k, auto s) {
            if (j == i + 1)
                return;
            auto score = [&](int a) { return (h[a] - h[i]).det(h[j] - h[i]); };
            while (t + 1 < j && score(t + 1) > score(t))
                ++t;
            s += score(t);
            if (!ans || s > ans->area2)
                ans = InscribedPolygon<T>{{i, t, j, k}, s};
        });
    }
    return ans;
}
// 最大面积内接 k 边形。k=3,4 走上面的专用算法，其余使用扇形 DP 和最后一步卡壳。
// 一般情形 O(k n³) 时间、O(kn) 空间，适合中小凸包。k 不在 [3,n] 时返回空。
template <class T>
std::optional<InscribedPolygon<T>> maximum_area_polygon(const Polygon<T> &h, int k) {
    int n = h.size();
    if (k < 3 || k > n)
        return {};
    if (k == 3)
        return maximum_area_triangle(h);
    if (k == 4)
        return maximum_area_quadrilateral(h);
    std::optional<InscribedPolygon<T>> ans;
    for (int i = 0; i + k <= n; ++i) {
        // 固定最小下标 i。dp[j] 表示当前选点数下以 j 结尾的最优二倍面积。
        // 初始只选 i,j 两点，面积为 0。每次追加一个顶点并记录最优前驱。
        std::vector<Wide<T>> dp(n);
        std::vector<std::vector<int>> parent(k, std::vector<int>(n, -1));
        for (int cnt = 3; cnt < k; ++cnt) {
            std::vector<Wide<T>> next(n);
            for (int j = i + cnt - 1; j <= n - 1 - (k - cnt); ++j) {
                for (int t = i + cnt - 2; t < j; ++t) {
                    auto s = dp[t] + (h[t] - h[i]).det(h[j] - h[i]);
                    if (parent[cnt][j] < 0 || s > next[j]) {
                        next[j] = s;
                        parent[cnt][j] = t;
                    }
                }
            }
            dp.swap(next);
        }
        // 给定倒数第二点后，最后一块三角形的最优顶点与此前的选择无关。
        detail::last_triangle(h, i, [&](int j, int last, auto s) {
            if (j < i + k - 2)
                return;
            s += dp[j];
            if (ans && s <= ans->area2)
                return;
            std::vector<int> v(k);
            v[0] = i;
            v[k - 1] = last;
            for (int cnt = k - 1; cnt >= 2; --cnt) {
                v[cnt - 1] = j;
                j = parent[cnt][j];
            }
            ans = InscribedPolygon<T>{std::move(v), s};
        });
    }
    return ans;
}
} // namespace geo
