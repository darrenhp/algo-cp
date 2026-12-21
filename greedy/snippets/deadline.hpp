#pragma once
#include <algorithm>
#include <functional>
#include <queue>
#include <utility>
#include <vector>

namespace cp {

// 每个任务耗时 1，可不做，(最晚完成时刻,收益)
inline long long unitProfit(std::vector<std::pair<int, long long>> a) {
  std::ranges::sort(a);
  std::priority_queue<long long, std::vector<long long>, std::greater<long long>> chosen;
  for (auto [deadline, profit] : a)
    if (deadline > 0 && profit > 0) {
      chosen.push(profit);
      if ((int)chosen.size() > deadline)
        chosen.pop();
    }
  long long ans = 0;
  while (!chosen.empty()) {
    ans += chosen.top();
    chosen.pop();
  }
  return ans;
}

// 每次选一个可负担项目，费用门槛不扣除。至多 k 次。
inline long long invest(std::vector<std::pair<long long, long long>> a, long long funds,
                        int k) {
  std::ranges::sort(a);
  std::priority_queue<long long> profits;
  int i = 0;
  for (int j = 0; j < k; j++) {
    while (i < (int)a.size() && a[i].first <= funds)
      profits.push(a[i++].second);
    if (profits.empty() || profits.top() <= 0)
      break;
    funds += profits.top();
    profits.pop();
  }
  return funds;
}
} // namespace cp
