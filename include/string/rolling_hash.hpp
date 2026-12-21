#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include "../ds/string_hash_monoid.hpp"
#include <concepts>
#include <ranges>
#include <string_view>
#include <vector>

// 滚动哈希 · O(n) · O(1)
// 下标从 0 开始，区间 [l,r) 左闭右开。
namespace cp {

struct RollingHash : StringHashMonoid {
  std::vector<U> pref{0}, pw{1};
  explicit RollingHash(std::string_view s = {}) {
    reserve(s.size());
    for (unsigned char c : s) push(c);
  }
  // 整数序列按模数编码，元素差为模数的倍数时无法区分。
  template <std::ranges::input_range R>
    requires std::integral<std::ranges::range_value_t<R>> &&
             (!std::convertible_to<R, std::string_view>)
  explicit RollingHash(R &&a) {
    if constexpr (std::ranges::sized_range<R>) reserve(std::ranges::size(a));
    for (auto x : a) push(static_cast<std::ranges::range_value_t<R>>(x));
  }
  template <std::integral T> static U encode(T x) {
    if constexpr (std::same_as<T, char>) return U((unsigned char)x) + 1;
    return U((__int128(x) % mod + mod + 1) % mod);
  }
  int size() const { return (int)pref.size() - 1; }
  void reserve(int n) { assert(n >= 0); pref.reserve(n + 1); pw.reserve(n + 1); }
  void pop() { assert(size()); pref.pop_back(); pw.pop_back(); }
  void clear() { pref.resize(1); pw.resize(1); }
  template <std::integral T> void push(T c) {
    pw.push_back(mul(pw.back(), base()));
    pref.push_back((mul(pref.back(), base()) + encode(c)) % mod);
  }
  U get(int l, int r) const {
    assert(0 <= l && l <= r && r < (int)pref.size());
    return (pref[r] + mod - mul(pref[l], pw[r - l])) % mod;
  }
  int lcp(int i, int j) const { return lcp(i, *this, j); }
  int lcp(int i, const RollingHash &b, int j) const {
    assert(0 <= i && i <= size() && 0 <= j && j <= b.size());
    int l = 0, r = std::min((int)pref.size() - i, (int)b.pref.size() - j);
    while (l + 1 < r) {
      int m = (l + r) / 2;
      if (get(i, i + m) == b.get(j, j + m)) l = m;
      else r = m;
    }
    return l;
  }
};

using RH = RollingHash;
}
