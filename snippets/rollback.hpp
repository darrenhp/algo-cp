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
  std::ranges::sort(jobs, {}, &std::pair<long long, long long>::second);
  std::priority_queue<i64> durations;
  i64 elapsed = 0;
  for (auto [duration, deadline] : jobs) {
    durations.push(duration);
    elapsed += duration;
    if (elapsed > deadline) {
      elapsed -= durations.top();
      durations.pop();
    }
  }
  return durations.size();
}

// 每步保持已选前缀和非负，返回最多服用数。
inline int potions(const std::vector<i64> &a) {
  std::priority_queue<i64, std::vector<i64>, std::greater<i64>> chosen;
  i64 hp = 0;
  for (auto x : a) {
    chosen.push(x);
    hp += x;
    if (hp < 0) {
      hp -= chosen.top();
      chosen.pop();
    }
  }
  return chosen.size();
}

// 每天至多一次买或卖，库存非负，最后清仓
inline i64 trading(const std::vector<i64> &prices) {
  std::priority_queue<i64, std::vector<i64>, std::greater<i64>> offers;
  i64 ans = 0;
  for (auto price : prices) {
    if (!offers.empty() && offers.top() < price) {
      ans += price - offers.top();
      offers.pop();
      offers.push(price); // 允许将今天的卖点推迟到未来。
    }
    offers.push(price); // 今天也可以作为买点。
  }
  return ans;
}

// 到达距离 goal 至少加油几次，初始油量 fuel。站点 (距离,油量)，油箱无限。
inline int refuel(i64 goal, i64 reach, std::vector<std::pair<i64, i64>> stations) {
  std::ranges::sort(stations);
  std::priority_queue<i64> available;
  int i = 0, ans = 0;
  while (reach < goal) {
    while (i < (int)stations.size() && stations[i].first <= reach)
      available.push(stations[i++].second);
    if (available.empty())
      return -1;
    reach += available.top();
    available.pop();
    ++ans;
  }
  return ans;
}
} // namespace cp
