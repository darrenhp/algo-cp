#include "greedy_theory.hpp"
#include "intersection.hpp"
#include "matroid.hpp"
#include <cassert>
#include <climits>
#include <random>
using namespace std;
using namespace cp;
using S = vector<char>;

int sizeOf(const S &s) {
  return count(s.begin(), s.end(), 1);
}

mt19937 rng(982314);

template <class A, class B>
void verify(const A &a, const B &b, const vector<long long> &w) {
  int n = w.size();
  vector<long long> best(n + 1, LLONG_MIN);
  long long first = 0;
  vector<char> ok(1 << n);
  auto value = [&](const S &s) {
    long long v = 0;
    for (int i = 0; i < n; i++)
      if (s[i])
        v += w[i];
    return v;
  };
  for (int m = 0; m < (1 << n); m++) {
    S s(n);
    for (int i = 0; i < n; i++)
      s[i] = m >> i & 1;
    ok[m] = a(s);
    if (!ok[m])
      continue;
    first = max(first, value(s));
    if (b(s))
      best[sizeOf(s)] = max(best[sizeOf(s)], value(s));
  }
  if (n <= 7)
    assert(checkMatroid(ok).kind == MatroidViolation::None);
  S greedy(n);
  for (int i : matroidGreedy(w, a))
    greedy[i] = 1;
  assert(a(greedy) && value(greedy) == first);
  S reach;
  auto s = matroidIntersection(n, a, b, &reach);
  auto dual = dualMatroid(n, a);
  assert(dual(reach) == (sizeOf(matroidBasis(reach, b)) ==
                         sizeOf(s) - sizeOf(matroidBasis(S(n, 1), a))));
  int r = sizeOf(matroidBasis(reach, b));
  for (char &x : reach)
    x = !x;
  r += sizeOf(matroidBasis(reach, a));
  assert(a(s) && b(s) && sizeOf(s) == r);
  auto history = weightedIntersection(w, a, b);
  assert((int)history.size() == r + 1);
  for (int k = 0; k <= r; k++) {
    auto &x = history[k];
    assert(a(x) && b(x) && sizeOf(x) == k && value(x) == best[k]);
  }
  if (r < n)
    assert(best[r + 1] == LLONG_MIN);
}

int main() {
  assert(checkMatroid({1, 1, 1, 0, 1, 1, 0, 0}).kind == MatroidViolation::Augment);
  assert(checkMatroid({1, 0, 1, 1}).kind == MatroidViolation::Hereditary);
  assert(checkMatroid({0}).kind == MatroidViolation::Empty);
  BinaryMatroid lin{{1, 2, 3}};
  assert(fundamentalCircuit({1, 1, 0}, 2, lin) == vector<int>({2, 0, 1}));
  auto qty = polymatroidGreedy({2, 5, 3}, CoverageRank{{{0, 1}, {1, 2}, {0, 2}}});
  assert(qty == vector<long long>({0, 2, 1}));
  for (int trial = 0; trial < 750; trial++) {
    int n = rng() % 10;
    BinaryMatroid a, b;
    GreedyPartitionMatroid p{{}, {1, 1, 2, 1}};
    LaminarMatroid l{{}, {2, 2, -1}, {1, 2, 2}};
    vector<long long> w;
    for (int i = 0; i < n; i++) {
      a.a.push_back(rng() % 16);
      b.a.push_back(rng() % 32);
      p.group.push_back(rng() % 4);
      l.group.push_back(rng() % 2);
      w.push_back(int(rng() % 13) - 6);
    }
    verify(a, p, w);
    verify(a, b, w);
    verify(l, a, w);
    if (n <= 6) {
      auto layers =
          matroidUnion(n, 2, [&](int j, const S &s) { return j ? a(s) : p(s); });
      S left(n), right(n);
      for (int i = 0; i < n; i++) {
        left[i] = layers[i] == 0;
        right[i] = layers[i] == 1;
      }
      assert(p(left) && a(right));
      int optimum = 0;
      for (int m = 0; m < (1 << n); m++) {
        S s(n);
        for (int i = 0; i < n; i++)
          s[i] = m >> i & 1;
        int t = sizeOf(matroidBasis(s, p));
        for (auto &x : s)
          x = !x;
        optimum = max(optimum, t + sizeOf(matroidBasis(s, a)));
      }
      assert(sizeOf(left) + sizeOf(right) == optimum);
    }
  }
}
