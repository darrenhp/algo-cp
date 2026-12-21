#pragma once
#include <map>
#include <set>
#include <utility>
#include <vector>

namespace cp {

// 空缓存，缺页必须装入，容量 k，所有页等大。
inline int belady(const std::vector<int> &a, int k) {
  int n = a.size();
  if (k <= 0)
    return n;
  std::map<int, int> pos;
  std::vector<int> next(n, n);
  for (int i = n - 1; i >= 0; --i) {
    if (pos.contains(a[i]))
      next[i] = pos[a[i]];
    pos[a[i]] = i;
  }
  // 键为 (下次访问时刻, 页号)，命中时旧键恰好是 (i, a[i])。
  std::set<std::pair<int, int>> pages;
  int faults = 0;
  for (int i = 0; i < n; ++i) {
    if (!pages.erase({i, a[i]})) {
      ++faults;
      if ((int)pages.size() == k)
        pages.erase(std::prev(pages.end()));
    }
    pages.emplace(next[i], a[i]);
  }
  return faults;
}
} // namespace cp
