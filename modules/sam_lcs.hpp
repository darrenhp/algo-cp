#ifndef CP_STRING_SAM_LCS_HPP
#define CP_STRING_SAM_LCS_HPP
#include "sam_core.hpp"
#include <algorithm>
#include <string>
#include <vector>

namespace cp {
// 选最短串建 SAM。每个串各做一次匹配与逆序传播，总时间 O(总长度)，固定字母表。
template <int Sigma = 26, int Base = 'a'>
std::string longest_common_substring(const std::vector<std::string> &words) {
  if (words.empty()) return {};
  auto it = std::min_element(words.begin(), words.end(),
    [](const auto &a, const auto &b) { return a.size() < b.size(); });
  if (it->empty()) return {};
  if (words.size() == 1) return *it;
  SAM<Sigma, Base> sam((int)it->size());
  auto ids = sam.insert(*it), ord = sam.order(), best = sam.lens();
  std::vector<int> cur(sam.size());
  for (auto j = words.begin(); j != words.end(); ++j) if (j != it) {
    std::fill(cur.begin(), cur.end(), 0);
    sam.scan(*j, [&](int v, int len) { cur[v] = std::max(cur[v], len); });
    for (int i = sam.size() - 1; i; --i) {
      int v = ord[i], p = sam.link(v);
      cur[p] = std::max(cur[p], std::min(cur[v], sam.len(p)));
      best[v] = std::min(best[v], cur[v]);
    }
  }
  // 前缀终点向父亲传播一个代表结束位置，克隆节点也会得到位置。
  std::vector<int> end(sam.size(), -1);
  for (int i = 0; i < (int)ids.size(); ++i) end[ids[i]] = i;
  int ans = 0;
  for (int i = sam.size() - 1; i; --i) {
    int v = ord[i], p = sam.link(v);
    end[p] = end[v];
    if (best[v] > best[ans]) ans = v;
  }
  return it->substr(end[ans] + 1 - best[ans], best[ans]);
}
} // namespace cp
#endif
