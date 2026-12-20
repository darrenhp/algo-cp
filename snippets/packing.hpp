#pragma once
#include <algorithm>
#include <functional>
#include <utility>
#include <vector>

namespace cp {

// (重量>0,价值>=0)，可分割
inline long double fractional(std::vector<std::pair<long long, long long>> a,
                              long long cap) {
  std::ranges::sort(a, [](auto x, auto y) {
    return (__int128)x.second * y.first > (__int128)y.second * x.first;
  });
  long double ans = 0;
  for (auto [w, v] : a) {
    auto take = std::min(w, cap);
    ans += (long double)take * v / w;
    cap -= take;
  }
  return ans;
}

// 面额为正，逐级整除，数量无限
inline long long coins(std::vector<long long> a, long long money) {
  std::ranges::sort(a, std::greater{});
  long long cnt = 0;
  for (auto x : a) {
    cnt += money / x;
    money %= x;
  }
  return money ? -1 : cnt;
}

// 各组库存，恰好每队需要 k 名来自不同组的成员。枚举队数的可行上界。
inline long long groups(std::vector<long long> a, int k) {
  if (k <= 0 || k > (int)a.size())
    return 0;
  std::ranges::sort(a);
  long long prefix = 0, ans = 0;
  for (int i = 0; i < (int)a.size(); ++i) {
    prefix += a[i];
    int need = k - ((int)a.size() - 1 - i);
    if (need > 0)
      ans = need == 1 ? prefix : std::min(ans, prefix / need);
  }
  return ans;
}
} // namespace cp
