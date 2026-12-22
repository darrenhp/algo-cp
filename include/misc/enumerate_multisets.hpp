#pragma once
#include <cassert>
#include <utility>
#include <vector>

// 多重集与频数向量枚举 · 每个结果 O(k)，栈空间 O(k)
// 类编号 [0,k)，每个频数非负，总和为 n。k 为 0 时仅 n=0 有一个空方案。回调不可保存临时引用。
namespace cp {
template <class Visit> void enumerate_multisets(int n, int k, Visit visit) {
    assert(n >= 0 && k >= 0);
    std::vector<int> a(k);
    auto dfs = [&](auto &&self, int i, int left) -> void {
        if (i == k) {
            if (!left)
                visit(std::as_const(a));
            return;
        }
        if (i + 1 == k) {
            a[i] = left;
            visit(std::as_const(a));
            return;
        }
        for (int j = 0; j <= left; ++j) {
            a[i] = j;
            self(self, i + 1, left - j);
        }
    };
    dfs(dfs, 0, n);
}
} // namespace cp
