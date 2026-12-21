#pragma once
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <vector>

// CUT begin
namespace cp {

// 可撤销线性基 · 插入 O(B) · CP DS
// snapshot 返回历史高度，只能回退到当前分支上的快照。回退成本与清掉的主元数成正比。
// cp::RollbackXorBasis<8> b;
// b.insert(3);
// int s = b.snapshot();
// b.insert(6);
// b.insert(5);
// assert(b.max_xor() == 6);
// b.rollback(s);
// assert(b.max_xor() == 3);
template <int B = 64> class RollbackXorBasis {
    using U = std::uint64_t;
    static_assert(1 <= B && B <= 64);
    std::array<U, B> a{};
    std::vector<int> history;

  public:
    int snapshot() const { return history.size(); }
    bool insert(U x) {
        if constexpr (B < 64) assert((x >> B) == 0);
        for (int i = B; i-- > 0;) {
            if (x >> i & 1) {
                if (!a[i]) {
                    a[i] = x;
                    history.push_back(i);
                    return true;
                }
                x ^= a[i];
            }
        }
        return false;
    }
    void rollback(int s) {
        assert(0 <= s && s <= snapshot());
        while (snapshot() > s) {
            a[history.back()] = 0;
            history.pop_back();
        }
    }
    U max_xor(U x = 0) const {
        for (int i = B; i-- > 0;)
            x = std::max(x, x ^ a[i]);
        return x;
    }
};

} // namespace cp
