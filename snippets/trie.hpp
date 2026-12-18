#pragma once
#include <array>
#include <cassert>
#include <string_view>
#include <vector>

namespace cp {

template <int Sigma = 26, int Base = 'a'> struct Trie {
  struct Node {
    std::array<int, Sigma> next{};
    int pass = 0, end = 0;
  };
  std::vector<Node> t{Node{}};
  static int code(char ch) {
    int c = ch - Base;
    assert(0 <= c && c < Sigma);
    return c;
  }
  int find(std::string_view s) const {
    int v = 0;
    for (char ch : s)
      if (!(v = t[v].next[code(ch)]))
        return -1;
    return v;
  }
  int count(std::string_view s) const {
    int v = find(s);
    return v < 0 ? 0 : t[v].end;
  }
  int prefix_count(std::string_view s) const {
    int v = find(s);
    return v < 0 ? 0 : t[v].pass;
  }
  int insert(std::string_view s) {
    int v = 0;
    ++t[v].pass;
    for (char ch : s) {
      int c = code(ch);
      if (!t[v].next[c]) {
        t[v].next[c] = t.size();
        t.emplace_back();
      }
      v = t[v].next[c];
      ++t[v].pass;
    }
    ++t[v].end;
    return v;
  }
  bool erase(std::string_view s) {
    if (!count(s))
      return false;
    int v = 0;
    --t[v].pass;
    for (char ch : s)
      --t[v = t[v].next[code(ch)]].pass;
    --t[v].end;
    return true;
  }

  // 后序处理仍在集合中的边，c 为字符编号。初值可按 end 或 pass 设置。
  template <class T, class Merge>
  void tree_dp(std::vector<T> &f, Merge merge) const {
    assert(f.size() == t.size());
    for (int v = (int)t.size() - 1; v >= 0; --v) {
      for (int c = 0; c < Sigma; ++c) {
        int u = t[v].next[c];
        if (u && t[u].pass)
          merge(v, c, u, f[v], f[u]);
      }
    }
  }
};

} // namespace cp
