#pragma once
#include <cassert>
#include <limits>
#include <numeric>
#include <utility>
#include <vector>

// 除 valid 外均要求输入是 [0,n) 的排列。p[i] 是 i 的像，apply 按下标取值。
namespace cp {
struct Permutation {
    using P = std::vector<int>;
    static P identity(int n) {
        assert(n >= 0);
        P p(n);
        std::iota(p.begin(), p.end(), 0);
        return p;
    }
    static bool valid(const P &p) {
        std::vector<char> seen(p.size());
        for (int x : p)
            if (x < 0 || x >= int(p.size()) || seen[x]++)
                return false;
        return true;
    }
    static P inverse(const P &p) {
        P q(p.size());
        for (int i = 0; i < int(p.size()); ++i)
            q[p[i]] = i;
        return q;
    }
    // compose(p,q)[i] = p[q[i]]，先走 q 再走 p。
    static P compose(const P &p, P q) {
        assert(p.size() == q.size());
        for (int &x : q)
            x = p[x];
        return q;
    }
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

    // 返回长 n+1 的表，第 d 项是长度恰为 d 的环数。
    static P cycle_type(const P &p) {
        P cnt(p.size() + 1);
        for (auto &c : cycles(p))
            ++cnt[c.size()];
        return cnt;
    }
    // 每个环旋转 k 步，支持负数和最小有符号整数，O(n)。
    static P pow(const P &p, long long k) {
        P q(p.size());
        for (auto &c : cycles(p)) {
            int n = c.size();
            long long r = k % n;
            if (r < 0)
                r += n;
            for (int i = 0; i < n; i++)
                q[c[i]] = c[(i + r) % n];
        }
        return q;
    }
    // 返回 b[i]=a[p^k(i)]，原数组保持不变。要把 a[i] 送到 p[i] 请传 -1。
    template <class T>
    static std::vector<T> apply(const P &p, const std::vector<T> &a, long long k = 1) {
        assert(p.size() == a.size());
        if (k != 1)
            return apply(pow(p, k), a);
        std::vector<T> b;
        b.reserve(p.size());
        for (int i : p)
            b.push_back(a[i]);
        return b;
    }
    // 阶为所有环长的最小公倍数，空排列为 1。超出 long long 时返回 -1。
    static long long order(const P &p) {
        long long x = 1;
        for (auto &c : cycles(p)) {
            long long d = c.size();
            d /= std::gcd(x, d);
            if (x > std::numeric_limits<long long>::max() / d)
                return -1;
            x *= d;
        }
        return x;
    }
    // 阶的质因数分解，按质数升序返回 {质数,指数}，无溢出。
    static std::vector<std::pair<int, int>> order_factors(const P &p) {
        P e(p.size() + 1), cnt = cycle_type(p);
        for (int d = 2; d < int(cnt.size()); ++d)
            if (cnt[d]) {
                int x = d;
                for (int i = 2; i <= x / i; ++i)
                    if (x % i == 0) {
                        int a = 0;
                        do {
                            ++a;
                            x /= i;
                        } while (x % i == 0);
                        if (a > e[i])
                            e[i] = a;
                    }
                if (x > 1 && !e[x])
                    e[x] = 1;
            }
        std::vector<std::pair<int, int>> f;
        for (int i = 2; i < int(e.size()); ++i)
            if (e[i])
                f.emplace_back(i, e[i]);
        return f;
    }
    // 任意交换两个下标，默认目标为单位置换。偶排列符号 +1，奇排列 -1。
    static int min_swaps(const P &p) { return int(p.size()) - int(cycles(p).size()); }
    static int min_swaps(const P &p, const P &q) { return min_swaps(compose(inverse(q), p)); }
    static int sign(const P &p) { return min_swaps(p) % 2 ? -1 : 1; }
    // 按返回顺序交换 p 的下标对，即可用最少次数得到 q。
    static std::vector<std::pair<int, int>> swaps(const P &p, const P &q) {
        std::vector<std::pair<int, int>> ans;
        for (auto &c : cycles(compose(inverse(q), p)))
            for (int i = 1; i < int(c.size()); ++i)
                ans.emplace_back(c[0], c[i]);
        return ans;
    }
    static std::vector<std::pair<int, int>> swaps(const P &p) { return swaps(p, identity(p.size())); }
    static bool conjugate(const P &p, const P &q) { return cycle_type(p) == cycle_type(q); }
    // 同长环逐个配对，构造 s 使 s∘p=q∘s。无解返回 {false,{}}。
    static std::pair<bool, P> conjugator(const P &p, const P &q) {
        if (p.size() != q.size())
            return {false, {}};
        std::vector<std::vector<P>> b(p.size() + 1);
        for (auto &c : cycles(q))
            b[c.size()].push_back(std::move(c));
        P s(p.size());
        for (auto &c : cycles(p)) {
            auto &v = b[c.size()];
            if (v.empty())
                return {false, {}};
            for (int i = 0; i < int(c.size()); ++i)
                s[c[i]] = v.back()[i];
            v.pop_back();
        }
        return {true, std::move(s)};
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
};
} // namespace cp
