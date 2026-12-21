#pragma once
#include <cassert>
#include <deque>
#include <vector>

// CUT begin
namespace cp {

// 单调队列 · O(n) · CP DS
// 窗口长 k 为正，超过数组长度时返回空。下标从 0 开始。
// auto p = cp::window_min<int>({2, 1, 1, 3}, 2);
// assert((p == std::vector<int>{1, 1, 2}));
template <class T> std::vector<int> window_min(const std::vector<T> &a, int k) {
    assert(k > 0);
    std::deque<int> q;
    std::vector<int> ans;
    for (int i = 0; i < int(a.size()); i++) {
        if (!q.empty() && q.front() <= i - k) q.pop_front();
        while (!q.empty() && a[i] < a[q.back()])
            q.pop_back();
        q.push_back(i);
        if (i + 1 >= k) ans.push_back(q.front());
    }
    return ans;
}

} // namespace cp
