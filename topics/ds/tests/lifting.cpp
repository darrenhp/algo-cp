#include "ds/binary_lifting.hpp"
#include "ds/monoid.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <functional>
#include <vector>

using U = std::uint64_t;

void check_graph(const std::vector<int> &to) {
    int n = to.size();
    const cp::BinaryLifting plain(to);
    cp::BinaryLifting<cp::SumMonoid<U>> weighted(to, std::vector<U>(n, 1));
    for (int v = -1; v < n; ++v) {
        std::vector<int> seen(n, -1);
        int u = v, steps = 0;
        while (u != -1 && seen[u] == -1) {
            seen[u] = steps++;
            u = to[u];
        }
        int depth = u == -1 ? -1 : seen[u];
        int length = u == -1 ? 0 : steps - depth;
        auto verify = [&](const auto &t) {
            assert(t.cycle_entry(v) == u);
            assert(t.distance_to_cycle(v) == depth);
            assert(t.in_cycle(v) == (depth == 0));
            assert(t.cycle_length(v) == length);
        };
        verify(plain);
        verify(weighted);
        if (depth >= 0) {
            assert(weighted.jump(v, depth) == u);
            assert(weighted.jump(v, depth + length) == u);
        }
        auto hit = weighted.first_vertex(v, n + 1, [&](int x) { return weighted.in_cycle(x); });
        if (depth < 0)
            assert(!hit.first);
        else
            assert(hit.first && hit.second == U(depth));
        for (int d = 0; d < 4; ++d) {
            U k = U(1) << d;
            assert(weighted.pow_next(v, d) == weighted.jump(v, k));
            assert(weighted.pow_prod(v, d) == (length ? k : std::min(k, U(steps))));
        }
    }
}

int main() {
    // 每步计离开点的权值，包括最后一次从 2 跳到 -1。
    auto chain = cp::make_binary_lifting<int>({1, 2, -1}, {3, 5, 7}, std::plus<>{}, 0);
    assert(chain.prod(0, 0) == 0 && chain.prod(0, 2) == 8);
    assert((chain.jump_prod(0, 3) == std::pair{-1, 15}));
    assert(chain.prod(0, 5) == 15);

    for (int n = 0; n <= 5; ++n) {
        std::vector<int> to(n, -1);
        while (true) {
            check_graph(to);
            int i = 0;
            while (i < n && ++to[i] == n) {
                to[i] = -1;
                ++i;
            }
            if (i == n) break;
        }
    }
    cp::BinaryLifting<cp::SumMonoid<U>> t({1, 0}, {1, 1});
    assert(t.pow_next(0, 63) == 0 && t.pow_prod(0, 63) == (U(1) << 63));
    // 只问落点时不能构建大步数的聚合表。
    int calls = 0;
    auto s = cp::make_binary_lifting<int>(
        {0}, {1},
        [&](int a, int b) {
            ++calls;
            return a + b;
        },
        0);
    assert(s.jump(0, UINT64_MAX) == 0 && s.in_cycle(0) && calls == 0);
    assert(s.prod(0, 3) == 3);
}
