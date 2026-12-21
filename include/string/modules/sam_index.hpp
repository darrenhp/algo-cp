#ifndef CP_STRING_SAM_INDEX_HPP
#define CP_STRING_SAM_INDEX_HPP
#include "sam_core.hpp"
#include "link_tree.hpp"
#include "substring_order.hpp"
#include <algorithm>
#include <cassert>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

// 位置从 0 开始，模式串 [l,r) 在文本 [L,R) 内完整匹配，出现排名 k 从 0 开始。
namespace cp {
// 单文本静态索引。副本共享只读文本及按需构造的索引，不借用外部字符串。
template <int Sigma = 26, int Base = 'a'> class SAMIndex {
  using Core = SAM<Sigma, Base>;
  struct Stat { int count = 0, first = -1, last = -1; };
  struct Data {
    Core sam;
    std::vector<int> ids;
    std::vector<Stat> stat;
    std::optional<LinkTree> tree;
    std::optional<SubstringOrder<Core>> lex;
    long long distinct;
    explicit Data(std::string_view s) : sam((int)s.size()), ids(sam.insert(s)), distinct(sam.distinct()) {}
  };
  std::shared_ptr<Data> d;

  // 状态按结束位置聚合。对外返回起点，必须减去实际模式长度而非 len(v)。
  Stat lookup(std::string_view s) const {
    if (s.empty()) return {size() + 1, 0, size()};
    int v = d->sam.find(s);
    if (v < 0) return {};
    prepare_positions();
    auto a = d->stat[v];
    a.first -= int(s.size()) - 1;
    a.last -= int(s.size()) - 1;
    return a;
  }

public:
  explicit SAMIndex(std::string_view s) : d(std::make_shared<Data>(s)) {}
  int size() const { return d->ids.size(); }
  const Core &core() const { return d->sam; }
  const std::vector<int> &prefix_states() const { return d->ids; }
  bool contains(std::string_view s) const { return core().contains(s); }
  long long distinct_substrings() const { return d->distinct; }
  int longest_common_substring(std::string_view s) const { return core().longest_common_substring(s); }

  void prepare_positions() const {
    if (!d->stat.empty()) return;
    d->stat.resize(core().size());
    for (int i = 0; i < size(); ++i) d->stat[d->ids[i]] = {1, i, i};
    core().fold_up(d->stat, [](Stat a, Stat b) {
      if (!a.count) return b;
      if (!b.count) return a;
      return Stat{a.count + b.count, std::min(a.first, b.first), std::max(a.last, b.last)};
    });
  }
  int count(std::string_view s) const { return lookup(s).count; }
  int first_pos(std::string_view s) const { return lookup(s).first; }
  int last_pos(std::string_view s) const { return lookup(s).last; }

  const LinkTree &tree() const {
    if (!d->tree) d->tree.emplace(core());
    return *d->tree;
  }
  int locate(int l, int r) const {
    assert(0 <= l && l <= r && r <= size());
    return l == r ? 0 : tree().locate(core(), d->ids[r - 1], r - l);
  }
  // 不同非空子串按字典序从 1 编号，越界返回空串。
  std::string kth_substring(long long k) const {
    if (!d->lex) d->lex.emplace(core());
    return d->lex->kth(k);
  }
};

// 将真实前缀按 link 树先序排列，子树内的结束位置形成一个连续区间。
// Matrix 传 cp::StringWaveletMatrix。区间半开，模式非空，k 从 0 开始。
template <class Matrix, int Sigma = 26, int Base = 'a'> class SAMRange {
  SAMIndex<Sigma, Base> index;
  std::vector<int> pref;
  Matrix mat;
  std::vector<int> ends() {
    const auto &tree = index.tree();
    std::vector<int> pos(tree.size(), -1), a;
    a.reserve(index.size());
    for (int i = 0; i < index.size(); ++i) pos[index.prefix_states()[i]] = i;
    pref.resize(tree.size() + 1);
    for (int v : tree.vtx) {
      if (pos[v] >= 0) a.push_back(pos[v]);
      pref[tree.tin[v] + 1] = a.size();
    }
    return a;
  }
  std::pair<int, int> interval(int l, int r, int L, int R) const {
    assert(0 <= l && l < r && r <= index.size());
    assert(0 <= L && L <= R && R <= index.size());
    if (R - L < r - l) return {0, 0};
    int v = index.locate(l, r);
    const auto &tree = index.tree();
    int i = tree.tin[v];
    return {pref[i], pref[i + tree.sz[v]]};
  }

public:
  explicit SAMRange(const SAMIndex<Sigma, Base> &s) : index(s), mat(ends()) {}
  int count(int l, int r, int L, int R) const {
    auto [a, b] = interval(l, r, L, R);
    return a == b ? 0 : mat.range_freq(a, b, L + (r - l) - 1, R);
  }
  int kth_occurrence(int l, int r, int L, int R, int k) const {
    auto [a, b] = interval(l, r, L, R);
    if (k < 0 || k >= b - a) return -1;
    int skip = mat.count_less(a, b, L + (r - l) - 1);
    if (k >= b - a - skip) return -1;
    int end = mat.kth(a, b, skip + k);
    return end < R ? end - (r - l) + 1 : -1;
  }
};
}
#endif
