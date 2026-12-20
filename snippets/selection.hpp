#pragma once
#include <algorithm>
#include <functional>
#include <queue>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

// 闭区间，要求每点覆盖不超过 k 次。返回最少删除的下标列表。
inline std::vector<int> trimOverlap(const std::vector<std::pair<int, int>> &a, int k) {
  if (k < 0)
    throw std::invalid_argument("negative cap");
  std::vector<std::pair<int, int>> order;
  std::vector<int> out;
  for (int i = 0; i < (int)a.size(); i++)
    order.emplace_back(a[i].first, i);
  std::ranges::sort(order);
  std::set<std::pair<int, int>> ends;
  for (auto [l, i] : order) {
    while (!ends.empty() && ends.begin()->first < l)
      ends.erase(ends.begin());
    ends.emplace(a[i].second, i);
    if ((int)ends.size() > k) {
      auto it = std::prev(ends.end());
      out.push_back(it->second);
      ends.erase(it);
    }
  }
  return out;
}

// 每人达到门槛后免费加入，也可以花非负费用立即招募。求全员加入的最小支出。
inline long long voting(std::vector<std::pair<int, long long>> a) {
  std::ranges::sort(a);
  std::priority_queue<long long, std::vector<long long>, std::greater<>> fees;
  int paid = 0;
  long long cost = 0;
  for (int i = (int)a.size() - 1; i >= 0; --i) {
    fees.push(a[i].second);
    if (i + paid < a[i].first) {
      cost += fees.top();
      fees.pop();
      ++paid;
    }
  }
  return cost;
}

// 单机任务 (耗时,截止)，从 0 开始。返回最小最大 lateness，可负。空集约定 0。
inline long long maxLateness(std::vector<std::pair<long long, long long>> a) {
  std::ranges::sort(a, {}, &std::pair<long long, long long>::second);
  long long t = 0, ans = 0;
  for (int i = 0; i < (int)a.size(); ++i) {
    t += a[i].first;
    auto late = t - a[i].second;
    ans = i ? std::max(ans, late) : late;
  }
  return ans;
}

// 正整数两两删除，首轮和自定，后续和等于上一对的最大值。空表示无解。
inline std::vector<std::pair<long long, long long>>
destroyPairs(std::vector<long long> a) {
  if (a.empty() || a.size() % 2)
    return {};
  std::ranges::sort(a);
  for (int i = 0; i + 1 < (int)a.size(); i++) {
    std::multiset<long long> s(a.begin(), a.end());
    long long sum = a.back() + a[i];
    std::vector<std::pair<long long, long long>> ans;
    while (!s.empty()) {
      auto it = std::prev(s.end());
      long long x = *it;
      s.erase(it);
      auto jt = s.find(sum - x);
      if (jt == s.end())
        break;
      ans.emplace_back(x, *jt);
      s.erase(jt);
      sum = x;
    }
    if (s.empty())
      return ans;
  }
  return {};
}
} // namespace cp
