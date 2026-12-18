#pragma once
#include "modint.hpp"
#include <string>
#include <stdexcept>

namespace comb {
template <class M = mint> struct Structures {
    using V = std::vector<M>;
    // board[i] has bit j set iff position (i,j) is forbidden.
    static V rooks(const std::vector<unsigned> &board) {
        int n = int(board.size());
        if (n >= 31) throw std::length_error("rook board too large");
        int size = 1<<n;
        V f(size), r(n+1);
        f[0] = 1;
        for (unsigned row : board) {
            if (row >= unsigned(size)) throw std::invalid_argument("column outside board");
            for (int s = size-1; s >= 0; --s) if (f[s])
                for (unsigned u = row & ~unsigned(s); u; u &= u-1)
                    f[s|(u&-u)] += f[s];
        }
        for (int s = 0; s < size; ++s) r[__builtin_popcount(s)] += f[s];
        return r;
    }
    static M hits(const std::vector<unsigned> &board, int k = 0) {
        int n = int(board.size());
        if (k < 0 || k > n) return 0;
        V r = rooks(board);
        M ans = 0;
        for (int j = k; j <= n; ++j) {
            M t = M::C(j,k)*r[j]*M::fac(n-j);
            ans += (j-k)%2 ? -t : t;
        }
        return ans;
    }
    // Number of permutations with l left and r right records.
    static M records(int n, int l, int r) {
        if (!n) return l == 0 && r == 0;
        if (l <= 0 || r <= 0 || l > n || r > n-l+1) return 0;
        int k = l+r-2;
        V a(k+1);
        a[0] = 1;
        for (int i = 1; i < n; ++i) {
            for (int j = std::min(i,k); j > 0; --j) a[j] = a[j-1]+(i-1)*a[j];
            a[0] = 0;
        }
        return a[k]*M::C(k,l-1);
    }
    // Maximal constant runs. allowed contains distinct positive lengths.
    static V runs(int n, M colors, const std::vector<int> &allowed) {
        V a(n+1);
        a[0] = 1;
        for (int i = 1; i <= n; ++i)
            for (int d : allowed) {
                assert(d > 0);
                if (i >= d) a[i] += i == d ? colors : (colors-1)*a[i-d];
            }
        return a;
    }
    // Inclusion-exclusion on bonds between successive copies of each symbol.
    static M separated(const std::vector<int> &counts) {
        V a{1};
        for (int c : counts) if (c) {
            assert(c > 0);
            V b(a.size()+c);
            for (int j = 1; j <= c; ++j) {
                M t = M::C(c-1,j-1)*M::ifac(j);
                if ((c-j)%2) t = -t;
                for (int i = 0; i < int(a.size()); ++i) b[i+j] += t*a[i];
            }
            a.swap(b);
        }
        M ans = 0;
        for (int j = 0; j < int(a.size()); ++j) ans += a[j]*M::fac(j);
        return ans;
    }
    // Goulden-Jackson for one nonempty word over the given alphabet.
    // Weight each occurrence by z. z=0 forbids the word.
    static V cluster(int n, M alphabet, const std::string &word, M z = 0) {
        int m = int(word.size());
        if (!m) throw std::invalid_argument("empty word");
        std::vector<int> pi(m), offsets;
        for (int i = 1; i < m; ++i) {
            int j = pi[i-1];
            while (j && word[j] != word[i]) j = pi[j-1];
            pi[i] = j+(word[i]==word[j]);
        }
        for (int j = pi.back(); j; j = pi[j-1]) offsets.push_back(m-j);
        V f(n+1), tail(n+1);
        f[0] = 1;
        for (int i = 1; i <= n; ++i) {
            if (i >= m) {
                tail[i] = f[i-m];
                for (int d : offsets) tail[i] += tail[i-d];
                tail[i] *= z-1;
            }
            f[i] = alphabet*f[i-1]+tail[i];
        }
        return f;
    }
    // Position 0 means absent. Otherwise first ending or last starting position (1-based).
    static V occurrence(int n, M alphabet, const std::string &word, bool last = false) {
        V a = cluster(n,alphabet,word), result(n+1);
        result[0] = a[n];
        M free = 1;
        for (int i = n; i >= 1; --i) {
            result[last ? n-i+1 : i] = (alphabet*a[i-1]-a[i])*free;
            free *= alphabet;
        }
        return result;
    }
    // Rooted unlabeled trees: (n-1)r[n] = sum b[j]r[n-j].
    static V rooted(int n) {
        V r(n+1), b(n+1);
        if (n) r[1] = 1;
        for (int i = 1; i <= n; ++i) {
            if (i > 1) {
                for (int j = 1; j < i; ++j) r[i] += b[j]*r[i-j];
                r[i] /= i-1;
            }
            for (int j = i; j <= n; j += i) b[j] += i*r[i];
        }
        return r;
    }
    static V unrooted(int n) {
        V r = rooted(n), u = r;
        for (int i = 2; i <= n; ++i) {
            M t = i%2 ? M(0) : -r[i/2];
            for (int j = 1; j < i; ++j) t += r[j]*r[i-j];
            u[i] -= t/2;
        }
        return u;
    }
    // Dyck word <-> preorder of a plane rooted tree (parent indices).
    static std::vector<int> parents(const std::string &s) {
        std::vector<int> p{-1};
        int u = 0;
        for (char c : s) {
            if (c == '(') {
                p.push_back(u);
                u = int(p.size())-1;
            } else if (c == ')' && u) u = p[u];
            else throw std::invalid_argument("invalid Dyck word");
        }
        if (u) throw std::invalid_argument("unclosed edge");
        return p;
    }
    static std::string dyck(const std::vector<int> &p) {
        if (p.empty() || p[0] != -1) throw std::invalid_argument("root required");
        int u = 0;
        std::string s;
        for (int i = 1; i < int(p.size()); ++i) {
            while (u != p[i]) {
                if (!u) throw std::invalid_argument("not preorder");
                s += ')';
                u = p[u];
            }
            s += '(';
            u = i;
        }
        while (u) s += ')', u = p[u];
        return s;
    }
};
} // namespace comb
