#pragma once
#include <cassert>
#include <vector>

// 连分数要求分子非负、分母为正。farey 按升序访问 [0,1] 内分母不超过 n 的既约分数。
namespace cp {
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
}
