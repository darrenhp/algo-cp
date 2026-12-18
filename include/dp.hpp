#pragma once
#include "modint.hpp"
#include <string>
#include <map>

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
    static V inversions(int n, int k) {
        V a(k+1);
        a[0] = 1;
        for (int i = 1; i <= n; ++i) {
            for (int j = 1; j <= k; ++j) a[j] += a[j-1];
            for (int j = k; j >= i; --j) a[j] -= a[j-i];
        }
        return a;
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
