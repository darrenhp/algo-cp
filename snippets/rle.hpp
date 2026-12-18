#pragma once
#include <string_view>
#include <utility>
#include <vector>

namespace cp {

inline std::vector<std::pair<char, int>> rle(std::string_view s) {
  std::vector<std::pair<char, int>> a;
  for (char c : s) {
    if (a.empty() || a.back().first != c)
      a.emplace_back(c, 0);
    ++a.back().second;
  }
  return a;
}

} // namespace cp
