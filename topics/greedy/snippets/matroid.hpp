#pragma once
#include <algorithm>
#include <bit>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace cp {

// 独立性判定接收长度 n 的 0/1 数组。按下标返回最大权独立集。
// k >= 0 时要求恰选 k 个，不可行则报错；k=-1 时允许留空。
template <class Independent>
std::vector<int> matroidGreedy(const std::vector<long long> &w, Independent independent,
                               int k = -1) {
  int n = w.size();
  std::vector<int> p(n), ans;
  std::vector<char> used(n);
  std::iota(p.begin(), p.end(), 0);
  std::stable_sort(p.begin(), p.end(), [&](int i, int j) { return w[i] > w[j]; });
  for (int i : p) {
    if ((int)ans.size() == k || (k < 0 && w[i] < 0))
      break;
    used[i] = 1;
    if (independent(used))
      ans.push_back(i);
    else
      used[i] = 0;
  }
  if (k >= 0 && (int)ans.size() != k)
    throw std::invalid_argument("rank below k");
  return ans;
}

// 返回 X 子集内一个极大独立集。在拟阵中其大小就是秩。
template <class Independent>
std::vector<char> matroidBasis(const std::vector<char> &x, Independent independent) {
  std::vector<char> s(x.size());
  for (int i = 0; i < (int)x.size(); i++)
    if (x[i]) {
      s[i] = 1;
      if (!independent(s))
        s[i] = 0;
    }
  return s;
}

// 已知 s 独立且 e 不在 s。返回基本回路，包括 e。能直接加入时返回空。
template <class Independent>
std::vector<int> fundamentalCircuit(std::vector<char> s, int e, Independent independent) {
  s[e] = 1;
  if (independent(s))
    return {};
  std::vector<int> c{e};
  for (int i = 0; i < (int)s.size(); i++)
    if (i != e && s[i]) {
      s[i] = 0;
      if (independent(s))
        c.push_back(i);
      s[i] = 1;
    }
  return c;
}

// 对偶拟阵。删除集合 d 后，剩余元素仍含原拟阵的一组基。
template <class Independent> auto dualMatroid(int n, Independent independent) {
  auto rank = [independent](const std::vector<char> &x) {
    auto b = matroidBasis(x, independent);
    return std::count(b.begin(), b.end(), 1);
  };
  auto r = rank(std::vector<char>(n, 1));
  return [rank, r](std::vector<char> d) {
    for (char &v : d)
      v = !v;
    return rank(d) == r;
  };
}

struct PartitionMatroid {
  std::vector<int> group, cap; // 组号从 0 开始

  bool operator()(const std::vector<char> &s) const {
    auto left = cap;
    for (int i = 0; i < (int)s.size(); i++)
      if (s[i] && --left[group[i]] < 0)
        return false;
    return true;
  }
};

struct BinaryMatroid {
  std::vector<unsigned long long> a;

  bool operator()(const std::vector<char> &s) const {
    unsigned long long basis[64] = {};
    for (int i = 0; i < (int)s.size(); i++)
      if (s[i]) {
        auto x = a[i];
        while (x) {
          int b = std::bit_width(x) - 1;
          if (!basis[b]) {
            basis[b] = x;
            break;
          }
          x ^= basis[b];
        }
        if (!x)
          return false;
      }
    return true;
  }
};

// 包含族。每个元素归入最小组，parent 指向严格父组，根用 -1。
struct LaminarMatroid {
  std::vector<int> group, parent, cap;

  bool operator()(const std::vector<char> &s) const {
    auto left = cap;
    for (int i = 0; i < (int)s.size(); i++)
      if (s[i])
        for (int j = group[i]; j != -1; j = parent[j])
          if (--left[j] < 0)
            return false;
    return true;
  }
};
} // namespace cp
