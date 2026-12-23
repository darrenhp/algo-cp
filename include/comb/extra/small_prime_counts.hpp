#pragma once
#include "../recurrence.hpp"
// 小质数模的远项斯特林数与 Bell 数 · 预处理 O(p²)，斯特林数 O(logₚ n)，Bell 数 O(p² log n)
// P 必须是小质数，表占 O(P²) 内存。first 默认有符号，第三参数 false 取无符号。n、k 从 0 开始。
namespace cp {
template <int P> class SmallPrimeCounts {
    using M = ModInt<P>;
    static_assert(M::is_prime());
    using Table = std::vector<std::vector<M>>;
    Table fall, tail;

  public:
    SmallPrimeCounts() : fall(P, std::vector<M>(P)), tail(fall) {
        fall[0][0] = tail[P - 1][0] = 1;
        for (int i = 1; i < P; i++)
            for (int j = 0; j <= i; j++)
                fall[i][j] = (j ? fall[i - 1][j - 1] : M(0)) - fall[i - 1][j] * (i - 1);
        for (int i = P - 2; i >= 0; i--)
            for (int j = 0; j < P; j++)
                tail[i][j] = tail[i + 1][j] - (j ? tail[i + 1][j - 1] * (i + 1) : M(0));
    }
    M first(long long n, long long k, bool sign = true) const {
        if (k < 0 || k > n)
            return 0;
        long long q = n / P, d = k - q;
        if (d < 0)
            return 0;
        M ans = 0;
        for (long long j = d % (P - 1); j <= n % P && j <= d; j += P - 1) {
            long long i = (d - j) / (P - 1);
            if (i <= q)
                ans += fall[n % P][j] * M::lucas(q, i) * ((q - i) % 2 ? -1 : 1);
        }
        return !sign && (n - k) % 2 ? -ans : ans;
    }
    M second(long long n, long long k) const {
        if (k < 0 || k > n)
            return 0;
        if (k == 0)
            return M(n == 0);
        long long d = n - k, i = d / (P - 1), q = k / P;
        int r = k % P;
        if (!r)
            return d % (P - 1) ? M(0) : M::lucas(q - 1 + i, i);
        return tail[r][d % (P - 1)] * M::lucas(q + i, i);
    }
    M bell(long long n) const {
        assert(n >= 0);
        FPS<M> a(P), c(P);
        for (int i = 0; i < P; i++)
            for (int j = 0; j <= i; j++)
                a[i] += second(i, j);
        c[P - 2] = c[P - 1] = 1;
        return Recurrence<M>::kitamasa(a, c, n);
    }
};
} // namespace cp
