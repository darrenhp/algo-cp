#pragma once
#include <algorithm>
#include <string_view>

namespace cp {

struct Brackets {
  int pairs = 0, open = 0, close = 0;
  bool valid() const { return !open && !close; }
  friend Brackets operator+(Brackets a, Brackets b) {
    int k = std::min(a.open, b.close);
    return {a.pairs + b.pairs + k, a.open + b.open - k, a.close + b.close - k};
  }
  static Brackets scan(std::string_view s) {
    Brackets a;
    for (char c : s)
      a = a + (c == '(' ? Brackets{0, 1, 0} : Brackets{0, 0, 1});
    return a;
  }
};

} // namespace cp
