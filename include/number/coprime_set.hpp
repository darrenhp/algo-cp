#pragma once
#include <algorithm>
#include <bit>
#include <cstdint>
#include <unordered_map>
#include <vector>
#include <cassert>
#include "../comb/sieve.hpp"

// 支持删除的互质邻居枚举 · 筛到 V，查询 O((1+ω(x))⌈n/64⌉ + 输出量)
// 正整数数组，最大值 V 应适合线性筛。下标从 0 开始，erase 可重复，查询不包含自身，按下标递增访问。回调期间以查询开始时的集合为准。
namespace cp {
class CoprimeSet {
    using U = std::uint64_t;
    struct Group {
        std::vector<int> pos;
        std::vector<U> mask;
    };
    std::vector<std::vector<int>> primes;
    std::unordered_map<int, Group> groups;
    std::vector<U> live;

  public:
    explicit CoprimeSet(const std::vector<int> &a) : primes(a.size()), live((a.size() + 63) / 64) {
        if (a.empty())
            return;
        Sieve s(*std::ranges::max_element(a));
        for (int i = 0; i < int(a.size()); ++i) {
            live[i / 64] |= U(1) << (i % 64);
            for (auto [p, e] : s.factor_powers(a[i])) {
                primes[i].push_back(p);
                groups[p].pos.push_back(i);
            }
        }
        for (auto &[p, g] : groups)
            if (g.pos.size() > live.size()) {
                g.mask.resize(live.size());
                for (int i : g.pos)
                    g.mask[i / 64] |= U(1) << (i % 64);
                g.pos.clear();
            }
    }
    void erase(int i) {
        assert(0 <= i && i < int(primes.size()));
        live[i / 64] &= ~(U(1) << (i % 64));
    }
    template <class F> void each(int i, F visit) const {
        auto v = live;
        assert(0 <= i && i < int(primes.size()));
        v[i / 64] &= ~(U(1) << (i % 64));
        for (int p : primes[i]) {
            auto &g = groups.at(p);
            if (g.mask.empty()) {
                for (int x : g.pos)
                    v[x / 64] &= ~(U(1) << (x % 64));
            } else
                for (int j = 0; j < int(v.size()); ++j)
                    v[j] &= ~g.mask[j];
        }
        for (int j = 0; j < int(v.size()); ++j)
            for (U x = v[j]; x; x &= x - 1)
                visit(64 * j + std::countr_zero(x));
    }
};
} // namespace cp
