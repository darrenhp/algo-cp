#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <string_view>
#include <utility>
#include <vector>

namespace cp {

template <int Sigma = 26, int Base = 'a'> struct KmpDfa {
  std::vector<std::array<int, Sigma>> go;
  int states() const { return size(); }
  static constexpr int sigma = Sigma, offset = Base;
  int step_code(int v, int c) const {
    assert(0 <= c && c < Sigma);
    return go[v][c];
  }
  int size() const { return go.size(); }
  static int code(unsigned char ch) {
    int c = ch - Base;
    assert(0 <= c && c < Sigma);
    return c;
  }
  explicit KmpDfa(std::string_view s) : go(s.size() + 1) {
    for (int i = 0; i < (int)s.size(); ++i) {
      int c = code(s[i]), f = go[i][c];
      go[i][c] = i + 1;
      go[i + 1] = go[f];
    }
  }
  int step(int state, char ch) const { return go[state][code(ch)]; }

  // 与 AC 的 layers 使用同一回调约定。wildcard=-1 表示所有字符均为字面量。
  template <class T, class Relax>
  std::vector<T> layers(std::string_view text, std::vector<T> f, T zero, Relax relax,
                        int wildcard = '?') const {
    assert(f.size() == go.size());
    std::vector<T> g(size());
    for (int i = 0; i < (int)text.size(); ++i) {
      std::fill(g.begin(), g.end(), zero);
      bool any = (unsigned char)text[i] == wildcard;
      int l = any ? 0 : code(text[i]), r = any ? Sigma : l + 1;
      for (int v = 0; v < size(); ++v)
        for (int c = l; c < r; ++c) {
          int u = go[v][c];
          relax(i, v, c, u, f[v], g[u]);
        }
      f.swap(g);
    }
    return f;
  }
  // 每个 wildcard 独立替换为任意字母，允许重叠命中。空模式出现 n+1 次。
  int max_matches(std::string_view text, int wildcard = '?') const {
    int m = (int)go.size() - 1;
    if (!m) return (int)text.size() + 1;
    std::vector<int> f(size(), -1); f[0] = 0;
    f = layers(text, std::move(f), -1, [m](int, int, int, int u, int x, int &y) {
      if (x >= 0) y = std::max(y, x + (u == m));
    }, wildcard);
    return *std::max_element(f.begin(), f.end());
  }
};

} // namespace cp
