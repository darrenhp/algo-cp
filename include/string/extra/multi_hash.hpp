#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <numeric>
#include <random>
#include <string_view>
#include <tuple>
#include <vector>

// 可组合的多模滚动哈希 · 建表 O(kn)，查询 O(k)
// 每个模数独立选底数并维护前缀哈希，多个模数的结果放在定长数组中。
// 下标从 0 开始，区间 [l,r)。比较前核对长度，哈希仍有碰撞概率。
namespace cp {
// 各维使用独立的素数模数，按字节加一编码。区间 [l,r)，从 0 开始。
// 不同实例自动共用同一组底数。比较前检查长度，仍存在碰撞概率。
template <int... Mods> class MultiHash {
    static constexpr size_t D = sizeof...(Mods);
    static_assert(D > 0 && ((Mods > 260) && ...));
    static constexpr std::array<int, D> mod{Mods...};
    static const auto &bases() {
        static const auto b = []() {
            std::mt19937 rng(std::random_device{}());
            std::array<int, D> out;
            for (size_t i = 0; i < D; ++i)
                out[i] = std::uniform_int_distribution<int>(257, mod[i] - 2)(rng);
            return out;
        }();
        return b;
    }

  public:
    using Value = std::array<int, D>;
    std::vector<Value> prefix{{}}, powers{{}};
    explicit MultiHash(std::string_view s) {
        powers[0].fill(1);
        for (unsigned char c : s)
            push(c);
    }
    void push(unsigned char c) {
        Value p = prefix.back(), q = powers.back();
        for (size_t i = 0; i < D; ++i) {
            p[i] = (1LL * p[i] * bases()[i] + c + 1) % mod[i];
            q[i] = 1LL * q[i] * bases()[i] % mod[i];
        }
        prefix.push_back(p);
        powers.push_back(q);
    }
    void pop() {
        assert(prefix.size() > 1);
        prefix.pop_back();
        powers.pop_back();
    }
    int size() const { return prefix.size() - 1; }
    Value get(int l, int r) const {
        assert(0 <= l && l <= r && r <= size());
        Value a;
        for (size_t i = 0; i < D; ++i)
            a[i] =
                (prefix[r][i] + 1LL * mod[i] - 1LL * prefix[l][i] * powers[r - l][i] % mod[i]) % mod[i];
        return a;
    }
    int lcp(int i, const MultiHash &b, int j) const {
        assert(0 <= i && i <= size() && 0 <= j && j <= b.size());
        int l = 0, r = std::min(size() - i, b.size() - j);
        while (l < r) {
            int m = std::midpoint(r, l);
            if (get(i, i + m) == b.get(j, j + m))
                l = m;
            else
                r = m - 1;
        }
        return l;
    }
};
using DoubleHash = MultiHash<1000000007, 1000000009>;
} // namespace cp
