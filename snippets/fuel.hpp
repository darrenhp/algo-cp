#pragma once
#include <algorithm>
#include <stdexcept>
#include <vector>
namespace cp {
// n 段路，在第 i 段之前可按 price[i] 无限购油。出发时空箱。
inline long long fuelCost(const std::vector<long long> &dist,
                          const std::vector<long long> &price, long long cap) {
  int n = dist.size();
  if (price.size() != dist.size())
    throw std::invalid_argument("size mismatch");
  std::vector<long long> pos(n + 1);
  for (int i = 0; i < n; i++) {
    if (dist[i] > cap)
      return -1;
    pos[i + 1] = pos[i] + dist[i];
  }
  std::vector<int> next(n, n), s;
  for (int i = n - 1; i >= 0; --i) {
    while (!s.empty() && price[s.back()] >= price[i])
      s.pop_back();
    if (!s.empty())
      next[i] = s.back();
    s.push_back(i);
  }
  long long fuel = 0, cost = 0;
  for (int i = 0; i < n; ++i) {
    long long want = std::min(cap, pos[next[i]] - pos[i]);
    long long buy = std::max(0LL, want - fuel);
    cost += buy * price[i];
    fuel += buy - dist[i];
  }
  return cost;
}
} // namespace cp
