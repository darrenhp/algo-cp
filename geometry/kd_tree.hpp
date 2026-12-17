#pragma once
// 静态二维 KD 树。平均构造 O(n log n)，最近邻查询最坏 O(n)。
// geo::KDTree<long long> tree(p);
// int j = tree.nearest(p[i],i);  // 排除自己，允许其他点和它重合
#include "point2d.hpp"
#include <numeric>
namespace geo {

template <class T> class KDTree {
    using P = Point2d<T>;
    Polygon<T> p;
    std::vector<int> id;
    // 按 x 和 y 交替取中位数，排列下标以保留输入点的编号。
    void build(int l, int r, bool y) {
        if (l >= r)
            return;
        int m = (l + r) / 2;
        std::nth_element(id.begin() + l, id.begin() + m, id.begin() + r,
                         [&](int i, int j) { return y ? p[i].y < p[j].y : p[i].x < p[j].x; });
        build(l, m, !y);
        build(m + 1, r, !y);
    }

  public:
    explicit KDTree(Polygon<T> a) : p(std::move(a)), id(p.size()) {
        std::iota(id.begin(), id.end(), 0);
        build(0, id.size(), false);
    }
    // 返回与 q 欧氏距离最小的原始下标，无可选点时返回 -1。
    int nearest(P q, int exclude = -1) const {
        int ans = -1;
        Wide<T> best = 0;
        auto search = [&](auto &&self, int l, int r, bool y) -> void {
            if (l >= r)
                return;
            int m = (l + r) / 2, i = id[m];
            auto v = q - p[i];
            if (i != exclude && (ans < 0 || v.norm2() < best)) {
                ans = i;
                best = v.norm2();
            }
            // 先搜索与 q 同侧的子树。到分割面的距离是另一侧所有距离的下界。
            Wide<T> d = y ? v.y : v.x;
            self(self, d < 0 ? l : m + 1, d < 0 ? m : r, !y);
            if (ans < 0 || d * d < best)
                self(self, d < 0 ? m + 1 : l, d < 0 ? r : m, !y);
        };
        search(search, 0, id.size(), false);
        return ans;
    }
};

} // namespace geo
