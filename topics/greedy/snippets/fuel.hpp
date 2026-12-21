#pragma once
#include <algorithm>
#include <deque>
#include <ranges>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

// capacity 是采购后、消耗前的上限。初始库存已付款，单价非负。
// 队列中的批次 (单价,数量) 只是备选采购计划，消耗时才计费。
inline long long fuelCost(const std::vector<long long> &dist,
                          const std::vector<long long> &price, long long capacity,
                          long long initial = 0) {
  if (dist.size() != price.size() || initial < 0 || initial > capacity)
    throw std::invalid_argument("bad size or initial stock");
  std::deque<std::pair<long long, long long>> q;
  if (initial)
    q.emplace_back(0, initial);
  long long freeSpace = capacity - initial, cost = 0;
  for (int i = 0; i < (int)dist.size(); i++) {
    if (dist[i] > capacity)
      return -1;
    // 今天可以无限买，撤回尚未使用且不便宜的历史批次。
    while (!q.empty() && q.back().first >= price[i]) {
      freeSpace += q.back().second;
      q.pop_back();
    }
    if (freeSpace)
      q.emplace_back(price[i], freeSpace);
    // 虚拟油箱已满，优先使用最便宜的油。
    long long need = dist[i];
    while (need) {
      auto &[p, qty] = q.front();
      long long take = std::min(qty, need);
      cost += take * p;
      qty -= take;
      need -= take;
      if (!qty)
        q.pop_front();
    }
    freeSpace = dist[i];
  }
  return cost;
}

// 每站都能加满。第 i 段之前可以加油，出发时已满。
// 返回需要停靠的站号 (0 起)，无解时返回 {-1}。
inline std::vector<int> fuelStops(const std::vector<long long> &dist, long long cap) {
  std::vector<int> stops;
  long long left = cap;
  for (int i = 0; i < (int)dist.size(); i++) {
    if (dist[i] > cap)
      return {-1};
    if (left < dist[i]) {
      stops.push_back(i);
      left = cap;
    }
    left -= dist[i];
  }
  return stops;
}

// 沿路加油站 (位置,价格)，起点不一定能买油。单位距离耗油 1。
inline long long roadFuel(long long goal, long long cap, long long initial,
                          std::vector<std::pair<long long, long long>> stations) {
  if (initial < 0 || initial > cap)
    throw std::invalid_argument("bad initial stock");
  std::ranges::sort(stations);
  if (stations.empty() || stations.front().first >= goal)
    return initial >= goal ? 0 : -1;
  auto start = stations.front().first;
  if (initial < start)
    return -1;
  std::vector<long long> d, p;
  for (int i = 0; i < (int)stations.size() && stations[i].first < goal; i++) {
    auto next =
        i + 1 == (int)stations.size() ? goal : std::min(goal, stations[i + 1].first);
    d.push_back(next - stations[i].first);
    p.push_back(stations[i].second);
  }
  return fuelCost(d, p, cap, initial - start);
}

// n 段路，在第 i 段之前可按 price[i] 无限购油。出发时空箱。
inline long long fuelCostLookahead(const std::vector<long long> &dist,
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
  for (int i : std::views::iota(0, n) | std::views::reverse) {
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
