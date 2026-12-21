#include "fuel.hpp"
#include "inventory.hpp"
#include "selection.hpp"
#include <cassert>
#include <random>
using namespace std;
using V = vector<long long>;

long long oracle(const V &d, const V &p, const V &q, int cap, int initial) {
  const long long inf = 1000000;
  V f(cap + 1, inf);
  f[initial] = 0;
  for (int i = 0; i < (int)d.size(); i++) {
    V g(cap + 1, inf);
    for (int j = 0; j <= cap; j++)
      for (int k = 0; k <= q[i] && j + k <= cap; k++)
        if (j + k >= d[i])
          g[j + k - d[i]] = min(g[j + k - d[i]], f[j] + k * p[i]);
    f = g;
  }
  auto v = *min_element(f.begin(), f.end());
  return v == inf ? -1 : v;
}

int main() {
  mt19937 gen(384);
  for (int t = 0; t < 4000; t++) {
    int n = gen() % 9, cap = gen() % 7, initial = gen() % (cap + 1);
    V d(n), p(n), q(n);
    for (int i = 0; i < n; i++) {
      d[i] = gen() % (cap + 1);
      p[i] = gen() % 9;
      q[i] = gen() % 10;
    }
    assert(cp::fuelCost(d, p, cap, initial) == oracle(d, p, V(n, cap), cap, initial));
    assert(cp::fuelCost(d, p, cap) == cp::fuelCostLookahead(d, p, cap));
    assert(cp::inventoryCost(p, d, q, cap) == oracle(d, p, q, cap, 0));
    int stops = n;
    vector<pair<int, int>> seg;
    vector<pair<int, long long>> people;
    for (int i = 0; i < n; i++) {
      int l = gen() % 5;
      seg.emplace_back(l, l + gen() % 5);
      people.emplace_back(gen() % (n + 1), p[i]);
    }
    int del = n;
    long long pay = 100000;
    for (int m = 0; m < (1 << n); m++) {
      int used = __builtin_popcount(m), left = cap;
      bool ok = true;
      int count[9] = {};
      long long fee = 0;
      vector<int> free;
      for (int i = 0; i < n; i++) {
        if (m >> i & 1) {
          left = cap;
          fee += p[i];
        } else {
          for (int x = seg[i].first; x <= seg[i].second; x++)
            count[x]++;
          free.push_back(people[i].first);
        }
        left -= d[i];
        if (left < 0)
          ok = false;
      }
      if (ok)
        stops = min(stops, used);
      if (*max_element(count, count + 9) <= cap)
        del = min(del, used);
      sort(free.begin(), free.end());
      int votes = used;
      for (int v : free)
        if (v <= votes)
          ++votes;
      if (votes == n)
        pay = min(pay, fee);
    }
    assert((int)cp::fuelStops(d, cap).size() == stops);
    assert((int)cp::trimOverlap(seg, cap).size() == del);
    assert(cp::voting(people) == pay);
  }
  assert(cp::roadFuel(10, 5, 3, {{2, 40}, {5, 10}}) == 130);
  assert(cp::roadFuel(10, 5, 1, {{2, 1}}) == -1);
  assert(cp::fuelCost({4}, {1}, 3) == -1);
  assert(cp::fuelStops({4}, 3) == vector<int>{-1});
  assert(cp::maxLateness({{4, 8}, {2, 4}}) == -2);
  assert(cp::destroyPairs({1, 2, 2, 3}).size() == 2);
  assert(cp::destroyPairs({1, 1, 1, 1}).empty());
}
