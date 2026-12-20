#pragma once
#include <algorithm>
#include <functional>
#include <queue>
#include <utility>
#include <vector>
namespace cp {
using i64 = long long;
// (工期,截止时刻)，从 0 开始
inline int repair(std::vector<std::pair<i64, i64>> jobs) {
  std::sort(jobs.begin(), jobs.end(),
            [](auto a, auto b) { return a.second < b.second; });
  std::priority_queue<i64> q;
  i64 t = 0;
  for (auto [len, d] : jobs) {
    q.push(len);
    t += len;
    if (t > d) {
      t -= q.top();
      q.pop();
    }
  }
  return q.size();
}
inline int potions(const std::vector<i64> &a) {
  std::priority_queue<i64, std::vector<i64>, std::greater<i64>> q;
  i64 hp = 0;
  for (auto x : a) {
    q.push(x);
    hp += x;
    if (hp < 0) {
      hp -= q.top();
      q.pop();
    }
  }
  return q.size();
}
// 每天至多一次买或卖，库存非负，最后清仓
inline i64 trading(const std::vector<i64> &prices) {
  std::priority_queue<i64, std::vector<i64>, std::greater<i64>> q;
  i64 ans = 0;
  for (auto x : prices) {
    if (!q.empty() && q.top() < x) {
      ans += x - q.top();
      q.pop();
      q.push(x);
    }
    q.push(x);
  }
  return ans;
}
// 到达距离 goal 至少加油几次，初始油量 fuel。站点 (距离,油量)，油箱无限。
inline int refuel(i64 goal, i64 fuel,
                  std::vector<std::pair<i64, i64>> stations) {
  std::sort(stations.begin(), stations.end());
  std::priority_queue<i64> q;
  int i = 0, ans = 0;
  while (fuel < goal) {
    while (i < (int)stations.size() && stations[i].first <= fuel)
      q.push(stations[i++].second);
    if (q.empty())
      return -1;
    fuel += q.top();
    q.pop();
    ++ans;
  }
  return ans;
}
} // namespace cp
