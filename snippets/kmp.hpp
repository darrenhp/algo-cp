#pragma once
#include <string>
#include <string_view>
#include <vector>

namespace cp {

template <class S> std::vector<int> prefix_function(const S &s) {
  std::vector<int> p(s.size());
  for (int i = 1; i < (int)s.size(); ++i) {
    int j = p[i - 1];
    while (j && s[i] != s[j])
      j = p[j - 1];
    p[i] = j + (s[i] == s[j]);
  }
  return p;
}
struct KMP {
  std::string pattern;
  std::vector<int> pi;
  explicit KMP(std::string_view p) : pattern(p), pi(prefix_function(pattern)) {}
  // 接受状态也可继续转移，保留重叠匹配
  int step(int j, char c) const {
    while (j && (j == (int)pattern.size() || pattern[j] != c))
      j = pi[j - 1];
    return j + (j < (int)pattern.size() && pattern[j] == c);
  }
  std::vector<int> find_all(std::string_view s) const {
    std::vector<int> ans;
    if (pattern.empty())
      ans.push_back(0);
    for (int i = 0, j = 0; i < (int)s.size(); ++i) {
      j = step(j, s[i]);
      if (j == (int)pattern.size())
        ans.push_back(i + 1 - j);
    }
    return ans;
  }
  std::vector<int> counts() const {
    int n = pattern.size();
    std::vector<int> f(n + 1, 1);
    for (int i = n; i; --i)
      f[pi[i - 1]] += f[i];
    return f;
  }
};

} // namespace cp
