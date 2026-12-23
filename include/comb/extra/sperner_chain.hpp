#pragma once
#include <vector>
#include <cassert>
#include <utility>

// 布尔格的对称链分解 · O(n)
// 下标从 0 开始，输入为 n 个 0 或 1。返回链底、依次加入的下标和当前步数。链顶与链底的元素个数之和为 n。
namespace cp {
struct SpernerChain {
    std::vector<int> base, add;
    int step;
};
inline SpernerChain sperner_chain(std::vector<int> a) {
    std::vector<int> st, free;
    int n = a.size();
    for (int i = 0; i < n; ++i) {
        assert(a[i] == 0 || a[i] == 1);
        if (!a[i])
            st.push_back(i);
        else if (!st.empty())
            st.pop_back();
        else {
            free.push_back(i);
            a[i] = 0;
        }
    }
    int k = free.size();
    free.insert(free.end(), st.begin(), st.end());
    return {std::move(a), std::move(free), k};
}
} // namespace cp
