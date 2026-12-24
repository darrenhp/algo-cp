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

// 在线维护各前缀的 Lyndon 分解。追加一个字符时，只合并末尾严格递增的相邻因子。
// 合并次数总计 O(n)，朴素字典序比较最坏总计 O(n²)。只求最终分解用线性的 lyndon。
class OnlineLyndon {
  std::string text;
  std::vector<int> starts, last{0};

public:
  // 返回新前缀的最小非空后缀长度，即末尾因子的长度。
  int push(char c) {
    starts.push_back(text.size());
    text.push_back(c);
    std::string_view s(text);
    while (starts.size() > 1) {
      int i = starts[starts.size()-2], j = starts.back();
      if (s.substr(i,j-i) >= s.substr(j)) break;
      starts.pop_back();
    }
    last.push_back(int(s.size())-starts.back());
    return last.back();
  }
  int size() const { return int(text.size()); }
  // 前缀 [0,r) 的最小后缀长度，空前缀返回 0。
  int suffix_length(int r) const { return last.at(r); }
  // 返回前缀 [0,r) 的各因子区间，均为 0 基左闭右开，耗时与因子数成正比。
  std::vector<std::pair<int,int>> factors(int r) const {
    std::vector<std::pair<int,int>> ans;
    while (r) {
      int l = r - suffix_length(r);
      ans.emplace_back(l,r);
      r = l;
    }
    std::ranges::reverse(ans);
    return ans;
  }
  auto factors() const { return factors(size()); }
};

}
