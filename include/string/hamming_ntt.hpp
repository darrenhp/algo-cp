#pragma once
#include <algorithm>
#include <array>
#include <stdexcept>
#include <string_view>
#include <vector>

namespace cp {
namespace hamming_detail {
constexpr int mod = 998244353;
inline int power(int x, int e) {
  int r = 1;
  for (; e; e >>= 1, x = 1LL * x * x % mod)
    if (e & 1) r = 1LL * r * x % mod;
  return r;
}
inline void transform(std::vector<int> &a, bool inverse) {
  int n = a.size();
  for (int i = 1, j = 0; i < n; ++i) {
    int b = n >> 1;
    while (j & b) {
      j ^= b;
      b >>= 1;
    }
    j ^= b;
    if (i < j) std::swap(a[i], a[j]);
  }
  for (int k = 1; k < n; k *= 2) {
    int w = power(3, (mod - 1) / (2 * k));
    if (inverse) w = power(w, mod - 2);
    for (int i = 0; i < n; i += 2 * k) {
      int r = 1;
      for (int j = 0; j < k; ++j) {
        int x = a[i + j], y = 1LL * r * a[i + j + k] % mod;
        a[i + j] = (x + y) % mod;
        a[i + j + k] = (x - y + mod) % mod;
        r = 1LL * r * w % mod;
      }
    }
  }
  if (inverse) {
    int scale = power(n, mod - 2);
    for (int &x : a) x = 1LL * x * scale % mod;
  }
}
inline int transform_size(std::size_t need) {
  if (need > (1u << 23)) throw std::length_error("NTT size exceeds 2^23");
  int len = 1;
  while (len < (int)need) len *= 2;
  return len;
}
}

// 输入系数已归一化到 [0,998244353)。保留末尾零，便于组合 Bostan–Mori。
inline std::vector<int> convolution998(std::vector<int> a, std::vector<int> b) {
  using namespace hamming_detail;
  if (a.empty() || b.empty()) return {};
  auto need = a.size()+b.size()-1;
  int len = transform_size(need);
  a.resize(len);
  b.resize(len);
  transform(a, false);
  transform(b, false);
  for (int i = 0; i < len; ++i) a[i] = 1LL*a[i]*b[i] % mod;
  transform(a, true);
  a.resize(need);
  return a;
}

// 每个对齐起点的 Hamming 距离。wildcard 默认仅对模式生效，both=true 时文本中也生效。-1 关闭通配。
inline std::vector<int> hamming_distances(std::string_view text, std::string_view pattern,
                                          int wildcard = -1, bool both = false) {
  using namespace hamming_detail;
  if (pattern.empty()) return std::vector<int>(text.size() + 1);
  if (pattern.size() > text.size()) return {};
  int len = transform_size(text.size()+pattern.size()-1);
  int n = text.size(), m = pattern.size();
  std::array<bool, 256> used{};
  int valid = 0;
  for (unsigned char c : pattern) if (c != wildcard) {
    used[c] = true;
    ++valid;
  }
  if (!valid) return std::vector<int>(n - m + 1);
  std::vector<int> a(len), b(len), sum(len);
  for (int c = 0; c < 256; ++c) if (used[c]) {
    std::ranges::fill(a, 0);
    std::ranges::fill(b, 0);
    for (int i = 0; i < n; ++i) a[i] = (unsigned char)text[i] == c || (both && (unsigned char)text[i] == wildcard);
    for (int j = 0; j < m; ++j) b[m - 1 - j] = (unsigned char)pattern[j] == c;
    transform(a, false);
    transform(b, false);
    for (int i = 0; i < len; ++i) sum[i] = (sum[i] + 1LL * a[i] * b[i]) % mod;
  }
  transform(sum, true);
  std::vector<int> ans(n - m + 1);
  for (int i = 0; i <= n - m; ++i) ans[i] = valid - sum[i + m - 1];
  return ans;
}
}
