#pragma once
#include <numeric>
// 轴对齐矩形扫描线。输入顺序为左下角、右上角，忽略宽或高非正的矩形。
// std::vector<geo::Box<long long>> boxes{{0,0,2,2},{1,0,3,2}};
// auto u = geo::rectangle_union(boxes,2);  // 面积 6，周长 10，u.at_least[2] 为 2
#include "point2d.hpp"
namespace geo {

template <class T> struct Box {
    T x1, y1, x2, y2;
};
using Rectangle = Box<Real>;
template <class T> struct BoxUnion {
    T area = 0, perimeter = 0;
    std::vector<T> at_least;
};
using RectangleUnion = BoxUnion<Real>;
// 同时求并面积、周长、至少 j 重覆盖面积 (1 ≤ j ≤ k)。O(kn log n) 时间，O(kn) 空间。
template <class T = Real>
BoxUnion<Wide<T>> rectangle_union(const std::vector<Box<T>> &boxes, int k = 1) {
    assert(k >= 1);
    struct Event {
        T x, a, b;
        int delta;
    };
    std::vector<Event> events;
    std::vector<T> y;
    for (auto [a, b, c, d] : boxes)
        if (a < c && b < d) {
            events.push_back({a, b, d, 1});
            events.push_back({c, b, d, -1});
            y.push_back(b);
            y.push_back(d);
        }
    BoxUnion<Wide<T>> ans;
    ans.at_least.resize(k + 1);
    if (events.empty())
        return ans;
    std::ranges::sort(y);
    y.erase(std::unique(y.begin(), y.end()), y.end());
    // 同一横坐标先加后删，避免把矩形之间共用的竖边算入外周长。
    std::sort(events.begin(), events.end(),
              [](auto a, auto b) { return a.x != b.x ? a.x < b.x : a.delta > b.delta; });
    // cover 为整段覆盖数。parts 为覆盖区间段数，左右端的覆盖标记用于合并相邻段。
    struct Node {
        int cover = 0, parts = 0;
        bool left = false, right = false;
    };
    int n = y.size() - 1;
    std::vector<Node> tree(4 * n + 4);
    std::vector<T> lengths(tree.size() * (k + 1));
    // len(i,j) 表示节点 i 内至少覆盖 j 次的长度，不含祖先节点的整段贡献。
    auto len = [&](int i, int j) -> T & { return lengths[size_t(i) * (k + 1) + j]; };
    auto update = [&](auto &&self, int i, int l, int r, Event e) -> void {
        if (y[r] <= e.a || y[l] >= e.b)
            return;
        auto &t = tree[i];
        int a = i * 2, b = a + 1;
        if (e.a <= y[l] && y[r] <= e.b)
            t.cover += e.delta;
        else {
            int m = std::midpoint(l, r);
            self(self, a, l, m, e);
            self(self, b, m, r, e);
        }
        for (int j = 1; j <= k; ++j) {
            // 整段已经贡献 cover 次，只需向两个子区间查询剩余次数。
            int w = j - t.cover;
            len(i, j) = w <= 0 ? y[r] - y[l] : r - l == 1 ? 0 : len(a, w) + len(b, w);
        }
        if (t.cover || r - l == 1) {
            t.parts = t.left = t.right = t.cover > 0;
        } else {
            t.left = tree[a].left;
            t.right = tree[b].right;
            t.parts = tree[a].parts + tree[b].parts - (tree[a].right && tree[b].left);
        }
    };
    T prev = events[0].x;
    // 每个连通段贡献上下两条水平边，竖边贡献等于单次更新前后总覆盖长度之差的绝对值。
    for (auto e : events) {
        for (int j = 1; j <= k; ++j)
            ans.at_least[j] += Wide<T>(len(1, j)) * (e.x - prev);
        ans.perimeter += Wide<T>(2) * tree[1].parts * (e.x - prev);
        T old = len(1, 1);
        update(update, 1, 0, n, e);
        ans.perimeter += std::abs(len(1, 1) - old);
        prev = e.x;
    }
    ans.area = ans.at_least[1];
    return ans;
}

}
