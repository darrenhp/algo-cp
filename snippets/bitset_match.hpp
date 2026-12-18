#pragma once
#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <string_view>
#include <vector>

namespace cp {

template <int N, int Sigma = 26, int Base = 'a'> struct BitsetMatch {
  using Bits = std::bitset<N>;
  std::array<Bits, Sigma> pos{};
  int n;
  explicit BitsetMatch(std::string_view s) : n(s.size()) {
    assert(n <= N);
    for (int i = 0; i < n; ++i)
      set(i, s[i]);
  }
  void set(int i, char c) {
    assert(0 <= i && i < n && 0 <= c - Base && c - Base < Sigma);
    for (auto &b : pos)
      b.reset(i);
    pos[c - Base].set(i);
  }
  // 非空模式，? 匹配一个字符；置位下标为起点
  Bits match(std::string_view p) const {
    assert(!p.empty());
    if ((int)p.size() > n)
      return {};
    Bits ans;
    ans.set();
    ans >>= N - n + p.size() - 1;
    for (int j = 0; j < (int)p.size(); ++j)
      if (p[j] != '?') {
        int c = p[j] - Base;
        assert(0 <= c && c < Sigma);
        ans &= pos[c] >> j;
      }
    return ans;
  }
};

// 状态位 j 表示模式前 j+1 位可在当前字符结束，至多错 e 位。
// N 是模式容量；只允许替换。返回零下标的结束位置。
template <int N>
std::vector<int> hamming_ends(std::string_view text, std::string_view pattern,
                              int k) {
  assert(k >= 0 && !pattern.empty() && pattern.size() <= N);
  int m = pattern.size();
  k = std::min(k, m);
  using Bits = std::bitset<N>;
  std::vector<Bits> mask(256), dp(k + 1);
  for (int j = 0; j < m; ++j)
    mask[(unsigned char)pattern[j]].set(j);
  std::vector<int> ans;
  for (int i = 0; i < (int)text.size(); ++i) {
    for (int e = k; e >= 0; --e) {
      dp[e] = (dp[e] << 1).set(0) & mask[(unsigned char)text[i]];
      if (e)
        dp[e] |= (dp[e - 1] << 1).set(0);
    }
    if (dp[k][m - 1])
      ans.push_back(i);
  }
  return ans;
}

} // namespace cp
