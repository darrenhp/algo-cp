#pragma once
#include <algorithm>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// 最小表示与 Lyndon 分解 · O(n)
namespace cp {

inline std::vector<std::pair<int, int>> lyndon(std::string_view s) {
  std::vector<std::pair<int, int>> ans;
  int n = s.size();
  for (int i = 0; i < n;) {
    int j = i + 1, k = i;
    while (j < n && (unsigned char)s[k] <= (unsigned char)s[j]) {
      k = (unsigned char)s[k] < (unsigned char)s[j] ? i : k + 1;
      ++j;
    }
    while (i <= k) {
      ans.emplace_back(i, i + j - k);
      i += j - k;
    }
  }
  return ans;
}
inline int min_rotation(std::string_view s) {
  int n = s.size(), i = 0, j = 1, k = 0;
  while (i < n && j < n && k < n) {
    unsigned char a = s[(i + k) % n], b = s[(j + k) % n];
    if (a == b) {
      ++k;
      continue;
    }
    if (a > b) i += k + 1;
    else j += k + 1;
    if (i == j) ++j;
    k = 0;
  }
  return std::min(i, j);
}

}
