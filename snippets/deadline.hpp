#pragma once
#include <algorithm>
#include <functional>
#include <queue>
#include <utility>
#include <vector>
namespace cp {
// 每个任务耗时 1，可不做，(最晚完成时刻,收益)
inline long long unitProfit(std::vector<std::pair<int, long long>> a) {
  std::sort(a.begin(), a.end());
  std::priority_queue<long long, std::vector<long long>,
                      std::greater<long long>>
      q;
  for (auto [d, x] : a)
    if (d > 0 && x > 0) {
      q.push(x);
      if ((int)q.size() > d)
        q.pop();
    }
  long long ans = 0;
  while (!q.empty()) {
    ans += q.top();
    q.pop();
  }
  return ans;
}
// 每次选一个可负担项目，费用门槛不扣除。至多 k 次。
inline long long invest(std::vector<std::pair<long long, long long>> a,
                        long long funds, int k) {
  std::sort(a.begin(), a.end());
  std::priority_queue<long long> q;
  int i = 0;
  for (int j = 0; j < k; j++) {
    while (i < (int)a.size() && a[i].first <= funds)
      q.push(a[i++].second);
    if (q.empty() || q.top() <= 0)
      break;
    funds += q.top();
    q.pop();
  }
  return funds;
}
} // namespace cp
