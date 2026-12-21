#pragma once
#include <algorithm>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cp {

// 两个判定函数均接收长度 n 的 0/1 数组。顶点 n、n+1 是源和汇。
template <class A, class B>
std::vector<std::vector<int>> exchangeGraph(std::vector<char> chosen, const A &first,
                                            const B &second) {
  int n = chosen.size();
  std::vector<std::vector<int>> edges(n + 2);
  const int source = n, sink = n + 1;
  std::vector<int> inside, outside;
  for (int i = 0; i < n; ++i) {
    if (chosen[i])
      inside.push_back(i);
    else
      outside.push_back(i);
  }
  for (int x : outside) {
    chosen[x] = 1;
    if (first(chosen))
      edges[source].push_back(x);
    if (second(chosen))
      edges[x].push_back(sink);

    // 两侧方向相反。试换一次后立即还原，所有边都针对同一个集合。
    for (int y : inside) {
      chosen[y] = 0;
      if (first(chosen))
        edges[y].push_back(x);
      if (second(chosen))
        edges[x].push_back(y);
      chosen[y] = 1;
    }
    chosen[x] = 0;
  }
  return edges;
}

// 无权最大公共独立集，返回 0/1 数组。最后一次 BFS 的可达集可作证书。
template <class A, class B>
std::vector<char> matroidIntersection(int n, const A &a, const B &b,
                                      std::vector<char> *reachable = nullptr) {
  const int source = n, sink = n + 1;
  std::vector<char> chosen(n);
  for (;;) {
    auto edges = exchangeGraph(chosen, a, b);
    std::vector<int> parent(n + 2, -1);
    parent[source] = source;
    std::queue<int> q;
    q.push(source);
    while (!q.empty()) {
      int u = q.front();
      q.pop();
      for (int v : edges[u])
        if (parent[v] < 0) {
          parent[v] = u;
          q.push(v);
        }
    }
    if (parent[sink] < 0) {
      if (reachable) {
        reachable->resize(n);
        for (int i = 0; i < n; i++)
          (*reachable)[i] = parent[i] >= 0;
      }
      return chosen;
    }
    for (int x = parent[sink]; x != source; x = parent[x])
      chosen[x] ^= 1;
  }
}

// 第 k 项是恰选 k 个的最大权方案，含 k=0。总权可负，不可提前停。
// 每轮用 Bellman-Ford 比较 (费用,边数)，费用相同时选最短增广路。
template <class A, class B>
std::vector<std::vector<char>> weightedIntersection(const std::vector<long long> &w,
                                                    const A &a, const B &b) {
  int n = w.size();
  const int source = n, sink = n + 1;
  std::vector<char> chosen(n);
  std::vector<std::vector<char>> history{chosen};
  using Distance = std::pair<__int128, int>;
  const Distance inf = {(__int128)1 << 110, 0};
  for (;;) {
    auto edges = exchangeGraph(chosen, a, b);
    // 进入集合外元素时获得收益，进入集合内元素时退回它的收益。
    std::vector<__int128> cost(n + 2, 0);
    for (int i = 0; i < n; i++)
      cost[i] = chosen[i] ? (__int128)w[i] : -(__int128)w[i];
    std::vector<Distance> distance(n + 2, inf);
    distance[source] = {0, 0};
    std::vector<int> parent(n + 2, -1);
    for (int pass = 0; pass < n + 1; pass++) {
      bool changed = false;
      for (int u = 0; u <= source; u++) {
        if (distance[u] == inf)
          continue;
        for (int v : edges[u]) {
          Distance alt{distance[u].first + cost[v], distance[u].second + 1};
          if (alt >= distance[v])
            continue;
          distance[v] = alt;
          parent[v] = u;
          changed = true;
        }
      }
      if (!changed)
        break;
    }
    if (parent[sink] < 0)
      return history;
    for (int x = parent[sink]; x != source; x = parent[x])
      chosen[x] ^= 1;
    history.push_back(chosen);
  }
}

// 拟阵并。independent(j,s) 检验第 j 层，返回每个元素被分到的层号或 -1。
template <class Independent>
std::vector<int> matroidUnion(int n, int layers, const Independent &independent) {
  if (layers < 0 || n < 0)
    throw std::invalid_argument("bad size");
  auto unique = [&](const std::vector<char> &s) {
    std::vector<char> seen(n);
    for (int i = 0; i < (int)s.size(); i++)
      if (s[i]) {
        if (seen[i % n])
          return false;
        seen[i % n] = 1;
      }
    return true;
  };
  auto direct = [&](const std::vector<char> &s) {
    for (int j = 0; j < layers; j++)
      if (!independent(j, std::vector<char>(s.begin() + j * n, s.begin() + (j + 1) * n)))
        return false;
    return true;
  };
  auto chosen = matroidIntersection(n * layers, unique, direct);
  std::vector<int> ans(n, -1);
  for (int i = 0; i < n * layers; i++)
    if (chosen[i])
      ans[i % n] = i / n;
  return ans;
}
} // namespace cp
