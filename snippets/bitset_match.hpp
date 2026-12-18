#pragma once
#include <array>
#include <bitset>
#include <cassert>
#include <string_view>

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

} // namespace cp
