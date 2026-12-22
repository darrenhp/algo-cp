#pragma once
#include <cassert>
#include <utility>
#include <vector>

// 任意阶幻方构造 · O(n²)
// n 为正，2 阶无解返回空。行列从 0 开始，n²+1 须在 int 内。目标和为 n(n²+1)/2。
namespace cp {
inline std::vector<std::vector<int>> magic_square(int n) {
    assert(n >= 1);
    if (n == 2)
        return {};
    std::vector a(n, std::vector<int>(n));
    if (n % 2) {
        int i = 0, j = n / 2;
        for (int x = 1; x <= n * n; ++x) {
            a[i][j] = x;
            int r = (i + n - 1) % n, c = (j + 1) % n;
            if (a[r][c])
                i = (i + 1) % n;
            else
                i = r, j = c;
        }
    } else if (n % 4 == 0) {
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) {
                int x = i * n + j + 1;
                a[i][j] = (i % 4 == j % 4 || i % 4 + j % 4 == 3) ? n * n + 1 - x : x;
            }
    } else {
        int m = n / 2, k = m / 2;
        auto b = magic_square(m);
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < m; ++j) {
                int x = b[i][j];
                a[i][j] = x;
                a[i + m][j] = x + 3 * m * m;
                a[i][j + m] = x + 2 * m * m;
                a[i + m][j + m] = x + m * m;
                if (j < k)
                    std::swap(a[i][j], a[i + m][j]);
                if (j > m - k)
                    std::swap(a[i][j + m], a[i + m][j + m]);
            }
        std::swap(a[k][0], a[k + m][0]);
        std::swap(a[k][k], a[k + m][k]);
    }
    return a;
}
} // namespace cp
