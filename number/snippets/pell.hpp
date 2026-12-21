#pragma once
#include <cassert>
#include <cmath>
#include <limits>
#include <optional>
#include <utility>

namespace cp {
// Pell 方程 x²-Dy²=1 的最小正解。完全平方数或结果超出 long long 时返回空。
inline std::optional<std::pair<long long,long long>> pell(int D) {
    assert(D > 0);
    long long a0 = std::sqrt(D), m = 0, d = 1, a = a0;
    if (a0*a0 == D) return {};
    using I = __int128;
    I x0 = 0, x1 = 1, y0 = 1, y1 = 0;
    for (;;) {
        I x = a*x1+x0, y = a*y1+y0;
        if (x > std::numeric_limits<long long>::max()) return {};
        if (x*x-1 == I(D)*y*y) return std::pair<long long,long long>{x,y};
        x0 = x1; x1 = x; y0 = y1; y1 = y;
        m = d*a-m;
        d = (D-m*m)/d;
        a = (a0+m)/d;
    }
}
}
