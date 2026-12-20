#pragma once
#include <algorithm>
#include <functional>
#include <queue>
#include <utility>
#include <vector>
namespace cp {
using Interval = std::pair<long long, long long>;
// 闭区间，返回最少刺点，也给出最大互不相交数。
inline std::vector<long long> stab(std::vector<Interval> a) {
  std::sort(a.begin(), a.end(),
            [](auto x, auto y) { return x.second < y.second; });
  std::vector<long long> pts;
  for (auto [l, r] : a)
    if (pts.empty() || pts.back() < l)
      pts.push_back(r);
  return pts;
}
// 连续覆盖 [l,r)，无解 -1
inline int cover(std::vector<Interval> a, long long l, long long r) {
  std::sort(a.begin(), a.end());
  int i = 0, ans = 0;
  while (l < r) {
    auto best = l;
    while (i < (int)a.size() && a[i].first <= l)
      best = std::max(best, a[i++].second);
    if (best == l)
      return -1;
    l = best;
    ++ans;
  }
  return ans;
}
// 半开非空区间
inline int rooms(std::vector<Interval> a) {
  std::sort(a.begin(), a.end());
  std::priority_queue<long long, std::vector<long long>,
                      std::greater<long long>>
      ends;
  for (auto [l, r] : a) {
    if (!ends.empty() && ends.top() <= l)
      ends.pop();
    ends.push(r);
  }
  return ends.size();
}
// 每个闭区间至多领取一个点，每份点至多用一次
inline int allocate(std::vector<Interval> a, std::vector<long long> pts) {
  std::sort(a.begin(), a.end());
  std::sort(pts.begin(), pts.end());
  std::priority_queue<long long, std::vector<long long>,
                      std::greater<long long>>
      ends;
  int i = 0, ans = 0;
  for (auto x : pts) {
    while (i < (int)a.size() && a[i].first <= x)
      ends.push(a[i++].second);
    while (!ends.empty() && ends.top() < x)
      ends.pop();
    if (!ends.empty()) {
      ends.pop();
      ++ans;
    }
  }
  return ans;
}
} // namespace cp
