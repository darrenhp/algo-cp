#pragma once
#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>

namespace cp {

// 可持久化 01-Trie，root[i] 表示前 i 个数
struct XorTrie {
  using U = std::uint32_t;
  struct Node {
    int ch[2] = {}, cnt = 0;
  };
  std::vector<Node> t{Node{}};
  std::vector<int> root{0};
  int size() const { return (int)root.size() - 1; }
  void reserve(int n) {
    assert(n >= 0);
    t.reserve(33ULL * n + 1); root.reserve(n + 1);
  }
  void clear() { t.resize(1); root.resize(1); }
  int clone(int v) {
    t.push_back(t[v]);
    ++t.back().cnt;
    return (int)t.size() - 1;
  }
  void push(U x) {
    int v = clone(root.back());
    root.push_back(v);
    for (int i = 31; i >= 0; --i) {
      int b = (x >> i) & 1, u = clone(t[v].ch[b]);
      t[v].ch[b] = u;
      v = u;
    }
  }
  // 返回异或值，k 从 0 开始
  U kth(int l, int r, U x, int k) const {
    assert(0 <= l && l <= r && r < (int)root.size() && 0 <= k && k < r - l);
    int a = root[l], b = root[r];
    U ans = 0;
    for (int i = 31; i >= 0; --i) {
      int c = (x >> i) & 1, cnt = t[t[b].ch[c]].cnt - t[t[a].ch[c]].cnt;
      if (k >= cnt) {
        k -= cnt;
        c ^= 1;
        ans |= U(1) << i;
      }
      a = t[a].ch[c];
      b = t[b].ch[c];
    }
    return ans;
  }
  // 统计 [l,r) 中 (a[i] xor x) < limit 的个数。允许上界 2^32。
  int count_less(int l, int r, U x, std::uint64_t limit) const {
    assert(0 <= l && l <= r && r <= size());
    if (limit >> 32) return r - l;
    int a = root[l], b = root[r], ans = 0;
    for (int i = 31; i >= 0 && a != b; --i) {
      int c = (x >> i) & 1;
      if ((limit >> i) & 1) {
        ans += t[t[b].ch[c]].cnt - t[t[a].ch[c]].cnt;
        c ^= 1;
      }
      a = t[a].ch[c]; b = t[b].ch[c];
    }
    return ans;
  }
  U min_xor(int l, int r, U x) const { return kth(l, r, x, 0); }
  U max_xor(int l, int r, U x) const { return kth(l, r, x, r - l - 1); }

  // 返回 {最小可能的最大异或值, 一组实现它的 x}。
  std::pair<U, U> minimax(int l, int r) const {
    assert(0 <= l && l < r && r < (int)root.size());
    auto solve = [&](auto &&self, int left, int right, int bit) -> std::pair<U, U> {
      if (bit < 0) return {0, 0};
      auto next = [&](int c) { return self(self, t[left].ch[c], t[right].ch[c], bit - 1); };
      int z = t[t[right].ch[0]].cnt - t[t[left].ch[0]].cnt;
      U high = U(1) << bit;
      if (z == t[right].cnt - t[left].cnt) return next(0);
      if (!z) {
        auto res = next(1);
        res.second |= high;
        return res;
      }
      auto a = next(0), b = next(1);
      if (a.first < b.first) return {a.first | high, a.second | high};
      return {b.first | high, b.second};
    };
    return solve(solve, root[l], root[r], 31);
  }
};

} // namespace cp
