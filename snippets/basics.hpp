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
  std::ranges::sort(a);
  int light = 0, heavy = (int)a.size() - 1, ans = 0;
  while (light <= heavy) {
    if (a[heavy] > limit)
      return -1;
    if (light < heavy && a[light] <= limit - a[heavy])
      ++light;
    --heavy;
    ++ans;
  }
  return ans;
}

// 正整数，每个最多一次
inline i64 missingSum(std::vector<i64> a) {
  std::ranges::sort(a);
  i64 missing = 1;
  for (auto coin : a) {
    if (coin > missing)
      break;
    missing += coin;
  }
  return missing;
}

// 保序任选 k 项，字典序最小
inline std::vector<i64> smallest(std::vector<i64> const &a, int k) {
  if (k < 0 || k > (int)a.size())
    throw std::invalid_argument("bad k");
  int drop = (int)a.size() - k;
  std::vector<i64> stack;
  for (auto x : a) {
    while (drop && !stack.empty() && stack.back() > x) {
      stack.pop_back();
      --drop;
    }
    stack.push_back(x);
  }
  stack.resize(k);
  return stack;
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
    i64 limit = lo + (hi - lo) / 2, load = 0;
    int segments = 1;
    for (auto x : a) {
      if (x > limit - load) {
        load = 0;
        ++segments;
      }
      load += x;
    }
    if (segments <= k)
      hi = limit;
    else
      lo = limit + 1;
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
  std::ranges::nth_element(a, m);
  i64 ans = 0;
  for (auto x : a)
    ans += std::max(x, *m) - std::min(x, *m);
  return ans;
}

// 恰选 k 项，最大化按位与
inline unsigned long long maxAnd(const std::vector<unsigned long long> &a, int k) {
  if (k <= 0 || k > (int)a.size())
    throw std::invalid_argument("bad k");
  unsigned long long ans = 0;
  for (int i = 63; i >= 0; --i) {
    auto mask = ans | (1ULL << i);
    int matches = 0;
    for (auto x : a)
      matches += ((x & mask) == mask);
    if (matches >= k)
      ans = mask;
  }
  return ans;
}

// 非负权，每次合并 2..d 项
inline i64 huffman(const std::vector<i64> &a, int d = 2) {
  if (d < 2)
    throw std::invalid_argument("bad arity");
  if (a.size() < 2)
    return 0;
  std::priority_queue<i64, std::vector<i64>, std::greater<i64>> weights(a.begin(),
                                                                        a.end());
  int count = 2 + (a.size() - 2) % (d - 1);
  i64 ans = 0;
  while (weights.size() > 1) {
    i64 merged = 0;
    for (int i = 0; i < count; ++i) {
      merged += weights.top();
      weights.pop();
    }
    ans += merged;
    weights.push(merged);
    count = d;
  }
  return ans;
}
} // namespace cp
