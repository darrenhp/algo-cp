#pragma once
#include <algorithm>
#include <functional>
#include <queue>
#include <utility>
#include <vector>

namespace cp {

// (原价,券价)，0 <= 券价 <= 原价。返回买 0..n 件的最低总价。
inline std::vector<long long>
coupons(const std::vector<std::pair<long long, long long>> &a, int k) {
  using Offer = std::pair<long long, int>;
  std::priority_queue<Offer, std::vector<Offer>, std::greater<Offer>> full, discounted;
  std::priority_queue<long long, std::vector<long long>, std::greater<long long>>
      transferCost;
  int n = a.size();
  std::vector<bool> used(n);
  std::vector<long long> ans{0};
  for (int i = 0; i < n; ++i) {
    full.emplace(a[i].first, i);
    discounted.emplace(a[i].second, i);
  }
  // 空券的转移损失等于零，已用券的损失等于原价减券价。
  for (int i = 0; i < std::min(n, k); ++i)
    transferCost.push(0);
  while ((int)ans.size() <= n) {
    while (used[full.top().second])
      full.pop();
    while (used[discounted.top().second])
      discounted.pop();
    auto [fullPrice, i] = full.top();
    auto [couponPrice, j] = discounted.top();
    if (!transferCost.empty() && transferCost.top() < fullPrice - couponPrice) {
      ans.push_back(ans.back() + couponPrice + transferCost.top());
      transferCost.pop();
      transferCost.push(a[j].first - couponPrice);
      used[j] = true;
    } else {
      used[i] = true;
      ans.push_back(ans.back() + fullPrice);
    }
  }
  return ans;
}
} // namespace cp
