#pragma once
#include <algorithm>
#include <cassert>
#include <iterator>
#include <vector>

namespace cp {
// 在 SA 排名上建归并排序树。按文本位置返回指定排名区间内的起点。
// 建表 O(n log n)，报告 O(log² n + occ log(occ+1))。
struct SubstringIndex {
  int n;
  std::vector<std::vector<int>> t;
  explicit SubstringIndex(const std::vector<int> &sa) : n(sa.size()), t(2 * n) {
    for (int i = 0; i < n; ++i)
      t[i + n] = {sa[i]};
    for (int i = n - 1; i > 0; --i) {
      auto &a = t[2 * i];
      auto &b = t[2 * i + 1];
      std::merge(a.begin(), a.end(), b.begin(), b.end(),
                 std::back_inserter(t[i]));
    }
  }
  // 需使用同一文本构造的 SuffixArray，并启用 RMQ。
  template <class SA>
  std::vector<int> occurrences(const SA &sa, int l, int r, int L, int R) const {
    assert(0 <= L && L <= R && R <= n && sa.n == n && 0 <= l && l < r &&
           r <= n);
    if (r - l > R - L)
      return {};
    auto [a, b] = sa.interval(l, r);
    std::vector<int> ans;
    auto collect = [&](const std::vector<int> &v) {
      auto x = std::lower_bound(v.begin(), v.end(), L);
      auto y = std::upper_bound(v.begin(), v.end(), R - (r - l));
      ans.insert(ans.end(), x, y);
    };
    for (a += n, b += n; a < b; a /= 2, b /= 2) {
      if (a & 1)
        collect(t[a++]);
      if (b & 1)
        collect(t[--b]);
    }
    std::sort(ans.begin(), ans.end());
    return ans;
  }
};
} // namespace cp
