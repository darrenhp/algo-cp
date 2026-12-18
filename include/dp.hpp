#pragma once
#include "modint.hpp"
#include <string>
#include <map>
#include <stdexcept>
#include <limits>

namespace comb {
template <class M = mint> struct DP {
    using V = std::vector<M>;
    using Matrix = std::vector<V>;
    static V knapsack(const std::vector<int> &weights, int s, bool repeat = false) {
        V a(s+1);
        a[0] = 1;
        for (int x : weights) {
            assert(x > 0);
            if (repeat) for (int i = x; i <= s; ++i) a[i] += a[i-x];
            else for (int i = s; i >= x; --i) a[i] += a[i-x];
        }
        return a;
    }
private:
    // Multiply by 1+x+...+x^cap. Entries above the reachable degree are zero.
    static void window(V &a, std::size_t cap, std::size_t &degree) {
        if (!cap) return;
        degree = std::min(a.size()-1, degree+cap);
        for (std::size_t j = 1; j <= degree; ++j) a[j] += a[j-1];
        for (std::size_t j = degree; j > cap; --j) a[j] -= a[j-cap-1];
    }
public:
    // Count lo[i] <= x[i] <= hi[i]. Use the closer endpoint as the origin.
    static M ranges(long long sum, const std::vector<int> &lo, const std::vector<int> &hi) {
        if (lo.size() != hi.size()) throw std::invalid_argument("ranges: size mismatch");
        long long low = 0, high = 0;
        for (std::size_t i = 0; i < lo.size(); ++i) {
            if (lo[i] > hi[i]) return 0;
            low += lo[i];
            high += hi[i];
        }
        if (sum < low || sum > high) return 0;
        long long target = std::min(sum-low, high-sum);
        if (!target) return 1;
        V a(target+1);
        a[0] = 1;
        std::size_t degree = 0;
        for (std::size_t i = 0; i < lo.size(); ++i)
            window(a, static_cast<long long>(hi[i])-lo[i], degree);
        return a.back();
    }
    static V inversions(int n, int k) {
        assert(n >= 0 && k >= 0);
        V a(std::size_t(k)+1);
        a[0] = 1;
        std::size_t degree = 0;
        for (int i = 1; i < n; ++i) window(a, i, degree);
        return a;
    }
    // One coefficient. Reversing a permutation complements its inversion count.
    static M inversion_count(int n, long long k) {
        assert(n >= 0);
        long long total = 1LL*n*(n-1)/2;
        if (k < 0 || k > total) return 0;
        k = std::min(k,total-k);
        if (!k) return 1;
        if (k > std::numeric_limits<int>::max()) throw std::length_error("inversion_count: degree too large");
        return inversions(n,int(k)).back();
    }
    // signs[i] compares p[i] to p[i+1]. The new last rank is zero-based.
    static M inequalities(const std::string &signs) {
        V a{1};
        a.reserve(signs.size()+1);
        for (char c : signs) {
            if (c != '<' && c != '>') throw std::invalid_argument("expected < or >");
            M total = 0;
            for (M x : a) total += x;
            M prefix = 0;
            a.push_back(0);
            for (M &x : a) {
                M old = x;
                x = c == '<' ? prefix : total-prefix;
                prefix += old;
            }
        }
        M ans = 0;
        for (M x : a) ans += x;
        return ans;
    }
    // Distribution of digit sums mod d for [0, bound].
    static V digits(const std::string &bound, int d) {
        assert(d > 0);
        V a(d);
        int eq = 0;
        for (char c : bound) {
            assert('0' <= c && c <= '9');
            V b(d);
            for (int i = 0; i < d; ++i)
                for (int j = 0; j < 10; ++j) b[(i+j)%d] += a[i];
            for (int j = 0; j < c-'0'; ++j) b[(eq+j)%d] += 1;
            eq = (eq+c-'0')%d;
            a.swap(b);
        }
        a[eq] += 1;
        return a;
    }
    static Matrix power(Matrix a, long long n) {
        int d = int(a.size());
        assert(n >= 0);
        Matrix r(d,V(d));
        for (int i = 0; i < d; ++i) r[i][i] = 1;
        auto mul = [d](const Matrix &x, const Matrix &y) {
            Matrix z(d,V(d));
            for (int i = 0; i < d; ++i)
                for (int k = 0; k < d; ++k)
                    for (int j = 0; j < d; ++j) z[i][j] += x[i][k]*y[k][j];
            return z;
        };
        for (; n; n >>= 1, a = mul(a,a)) if (n&1) r = mul(r,a);
        return r;
    }
    // Number of connected nonempty vertex subsets by size. parent[0]=-1.
    static V connected(const std::vector<int> &parent) {
        int n = int(parent.size());
        std::vector<V> dp(n,V{0,1});
        V ans(n+1);
        for (int i = n-1; i >= 0; --i) {
            V &a = dp[i];
            for (int j = 1; j < int(a.size()); ++j) ans[j] += a[j];
            if (!i) break;
            assert(0 <= parent[i] && parent[i] < i);
            V &b = dp[parent[i]];
            int m = int(b.size());
            b.resize(m+a.size()-1);
            for (int j = m-1; j; --j)
                for (int k = 1; k < int(a.size()); ++k) b[j+k] += b[j]*a[k];
            V().swap(a);
        }
        return ans;
    }
    // Number of surjective proper colorings of an n-vertex tree.
    static M tree_colors(int n, int k) {
        assert(n > 0);
        M ans = 0;
        for (int i = 1; i <= k; ++i) {
            M t = M::C(k,i)*i*M(i-1).pow(n-1);
            ans += (k-i)%2 ? -t : t;
        }
        return ans;
    }
    // Count distinct nonempty subsequences by value, not by position.
    static M distinct(const std::vector<int> &a) {
        std::map<int,M> last;
        M total = 1;
        for (int x : a) {
            M old = total;
            total = total+total-last[x];
            last[x] = old;
        }
        return total-1;
    }
};
} // namespace comb
