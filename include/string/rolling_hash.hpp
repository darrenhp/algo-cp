#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <random>
#include <string_view>
#include <vector>

// 滚动哈希 · O(n) · O(1)
namespace cp {

struct RollingHash {
  using U = std::uint64_t;
  static constexpr U mod = (U(1) << 61) - 1;
  static U base() {
    static const U b = std::uniform_int_distribution<U>(257, mod - 2)(engine());
    return b;
  }
  static std::mt19937_64 &engine() {
    static std::mt19937_64 g(std::random_device{}());
    return g;
  }
  static U mul(U a, U b) {
    __uint128_t p = __uint128_t(a) * b;
    U x = (p >> 61) + (U(p) & mod);
    return x >= mod ? x - mod : x;
  }
  std::vector<U> pref{0}, pw{1};
  explicit RollingHash(std::string_view s = {}) {
    reserve(s.size());
    for (unsigned char c : s) push(c);
  }
  int size() const { return (int)pref.size() - 1; }
  void reserve(int n) { assert(n >= 0); pref.reserve(n + 1); pw.reserve(n + 1); }
  void pop() { assert(size()); pref.pop_back(); pw.pop_back(); }
  void clear() { pref.resize(1); pw.resize(1); }
  void push(unsigned char c) {
    pw.push_back(mul(pw.back(), base()));
    pref.push_back((mul(pref.back(), base()) + c + 1) % mod);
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
