#pragma once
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
};

} // namespace cp
