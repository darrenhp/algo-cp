#pragma once
#include <vector>
#include <algorithm>
#include <numeric>
#include <cassert>
#include "../../number/congruence.hpp"

// 合数模下的最短线性递推 · 样本长 n，模数 m 有 t 个不同质因子，O(√m + tn³ log(n+1)) 次字长运算
// m≥2，样本从下标 0 开始。返回 c[j] 乘前 j+1 项，全零样本返回空。样本太短时延拓可能不唯一。采用消元，适合中小样本。
namespace cp {
inline std::vector<int> composite_recurrence(const std::vector<int> &a, int mod) {
    assert(mod >= 2);
    using I = long long;
    int n = a.size();
    std::vector<int> parts;
    int x = mod;
    for (int p = 2; p <= x / p; ++p)
        if (x % p == 0) {
            int q = 1;
            do {
                x /= p;
                q *= p;
            } while (x % p == 0);
            parts.push_back(q);
        }
    if (x > 1)
        parts.push_back(x);
    auto fit = [&](int k, std::vector<int> &result) {
        result.assign(k, 0);
        for (int q : parts) {
            auto norm = [&](I v) { return int((v % q + q) % q); };
            int h = n - k;
            std::vector mat(h, std::vector<int>(k + 1));
            std::vector<int> col(k);
            std::iota(col.begin(), col.end(), 0);
            for (int i = 0; i < h; ++i) {
                for (int j = 0; j < k; ++j)
                    mat[i][j] = norm(a[i + k - j - 1]);
                mat[i][k] = norm(a[i + k]);
            }
            int r = 0;
            for (; r < std::min(h, k); ++r) {
                int d = q, u = r, v = r;
                for (int i = r; i < h; ++i)
                    for (int j = r; j < k; ++j) {
                        int g = std::gcd(mat[i][j], q);
                        if (g < d)
                            d = g, u = i, v = j;
                    }
                if (d == q)
                    break;
                std::swap(mat[u], mat[r]);
                std::swap(col[v], col[r]);
                for (auto &row : mat)
                    std::swap(row[r], row[v]);
                if (mat[r][k] % d)
                    return false;
                I inv = mod_inverse(mat[r][r] / d, q / d);
                for (int j = r; j <= k; ++j)
                    mat[r][j] = norm(inv * mat[r][j]);
                for (int i = r + 1; i < h; ++i) {
                    I times = mat[i][r] / d;
                    for (int j = r; j <= k; ++j)
                        mat[i][j] = norm(mat[i][j] - times * mat[r][j]);
                }
            }
            for (int i = r; i < h; ++i)
                if (mat[i][k])
                    return false;
            std::vector<int> sol(k);
            for (int i = r - 1; i >= 0; --i) {
                int y = mat[i][k];
                for (int j = i + 1; j < k; ++j)
                    y = norm(y - I(mat[i][j]) * sol[j]);
                sol[i] = y / mat[i][i];
            }
            I weight = I(mod / q) * mod_inverse(mod / q, q) % mod;
            for (int i = 0; i < k; ++i)
                result[col[i]] = (result[col[i]] + weight * sol[i]) % mod;
        }
        return true;
    };
    int l = 0, r = n;
    std::vector<int> ans;
    while (l < r) {
        int mid = (l + r) / 2;
        if (fit(mid, ans))
            r = mid;
        else
            l = mid + 1;
    }
    fit(l, ans);
    return ans;
}
} // namespace cp
