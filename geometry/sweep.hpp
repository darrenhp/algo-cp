#pragma once
// 线段相交扫描、极角排序和旋转扫描线。方向比较建议使用整数坐标。
#include "line.hpp"
#include <set>
#include <numeric>
namespace geo {

// Shamos–Hoey 扫描线，O(n log n) 返回任意一对相交线段的下标，无交返回空。端点接触也算相交。
template <class T> std::optional<std::pair<int, int>> any_intersection(std::vector<Segment<T>> s) {
    using P = Point2d<T>;
    std::vector<std::pair<P, int>> events;
    for (int i = 0; i < int(s.size()); ++i) {
        auto &e = s[i];
        if (e.b < e.a)
            std::swap(e.a, e.b);
        events.emplace_back(e.a, -i - 1);
        events.emplace_back(e.b, i);
    }
    std::sort(events.begin(), events.end());
    // 在较晚出现的左端点处比较纵向顺序。竖直线段从下端点插入。
    auto less = [&](int i, int j) {
        auto a = s[i], b = s[j];
        if (a.a == b.a)
            return i < j;
        if (a.a.x == b.a.x)
            return a.a.y < b.a.y;
        int d = a.a < b.a ? orient(a.a, a.b, b.a) : -orient(b.a, b.b, a.a);
        return d ? d > 0 : i < j;
    };
    std::set<int, decltype(less)> active(less);
    // 只检查新成为邻居的线段。插入时检查两侧，删除时检查两侧之间。
    for (auto event : events) {
        int id = event.second;
        if (id < 0) {
            int i = -id - 1;
            auto it = active.insert(i).first;
            if (it != active.begin() && intersects(s[i], s[*std::prev(it)]))
                return std::pair{i, *std::prev(it)};
            if (std::next(it) != active.end() && intersects(s[i], s[*std::next(it)]))
                return std::pair{i, *std::next(it)};
        } else {
            auto it = active.find(id);
            if (it != active.begin() && std::next(it) != active.end()) {
                int a = *std::prev(it), b = *std::next(it);
                if (intersects(s[a], s[b]))
                    return std::pair{a, b};
            }
            active.erase(it);
        }
    }
    return {};
}
// 返回绕中心按极角递增的原始下标，不改变输入点序。
template <class T> std::vector<int> angular_order(const Polygon<T> &p, Point2d<T> center) {
    std::vector<int> order(p.size());
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(),
              [&](int a, int b) { return argument_less(p[a] - center, p[b] - center); });
    return order;
}
// 点必须互不重合。投影方向转过半圈，按角度枚举所有相邻交换，O(n² log n)。
// geo::rotating_swaps(p, [&](const auto& order,int a,int b){ ... });
// 回调发生在交换前，order[a] 和 order[b] 为原始点号。不要修改 order 或长期保存其引用。
template <class T, class Callback> void rotating_swaps(const Polygon<T> &p, Callback visit) {
    struct Event {
        Point2d<T> dir;
        int i, j;
    };
    std::vector<Event> events;
    int n = p.size();
    std::vector<int> order(n), pos(n);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(),
              [&](int i, int j) { return p[i].y != p[j].y ? p[i].y < p[j].y : p[i].x < p[j].x; });
    for (int i = 0; i < n; ++i) {
        pos[order[i]] = i;
        for (int j = i + 1; j < n; ++j)
            events.push_back({p[order[j]] - p[order[i]], order[i], order[j]});
    }
    std::sort(events.begin(), events.end(), [](auto a, auto b) {
        auto d = a.dir.det(b.dir);
        return d ? d > 0 : a.i != b.i ? a.i < b.i : a.j < b.j;
    });
    for (size_t l = 0, r; l < events.size(); l = r) {
        r = l;
        std::set<int> affected;
        while (r < events.size() && !events[l].dir.det(events[r].dir)) {
            auto e = events[r++];
            affected.insert(pos[e.i]);
            affected.insert(pos[e.j]);
        }
        // 相同角度下，分别反转每组投影重合的连续区间。整批完成后才是新的投影顺序。
        while (!affected.empty()) {
            int i = *affected.begin(), j;
            j = i + 1;
            while (j < n && !events[l].dir.det(p[order[j]] - p[order[i]]))
                ++j;
            affected.erase(affected.begin(), affected.lower_bound(j));
            for (int k = j - 1; k > i; --k)
                for (int a = i; a < k; ++a) {
                    int b = a + 1;
                    visit(order, a, b);
                    std::swap(order[a], order[b]);
                    pos[order[a]] = a;
                    pos[order[b]] = b;
                }
        }
    }
}

} // namespace geo
