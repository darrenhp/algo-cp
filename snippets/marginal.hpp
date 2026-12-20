#pragma once
#include <algorithm>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>
namespace cp {
// 每组收益非增，只能取前缀，共取 k 个。
inline long long marginal(const std::vector<std::vector<long long>> &a, int k) {
  std::vector<int> pos(a.size());
  std::priority_queue<std::pair<long long, int>> q;
  for (int i = 0; i < (int)a.size(); ++i)
    if (!a[i].empty())
      q.emplace(a[i][0], i);
  long long sum = 0;
  if (k < 0)
    throw std::invalid_argument("bad k");
  while (k--) {
    if (q.empty())
      throw std::invalid_argument("too few items");
    auto [x, i] = q.top();
    q.pop();
    sum += x;
    if (++pos[i] < (int)a[i].size())
      q.emplace(a[i][pos[i]], i);
  }
  return sum;
}
// 点 (速度,质量) 非负，恰选 k 个，最大化速度和乘最低质量
inline long long team(std::vector<std::pair<long long, long long>> a, int k) {
  if (k <= 0 || k > (int)a.size())
    throw std::invalid_argument("bad k");
  std::sort(a.begin(), a.end(),
            [](auto x, auto y) { return x.second > y.second; });
  std::priority_queue<long long> q;
  long long s = 0, ans = 0;
  for (auto [x, y] : a) {
    s += x;
    q.push(-x);
    if ((int)q.size() > k) {
      s += q.top();
      q.pop();
    }
    if ((int)q.size() == k)
      ans = std::max(ans, s * y);
  }
  return ans;
}
} // namespace cp
