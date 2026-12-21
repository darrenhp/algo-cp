#pragma once
#include <cassert>
#include <vector>

// CUT begin
namespace cp {

// 对每个询问求最小满足前缀长度 t ∈ [0,m]，无解为 m+1。
// 每轮 reset() 回到空前缀，apply(i) 追加第 i 个事件（从 0 开始）。
// check(q) 对前缀长度单调不降，不改变逻辑状态。额外空间 O(m+q)。
// int sum = 0, a[] = {2, 3}, need[] = {0, 3, 6};
// auto ans = cp::parallel_first_true(
//     2, 3, [&] { sum = 0; }, [&](int i) { sum += a[i]; }, [&](int j) { return sum >= need[j]; });
// assert((ans == std::vector<int>{0, 2, 3}));
template <class Reset, class Apply, class Check>
std::vector<int> parallel_first_true(int m, int q, Reset reset, Apply apply, Check check) {
    assert(m >= 0 && q >= 0);
    std::vector<int> lo(q, 0), hi(q, m + 1), head(m + 1, -1), next(q);
    while (true) {
        int last = -1;
        for (int i = 0; i < q; ++i) {
            if (lo[i] == hi[i]) continue;
            int mid = lo[i] + (hi[i] - lo[i]) / 2;
            next[i] = head[mid];
            head[mid] = i;
            if (mid > last) last = mid;
        }
        if (last < 0) return lo;
        reset();
        for (int t = 0; t <= last; ++t) {
            if (t) apply(t - 1);
            for (int i = head[t]; i != -1; i = next[i]) {
                if (check(i))
                    hi[i] = t;
                else
                    lo[i] = t + 1;
            }
            head[t] = -1;
        }
    }
}

} // namespace cp
