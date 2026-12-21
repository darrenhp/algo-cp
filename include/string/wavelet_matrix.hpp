#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <vector>

// 位置从 0 开始，模式串 [l,r) 在文本 [L,R) 内完整匹配，出现排名 k 从 0 开始。
namespace cp {
// 静态整数序列，区间半开，k 从 0 开始。每层每 64 位存一次前缀计数。
struct StringWaveletMatrix {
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
  explicit StringWaveletMatrix(std::vector<int> a) : n(a.size()), keys(a) {
    std::ranges::sort(keys);
    keys.erase(std::ranges::unique(keys).begin(), keys.end());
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
  int code(long long x) const { return std::ranges::lower_bound(keys, x) - keys.begin(); }
  int kth(int l, int r, int k) const {
    assert(0 <= l && l <= r && r <= n && 0 <= k && k < r - l);
    int x = 0;
    for (const auto &v : levels) {
      int a = v.ones(l), b = v.ones(r), z = r - l - (b - a);
      x *= 2;
      if (k < z) {
        l -= a;
        r -= b;
      } else {
        ++x;
        k -= z;
        l = v.zeros + a;
        r = v.zeros + b;
      }
    }
    return keys[x];
  }
  int count_less(int l, int r, long long x) const {
    assert(0 <= l && l <= r && r <= n);
    int t = code(x), ans = 0, bit = levels.size();
    if (t == (int)keys.size()) return r - l;
    for (const auto &v : levels) {
      int a = v.ones(l), b = v.ones(r);
      --bit;
      if (t >> bit & 1) {
        ans += r - l - (b - a);
        l = v.zeros + a;
        r = v.zeros + b;
      } else {
        l -= a;
        r -= b;
      }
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
  struct Progression {
    int first = -1, step = 0, count = 0;
    int last() const { return first + (count - 1) * step; }
  };
  // 短窗口内的全部出现，要求窗口长度严格小于两倍模式长。
  template <class SA> Progression ipm(const SA &sa, int l, int r, int L, int R) const {
    assert(R - L < 2LL * (r - l));
    int m = count(sa, l, r, L, R);
    if (!m) return {};
    int x = first(sa, l, r, L, R);
    int d = m > 1 ? kth_occurrence(sa, l, r, L, R, 1) - x : 0;
    return {x, d, m};
  }
  // 按 border 长度 [k,2k) 从大到小枚举。允许最后一个周期不完整。
  template <class SA> int min_period(const SA &sa, int l, int r) const {
    assert(sa.n == n && 0 <= l && l <= r && r <= n);
    int len = r - l;
    if (len <= 1) return len;
    for (int k = 1 << (31 - __builtin_clz(len - 1)); k; k >>= 1) {
      auto g = ipm(sa, l, l + k, std::max(l + 1, r - k - (k - 1)), r);
      if (!g.count) continue;
      int x = g.first, d = g.step;
      if (d) {
        // 两段 d 周期区间的首个失配点必须对齐，或均已覆盖目标。
        int p = d + sa.lcp(l, l + d);
        int stop = g.last() + d + sa.lcp(g.last(), g.last() + d);
        if (stop < r) x = stop - p;
        else if (r - x > p) x += ((r - x - p - 1) / d + 1) * d;
        if (x < g.first || x > g.last() || (x - g.first) % d) continue;
      }
      if (sa.lcp(l, x) >= r - x) return x - l;
    }
    return len;
  }
};

// 两个方向的矩阵分别处理排名与起点。SA 按需建立 RMQ。
struct MinSuffixIndex {
  StringWaveletMatrix starts, ranks;
  template <class SA> explicit MinSuffixIndex(const SA &sa) : starts(sa.sa), ranks(sa.rank) {}
  // 返回 s[l,r) 的最小非空后缀的起点。空区间返回 r。
  template <class SA> int query(const SA &sa, int l, int r) const {
    assert(sa.n == starts.n && 0 <= l && l <= r && r <= sa.n);
    if (l == r) return r;
    int best = r-1;
    for (int k = 1 << (31 - __builtin_clz(r-l)); k; k >>= 1) {
      int a = std::max(l, r-k-(k-1)), b = r-k+1;
      int x = sa.sa[ranks.kth(a, b, 0)];
      auto g = starts.ipm(sa, x, x+k, a, r);
      // 候选均为同一周期块的若干次重复，后接同一尾串。
      for (int i : {g.first, g.last()})
        if (sa.compare(i, r, best, r) < 0) best = i;
    }
    return best;
  }
};
}
