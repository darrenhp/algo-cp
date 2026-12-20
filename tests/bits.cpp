#include "bit_greedy.hpp"
#include "bit_pairing.hpp"
#include <bit>
#include <cassert>
#include <numeric>
#include <random>
using namespace std;
using namespace cp;
using U = BitWord;
using V = vector<U>;

U incrementOracle(const V &a, int i, int budget, U mask = ~0ULL) {
  if (i == (int)a.size())
    return mask;
  U best = 0;
  for (int k = 0; k <= budget; k++)
    best = max(best, incrementOracle(a, i + 1, budget - k, mask & (a[i]+k)));
  return best;
}

int main() {
  for (U a = 0; a < 64; a++) {
    for (int k = 0; k <= 6; k++) {
      U x = closestXor(a, k);
      assert(popcount(x) == k);
      for (U y = 0; y < 64; y++)
        if (popcount(y) == k)
          assert((a ^ x) <= (a ^ y));
    }
    for (U b = 0; b < 64; b++) {
      U mex = 0;
      while ((mex ^ a) <= b)
        ++mex;
      assert(xorMex(a, b) == mex);
      U best = ~0ULL;
      for (U r = 0; r < 64; r++) {
        best = min(best, max(a ^ r, b ^ r) - min(a ^ r, b ^ r));
        assert(xorDistance(a, b, r) == best);
      }
    }
  }
  mt19937 gen(723);
  for (int trial = 0; trial < 800; trial++) {
    int n = 1 + gen() % 7, budget = gen() % 8;
    V a(n), b(n);
    for (auto &v : a)
      v = gen() % 16;
    for (auto &v : b)
      v = gen() % 16;
    U limit = gen() % 16, best = 0;
    int cuts = -1;
    for (int m = 0; m < 1 << (n - 1); m++) {
      U total = 0, part = 0;
      for (int i = 0; i < n; i++) {
        part ^= a[i];
        if (m >> i & 1) {
          total |= part;
          part = 0;
        }
      }
      if ((total | part) <= limit)
        cuts = max(cuts, 1 + popcount(unsigned(m)));
    }
    assert(xorSegments(a, limit) == cuts);
    assert(andByIncrements(a, budget) == incrementOracle(a, 0, budget));
    for (U mask = 0; mask < 16; mask++) {
      int cost = 0;
      for (U x : a)
        cost += popcount(mask & ~x);
      if (cost <= budget)
        best = mask;
    }
    assert(andByFlips(a, budget, 4) == best);
    best = 0;
    ranges::sort(b);
    do {
      U score = ~0ULL;
      for (int i = 0; i < n; i++)
        score &= a[i] ^ b[i];
      best = max(best, score);
    } while (ranges::next_permutation(b).found);
    assert(pairedAnd(a, b) == best);
    auto c = concentrateBits(a);
    for (int i = 0; i < n; i++)
      for (int j = i + 1; j < n; j++) {
        auto x = a[i], y = a[j];
        a[i] = x | y;
        a[j] = x & y;
      }
    assert(c == a);
  }
  assert(closestXor(0, 64) == ~0ULL);
  assert(andByIncrements({0}, ~0ULL) == ~0ULL);
  assert(xorDistance(0, ~0ULL, ~0ULL) == 1);
}
