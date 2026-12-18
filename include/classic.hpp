#pragma once
#include "modint.hpp"
#include <numeric>

namespace comb {
template <class M = mint> struct Classic {
    using V = std::vector<M>;
    static V pascal(int n) {
        V a(n+1);
        a[0] = 1;
        for (int i = 1; i <= n; ++i)
            for (int j = i; j; --j) a[j] += a[j-1];
        return a;
    }
    static V eulerian(int n) {
        V a(n+1);
        a[0] = 1;
        for (int i = 1; i <= n; ++i)
            for (int j = i-1; j; --j) a[j] = (j+1)*a[j]+(i-j)*a[j-1];
        return a;
    }
    static M lah(int n, int k) {
        if (!k) return n==0;
        return M::C(n-1,k-1)*M::fac(n)*M::ifac(k);
    }
    // Motzkin or large Schroeder, indexed by length or semilength respectively.
    static V paths(int n, bool schroeder = false) {
        V a(n+1);
        a[0] = 1;
        for (int i = 1; i <= n; ++i) {
            a[i] = a[i-1];
            int d = i-(schroeder ? 1 : 2);
            for (int j = 0; j <= d; ++j) a[i] += a[j]*a[d-j];
        }
        return a;
    }
    // q-Lucas. Use the first zero q-integer as block size.
    static M gaussian(int n, int k, M q) {
        if (k < 0 || k > n) return 0;
        if (!q) return 1;
        int d = 0;
        V f{1};
        M s = 0;
        for (int i = 1; i <= n; ++i) {
            s = s*q+1;
            if (!s) { d = i; break; }
            f.push_back(f.back()*s);
        }
        M r = 1;
        if (d) {
            r = M::lucas(n/d,k/d);
            n %= d; k %= d;
            if (k > n) return 0;
        }
        return r*f[n]/(f[k]*f[n-k]);
    }
    // Weakly increasing rows, strictly increasing columns for repeated letters.
    static std::vector<int> shape(const std::vector<int> &word) {
        std::vector<std::vector<int>> rows;
        for (int x : word) {
            int i = 0;
            for (; i < int(rows.size()); ++i) {
                auto &r = rows[i];
                auto it = std::upper_bound(r.begin(),r.end(),x);
                if (it == r.end()) { r.push_back(x); break; }
                std::swap(*it,x);
            }
            if (i == int(rows.size())) rows.push_back({x});
        }
        std::vector<int> ans;
        for (auto &r : rows) ans.push_back(int(r.size()));
        return ans;
    }
    static M tableaux(const std::vector<int> &lambda) {
        int n = std::accumulate(lambda.begin(),lambda.end(),0);
        std::vector<int> below(n);
        M hooks = 1;
        for (auto it = lambda.rbegin(); it != lambda.rend(); ++it)
            for (int j = 0; j < *it; ++j) hooks *= *it-j+below[j]++;
        return M::fac(n)/hooks;
    }
    // Schur specialization s_lambda(1^m), via hook-content.
    static M schur(const std::vector<int> &lambda, int m) {
        M r = tableaux(lambda);
        int n = 0;
        for (int i = 0; i < int(lambda.size()); ++i)
            for (int j = 0; j < lambda[i]; ++j) r *= M(m)+j-i, ++n;
        return r*M::ifac(n);
    }
};
} // namespace comb
