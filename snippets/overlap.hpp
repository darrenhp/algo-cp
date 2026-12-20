#pragma once
#include <algorithm>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>
namespace cp {
// 两列各选 k 个，至少 l 个下标相同。支持负数。
inline long long overlap(const std::vector<long long> &a,
                         const std::vector<long long> &b, int k, int l) {
  using P = std::pair<long long, int>;
  int n = a.size();
  if (b.size() != a.size() || l < 0 || l > k || k > n)
    throw std::invalid_argument("bad sizes");
  std::priority_queue<P> x, y, both, finishX, finishY;
  std::vector<bool> u(n), v(n);
  for (int i = 0; i < n; ++i) {
    x.emplace(a[i], i);
    y.emplace(b[i], i);
    both.emplace(a[i] + b[i], i);
  }
  long long ans = 0;
  int slack = k - l;
  while (k--) {
    while (u[x.top().second])
      x.pop();
    while (v[y.top().second])
      y.pop();
    while (!both.empty() && (u[both.top().second] || v[both.top().second]))
      both.pop();
    while (!finishX.empty() && u[finishX.top().second])
      finishX.pop();
    while (!finishY.empty() && v[finishY.top().second])
      finishY.pop();
    int i = -1, j = -1;
    auto offer = [&](int s, int t) {
      if (i < 0 || a[s] + b[t] > a[i] + b[j]) {
        i = s;
        j = t;
      }
    };
    if (slack)
      offer(x.top().second, y.top().second);
    if (!both.empty())
      offer(both.top().second, both.top().second);
    if (!finishX.empty())
      offer(finishX.top().second, y.top().second);
    if (!finishY.empty())
      offer(x.top().second, finishY.top().second);
    slack += (i == j ? 1 : int(v[i]) + int(u[j])) - 1;
    ans += a[i] + b[j];
    u[i] = v[j] = true;
    if (!v[i])
      finishY.emplace(b[i], i);
    if (!u[j])
      finishX.emplace(a[j], j);
  }
  return ans;
}
} // namespace cp
