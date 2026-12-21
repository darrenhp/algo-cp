#pragma once
#include <algorithm>
#include <bit>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <random>
#include <ranges>
#include <stdexcept>
#include <utility>
#include <vector>

// 随机数、洗牌与多元正态采样 · 协方差分解 O(d³)，每次采样 O(d²)
// 用 Cholesky 下三角因子变换独立标准正态变量。XorShift 与自定义哈希可用于随机化竞赛数据结构。
// 指数分布参数为速率。多元正态协方差必须对称正定。指定种子便于复现实验。
namespace cp {
// 竞赛随机化工具。传入固定种子可复现实验。
inline std::uint64_t random_seed() {
    std::random_device rd;
    return (std::uint64_t(rd()) << 32) ^ rd();
}
struct XorShift {
    using result_type = std::uint64_t;
    result_type state;
    explicit XorShift(result_type seed = random_seed()) : state(seed ? seed : 1) {}
    static constexpr result_type min() { return 1; }
    static constexpr result_type max() { return UINT64_MAX; }
    result_type operator()() {
        state ^= state << 13;
        state ^= state >> 7;
        state ^= state << 17;
        return state;
    }
    template <class R> void shuffle(R &&r) { std::ranges::shuffle(r, *this); }
};
struct CustomHash {
    static std::uint64_t mix(std::uint64_t x) {
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    size_t operator()(std::uint64_t x) const {
        static const auto salt = random_seed();
        return mix(x + salt);
    }
    template <class A, class B> size_t operator()(const std::pair<A, B> &p) const {
        return (*this)(mix(p.first) ^ std::rotl(mix(p.second), 23));
    }
};
// 指数分布参数为速率。多元正态分布要求对称正定协方差矩阵。
struct Sampler {
    std::mt19937_64 rng;
    explicit Sampler(std::uint64_t seed = random_seed()) : rng(seed) {}
    double exponential(double rate) {
        assert(rate > 0);
        return std::exponential_distribution<double>(rate)(rng);
    }
    using V = std::vector<double>;
    using Matrix = std::vector<V>;
    static Matrix cholesky(Matrix a) {
        for (int i = 0; i < int(a.size()); ++i) {
            assert(a[i].size() == a.size());
            a[i].resize(i + 1);
            for (int j = 0; j <= i; ++j) {
                for (int k = 0; k < j; ++k)
                    a[i][j] -= a[i][k] * a[j][k];
                if (i == j) {
                    if (!(a[i][i] > 0))
                        throw std::domain_error("协方差矩阵非正定");
                    a[i][i] = std::sqrt(a[i][i]);
                } else
                    a[i][j] /= a[j][j];
            }
        }
        return a;
    }
    V normal(V mean, const Matrix &lower) {
        std::normal_distribution<double> d;
        V z(mean.size());
        for (auto &v : z)
            v = d(rng);
        assert(lower.size() == mean.size());
        for (int i = 0; i < int(mean.size()); ++i) {
            assert(int(lower[i].size()) == i + 1);
            for (int j = 0; j <= i; ++j)
                mean[i] += lower[i][j] * z[j];
        }
        return mean;
    }
};
} // namespace cp
