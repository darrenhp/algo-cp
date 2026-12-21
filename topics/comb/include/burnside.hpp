#pragma once
#include "modint.hpp"
#include <numeric>
#include <utility>

namespace cp {
template <class M = mint> struct Burnside {
    // fixed(i) counts fixed points of the i-th element of the full group.
    template <class Fixed> static M orbits(int size, Fixed fixed) {
        if (size <= 0) throw std::invalid_argument("empty group");
        M sum = 0;
        for (int i = 0; i < size; ++i) sum += fixed(i);
        return sum / size;
    }
    template <class Weight>
    static M polya(const std::vector<std::vector<int>> &group, Weight weight) {
        return orbits(int(group.size()), [&](int i) {
            const auto &p = group[i];
            if (p.size() != group.front().size()) throw std::invalid_argument("group degree");
            std::vector<bool> seen(p.size());
            M product = 1;
            for (int v = 0; v < int(p.size()); ++v) if (!seen[v]) {
                int u = v, length = 0;
                do {
                    if (u < 0 || u >= int(p.size()) || seen[u])
                        throw std::invalid_argument("invalid permutation");
                    seen[u] = true;
                    ++length;
                    u = p[u];
                } while (u != v);
                product *= weight(length);
            }
            return product;
        });
    }
    // (cycle length d, number of rotations of that type = phi(d)), d divides n.
    static std::vector<std::pair<int,int>> rotations(int n) {
        assert(n > 0);
        std::vector<std::pair<int,int>> types{{1,1}};
        auto add = [&](int p) {
            int size = int(types.size()), q = 1, phi = 1;
            do {
                n /= p;
                phi *= q == 1 ? p-1 : p;
                q *= p;
                for (int i = 0; i < size; ++i) types.emplace_back(types[i].first*q, types[i].second*phi);
            } while (n%p == 0);
        };
        for (int p = 2; p <= n/p; ++p) if(n%p == 0) add(p);
        if(n > 1) add(n);
        return types;
    }
    // Number of colorings of a cycle up to rotation, optionally reflection.
    static M necklaces(int n, M colors, bool reflect = false) {
        assert(n > 0);
        M s = 0;
        for (auto [d, count] : rotations(n)) s += count*colors.pow(n/d);
        if(!reflect) return s / n;
        if(n % 2) s += n * colors.pow(n/2+1);
        else s += (n/2) * (colors.pow(n/2) + colors.pow(n/2+1));
        return s / n / 2;
    }
    // Fixed inventory: exactly k black beads on an n-cycle.
    static M binary(int n, int k) {
        assert(n > 0 && k >= 0 && k <= n);
        M r = 0;
        for (auto [d, count] : rotations(n)) if(k%d == 0) r += count*M::C(n/d,k/d);
        return r/n;
    }
    // Unlabeled simple graphs via cycle types of vertex permutations.
    static M graphs(int n) {
        assert(0 <= n && n < M::mod());
        M r = 0;
        std::vector<int> parts;
        auto dfs = [&](auto &&self, int rem, int lo, int rep, M w, long long orbits) -> void {
            if(!rem) { r += w*M(2).pow(orbits); return; }
            for (int d = lo; d <= rem; ++d) {
                int cnt = d == lo ? rep+1 : 1;
                long long extra = d/2;
                for (int t : parts) extra += std::gcd(t,d);
                parts.push_back(d);
                self(self,rem-d,d,cnt,w/M(d)/M(cnt),orbits+extra);
                parts.pop_back();
            }
        };
        dfs(dfs,n,1,0,1,0);
        return r;
    }
    // Reflection fixes zero, one or two singletons; remaining cycles are pairs.
    static M bracelets(const std::vector<int> &counts) {
        int n = 0, odd = 0;
        std::vector<int> halves;
        for (int c : counts) {
            if(c < 0 || c >= M::mod()-n) throw std::invalid_argument("invalid inventory");
            n += c; odd += c&1; halves.push_back(c/2);
        }
        if(n <= 1) return 1;
        M fixed = odd <= 2 ? M::multinomial(halves) : M(0);
        return (inventory(counts)+fixed)/2;
    }
    // Rotations only, prescribed counts for distinguishable colors.
    static M inventory(const std::vector<int> &counts) {
        int n = 0;
        for (int c : counts) {
            assert(c >= 0 && c < M::mod()-n);
            n += c;
        }
        if(!n) return 1;
        M ans = 0;
        for (auto [d,phi] : rotations(n)) {
            M t = M::fac(n/d);
            for (int c : counts) {
                if(c%d) { t = 0; break; }
                t *= M::ifac(c/d);
            }
            ans += t*phi;
        }
        return ans/n;
    }
};
} // namespace cp
