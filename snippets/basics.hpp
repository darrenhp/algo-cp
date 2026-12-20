#pragma once
#include <algorithm>
#include <functional>
#include <queue>
#include <stdexcept>
#include <vector>
namespace cp {
using i64 = long long;
// 非负重量，至多两人
inline int boats(std::vector<i64> a, i64 limit) {
  std::sort(a.begin(), a.end());
  int i = 0, j = (int)a.size() - 1, ans = 0;
  while (i <= j) {
    if (a[j] > limit)
      return -1;
    if (i < j && a[i] <= limit - a[j])
      ++i;
    --j;
    ++ans;
  }
  return ans;
}
// 正整数，每个最多一次
inline i64 missingSum(std::vector<i64> a) {
  std::sort(a.begin(), a.end());
  i64 x = 1;
  for (auto y : a) {
    if (y > x)
      break;
    x += y;
  }
  return x;
}
// 保序任选 k 项，字典序最小
inline std::vector<i64> smallest(std::vector<i64> const &a, int k) {
  if (k < 0 || k > (int)a.size())
    throw std::invalid_argument("bad k");
  int drop = (int)a.size() - k;
  std::vector<i64> s;
  for (auto x : a) {
    while (drop && !s.empty() && s.back() > x) {
      s.pop_back();
      --drop;
    }
    s.push_back(x);
  }
  s.resize(k);
  return s;
}
// 非负数分成至多 k 个非空连续段，最小化最大段和
inline i64 splitLoad(const std::vector<i64> &a, int k) {
  if (k <= 0)
    throw std::invalid_argument("bad k");
  i64 lo = 0, hi = 0;
  for (auto x : a) {
    lo = std::max(lo, x);
    hi += x;
  }
  while (lo < hi) {
    i64 m = lo + (hi - lo) / 2, s = 0;
    int cnt = 1;
    for (auto x : a) {
      if (x > m - s) {
        s = 0;
        ++cnt;
      }
      s += x;
    }
    if (cnt <= k)
      hi = m;
    else
      lo = m + 1;
  }
  return lo;
}
// 将 a[i] 调到 b+i，最小绝对改变量之和
inline i64 consecutive(std::vector<i64> a) {
  if (a.empty())
    return 0;
  for (int i = 0; i < (int)a.size(); ++i)
    a[i] -= i;
  auto m = a.begin() + a.size() / 2;
  std::nth_element(a.begin(), m, a.end());
  i64 ans = 0;
  for (auto x : a)
    ans += std::max(x, *m) - std::min(x, *m);
  return ans;
}
// 恰选 k 项，最大化按位与
inline unsigned long long maxAnd(const std::vector<unsigned long long> &a,
                                 int k) {
  if (k <= 0 || k > (int)a.size())
    throw std::invalid_argument("bad k");
  unsigned long long ans = 0;
  for (int i = 63; i >= 0; --i) {
    auto t = ans | (1ULL << i);
    int n = 0;
    for (auto x : a)
      n += ((x & t) == t);
    if (n >= k)
      ans = t;
  }
  return ans;
}
// 非负权，每次合并 2..d 项
inline i64 huffman(const std::vector<i64> &a, int d = 2) {
  if (d < 2)
    throw std::invalid_argument("bad arity");
  if (a.size() < 2)
    return 0;
  std::priority_queue<i64, std::vector<i64>, std::greater<i64>> q(a.begin(),
                                                                  a.end());
  int count = 2 + (a.size() - 2) % (d - 1);
  i64 ans = 0;
  while (q.size() > 1) {
    i64 s = 0;
    for (int i = 0; i < count; ++i) {
      s += q.top();
      q.pop();
    }
    ans += s;
    q.push(s);
    count = d;
  }
  return ans;
}
} // namespace cp
