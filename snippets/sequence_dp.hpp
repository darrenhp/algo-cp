#pragma once
#include <algorithm>
#include <numeric>
#include <string_view>
#include <vector>

namespace cp {

inline int lcs_length(std::string_view a, std::string_view b) {
  if (a.size() < b.size())
    a.swap(b);
  std::vector<int> f(b.size() + 1);
  for (char x : a) {
    int last = 0;
    for (int j = 1; j <= (int)b.size(); ++j) {
      int old = f[j];
      f[j] = x == b[j - 1] ? last + 1 : std::max(f[j], f[j - 1]);
      last = old;
    }
  }
  return f.back();
}
inline int edit_distance(std::string_view a, std::string_view b) {
  if (a.size() < b.size())
    a.swap(b);
  std::vector<int> f(b.size() + 1);
  std::iota(f.begin(), f.end(), 0);
  for (char x : a) {
    int last = f[0]++;
    for (int j = 1; j <= (int)b.size(); ++j) {
      int old = f[j];
      f[j] = std::min({last + (x != b[j - 1]), old + 1, f[j - 1] + 1});
      last = old;
    }
  }
  return f.back();
}

} // namespace cp
