#pragma once
#include <limits>
#include <optional>
#include <stdexcept>

// CUT begin
namespace cp {
// ax + by = gcd(a,b). Wide intermediates also handle LLONG_MIN.
struct Bezout {
    __int128 gcd, x, y;
};
inline Bezout ext_gcd(long long a, long long b) {
    Bezout u{a, 1, 0}, v{b, 0, 1};
    while (v.gcd) {
        auto q = u.gcd / v.gcd;
        Bezout r{u.gcd % v.gcd, u.x - q * v.x, u.y - q * v.y};
        u = v;
        v = r;
    }
    return u.gcd < 0 ? Bezout{-u.gcd, -u.x, -u.y} : u;
}

// All solutions are x = residue + k * period. Default accepts every integer.
struct Congruence {
    long long residue = 0, period = 1;

    // Intersect with a*x = b (mod m). Failure leaves the current solution intact.
    bool add(long long a, long long b, long long m) {
        if (m <= 0) throw std::invalid_argument("nonpositive modulus");
        using I = __int128;
        auto [g, inv, unused] = ext_gcd(I(a) * period % m, m);
        I rhs = (I(b) - I(a) * residue) % m;
        if (rhs % g) return false;
        I step = m / g, next = step * period;
        if (next > std::numeric_limits<long long>::max()) throw std::overflow_error("period");
        I k = (rhs / g * inv % step + step) % step;
        residue += period * k;
        period = next;
        return true;
    }
    bool merge(long long r, long long m) { return add(1, r, m); }
};
inline std::optional<long long> mod_inverse(long long a, long long m) {
    Congruence c;
    if (!c.add(a, 1, m)) return std::nullopt;
    return c.residue;
}
} // namespace cp
