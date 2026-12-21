#pragma once
#include <algorithm>
#include <numeric>
#include <utility>
#include <vector>

namespace cp {

using ScheduleJob = std::pair<long long, long long>;

// (耗时,权重)，耗时正，权重非负，返回下标
inline std::vector<int> smith(const std::vector<ScheduleJob> &a) {
  std::vector<int> p(a.size());
  std::iota(p.begin(), p.end(), 0);
  std::ranges::sort(p, [&](int i, int j) {
    return (__int128)a[i].first * a[j].second < (__int128)a[j].first * a[i].second;
  });
  return p;
}

// 盈利组先做，按门槛升序。亏损组后做，按返还降序。
// 两机调度使用同一个顺序，两个分量对应两台机器耗时。
inline bool johnsonBefore(ScheduleJob a, ScheduleJob b) {
  auto [costA, backA] = a;
  auto [costB, backB] = b;
  bool earlyA = costA <= backA, earlyB = costB <= backB;
  if (earlyA != earlyB)
    return earlyA;
  return earlyA ? costA < costB : backA > backB;
}

// (第一台耗时,第二台耗时)，两台同序
inline std::vector<int> johnson(const std::vector<ScheduleJob> &a) {
  std::vector<int> p(a.size());
  std::iota(p.begin(), p.end(), 0);
  std::ranges::sort(p, johnsonBefore, [&](int i) { return a[i]; });
  return p;
}

// (消耗,返还)，非负，执行前必须付得起。求最少初始资源。
inline long long capital(std::vector<ScheduleJob> a) {
  std::ranges::sort(a, johnsonBefore);
  long long balance = 0, need = 0;
  for (auto [cost, refund] : a) {
    need = std::max(need, cost - balance);
    balance += refund - cost;
  }
  return need;
}
}
