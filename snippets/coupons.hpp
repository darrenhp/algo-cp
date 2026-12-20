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
  using P = std::pair<long long, int>;
  std::priority_queue<P, std::vector<P>, std::greater<P>> full, sale;
  std::priority_queue<long long, std::vector<long long>,
                      std::greater<long long>>
      loss;
  int n = a.size();
  std::vector<bool> used(n);
  std::vector<long long> ans{0};
  for (int i = 0; i < n; ++i) {
    full.emplace(a[i].first, i);
    sale.emplace(a[i].second, i);
  }
  for (int i = 0; i < std::min(n, k); ++i)
    loss.push(0);
  while ((int)ans.size() <= n) {
    while (used[full.top().second])
      full.pop();
    while (used[sale.top().second])
      sale.pop();
    auto [p, i] = full.top();
    auto [c, j] = sale.top();
    if (!loss.empty() && loss.top() < p - c) {
      ans.push_back(ans.back() + c + loss.top());
      loss.pop();
      loss.push(a[j].first - c);
      used[j] = true;
    } else {
      used[i] = true;
      ans.push_back(ans.back() + p);
    }
  }
  return ans;
}
} // namespace cp
