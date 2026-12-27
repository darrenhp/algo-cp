#pragma once
#include <algorithm>
#include <bit>
#include <utility>
#include <vector>

namespace cp::detail {
// 从 [l,r) 一端开始，每次取能放进剩余区间的最大对齐块。每层至多两块，二分 O(log n)。
// 懒线段树先下推两个端点的标记，只有在第一个不满足条件的块内才需要继续下推。
template <bool Left, auto op, class S>
int flat_segment_boundary(const std::vector<S> &d, int l, int r, auto &pred, S acc, auto push) {
    const int size = int(d.size() / 2);
    auto take = [&](int k) {
        S next = Left ? op(d[k], acc) : op(acc, d[k]);
        if (!pred(next)) return false;
        acc = std::move(next);
        return true;
    };
    while (l < r) {
        int p = size + (Left ? r : l);
        int h = std::min(std::countr_zero(unsigned(p)), int(std::bit_width(unsigned(r - l))) - 1);
        int k = (p >> h) - int(Left);
        if (!take(k)) {
            // 向左扩展时优先尝试右儿子，向右扩展时优先尝试左儿子。
            while (k < size) {
                push(k);
                k = 2 * k + int(Left);
                if (take(k)) k ^= 1;
            }
            return k - size + int(Left);
        }
        if constexpr (Left) r -= 1 << h;
        else l += 1 << h;
    }
    return l;
}
}
