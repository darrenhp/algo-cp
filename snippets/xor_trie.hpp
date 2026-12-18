#pragma once
#include <cassert>
#include <cstdint>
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
  U max_xor(int l, int r, U x) const { return kth(l, r, x, r - l - 1); }
};

} // namespace cp
