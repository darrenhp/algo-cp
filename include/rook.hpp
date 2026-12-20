#pragma once
#include <bit>
#include "modint.hpp"
#include <stdexcept>
#include <utility>

namespace cp {
// Row i encodes forbidden columns as set bits. Build once for all hit counts.
template <class M = mint> class RookBoard {
    using V = std::vector<M>;
    V r, exact;
public:
    explicit RookBoard(const std::vector<unsigned> &board) {
        int n = int(board.size());
        if(n >= 31) throw std::length_error("rook board too large");
        int size = 1<<n;
        V f(size); f[0] = 1; r.resize(n+1);
        for (unsigned row : board) {
            if(row >= unsigned(size)) throw std::invalid_argument("column outside board");
            for (int s = size-1; s >= 0; --s) if(f[s])
                for (unsigned u = row & ~unsigned(s); u; u &= u-1) f[s|(u&-u)] += f[s];
        }
        for (int s = 0; s < size; ++s) r[std::popcount(unsigned(s))] += f[s];
        // B(x) = sum_j r[j] (n-j)! (x-1)^j. Horner needs no inverses.
        exact.resize(n+1);
        M fac = 1;
        for (int j = n; j >= 0; --j) {
            for (int k = n-j; k > 0; --k) exact[k] = exact[k-1]-exact[k];
            exact[0] = r[j]*fac-exact[0];
            fac *= n-j+1;
        }
    }
    const V &rooks() const & { return r; }
    V rooks() && { return std::move(r); }
    const V &distribution() const & { return exact; }
    V distribution() && { return std::move(exact); }
    M hits(int k = 0) const { return k < 0 || k >= int(exact.size()) ? M(0) : exact[k]; }
};
} // namespace cp
