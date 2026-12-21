#pragma once
#include <algorithm>
#include <cassert>
#include <cmath>
#include <map>
#include <utility>
#include <vector>

// 整数拆分枚举、位筛与分圆多项式 · 拆分按输出规模，位筛 O(n log log n)
// 递归限制下一项不大于上一项。位筛只存奇数。分圆多项式按约数递推，从 x^n−1 中除掉真约数的贡献。
// 位筛覆盖闭区间 [0,n]。分圆多项式按常数项到最高次排列，注意中间系数溢出。
namespace cp {
// n 的无序拆分，按非增序列逐个回调。n=0 时回调一次空序列。
inline void enumerate_partitions(int n, auto visit) {
    assert(n >= 0);
    std::vector<int> part;
    auto rec = [&](this auto &&self, int rest, int bound) -> void {
        if (!rest) {
            visit(std::as_const(part));
            return;
        }
        for (int i = std::min(rest, bound); i > 0; --i) {
            part.push_back(i);
            self(rest - i, i);
            part.pop_back();
        }
    };
    rec(n, n);
}
// 奇数位筛。下标闭区间 [0,n]，第 i 位对应 2i+1。
struct BitSieve {
    int n;
    std::vector<bool> composite;
    explicit BitSieve(int limit) : n(limit), composite(n / 2 + 1) {
        assert(n >= 0);
        composite[0] = true;
        for (int p = 3; p <= n / p; p += 2)
            if (!composite[p / 2])
                for (long long x = 1LL * p * p; x <= n; x += 2 * p)
                    composite[x / 2] = true;
    }
    bool is_prime(int x) const {
        assert(0 <= x && x <= n);
        return x == 2 || ((x & 1) && !composite[x / 2]);
    }
};
// 利用 x^n-1 是各约数对应分圆多项式之积，按约数递增进行首一多项式长除。
template <class T = long long> std::vector<T> cyclotomic(int n) {
    assert(n > 0);
    std::map<int, std::vector<T>> phi;
    for (int k = 1; k <= n; ++k)
        if (n % k == 0) {
            std::vector<T> a(k + 1);
            a[0] = -1;
            a[k] = 1;
            for (auto &[d, b] : phi)
                if (k % d == 0) {
                    int deg = int(b.size()) - 1;
                    for (int i = int(a.size()) - 1; i >= deg; --i) {
                        T c = a[i];
                        for (int j = 0; j < deg; ++j)
                            a[i - deg + j] -= c * b[j];
                    }
                    a.erase(a.begin(), a.begin() + deg);
                }
            phi[k] = std::move(a);
        }
    return std::move(phi[n]);
}
} // namespace cp
