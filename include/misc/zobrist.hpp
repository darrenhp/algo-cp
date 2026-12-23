#pragma once
#include <cstdint>
#include <random>
#include <unordered_map>
#include <functional>

// Zobrist 集合指纹 · 单次期望 O(1)，空间 O(不同键数)
// 同一实例内比较，空集指纹为 0。只表示出现次数的奇偶性。可能碰撞，需要精确结论时再比较原集合。
namespace cp {
template <class Key, class Hash = std::hash<Key>> class Zobrist {
    std::mt19937_64 rng;
    std::unordered_map<Key, std::uint64_t, Hash> codes;

  public:
    explicit Zobrist(std::uint64_t seed = std::random_device{}()) : rng(seed) {}
    std::uint64_t operator()(const Key &key) {
        auto [it, inserted] = codes.try_emplace(key);
        if (inserted)
            it->second = rng();
        return it->second;
    }
};
} // namespace cp
