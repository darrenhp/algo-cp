#pragma once
#include <cassert>
#include <numeric>
#include <utility>
#include <vector>
#include "modint.hpp"

// 偏序集上的 Möbius 反演
// 排列和组合的字典序排名从 0 开始。
namespace cp {
struct Order {
    // p 是 [0,n) 的排列。每个环按 p 的方向列出，包含长度为 1 的环。
    static std::vector<std::vector<int>> cycles(const std::vector<int> &p) {
        int n = p.size();
        std::vector<char> seen(n);
        std::vector<std::vector<int>> out;
        for (int i = 0; i < n; ++i)
            if (!seen[i]) {
                auto &c = out.emplace_back();
                int u = i;
                do {
                    assert(0 <= u && u < n && !seen[u]);
                    seen[u] = 1;
                    c.push_back(u);
                    u = p[u];
                } while (u != i);
            }
        return out;
    }
    // q 连续作用 k 次得到 p。k 为正，无解返回 {false,{}}。
    static std::pair<bool, std::vector<int>> kth_root(const std::vector<int> &p, long long k) {
        assert(k > 0);
        int n = p.size();
        std::vector<std::vector<std::vector<int>>> by(n + 1);
        for (auto &c : cycles(p))
            by[c.size()].push_back(std::move(c));
        std::vector<int> q(n);
        for (int len = 1; len <= n; ++len)
            if (!by[len].empty()) {
                // 将 k 中与环长不互素的因子逐次剥出，得到最小可拼接环数 g。
                long long step = k;
                for (long long d; (d = std::gcd(step, len)) > 1;)
                    step /= d;
                if (by[len].size() % (k / step))
                    return {false, {}};
                int g = k / step;
                std::vector<int> ring(g * len);
                for (int i = 0; i < int(by[len].size()); i += g) {
                    for (int t = 0; t < g; ++t)
                        for (int j = 0; j < len; ++j)
                            ring[(j * (step % len) % len) * g + t] = by[len][i + t][j];
                    for (int j = 0; j < g * len; ++j)
                        q[ring[j]] = ring[(j + 1) % (g * len)];
                }
            }
        return {true, std::move(q)};
    }

    static int matching(const std::vector<std::vector<int>> &g, int m) {
        std::vector<int> match(m,-1), seen(m,-1);
        int ans = 0;
        for (int i = 0; i < int(g.size()); ++i) {
            auto aug = [&](auto &&self, int u) -> bool {
                for (int v : g[u]) if(seen[v] != i) {
                    seen[v] = i;
                    if(match[v] < 0 || self(self,match[v])) {
                        match[v] = u;
                        return true;
                    }
                }
                return false;
            };
            ans += aug(aug,i);
        }
        return ans;
    }
    static int width(const std::vector<std::vector<int>> &less) {
        int n = int(less.size());
        return n-matching(less,n);
    }
    static int lis(const std::vector<int> &a) {
        std::vector<int> f;
        for (int v : a) {
            auto it = std::ranges::lower_bound(f,v);
            if(it == f.end()) f.push_back(v);
            else *it = v;
        }
        return int(f.size());
    }
    static long long rank(const std::vector<int> &p) {
        int n = int(p.size());
        assert(n <= 20);
        long long r = 0;
        for (int i = 0; i < n; ++i) {
            r *= n-i;
            for (int j = i+1; j < n; ++j) r += p[j] < p[i];
        }
        return r;
    }
    static std::vector<int> unrank(int n, long long rank) {
        if (n < 0 || n > 20 || rank < 0) throw std::out_of_range("permutation rank");
        std::vector<int> p(n);
        for (int i = 1; i <= n; ++i) {
            p[n-i] = rank % i;
            rank /= i;
        }
        if (rank) throw std::out_of_range("permutation rank");
        for (int i = n - 1; i >= 0; --i)
            for (int j = i + 1; j < n; ++j) p[j] += p[j] >= p[i];
        return p;
    }
    template <class T> static std::vector<T> invert(
        const std::vector<std::vector<int>> &lower, std::vector<T> sums) {
        for (int i = 0; i < int(sums.size()); ++i) {
            for (int j : lower[i]) {
                assert(j < i);
                sums[i] -= sums[j];
            }
        }
        return sums;
    }
};

class CombinationOrder {
    using U = unsigned long long;
    int n, k;
    std::vector<std::vector<U>> choose;
public:
    CombinationOrder(int n, int k) : n(n), k(k) {
        if (k < 0 || k > n || n > 67) throw std::invalid_argument("combination size");
        choose.assign(n + 1, std::vector<U>(k + 1));
        for (int i = 0; i <= n; ++i) {
            choose[i][0] = 1;
            for (int j = 1; j <= std::min(i, k); ++j)
                choose[i][j] = choose[i-1][j] + choose[i-1][j-1];
        }
    }
    U size() const { return choose[n][k]; }
    U rank(const std::vector<int> &a) const {
        if (int(a.size()) != k) throw std::invalid_argument("combination length");
        U r = 0;
        int lo = 0, left = k;
        for (int x : a) {
            if (x < lo || x >= n) throw std::invalid_argument("combination order");
            r += choose[n-lo][left] - choose[n-x][left];
            lo = x + 1;
            --left;
        }
        return r;
    }
    std::vector<int> unrank(U r) const {
        if (r >= size()) throw std::out_of_range("combination rank");
        std::vector<int> a;
        for (int x = 0, left = k; left; ++x) {
            U count = choose[n-x-1][left-1];
            if (r >= count) r -= count;
            else { a.push_back(x); --left; }
        }
        return a;
    }
};
}
