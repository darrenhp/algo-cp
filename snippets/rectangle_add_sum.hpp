#pragma once
#include "compress.hpp"
#include "fenwick.hpp"
#include "rectangle_moment.hpp"
#include <algorithm>
#include <cassert>
#include <vector>

// CUT begin
namespace cp {
// 离线矩形加、矩形和，参数 (xl,xr,yl,yr) 左闭右开。所有查询看到全部修改。
// cp::RectangleAddSum<> t;
// t.add(0, 2, 0, 3, 4);
// t.add_query(1, 3, 1, 4);
// assert(t.solve()[0] == 8);
template <class T = long long> class RectangleAddSum {
    using I = long long;
    struct Event {
        I x, y;
        T w;
        int id;
    };
    std::vector<Event> events;
    std::vector<I> ys;
    int q = 0;
    void corners(I l, I r, I d, I u, T w, int id) {
        rectangle_corners(l, r, d, u, w, [&](I x, I y, T v) { events.push_back({x, y, v, id}); });
    }

  public:
    void add(I l, I r, I d, I u, T w) {
        corners(l, r, d, u, w, -1);
        ys.push_back(d);
        ys.push_back(u);
    }
    int add_query(I l, I r, I d, I u) {
        corners(l, r, d, u, T(1), q);
        return q++;
    }
    std::vector<T> solve() {
        Compress<I> coords(ys);
        std::sort(events.begin(), events.end(),
                  [](const Event &a, const Event &b) { return a.x < b.x; });
        using M = RectangleMoment<T>;
        Fenwick<M> bit(coords.size());
        std::vector<T> ans(q);
        for (auto [x, y, w, id] : events) {
            int i = coords.lower(y);
            if (id < 0) bit.add(i, M::point(x, y, w));
            // 同 x 的贡献为零，无需为同坐标事件规定先后次序。
            else
                ans[id] += w * bit.sum(i).eval(x, y);
        }
        return ans;
    }
};
} // namespace cp
