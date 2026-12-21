#pragma once
#include <algorithm>
#include <utility>
#include <vector>

namespace cp {

// height[0]=0；对所有无序、不同起点的后缀对求 LCP 之和
inline long long lcp_sum(const std::vector<int> &height) {
  std::vector<std::pair<int, int>> st;
  long long res = 0, sum = 0;
  for (int i = 1; i < (int)height.size(); ++i) {
    int x = height[i], cnt = 1;
    while (!st.empty() && st.back().first >= x) {
      auto [v, c] = st.back();
      st.pop_back();
      cnt += c;
      sum -= 1LL * v * c;
    }
    sum += 1LL * x * cnt;
    st.emplace_back(x, cnt);
    res += sum;
  }
  return res;
}

} // namespace cp
