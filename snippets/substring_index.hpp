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
    for (int i = 0; i < n; ++i) t[i + n] = {sa[i]};
    for (int i = n - 1; i > 0; --i) {
      auto &a = t[2 * i];
      auto &b = t[2 * i + 1];
      std::merge(a.begin(), a.end(), b.begin(), b.end(), std::back_inserter(t[i]));
    }
  }
  // 需使用同一文本构造的 SuffixArray，并启用 RMQ。
  // 每次传入一段有序的起点迭代器 [first,last)，不同段间无序。
  template <class SA, class Visit>
  void visit_ranges(const SA &sa, int l, int r, int L, int R, Visit visit) const {
    assert(0 <= L && L <= R && R <= n && sa.n == n && 0 <= l && l < r && r <= n);
    if (r - l > R - L) return;
    auto [a, b] = sa.interval(l, r);
    auto collect = [&](const std::vector<int> &v) {
      auto x = std::lower_bound(v.begin(), v.end(), L);
      auto y = std::upper_bound(v.begin(), v.end(), R - (r - l));
      if (x != y) visit(x, y);
    };
    for (a += n, b += n; a < b; a /= 2, b /= 2) {
      if (a & 1) collect(t[a++]);
      if (b & 1) collect(t[--b]);
    }
  }
  // 只统计次数，无需枚举出现位置。O(log² n)。
  template <class SA> int count(const SA &sa, int l, int r, int L, int R) const {
    int ans = 0;
    visit_ranges(sa, l, r, L, R, [&](auto x, auto y) { ans += y - x; });
    return ans;
  }
  // 最早出现的起点，无解返回 -1。
  template <class SA> int first(const SA &sa, int l, int r, int L, int R) const {
    int ans = n;
    visit_ranges(sa, l, r, L, R, [&](auto x, auto) { ans = std::min(ans, *x); });
    return ans == n ? -1 : ans;
  }
  template <class SA> std::vector<int> occurrences(const SA &sa, int l, int r, int L, int R) const {
    std::vector<int> ans;
    visit_ranges(sa, l, r, L, R, [&](auto x, auto y) { ans.insert(ans.end(), x, y); });
    std::sort(ans.begin(), ans.end());
    return ans;
  }
};
} // namespace cp
