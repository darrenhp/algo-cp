#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <vector>

// CUT begin
namespace cp {
// 离线矩形加、矩形和，参数 (xl,xr,yl,yr) 左闭右开。所有查询看到全部修改。
// cp::RectangleAddSum<> t; t.add(0,2,0,3,4);
// t.add_query(1,3,1,4); assert(t.solve()[0]==8);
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
        assert(l <= r && d <= u);
        if (l == r || d == u) return;
        events.push_back({l, d, w, id});
        events.push_back({l, u, -w, id});
        events.push_back({r, d, -w, id});
        events.push_back({r, u, w, id});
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
        std::sort(ys.begin(), ys.end());
        ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
        std::sort(events.begin(), events.end(),
                  [](const Event &a, const Event &b) { return a.x < b.x; });
        std::vector<std::array<T, 4>> bit(ys.size() + 1);
        std::vector<T> ans(q);
        for (auto [x, y, w, id] : events) {
            int i = std::lower_bound(ys.begin(), ys.end(), y) - ys.begin();
            if (id < 0) {
                for (++i; i < int(bit.size()); i += i & -i) {
                    auto &[a, b, c, d] = bit[i];
                    a += w;
                    b += w * x;
                    c += w * y;
                    d += w * x * y;
                }
            } else {
                // 对 (x0,y0) 的差分贡献为 w*(x-x0)*(y-y0)，同 x 的贡献为零。
                for (; i; i -= i & -i) {
                    auto [a, b, c, d] = bit[i];
                    ans[id] += w * ((a * x - b) * y - c * x + d);
                }
            }
        }
        return ans;
    }
};
} // namespace cp
