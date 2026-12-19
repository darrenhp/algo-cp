#pragma once
#include "modint.hpp"
#include <utility>
#include <stdexcept>

namespace cp {
template <class M = mint> struct Trees {
    using Matrix = std::vector<std::vector<M>>;
    Matrix minor;
private:
    int root;
    int id(int i) const { return i-(i>root); }
public:
    explicit Trees(int n) : Trees(n,n-1) {}
    Trees(int n, int r) : root(r) {
        assert(0 <= r && r < n);
        minor.assign(n-1,std::vector<M>(n-1));
    }
    // Outgoing Laplacian: each non-root chooses one arc toward the root.
    void arc(int i, int j, M w = 1) {
        assert(0 <= i && i <= int(minor.size()) && 0 <= j && j <= int(minor.size()));
        if(i == root || i == j) return;
        auto &row = minor[id(i)];
        row[id(i)] += w;
        if(j != root) row[id(j)] -= w;
    }
    void edge(int i, int j, M w = 1) { arc(i,j,w); arc(j,i,w); }
    static M det(Matrix a) {
        int n = int(a.size());
        M ans = 1;
        for (int i = 0; i < n; ++i) {
            int j = i;
            while (j < n && !a[j][i]) ++j;
            if(j == n) return 0;
            if(i != j) std::swap(a[i], a[j]), ans = -ans;
            ans *= a[i][i];
            M inv = a[i][i].inv();
            for (int r = i+1; r < n; ++r) {
                M t = a[r][i] * inv;
                for (int c = i; c < n; ++c) a[r][c] -= a[i][c] * t;
            }
        }
        return ans;
    }
    M count() const { return det(minor); }
    // Weighted sum over trees using this specific undirected edge.
    M through(int i, int j, M weight = 1) const {
        Trees without = *this;
        without.edge(i,j,-weight);
        return count()-without.count();
    }
    static M cayley(int n) { return n == 1 ? M(1) : M(n).pow(n-2); }
    static M degrees(std::vector<int> d) {
        if(d.size() == 1) return d[0] == 0;
        long long sum = 0;
        for (int &v : d) {
            if(v < 1) return 0;
            sum += --v;
        }
        return sum == int(d.size()) - 2 ? M::multinomial(d) : M(0);
    }
    // det(A+xB). Normalize the leading matrix one row at a time.
    static std::vector<M> pencil(Matrix a, Matrix b) {
        int n = int(a.size()), shift = 0;
        assert(int(b.size()) == n);
        M scale = 1;
        for (int i = 0; i < n; ++i) {
            for (;;) {
                for (int j = 0; j < i; ++j) if(M t = b[i][j]) {
                    for (int l = 0; l < n; ++l) {
                        a[i][l] -= t*a[j][l];
                        b[i][l] -= t*b[j][l];
                    }
                }
                int col = i;
                while (col < n && !b[i][col]) ++col;
                if(col == n) {
                    // Multiplying this constant row by x adds one known factor.
                    if(++shift > n) return std::vector<M>(n+1);
                    a[i].swap(b[i]);
                    continue;
                }
                if(col != i) {
                    scale = -scale;
                    for (auto *m : {&a,&b})
                        for (auto &row : *m) std::swap(row[i],row[col]);
                }
                scale *= b[i][i];
                M inv = b[i][i].inv();
                for (int j = 0; j < n; ++j) a[i][j] *= inv, b[i][j] *= inv;
                break;
            }
        }
        for (int i = n-1; i >= 0; --i)
            for (int j = 0; j < i; ++j)
                for (int l = 0; l < n; ++l) a[j][l] -= b[j][i]*a[i][l];
        // Similarity reductions preserve det(xI+A). Zero below the subdiagonal.
        for (int i = 1; i < n; ++i) {
            int p = i;
            while (p < n && !a[p][i-1]) ++p;
            if(p == n) continue;
            if(p != i) {
                a[p].swap(a[i]);
                for (auto &row : a) std::swap(row[p],row[i]);
            }
            M inv = a[i][i-1].inv();
            for (int j = i+1; j < n; ++j) {
                M t = a[j][i-1]*inv;
                for (int l = i-1; l < n; ++l) a[j][l] -= t*a[i][l];
                for (auto &row : a) row[i] += t*row[j];
            }
        }
        // Expand the last column of each leading principal minor.
        Matrix f(n+1); f[0] = {scale};
        for (int i = 0; i < n; ++i) {
            f[i+1].resize(i+2);
            for (int j = 0; j <= i; ++j) f[i+1][j+1] = f[i][j];
            M prod = 1;
            for (int j = i; j >= 0; --j) {
                M t = prod*a[j][i];
                for (int k = 0; k <= j; ++k) f[i+1][k] += t*f[j][k];
                if(j) prod *= -a[j][j-1];
            }
        }
        auto &r = f.back();
        r.erase(r.begin(),r.begin()+shift);
        r.resize(n+1);
        return r;
    }
    static std::vector<M> degree_distribution(int n, const std::vector<std::pair<int,int>> &edges) {
        Trees a(n), b(n);
        for (auto [i,j] : edges) (i == n-1 || j == n-1 ? b : a).edge(i,j);
        return pencil(std::move(a.minor),std::move(b.minor));
    }
};

// Keep the full Laplacian by deleting a dummy isolated vertex.
// Every non-root chooses one outgoing arc toward its component root.
template <class M = mint> class RootedForests {
    using T = Trees<M>;
    using Matrix = typename T::Matrix;
    T lap;
    int n;
    void check(int i) const {
        if(i < 0 || i >= n) throw std::out_of_range("RootedForests: vertex");
    }
public:
    explicit RootedForests(int size) : lap(size+1), n(size) {}
    void arc(int i, int j, M w = 1) { check(i); check(j); lap.arc(i,j,w); }
    void edge(int i, int j, M w = 1) { check(i); check(j); lap.edge(i,j,w); }
    // Raw (unsigned) complementary minor. Row and column sets are unordered.
    M minor(const std::vector<int> &rows, const std::vector<int> &cols) const {
        if(rows.size() != cols.size()) throw std::invalid_argument("minor: unequal deletion counts");
        auto keep = [&](const std::vector<int> &drop) {
            std::vector<bool> erased(n);
            for (int i : drop) {
                check(i);
                if(erased[i]) throw std::invalid_argument("minor: duplicate vertex");
                erased[i] = true;
            }
            std::vector<int> ids;
            for (int i = 0; i < n; ++i) if(!erased[i]) ids.push_back(i);
            return ids;
        };
        auto r = keep(rows), c = keep(cols);
        int d = int(r.size());
        Matrix a(d,std::vector<M>(d));
        for (int i = 0; i < d; ++i)
            for (int j = 0; j < d; ++j) a[i][j] = lap.minor[r[i]][c[j]];
        return T::det(std::move(a));
    }
    M fixed(const std::vector<int> &roots) const { return minor(roots,roots); }
    // Coefficient k counts forests with k chosen roots, including root weights.
    std::vector<M> distribution(const std::vector<M> &weights = {}) const {
        if(!weights.empty() && int(weights.size()) != n) throw std::invalid_argument("RootedForests: weights");
        Matrix b(n,std::vector<M>(n));
        for (int i = 0; i < n; ++i) b[i][i] = weights.empty() ? M(1) : weights[i];
        return T::pencil(lap.minor,std::move(b));
    }
};
} // namespace cp
