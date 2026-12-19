#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>

namespace cp {
// Mod 为质数，系数在 [0,Mod) 中。多项式按常数项在前存储。
template <int Mod = 998244353> struct LinearRecurrence {
  using Poly = std::vector<int>;
  static int norm(long long x) { return (x % Mod + Mod) % Mod; }
  static int inv(int x) {
    assert(x);
    int y = 1;
    for (int k = Mod-2; k; k >>= 1, x = 1LL*x*x % Mod)
      if (k&1) y = 1LL*x*y % Mod;
    return y;
  }
  // 返回 c，使 a[i] = c[0]*a[i-1] + ... + c[d-1]*a[i-d]。
  static Poly berlekamp_massey(const Poly &a) {
    Poly q{1}, b{1};
    int d = 0, shift = 1, scale = 1;
    for (int i = 0; i < (int)a.size(); ++i) {
      int e = a[i];
      for (int j = 1; j <= d; ++j) e = (e + 1LL*q[j]*a[i-j]) % Mod;
      if (!e) {
        ++shift;
        continue;
      }
      int k = 1LL*e*scale % Mod;
      Poly old = q;
      q.resize(std::max(q.size(), b.size()+shift));
      for (int j = 0; j < (int)b.size(); ++j) q[j+shift] = norm(q[j+shift] - 1LL*k*b[j]);
      if (2*d <= i) {
        d = i+1-d;
        b = std::move(old);
        scale = inv(e);
        shift = 1;
      } else ++shift;
    }
    Poly c(d);
    for (int i = 0; i < d; ++i) c[i] = norm(-q[i+1]);
    return c;
  }
  struct Multiply {
    Poly operator()(const Poly &a, const Poly &b) const {
      if (a.empty() || b.empty()) return {};
      Poly c(a.size()+b.size()-1);
      for (int i = 0; i < (int)a.size(); ++i) if (a[i])
        for (int j = 0; j < (int)b.size(); ++j) c[i+j] = (c[i+j]+1LL*a[i]*b[j]) % Mod;
      return c;
    }
  };
  // Bostan–Mori 求 [x^n] P/Q，可传入返回完整卷积的 NTT 函数。
  template <class Mul = Multiply>
  static int coefficient(Poly p, Poly q, std::uint64_t n, Mul mul = {}) {
    assert(!q.empty() && q[0]);
    auto parity = [](const Poly &a, int bit) {
      Poly b;
      b.reserve((a.size()+1)/2);
      for (int i = bit; i < (int)a.size(); i += 2) b.push_back(a[i]);
      return b;
    };
    for (; n && !p.empty(); n >>= 1) {
      Poly t = q;
      for (int i = 1; i < (int)t.size(); i += 2)
        if (t[i]) t[i] = Mod-t[i];
      p = parity(mul(p, t), n&1);
      q = parity(mul(q, t), 0);
    }
    return p.empty() ? 0 : 1LL*p[0]*inv(q[0]) % Mod;
  }
  template <class Mul = Multiply>
  static int nth(const Poly &a, const Poly &c, std::uint64_t n, Mul mul = {}) {
    int d = c.size();
    assert(a.size() >= c.size());
    if (n < a.size()) return a[n];
    if (!d) return 0;
    Poly q{1}, p(a.begin(), a.begin()+d);
    for (int x : c) q.push_back(norm(-x));
    p = mul(p, q);
    p.resize(d);
    return coefficient(std::move(p), std::move(q), n, mul);
  }
  // ac 已 build。利用 S 维线性转移的前 2S 项求递推。
  template <class AC> static Poly avoiding_prefix(const AC &ac, const Poly &terminals) {
    int s = ac.states();
    Poly bad(s), f(s), g(s), a(2*s);
    for (int v : terminals) {
      assert(0 <= v && v < s);
      bad[v] = 1;
    }
    ac.fold_down(bad, [](int x, int y) { return x | y; });
    f[0] = !bad[0];
    for (int &sum : a) {
      std::fill(g.begin(), g.end(), 0);
      for (int v = 0; v < s; ++v) if (f[v]) {
        sum = (sum + 0LL + f[v]) % Mod;
        for (int c = 0; c < AC::sigma; ++c) {
          int u = ac.step_code(v,c);
          if (!bad[u]) g[u] = (g[u] + 0LL + f[v]) % Mod;
        }
      }
      f.swap(g);
    }
    return a;
  }
  template <class AC> static int avoiding(const AC &ac, const Poly &terminals, std::uint64_t n) {
    auto a = avoiding_prefix(ac, terminals);
    return n < a.size() ? a[n] : nth(a, berlekamp_massey(a), n);
  }
  // 输入模式的 Z 数组。位移 i 可重叠 iff z[i] >= m-i。默认计入零位移。
  static Poly autocorrelation(const Poly &z) {
    int m = z.size();
    Poly c(m);
    if (m) c[0] = 1;
    for (int i = 1; i < m; ++i) c[i] = z[i] >= m-i;
    return c;
  }
  static std::pair<Poly, Poly> avoiding_fraction(const Poly &z, int sigma) {
    assert(sigma >= 0);
    if (z.empty()) return {{0}, {1}};
    auto c = autocorrelation(z);
    Poly q = c;
    q.push_back(1);
    for (int i = 0; i < (int)c.size(); ++i)
      if (c[i]) q[i+1] = norm(1LL*q[i+1]-sigma);
    return {std::move(c), std::move(q)};
  }
};
} // namespace cp
