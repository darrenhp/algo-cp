#pragma once
#include <algorithm>
#include <vector>

namespace cp {

template <class S> std::vector<int> z_function(const S &s) {
  int n = s.size();
  std::vector<int> z(n);
  if (n)
    z[0] = n;
  for (int i = 1, l = 0, r = 0; i < n; ++i) {
    if (i < r)
      z[i] = std::min(r - i, z[i - l]);
    while (i + z[i] < n && s[z[i]] == s[i + z[i]])
      ++z[i];
    if (i + z[i] > r)
      l = i, r = i + z[i];
  }
  return z;
}

} // namespace cp
