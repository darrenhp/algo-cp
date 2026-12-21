#ifndef CP_DP_DELETION_STEP_HPP
#define CP_DP_DELETION_STEP_HPP
#include <array>
#include <cassert>
#include <limits>

// 动态禁用子序列 · log n 每次
// 单点修改字符串，每次求最少再替换几位，才能不包含 abc 子序列。
namespace cp {
template <int N, class T = int, class Next> auto deletion_step(Next next, T price = T(1)) {
    static_assert(N > 0);
    assert(price >= T{} && price < std::numeric_limits<T>::max());
    std::array<std::array<T, N>, N> m;
    for (int i = 0; i < N; ++i) {
        m[i].fill(std::numeric_limits<T>::max());
        m[i][i] = price;
        int j = next(i);
        assert(-1 <= j && j < N);
        if (j >= 0) m[i][j] = T{};
    }
    return m;
}
}
#endif
