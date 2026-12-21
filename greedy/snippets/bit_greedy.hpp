#pragma once
#include <algorithm>
#include <stdexcept>
#include <vector>

namespace cp {

using BitWord = unsigned long long;

// popcount(x)=k，最小化 a xor x。返回 x。
inline BitWord closestXor(BitWord a, int k) {
  if (k < 0 || k > 64)
    throw std::invalid_argument("bad popcount");
  BitWord x = 0;
  for (int b = 63; b >= 0 && k; b--)
    if (a >> b & 1) {
      x |= 1ULL << b;
      --k;
    }
  for (int b = 0; b < 64 && k; b++)
    if (!(a >> b & 1)) {
      x |= 1ULL << b;
      --k;
    }
  return x;
}

// mex{n xor i : 0<=i<=m}。m 不能为 2^64-1。
inline BitWord xorMex(BitWord n, BitWord m) {
  if (m == ~0ULL)
    throw std::overflow_error("mex is 2^64");
  BitWord target = m + 1, x = 0;
  for (int b = 63; b >= 0; --b) {
    if ((n >> b & 1) > (target >> b & 1))
      break;
    if ((n >> b & 1) < (target >> b & 1))
      x |= 1ULL << b;
  }
  return x;
}

// 最小化 (a xor x) 和 (b xor x) 的绝对差，0<=x<=r，返回最小差。
inline BitWord xorDistance(BitWord a, BitWord b, BitWord r) {
  if (a < b)
    std::swap(a, b);
  BitWord x = 0;
  bool first = true;
  for (int i = 63; i >= 0; i--) {
    BitWord bit = 1ULL << i;
    if (!((a ^ b) & bit))
      continue;
    if (first) {
      first = false;
      continue;
    }
    if ((a & bit) && bit <= r - x)
      x |= bit;
  }
  return (a ^ x) - (b ^ x);
}

// 可任选数的任意一个零位改成一，共至多 k 次。只考虑最低 bits 位。
inline BitWord andByFlips(const std::vector<BitWord> &a, long long k, int bits = 31) {
  if (a.empty() || bits < 0 || bits > 64 || k < 0)
    throw std::invalid_argument("bad input");
  BitWord ans = 0;
  for (int i = bits - 1; i >= 0; i--) {
    long long need = 0;
    for (auto x : a)
      need += !(x >> i & 1);
    if (need <= k) {
      ans |= 1ULL << i;
      k -= need;
    }
  }
  return ans;
}

// 每次给任意一项加一，最大化全体 AND。答案限制在 64 位。
inline BitWord andByIncrements(std::vector<BitWord> a, BitWord budget) {
  if (a.empty())
    throw std::invalid_argument("empty array");
  BitWord ans = 0;
  for (int b = 63; b >= 0; b--) {
    BitWord bit = 1ULL << b, left = budget;
    bool ok = true;
    for (auto x : a)
      if (!(x & bit)) {
        BitWord delta = bit - (x & (bit - 1));
        if (delta > left) {
          ok = false;
          break;
        }
        left -= delta;
      }
    if (!ok)
      continue;
    budget = left;
    ans |= bit;
    for (auto &x : a)
      if (!(x & bit))
        x += bit - (x & (bit - 1));
  }
  return ans;
}

// (x,y) -> (x|y,x&y)。返回使平方和最大的完整序列，避免在此累加平方。
inline std::vector<BitWord> concentrateBits(const std::vector<BitWord> &a) {
  std::vector<BitWord> ans(a.size());
  for (int b = 0; b < 64; b++) {
    int j = 0;
    for (auto x : a)
      if (x >> b & 1)
        ans[j++] |= 1ULL << b;
  }
  return ans;
}

// 最大段数，使每段 XOR 的总 OR <= limit。非空数组无解返回 -1。
inline int xorSegments(const std::vector<BitWord> &a, BitWord limit) {
  int best = -1;
  auto test = [&](BitWord allowed) {
    BitWord bad = 0;
    int cnt = 0;
    for (auto x : a) {
      bad ^= x & ~allowed;
      if (!bad)
        ++cnt;
    }
    if (!bad)
      best = std::max(best, cnt);
  };
  test(limit);
  for (int b = 0; b < 64; b++)
    if (limit >> b & 1) {
      BitWord bit = 1ULL << b;
      test((limit ^ bit) | (bit - 1));
    }
  return best;
}
} // namespace cp
