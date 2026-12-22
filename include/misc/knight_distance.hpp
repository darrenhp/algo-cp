#pragma once
#include <algorithm>
#include <cstdlib>

// 无限棋盘马步距离 · O(1)
// 使用位移而非终点。有限棋盘、障碍或非标准走法请改用搜索。两个坐标绝对值之和加 2 需在 long long 内。
namespace cp {
inline long long knight_distance(long long x, long long y) {
    x = std::abs(x);
    y = std::abs(y);
    if (x < y)
        std::swap(x, y);
    if (x == 1 && y == 0)
        return 3;
    if (x == 2 && y == 2)
        return 4;
    auto k = std::max((x + 1) / 2, (x + y + 2) / 3);
    return k + ((k % 2 + (x + y) % 2) % 2);
}
} // namespace cp
