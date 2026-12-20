#pragma once
#include <algorithm>
#include <deque>
#include <stdexcept>
#include <utility>
#include <vector>
namespace cp {
using i64 = long long;
// 高度非负。一次减一，不能超挖。
inline i64 snowLine(const std::vector<i64> &a) {
  i64 prev = 0, res = 0;
  for (auto x : a) {
    res += std::max(0LL, x - prev);
    prev = x;
  }
  return res;
}
inline i64 snowRing(const std::vector<i64> &a) {
  if (a.empty())
    return 0;
  i64 prev = a.back(), rise = 0, peak = 0;
  for (auto x : a) {
    rise += std::max(0LL, x - prev);
    peak = std::max(peak, x);
    prev = x;
  }
  return std::max(peak, rise);
}
// 单次整段询问，每条长度 <= k。按起点分批，保留较新的批次。
inline i64 snowLimited(const std::vector<i64> &a, int k) {
  if (k <= 0)
    throw std::invalid_argument("nonpositive length");
  std::deque<std::pair<int, i64>> q;
  i64 active = 0, res = 0;
  for (int i = 0; i < (int)a.size(); ++i) {
    if (!q.empty() && q.front().first <= i - k) {
      active -= q.front().second;
      q.pop_front();
    }
    while (active > a[i]) {
      auto &c = q.front().second;
      auto d = std::min(c, active - a[i]);
      c -= d;
      active -= d;
      if (!c)
        q.pop_front();
    }
    if (active < a[i]) {
      q.emplace_back(i, a[i] - active);
      res += a[i] - active;
      active = a[i];
    }
  }
  return res;
}
// 一条操作的步长固定为 1 或 2。pending 是上一格尚未决定走法的数量。
inline i64 snowJump(const std::vector<i64> &a) {
  i64 line = 0, jump[2] = {}, pending = 0, cost = 0;
  int p = 0;
  for (auto x : a) {
    i64 used = std::min(x, line + jump[p]);
    i64 straight = std::max(0LL, used - jump[p]),
        skip = std::max(0LL, used - line);
    i64 flexible = used - straight - skip;
    auto paired = std::min(pending, x - used);
    cost += pending - flexible;
    jump[p ^ 1] += pending - paired;
    jump[p] = skip;
    line = straight + paired;
    pending = x - used - paired + flexible;
    p ^= 1;
  }
  return cost + pending;
}
} // namespace cp
