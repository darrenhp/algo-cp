#pragma once
#include <algorithm>
#include <cmath>
#include <numeric>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

// 倍增构造后缀数组 · O(n log n)
// 每轮按后半段已有顺序排列起点，再按前半段排名稳定计数排序，给相邻二元组重新编号。
// 起点从 0 开始，空后缀不参与排序。按无符号字节比较。
namespace cp {
// 字节串后缀数组。按无符号字节排序，返回从 0 开始的起点，不含空后缀。
inline std::vector<int> doubling_sa(std::string_view s) {
    int n = s.size();
    std::vector<int> sa(n), r(n), order(n), next(n);
    for (int i = 0; i < n; ++i)
        r[i] = 1 + (unsigned char)s[i];
    int classes = 256;
    std::iota(order.begin(), order.end(), 0);
    auto sort = [&] {
        std::vector<int> cnt(classes + 1);
        for (int v : r)
            ++cnt[v];
        std::partial_sum(cnt.begin(), cnt.end(), cnt.begin());
        for (int i : std::views::reverse(order))
            sa[--cnt[r[i]]] = i;
    };
    sort();
    for (int len = 1; len < n; len *= 2) {
        int k = 0;
        for (int i = n - len; i < n; ++i)
            order[k++] = i;
        for (int x : sa)
            if (x >= len)
                order[k++] = x - len;
        sort();
        classes = 0;
        auto key = [&](int x) { return std::pair{r[x], x + len < n ? r[x + len] : 0}; };
        for (int i = 0; i < n; ++i) {
            if (!i || key(sa[i - 1]) != key(sa[i]))
                ++classes;
            next[sa[i]] = classes;
        }
        r.swap(next);
        if (classes == n)
            break;
    }
    return sa;
}
} // namespace cp
