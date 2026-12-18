#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <string_view>
#include <vector>

namespace cp {

template <int Sigma = 26, int Base = 'a'> struct KmpDfa {
  std::vector<std::array<int, Sigma>> go;
  explicit KmpDfa(std::string_view s) : go(s.size() + 1) {
    int f = 0;
    for (int i = 0; i < (int)s.size(); ++i) {
      int c = s[i] - Base;
      assert(0 <= c && c < Sigma);
      int next = go[i][c];
      go[i][c] = i + 1;
      f = next;
      go[i + 1] = go[f];
    }
  }
  int step(int state, char ch) const {
    assert(0 <= ch - Base && ch - Base < Sigma);
    return go[state][ch - Base];
  }

  // 每个 wildcard 独立替换为任意字母，允许重叠命中。空模式出现 n+1 次。
  int max_matches(std::string_view text, char wildcard = '?') const {
    int m = (int)go.size() - 1;
    if (!m)
      return (int)text.size() + 1;
    std::vector<int> f(m + 1, -1), g(m + 1);
    f[0] = 0;
    for (char ch : text) {
      std::fill(g.begin(), g.end(), -1);
      int l = ch == wildcard ? 0 : ch - Base,
          r = ch == wildcard ? Sigma : l + 1;
      assert(0 <= l && r <= Sigma);
      for (int v = 0; v <= m; ++v)
        if (f[v] >= 0) {
          for (int c = l; c < r; ++c) {
            int u = go[v][c];
            g[u] = std::max(g[u], f[v] + (u == m));
          }
        }
      f.swap(g);
    }
    return *std::max_element(f.begin(), f.end());
  }
};

} // namespace cp
