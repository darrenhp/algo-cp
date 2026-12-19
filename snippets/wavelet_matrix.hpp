#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <vector>

namespace cp {
// 静态整数序列，区间半开，k 从 0 开始。每层每 64 位存一次前缀计数。
struct WaveletMatrix {
  struct Level {
    int zeros = 0;
    std::vector<std::uint64_t> bits;
    std::vector<int> pref;
    explicit Level(int n) : bits((n + 63LL) / 64), pref(bits.size() + 1) {}
    int ones(int i) const {
      int b = i / 64, k = i % 64;
      return pref[b] + (k ? __builtin_popcountll(bits[b] << (64 - k)) : 0);
    }
  };
  int n;
  std::vector<int> keys;
  std::vector<Level> levels;
  explicit WaveletMatrix(std::vector<int> a) : n(a.size()), keys(a) {
    std::sort(keys.begin(), keys.end());
    keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
    for (int &x : a) x = code(x);
    std::vector<int> tmp(n);
    int m = keys.size();
    for (int bit = m > 1 ? 31 - __builtin_clz(m - 1) : -1; bit >= 0; --bit) {
      auto &v = levels.emplace_back(n);
      for (int i = 0; i < n; ++i) {
        if (a[i] >> bit & 1) v.bits[i / 64] |= std::uint64_t(1) << (i % 64);
        else ++v.zeros;
      }
      for (int i = 0; i < (int)v.bits.size(); ++i)
        v.pref[i + 1] = v.pref[i] + __builtin_popcountll(v.bits[i]);
      int l = 0, r = v.zeros;
      for (int x : a) tmp[(x >> bit & 1) ? r++ : l++] = x;
      a.swap(tmp);
    }
  }
  int code(long long x) const { return std::lower_bound(keys.begin(), keys.end(), x) - keys.begin(); }
  int kth(int l, int r, int k) const {
    assert(0 <= l && l <= r && r <= n && 0 <= k && k < r - l);
    int x = 0;
    for (const auto &v : levels) {
      int a = v.ones(l), b = v.ones(r), z = r - l - (b - a);
      x *= 2;
      if (k < z) l -= a, r -= b;
      else ++x, k -= z, l = v.zeros + a, r = v.zeros + b;
    }
    return keys[x];
  }
  int count_less(int l, int r, long long x) const {
    assert(0 <= l && l <= r && r <= n);
    int t = code(x), ans = 0, bit = levels.size();
    if (t == (int)keys.size()) return r - l;
    for (const auto &v : levels) {
      int a = v.ones(l), b = v.ones(r);
      if (t >> --bit & 1) ans += r - l - (b - a), l = v.zeros + a, r = v.zeros + b;
      else l -= a, r -= b;
    }
    return ans;
  }
  int range_freq(int l, int r, long long lo, long long hi) const {
    return lo < hi ? count_less(l, r, hi) - count_less(l, r, lo) : 0;
  }
  // 用同一份 sa.sa 建表，匹配串 s[l,r) 必须完整落在 [L,R)。
  template <class SA> int count(const SA &sa, int l, int r, int L, int R) const {
    assert(sa.n == n && 0 <= L && L <= R && R <= n);
    auto [a, b] = sa.interval(l, r);
    return range_freq(a, b, L, R - (r - l) + 1);
  }
  template <class SA> int kth_occurrence(const SA &sa, int l, int r, int L, int R, int k) const {
    assert(sa.n == n && 0 <= L && L <= R && R <= n && k >= 0);
    auto [a, b] = sa.interval(l, r);
    int skip = count_less(a, b, L);
    if (k >= b - a - skip) return -1;
    int pos = kth(a, b, skip + k);
    return pos <= R - (r - l) ? pos : -1;
  }
  template <class SA> int first(const SA &sa, int l, int r, int L, int R) const {
    return kth_occurrence(sa, l, r, L, R, 0);
  }
};
} // namespace cp
