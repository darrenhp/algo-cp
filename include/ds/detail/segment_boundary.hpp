#pragma once
#include <cassert>
#include <numeric>

namespace cp::detail {
// 从 x 向右或向左试探，整段能通过时直接跳过。空节点由调用者提供默认聚合。
// 左搜也按原序拼接，支持非交换运算。只有起点和首次失败所在的两条路径会继续下降。
template<bool Left, class View, class S>
long long segment_boundary(long long lo, long long hi, long long x, View root, S acc,
                           auto op, auto pred, auto value, auto child) {
    using I = long long;
    assert(lo <= x && x <= hi && pred(acc));
    I result = x;
    auto walk = [&](auto &&self, View v, I l, I r) -> bool {
        if (Left ? l >= x : r <= x) return true;
        if (Left ? r <= x : l >= x) {
            auto part = value(v, l, r);
            auto next = Left ? op(part, acc) : op(acc, part);
            if (pred(next)) {
                acc = next;
                result = Left ? l : r;
                return true;
            }
            if (l + 1 == r) return false;
        }
        I m = std::midpoint(l, r);
        auto visit = [&](bool right) {
            return self(self, child(v, right), right ? m : l, right ? r : m);
        };
        return visit(Left) && visit(!Left);
    };
    if (lo < hi) walk(walk, root, lo, hi);
    return result;
}
}
