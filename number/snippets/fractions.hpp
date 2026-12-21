#pragma once
#include <cassert>
#include <vector>

// CUT begin
namespace cp {
// Canonical finite continued fraction of a nonnegative rational.
inline std::vector<long long> continued_fraction(long long a, long long b) {
    assert(a >= 0 && b > 0);
    std::vector<long long> terms;
    while (b) {
        terms.push_back(a / b);
        long long r = a % b;
        a = b;
        b = r;
    }
    return terms;
}

// Increasing reduced fractions in [0,1], denominators at most n.
template <class Visit> void farey(int n, Visit visit) {
    assert(n > 0);
    long long a = 0, b = 1, c = 1, d = n;
    visit(a, b);
    while (c <= d) {
        visit(c, d);
        long long k = (n + b) / d;
        long long x = k * c - a, y = k * d - b;
        a = c; b = d;
        c = x; d = y;
    }
}
} // namespace cp
