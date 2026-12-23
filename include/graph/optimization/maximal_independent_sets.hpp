#pragma once
#include <array>
#include <bit>
#include <cassert>
#include <cstdint>
#include <utility>
#include <vector>
// 枚举极大独立集 · 指数级，回调逐个输出
// 顶点为 0 基，限 0≤n≤64 且无自环，回调接收位掩码。
namespace cp {
template <class Emit>
void maximal_independent_sets(int n, const std::vector<std::pair<int, int>> &edges, Emit emit) {
    using U = std::uint64_t;
    assert(0 <= n && n <= 64);
    U all = n == 64 ? ~U(0) : (U(1) << n) - 1;
    std::vector<U> a(n, all);
    for (int i = 0; i < n; i++)
        a[i] ^= U(1) << i;
    for (auto [u, v] : edges) {
        a[u] &= ~(U(1) << v);
        a[v] &= ~(U(1) << u);
    }
    auto dfs = [&](auto &&self, U s, U p, U x) -> void {
        if (!(p | x)) {
            emit(s);
            return;
        }
        int best = -1;
        U branch = 0;
        for (U w = p | x; w; w &= w - 1) {
            U q = p & a[std::countr_zero(w)];
            if (std::popcount(q) > best) {
                best = std::popcount(q);
                branch = p ^ q;
            }
        }
        while (branch) {
            U bit = branch & -branch;
            branch -= bit;
            U q = a[std::countr_zero(bit)];
            self(self, s | bit, p & q, x & q);
            p ^= bit;
            x |= bit;
        }
    };
    dfs(dfs, 0, all, 0);
}
} // namespace cp
