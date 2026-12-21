#pragma once
#include <cstdint>
#include <random>
#include <utility>

namespace cp {
// 字符串拼接幺半群，合并顺序为左段接右段。指纹相等有碰撞概率。
struct StringHashMonoid {
  using U = std::uint64_t;
  static constexpr U mod = (U(1) << 61) - 1;
  static U base() {
    static const U b = std::uniform_int_distribution<U>(257, mod - 2)(engine());
    return b;
  }
  static std::mt19937_64 &engine() {
    static std::mt19937_64 g(std::random_device{}());
    return g;
  }
  static U mul(U a, U b) {
    __uint128_t p = __uint128_t(a) * b;
    U x = (p >> 61) + (U(p) & mod);
    return x >= mod ? x - mod : x;
  }
  struct S {
    U forward = 0, backward = 0, power = 1;
    int length = 0;
    bool is_pal() const { return forward == backward; }
    bool operator==(const S &) const = default;
  };
  static S e() { return {}; }
  static S leaf(unsigned char c) { return {U(c) + 1, U(c) + 1, base(), 1}; }
  static S op(S a, S b) {
    return {(mul(a.forward, b.power) + b.forward) % mod,
            (mul(b.backward, a.power) + a.backward) % mod,
            mul(a.power, b.power), a.length + b.length};
  }
  // 只翻转摘要。翻转序列区间要同时调整元素顺序。
  static S reverse(S x) {
    std::swap(x.forward, x.backward);
    return x;
  }
};
}
