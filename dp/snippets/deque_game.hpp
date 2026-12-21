#ifndef CP_DP_DEQUE_GAME_HPP
#define CP_DP_DEQUE_GAME_HPP
#include <algorithm>
#include <vector>

// 区间博弈与分差 · n²
// 两人轮流取走序列任一端，都希望自己的总分最大。
namespace cp {
template <class T> T deque_game(const std::vector<T> &a) {
    auto f = a;
    for (int r = 1; r < int(a.size()); ++r)
        for (int l = r - 1; l >= 0; --l) f[l] = std::max(a[l] - f[l + 1], a[r] - f[l]);
    return f.empty() ? T{} : f[0];
}
}
#endif
