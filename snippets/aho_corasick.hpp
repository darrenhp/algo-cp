#pragma once
#include <array>
#include <cassert>
#include <string_view>
#include <vector>

namespace cp {

template <int Sigma = 26, int Base = 'a'> struct AhoCorasick {
  struct Node {
    std::array<int, Sigma> go{};
    int fail = 0;
  };
  std::vector<Node> t{Node{}};
  std::vector<int> order;
  static int code(char ch) {
    int c = ch - Base;
    assert(0 <= c && c < Sigma);
    return c;
  }
  int insert(std::string_view s) {
    assert(order.empty());
    int v = 0;
    for (char ch : s) {
      int c = code(ch);
      if (!t[v].go[c]) {
        t[v].go[c] = t.size();
        t.emplace_back();
      }
      v = t[v].go[c];
    }
    return v;
  }
  void build() {
    if (!order.empty())
      return;
    order.push_back(0);
    for (int i = 0; i < (int)order.size(); ++i) {
      int v = order[i];
      for (int c = 0; c < Sigma; ++c) {
        int &u = t[v].go[c], f = v ? t[t[v].fail].go[c] : 0;
        if (u) {
          t[u].fail = f;
          order.push_back(u);
        } else
          u = f;
      }
    }
  }
  int step(int v, char ch) const {
    assert(!order.empty());
    return t[v].go[code(ch)];
  }
  std::vector<int> counts(std::string_view s) const {
    assert(!order.empty());
    std::vector<int> f(t.size());
    int v = 0;
    f[0] = 1;
    for (char ch : s)
      ++f[v = step(v, ch)];
    for (int i = (int)t.size() - 1; i; --i) {
      int u = order[i];
      f[t[u].fail] += f[u];
    }
    return f;
  }
  std::vector<std::vector<int>> fail_tree() const {
    assert(!order.empty());
    std::vector<std::vector<int>> g(t.size());
    for (int i = 1; i < (int)t.size(); ++i)
      g[t[i].fail].push_back(i);
    return g;
  }
};

} // namespace cp
