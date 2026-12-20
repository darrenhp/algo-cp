#pragma once
#include <array>
#include <cstdint>
#include <ranges>
#include <string_view>
#include <vector>

namespace cp {
// 固定第一串，逐字节追加第二串。第 j 位为 DP 行在 j 到 j+1 的增量。
struct BitsetLCS {
  using Word = std::uint64_t;
  int n;
  std::array<int, 256> id;
  std::vector<std::vector<Word>> masks;
  std::vector<Word> row;
  explicit BitsetLCS(std::string_view s) : n(s.size()), row((s.size() + 63) / 64) {
    id.fill(-1);
    for (int i = 0; i < n; ++i) {
      int &k = id[(unsigned char)s[i]];
      if (k < 0) {
        k = masks.size();
        masks.emplace_back(row.size());
      }
      masks[k][i / 64] |= Word(1) << (i % 64);
    }
  }
  void reset() { for (auto &x : row) x = 0; }
  void push(unsigned char c) {
    if (id[c] < 0) return;
    const auto &m = masks[id[c]];
    Word carry = 1, borrow = 0;
    for (auto [word, mask] : std::views::zip(row, m)) {
      Word x = word | mask, y = (word << 1) | carry;
      Word z = x - y - borrow;
      carry = word >> 63;
      borrow = x < y || (borrow && x == y);
      word = x & ~z;
    }
  }
  int length() const {
    int ans = 0;
    for (Word x : row) ans += __builtin_popcountll(x);
    return ans;
  }
  int solve(std::string_view t) {
    reset();
    for (unsigned char c : t) push(c);
    return length();
  }
  std::vector<int> prefix_lengths() const {
    std::vector<int> f(n + 1);
    for (int i = 0; i < n; ++i) f[i + 1] = f[i] + ((row[i / 64] >> (i % 64)) & 1);
    return f;
  }
};
} // namespace cp
