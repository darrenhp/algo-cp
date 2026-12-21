#pragma once
#include <algorithm>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

// 两列各选 k 个，至少 required 个下标相同。支持负数。
inline long long overlap(const std::vector<long long> &a, const std::vector<long long> &b,
                         int k, int required) {
  using Candidate = std::pair<long long, int>;
  int n = a.size();
  if (b.size() != a.size() || required < 0 || required > k || k > n)
    throw std::invalid_argument("bad sizes");
  std::priority_queue<Candidate> bestA, bestB, both, completeA, completeB;
  std::vector<bool> usedA(n), usedB(n);
  for (int i = 0; i < n; ++i) {
    bestA.emplace(a[i], i);
    bestB.emplace(b[i], i);
    both.emplace(a[i] + b[i], i);
  }
  long long ans = 0;
  // 还能容许多少轮没有形成新同位。两侧都补旧时会返还一轮。
  int slack = k - required;
  while (k--) {
    while (usedA[bestA.top().second])
      bestA.pop();
    while (usedB[bestB.top().second])
      bestB.pop();
    while (!both.empty() && (usedA[both.top().second] || usedB[both.top().second]))
      both.pop();
    while (!completeA.empty() && usedA[completeA.top().second])
      completeA.pop();
    while (!completeB.empty() && usedB[completeB.top().second])
      completeB.pop();
    int i = -1, j = -1;
    auto offer = [&](int s, int t) {
      if (i < 0 || a[s] + b[t] > a[i] + b[j]) {
        i = s;
        j = t;
      }
    };
    if (slack)
      offer(bestA.top().second, bestB.top().second);
    if (!both.empty())
      offer(both.top().second, both.top().second);
    if (!completeA.empty())
      offer(completeA.top().second, bestB.top().second);
    if (!completeB.empty())
      offer(bestA.top().second, completeB.top().second);
    int completed = i == j ? 1 : int(usedB[i]) + int(usedA[j]);
    slack += completed - 1;
    ans += a[i] + b[j];
    usedA[i] = usedB[j] = true;
    if (!usedB[i])
      completeB.emplace(b[i], i);
    if (!usedA[j])
      completeA.emplace(a[j], j);
  }
  return ans;
}
} // namespace cp
