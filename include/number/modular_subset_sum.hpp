#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <vector>

// 模意义子集和与方案还原 · O(n⌈m/64⌉ + m) 时间，O(m) 额外空间
// 模数 m 为正，允许负数与重复值，每个位置至多用一次。can 接受任意整数，restore 返回递增的 0 基下标。空集可达 0，无解也返回空，先用 can 区分。
namespace cp {
class ModularSubsetSum {
    using U = std::uint64_t;
    int m;
    std::vector<int> prev, item;
    int norm(long long x) const { return int((x % m + m) % m); }

  public:
    ModularSubsetSum(int mod, const std::vector<long long> &a) : m(mod) {
        assert(m > 0);
        prev.assign(m, -1);
        item.assign(m, -1);
        prev[0] = 0;
        int w = (m - 1) / 64 + 1;
        std::vector<U> d(w), b(w);
        d[0] = 1;
        for (int i = 0; i < int(a.size()); ++i) {
            int x = norm(a[i]);
            if (!x)
                continue;
            std::fill(b.begin(), b.end(), 0);
            int l = x / 64, r = (m - x) / 64, p = x % 64, q = (m - x) % 64;
            for (int j = 0; j < w; ++j) {
                if (j + l < w)
                    b[j + l] |= d[j] << p;
                if (p && j + l + 1 < w)
                    b[j + l + 1] |= d[j] >> (64 - p);
                if (j >= r)
                    b[j - r] |= d[j] >> q;
                if (q && j > r)
                    b[j - r - 1] |= d[j] << (64 - q);
            }
            if (m % 64)
                b.back() &= (U(1) << (m % 64)) - 1;
            for (int j = 0; j < w; ++j) {
                for (U z = b[j] & ~d[j]; z; z &= z - 1) {
                    int y = j * 64 + std::countr_zero(z);
                    item[y] = i;
                    prev[y] = norm(y - x);
                }
                d[j] |= b[j];
            }
        }
    }
    bool can(long long x) const { return prev[norm(x)] >= 0; }
    std::vector<int> restore(long long x) const {
        std::vector<int> a;
        for (int i = norm(x); i > 0 && item[i] >= 0; i = prev[i])
            a.push_back(item[i]);
        std::ranges::reverse(a);
        return a;
    }
};
} // namespace cp
