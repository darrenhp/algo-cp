#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <concepts>
#include <ranges>
#include <string_view>
#include <type_traits>
#include <unordered_map>
#include <vector>

namespace cp {
// 按字母种类插入。Pascal 三角不要求 mod 是素数。
inline int bounded_words(const std::vector<int> &freq, int k, int mod = 998244353) {
  assert(k >= 0 && mod > 0);
  long long total = 0;
  for (int limit : freq) {
    assert(limit >= 0);
    total += limit;
  }
  if (total < k) return 0;
  std::vector<std::vector<int>> choose(k + 1);
  for (int i = 0; i <= k; ++i) {
    choose[i].assign(i + 1, 1 % mod);
    for (int j = 1; j < i; ++j)
      choose[i][j] = (choose[i - 1][j] + 0LL + choose[i - 1][j - 1]) % mod;
  }
  std::vector<int> f(k + 1); f[0] = 1 % mod;
  for (int limit : freq) if (limit) {
    for (int i = k; i >= 0; --i)
      for (int j = 1; j <= std::min(limit, k - i); ++j)
        f[i + j] = (f[i + j] + 1LL * f[i] * choose[i + j][j]) % mod;
  }
  return f[k];
}
// 按下标统计子序列。
inline int subsequence_count(std::string_view s, std::string_view p, int mod = 998244353) {
  assert(mod > 0);
  std::vector<int> f(p.size() + 1); f[0] = 1 % mod;
  for (char x : s)
    for (int j = p.size(); j > 0; --j)
      if (x == p[j - 1]) f[j] = (f[j] + 0LL + f[j - 1]) % mod;
  return f.back();
}
// 按内容统计不同非空子序列。支持可哈希的序列元素。
template <std::ranges::input_range S>
  requires (!std::is_array_v<std::remove_reference_t<S>> || !std::same_as<std::ranges::range_value_t<S>, char>)
int distinct_subsequences(S &&s, int mod = 998244353) {
  assert(mod > 0);
  std::unordered_map<std::ranges::range_value_t<S>, int> prev;
  int f = 1 % mod;
  for (auto x : s) {
    auto &last = prev[x];
    int old = f;
    f = (2LL * f - last + mod) % mod;
    last = old;
  }
  return (f + 0LL + mod - 1) % mod;
}
template <std::size_t N> int distinct_subsequences(const char (&s)[N], int mod = 998244353) {
  return distinct_subsequences(std::string_view(s, N - (s[N - 1] == 0)), mod);
}
// 每段至多 k 个坏字符，窗口和维护所有合法前驱的方案数。
template <class Bad> int count_splits(std::string_view s, int k, Bad bad, int mod = 998244353) {
  assert(k >= 0 && mod > 0);
  std::vector<int> f(s.size() + 1); f[0] = 1 % mod;
  int l = 0, cnt = 0;
  long long sum = f[0];
  for (int r = 1; r < (int)f.size(); ++r) {
    cnt += bool(bad(s[r - 1]));
    while (cnt > k) {
      cnt -= bool(bad(s[l]));
      sum = (sum - f[l++] + mod) % mod;
    }
    f[r] = sum;
    sum = (sum + f[r]) % mod;
  }
  return f.back();
}
// 小写字母默认映射到 [0,26)，统计可重排成回文的非空子串。
template <int Sigma = 26, int Base = 'a'> long long palindrome_permutations(std::string_view s) {
  static_assert(Sigma >= 1 && Sigma <= 64);
  using Mask = unsigned long long;
  std::unordered_map<Mask, int> freq{{0, 1}};
  Mask mask = 0;
  long long ans = 0;
  for (unsigned char c : s) {
    assert(c >= Base && c - Base < Sigma);
    mask ^= Mask(1) << (c - Base);
    for (int i = 0; i < Sigma; ++i) {
      auto it = freq.find(mask ^ (Mask(1) << i));
      if (it != freq.end()) ans += it->second;
    }
    ans += freq[mask]++;
  }
  return ans;
}
} // namespace cp
