#ifndef CP_STRING_SUBSTRING_ORDER_HPP
#define CP_STRING_SUBSTRING_ORDER_HPP
#include <string>
#include <string_view>
#include <vector>

namespace cp {

// 静态字典序索引。引用的 SAM 必须保持存活且不再修改。
// 默认按不同子串计数；传入所有前缀编号时按出现次数计数。
template <class SAM> struct SubstringOrder {
  const SAM &sam;
  std::vector<long long> weight, ways;
  explicit SubstringOrder(const SAM &a, bool include_empty = false) : sam(a), weight(a.size(), 1) {
    weight[0] = include_empty;
    build();
  }
  SubstringOrder(const SAM &a, const std::vector<int> &ids) : sam(a), weight(a.size()) {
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

  // 按字母表顺序计数，默认不含空串。需要空串时构造时传 true。
  long long count_lt(std::string_view s) const { return rank(s, false); }
  long long count_leq(std::string_view s) const { return rank(s, true); }
  // 字典序区间 [l,r)，逆序或空区间返回 0。
  long long count_range(std::string_view l, std::string_view r) const {
    return l < r ? count_lt(r) - count_lt(l) : 0;
  }

private:
  long long rank(std::string_view s, bool inclusive) const {
    int v = 0;
    long long ans = 0;
    for (char ch : s) {
      ans += weight[v];
      int next = -1, key = SAM::code(ch);
      sam.visit_edges(v, [&](int c, int u) {
        if (c == key) next = u;
        if (c < key) ans += ways[u];
        return c < key;
      });
      if (next < 0) return ans;
      v = next;
    }
    return ans + (inclusive ? weight[v] : 0);
  }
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

}
#endif // CP_STRING_SUBSTRING_ORDER_HPP
