#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <random>
#include <string_view>
#include <vector>

namespace cp {

struct DynamicHash {
  using U = std::uint64_t;
  static constexpr U mod = (U(1) << 61) - 1;
  static U mul(U a, U b) {
    __uint128_t p = __uint128_t(a) * b;
    U x = (p >> 61) + (U(p) & mod);
    return x >= mod ? x - mod : x;
  }
  struct Node {
    U forward = 0, backward = 0, power = 1;
  };
  static Node join(Node a, Node b) {
    return {(mul(a.forward, b.power) + b.forward) % mod,
            (mul(b.backward, a.power) + a.backward) % mod, mul(a.power, b.power)};
  }
  int n, m = 1;
  std::vector<Node> t;
  static Node leaf(unsigned char c) {
    static const U base = 257 + std::mt19937_64(std::random_device{}())() % (mod - 258);
    return {U(c) + 1, U(c) + 1, base};
  }
  explicit DynamicHash(std::string_view s) : n(s.size()) {
    while (m < n) m *= 2;
    t.resize(2 * m);
    for (int i = 0; i < n; ++i) t[m + i] = leaf(s[i]);
    for (int i = m - 1; i; --i) t[i] = join(t[i * 2], t[i * 2 + 1]);
  }
  void set(int i, char c) {
    assert(i >= 0 && i < n);
    t[i += m] = leaf(c);
    while (i /= 2) t[i] = join(t[i * 2], t[i * 2 + 1]);
  }
  Node get(int l, int r) const {
    assert(0 <= l && l <= r && r <= n);
    Node a, b;
    for (l += m, r += m; l < r; l /= 2, r /= 2) {
      if (l & 1) a = join(a, t[l++]);
      if (r & 1) b = join(t[--r], b);
    }
    return join(a, b);
  }
  // 同一串的两后缀 LCP，可选长度上限。O(log² n)，哈希判等有碰撞概率。
  int lcp(int i, int j, int limit) const {
    assert(0 <= i && i <= n && 0 <= j && j <= n && limit >= 0);
    int l = 0, r = std::min({n - i, n - j, limit});
    if (i == j) return r;
    while (l < r) {
      int m = l + (r - l + 1) / 2;
      if (get(i, i + m).forward == get(j, j + m).forward) l = m;
      else r = m - 1;
    }
    return l;
  }
  int lcp(int i, int j) const { return lcp(i, j, n); }
  bool is_pal(int l, int r) const {
    auto x = get(l, r);
    return x.forward == x.backward;
  }
};

using DRH = DynamicHash;
} // namespace cp
