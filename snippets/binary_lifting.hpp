#pragma once
#include <bit>
#include <cassert>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

// CUT begin
namespace cp {

// 后继倍增 · O(log K) 查询 · CP DS
// jump(v,0) 返回 v，-1 表示终止。first_true 包含起点，谓词沿可达轨迹必须先假后真。首次扩层总开销 O(n log K)。
// cp::BinaryLifting t({1, 2, 3, -1});
// assert(t.jump(0, 2) == 2 && t.jump(0, 4) == -1);
// assert(t.first_true(0, 10, [](int v) { return v >= 2; }) == 2);
class BinaryLifting {
    using U = std::uint64_t;
    std::vector<std::vector<int>> up;
    void check(int v) const { assert(-1 <= v && v < int(up[0].size())); }

  public:
    explicit BinaryLifting(const std::vector<int> &next) : up{next} {
        for (int v : next)
            check(v);
    }
    void reserve(U k) {
        while (int(up.size()) < std::bit_width(k)) {
            auto row = up.back();
            for (int &v : row) {
                if (v != -1) v = up.back()[v];
            }
            up.push_back(std::move(row));
        }
    }
    int jump(int v, U k) {
        check(v);
        if (v == -1) return -1;
        reserve(k);
        while (k && v != -1) {
            v = up[std::countr_zero(k)][v];
            k &= k - 1;
        }
        return v;
    }
    // pred 在沿途节点上依次为假、真。只搜索仍存在的节点。
    template <class Pred> std::optional<U> first_true(int v, U limit, Pred pred) {
        check(v);
        if (v == -1) return {};
        if (pred(v)) return U(0);
        reserve(limit);
        U used = 0;
        for (int d = std::bit_width(limit); d-- > 0;) {
            U step = U(1) << d;
            if (step > limit - used) continue;
            int w = up[d][v];
            if (w != -1 && !pred(w)) {
                used += step;
                v = w;
            }
        }
        if (used == limit || up[0][v] == -1) return {};
        return used + 1;
    }
};

} // namespace cp
