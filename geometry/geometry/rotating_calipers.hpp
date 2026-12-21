#pragma once
// 通用旋转卡壳。输入 h 必须是 convex_hull 默认生成的逆时针严格凸包。
// 回调下标均对应 h，若需原始下标可配合 convex_hull_indices 使用。
#include "convex_hull.hpp"

namespace geo {
// 每条有向边 i→(i+1)%n 调用一次 visit(i,j)，j 为与该边距离最大的顶点。
// 若对面是平行边，j 取沿逆时针方向遇到的第一个端点。少于三个点时不调用。
// 例如 rotating_calipers(h, [&](int i,int j){ ... }); 可逐边计算宽度。
template <class T, class Visit> void rotating_calipers(const Polygon<T> &h, Visit visit) {
    int n = h.size();
    if (n < 3)
        return;
    for (int i = 0, j = 1; i < n; ++i) {
        auto e = h[(i + 1) % n] - h[i];
        // 叉积增量等于高的增量乘边长。对踵点随支撑边转动而单调前进。
        while (e.det(h[(j + 1) % n] - h[j]) > 0)
            j = (j + 1) % n;
        visit(i, j);
    }
}

// 多指针版。directions 中每个非零向量 (x,y) 表示相对当前边 e 的固定方向
// x*e + y*e.rot90()。visit(i,ids) 收到各方向点积最大的顶点下标，引用仅当次有效。
// 例如传入 {{-1,0},{1,0},{0,1}}，即可同时取得左右和上方支撑点。
// m 个方向共 O(mn) 时间、O(m) 空间，至少三个顶点才调用回调。
template <class T, class Visit>
void multi_calipers(const Polygon<T> &h, const Polygon<T> &directions, Visit visit) {
    int n = h.size();
    if (n < 3)
        return;
    std::vector<int> ids(directions.size());
    for (int i = 0; i < n; ++i) {
        auto e = h[(i + 1) % n] - h[i];
        for (size_t k = 0; k < ids.size(); ++k) {
            T x = directions[k].x, y = directions[k].y;
            assert(x != 0 || y != 0);
            auto delta = [&](int a, int b) {
                auto v = h[b] - h[a];
                return e.dot(v) * x + e.det(v) * y;
            };
            int &j = ids[k];
            if (!i)
                for (int t = 1; t < n; ++t)
                    if (delta(j, t) > 0)
                        j = t;
            while (delta(j, (j + 1) % n) > 0)
                j = (j + 1) % n;
        }
        visit(i, std::as_const(ids));
    }
}

// 枚举所有能被一对平行支撑线分别接触的顶点对，含平行边的四种端点组合。
// 每对只返回一次且 i<j。按第一个下标分桶可在线性时间去重。
template <class T> std::vector<std::pair<int, int>> antipodal_pairs(const Polygon<T> &h) {
    int n = h.size();
    if (n == 2)
        return {{0, 1}};
    std::vector<std::vector<int>> buckets(n);
    rotating_calipers(h, [&](int i, int j) {
        int k = (i + 1) % n, t = (j + 1) % n;
        bool tie = !sign((h[k] - h[i]).det(h[t] - h[j]));
        for (int a : {i, k}) {
            buckets[std::min(a, j)].push_back(std::max(a, j));
            if (tie)
                buckets[std::min(a, t)].push_back(std::max(a, t));
        }
    });
    std::vector<std::pair<int, int>> out;
    std::vector<int> seen(n, -1);
    for (int i = 0; i < n; ++i)
        for (int j : buckets[i])
            if (i != j && seen[j] != i) {
                seen[j] = i;
                out.emplace_back(i, j);
            }
    return out;
}
} // namespace geo
