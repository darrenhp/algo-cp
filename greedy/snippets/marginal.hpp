#pragma once
#include <algorithm>
#include <functional>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

// 每组收益非增，只能取前缀，共取 k 个。
inline long long marginal(const std::vector<std::vector<long long>> &a, int k) {
  std::vector<int> next(a.size());
  std::priority_queue<std::pair<long long, int>> heads;
  for (int i = 0; i < (int)a.size(); ++i)
    if (!a[i].empty())
      heads.emplace(a[i][0], i);
  long long sum = 0;
  if (k < 0)
    throw std::invalid_argument("bad k");
  while (k--) {
    if (heads.empty())
      throw std::invalid_argument("too few items");
    auto [x, i] = heads.top();
    heads.pop();
    sum += x;
    if (++next[i] < (int)a[i].size())
      heads.emplace(a[i][next[i]], i);
  }
  return sum;
}

// 点 (速度,质量) 非负，恰选 k 个，最大化速度和乘最低质量
inline long long team(std::vector<std::pair<long long, long long>> a, int k) {
  if (k <= 0 || k > (int)a.size())
    throw std::invalid_argument("bad k");
  std::ranges::sort(a, std::greater{}, &std::pair<long long, long long>::second);
  std::priority_queue<long long, std::vector<long long>, std::greater<>> fastest;
  long long totalSpeed = 0, ans = 0;
  for (auto [speed, quality] : a) {
    totalSpeed += speed;
    fastest.push(speed);
    if ((int)fastest.size() > k) {
      totalSpeed -= fastest.top();
      fastest.pop();
    }
    if ((int)fastest.size() == k)
      ans = std::max(ans, totalSpeed * quality);
  }
  return ans;
}
} // namespace cp
