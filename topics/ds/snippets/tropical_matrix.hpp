#pragma once
#include <array>
#include <cassert>
#include <limits>

// CUT begin
namespace cp {
// 行下标是起点，列下标是终点，op(L,R) 先 L 后 R。保留最低/最高值表示不可达。
// using M = cp::MaxPlus<2>;
// auto a = M::e();
// a[0][1] = 3;
// assert(M::op(a, a)[0][1] == 3);
template <int N, class T, bool Maximize> struct TropicalMatrix {
    static_assert(N > 0);
    using S = std::array<std::array<T, N>, N>;
    static constexpr T unreachable =
        Maximize ? std::numeric_limits<T>::lowest() : std::numeric_limits<T>::max();
    static S zero() {
        S a;
        for (auto &row : a)
            row.fill(unreachable);
        return a;
    }
    static S e() {
        S a = zero();
        for (int i = 0; i < N; ++i)
            a[i][i] = T{};
        return a;
    }
    static S op(S l, S r) {
        S c = zero();
        for (int i = 0; i < N; i++) {
            for (int k = 0; k < N; k++) {
                if (l[i][k] == unreachable) continue;
                for (int j = 0; j < N; j++) {
                    if (r[k][j] == unreachable) continue;
                    T v = l[i][k] + r[k][j];
                    if (Maximize ? v > c[i][j] : v < c[i][j]) c[i][j] = v;
                }
            }
        }
        return c;
    }
};
template <int N, class T = long long> using MaxPlus = TropicalMatrix<N, T, true>;
template <int N, class T = long long> using MinPlus = TropicalMatrix<N, T, false>;
} // namespace cp
