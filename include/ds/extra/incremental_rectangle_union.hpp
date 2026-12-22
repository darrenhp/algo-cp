#pragma once
#include <cassert>
#include <iterator>
#include <map>

namespace cp {
// 依次插入 [0,x) × [0,y)，边长非负。插入均摊 O(log n)，查询 O(1)。
// 每个键为一段的右端点，值为该段的高度。右端点递增，高度严格递减。
// 坐标、面积和中间乘积都须在 T 范围内。
template <class T = long long> class IncrementalRectangleUnion {
    std::map<T, T> height;
    T total{};

  public:
    T area() const { return total; }
    T insert(T x, T y) {
        assert(x >= 0 && y >= 0);
        if (x == 0 || y == 0)
            return total;
        auto right = height.lower_bound(x);
        T base = right == height.end() ? T{} : right->second;
        if (base >= y)
            return total;
        auto left = [&]() { return right == height.begin() ? T{} : std::prev(right)->first; };
        // 先把被吞并的整段降到基准高度，再统一抬到 y。
        while (right != height.begin()) {
            auto p = std::prev(right);
            if (p->second > y)
                break;
            T width = p->first - (p == height.begin() ? T{} : std::prev(p)->first);
            total -= width * (p->second - base);
            height.erase(p);
        }
        total += (x - left()) * (y - base);
        height.insert_or_assign(right, x, y);
        return total;
    }
};
} // namespace cp
