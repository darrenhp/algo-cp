#ifndef CP_STRING_SUBSTRING_ORDER_HPP
#define CP_STRING_SUBSTRING_ORDER_HPP
#include <string>
#include <vector>

namespace cp {

// 静态字典序索引。引用的 SAM 必须保持存活且不再修改。
// 默认按不同子串计数；传入所有前缀编号时按出现次数计数。
template <class SAM> struct substring_order {
  const SAM &sam;
  std::vector<long long> weight, ways;
  explicit substring_order(const SAM &a) : sam(a), weight(a.size(), 1) {
    weight[0] = 0;
    build();
  }
  substring_order(const SAM &a, const std::vector<int> &ids) : sam(a), weight(a.size()) {
    auto cnt = a.counts(ids);
    weight.assign(cnt.begin(), cnt.end());
    weight[0] = 0;
    build();
  }
  long long size() const { return ways[0]; }
  // k 从 1 开始；越界返回空串。适用于字符型字母表。
  std::string kth(long long k) const {
    std::string ans;
    walk(k, [&](int c) { ans += char(SAM::offset + c); });
    return ans;
  }
  std::vector<int> kth_codes(long long k) const {
    std::vector<int> ans;
    walk(k, [&](int c) { ans.push_back(c); });
    return ans;
  }

private:
  template <class Emit> void walk(long long k, Emit emit) const {
    if (k < 1 || k > size()) return;
    int v = 0;
    while (k > weight[v]) {
      k -= weight[v];
      sam.visit_edges(v, [&](int c, int u) {
        if (k > ways[u]) {
          k -= ways[u];
          return true;
        }
        emit(c); v = u;
        return false;
      });
    }
  }
  void build() {
    ways = weight;
    sam.dag_dp(ways, [](int, int, int, long long &x, long long y) { x += y; });
  }
};

} // namespace cp
#endif // CP_STRING_SUBSTRING_ORDER_HPP
