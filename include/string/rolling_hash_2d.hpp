#pragma once
#include "rolling_hash.hpp"

namespace cp {
// 二维滚动哈希，支持等长字符串或整数行。建表 O(nm)，查询 O(1)。
// 参考并致谢 hitonanode/cplib-cpp/string/rolling_hash_2d.hpp。
struct RollingHash2D {
  using H = RollingHash;
  using U = H::U;
  static constexpr U mod = H::mod;
  int n, m;
  std::vector<U> rows, cols;
  std::vector<std::vector<U>> pref;

  // 所有矩阵共用同一组底数，横向底数与一维哈希一致。
  static U row_base() {
    static const U b = [] {
      U x;
      do x = std::uniform_int_distribution<U>(257, mod - 2)(H::engine());
      while (x == H::base());
      return x;
    }();
    return b;
  }
  template <class Matrix>
  explicit RollingHash2D(const Matrix &a)
      : n(a.size()), m(n ? a[0].size() : 0), rows(n + 1, 1), cols(m + 1, 1),
        pref(n + 1, std::vector<U>(m + 1)) {
    for (int j = 0; j < m; ++j) cols[j + 1] = H::mul(cols[j], H::base());
    for (int i = 0; i < n; ++i) {
      assert(int(a[i].size()) == m);
      rows[i + 1] = H::mul(rows[i], row_base());
      U line = 0;
      for (int j = 0; j < m; ++j) {
        line = (H::mul(line, H::base()) + H::encode(a[i][j])) % mod;
        pref[i + 1][j + 1] = (H::mul(pref[i][j + 1], row_base()) + line) % mod;
      }
    }
  }
  // 从 0 开始，行 [xl,xr)，列 [yl,yr)。比较时先确认形状相同，指纹可能碰撞。
  U get(int xl, int xr, int yl, int yr) const {
    assert(0 <= xl && xl <= xr && xr <= n && 0 <= yl && yl <= yr && yr <= m);
    auto strip = [&](int j) {
      return (pref[xr][j] + mod - H::mul(pref[xl][j], rows[xr - xl])) % mod;
    };
    return (strip(yr) + mod - H::mul(strip(yl), cols[yr - yl])) % mod;
  }
};
}
