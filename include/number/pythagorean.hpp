#pragma once
#include <array>
#include <vector>
#include <algorithm>

// 枚举勾股三元组 · 仅原始 O(c)，含倍数 O(c log c)，额外空间 O(√c)
// 斜边不超过 limit，回调接收 0<a<b<c，每组一次，顺序未排序。primitive 为 true 时跳过非原始倍数。
namespace cp {
template <class F> void pythagorean(int limit, F emit, bool primitive = false) {
    using I = long long;
    std::vector<std::array<I, 3>> st;
    if (limit >= 5)
        st.push_back({3, 4, 5});
    while (!st.empty()) {
        auto [x, y, z] = st.back();
        st.pop_back();
        for (I k = 1; k * z <= limit; ++k) {
            emit(int(k * std::min(x, y)), int(k * std::max(x, y)), int(k * z));
            if (primitive)
                break;
        }
        for (auto [a, b] : std::array<std::array<I, 2>, 3>{{{x, -y}, {-x, y}, {x, y}}}) {
            I c = 2 * (a + b) + 3 * z;
            if (c <= limit)
                st.push_back({a + 2 * (b + z), b + 2 * (a + z), c});
        }
    }
}
} // namespace cp
