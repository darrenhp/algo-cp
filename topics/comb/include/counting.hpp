#pragma once
#include <bit>
#include "dp.hpp"

namespace cp {
template <class M = mint> struct Counting {
    // intersection(mask) counts objects in every event selected by mask.
    template <class Count> static M union_size(int n, Count intersection) {
        if (n < 0 || n >= 64) throw std::invalid_argument("event count");
        M total = 0;
        for (auto mask = 1ULL; mask < (1ULL << n); ++mask) {
            M value = intersection(mask);
            if (std::popcount(mask) % 2) total += value;
            else total -= value;
        }
        return total;
    }
    static M catalan(int n) { return M::choose(2LL*n,n)-M::choose(2LL*n,1LL*n-1); }
    static M ballot(int up, int down) {
        return up < down ? M(0) : M::choose(1LL*up+down,down)-M::choose(1LL*up+down,1LL*down-1);
    }
    static M narayana(int n, int peaks) {
        if(!n) return peaks == 0;
        return M::C(n, peaks) * M::C(n, peaks-1) / n;
    }
    static M derange(int n) {
        M d = 1;
        for (int i = 1; i <= n; ++i) d = d * i + (i % 2 ? -1 : 1);
        return d;
    }
    static M fixed_points(int n, int k) {
        return k < 0 || k > n ? M(0) : M::C(n,k) * derange(n-k);
    }
    // k nonnegative parts, each <= cap.
    static M bounded(int sum, int k, int cap) {
        if(!k) return sum == 0;
        if(sum < 0 || 1LL * k * cap < sum) return 0;
        M r = 0;
        for (int j = 0; j <= k && j * (cap + 1LL) <= sum; ++j) {
            M t = M::C(k,j) * M::H(k, sum - j * (cap + 1LL));
            r += j % 2 ? -t : t;
        }
        return r;
    }
    // a[j] counts ways to mark j true events, not ways with >= j events.
    static M exactly(const std::vector<M> &a, int k) {
        if(k < 0) return 0;
        M r = 0;
        for (int j = k; j < int(a.size()); ++j) {
            M t = M::C(j,k) * a[j];
            r += (j-k) % 2 ? -t : t;
        }
        return r;
    }
    // Number of strictly positive rotations, counting starts with multiplicity.
    static int cycle_lemma(const std::vector<int> &steps) {
        long long s = 0;
        for (int x : steps) {
            if(x > 1) throw std::invalid_argument("cycle_lemma: step exceeds one");
            s += x;
        }
        return int(std::max(0LL,s));
    }
    static M circular(int n) { return n == 0 ? M(1) : M::fac(n-1); }
    static M onto(int n, int m) {
        M r = 0;
        for (int i = 0; i <= m; ++i) {
            M t = M::C(m,i)*M(i).pow(n);
            r += (m-i)%2 ? -t : t;
        }
        return r;
    }
    static M avoid_events(int n, const std::vector<M> &intersection) {
        assert(n >= 0 && n < 31 && int(intersection.size()) == (1<<n));
        M r = 0;
        for (int s = 0; s < (1<<n); ++s) r += (std::popcount(unsigned(s))&1) ? -intersection[s] : intersection[s];
        return r;
    }
    // Different inclusive bounds per labeled box, O(2^m) after factorials.
    static M ranges(int sum, const std::vector<int> &lo, const std::vector<int> &hi) {
        if(lo.size() != hi.size()) throw std::invalid_argument("ranges: size mismatch");
        int n = int(lo.size());
        long long rem = sum;
        for (auto [l,h] : std::views::zip(lo,hi)) {
            assert(l >= 0);
            if(h < l) return 0;
            rem -= l;
        }
        if(rem < 0) return 0;
        assert(!n || rem+n-1 < M::mod());
        auto dfs = [&](auto &&self, int i, long long s) -> M {
            if(s < 0) return 0;
            if(i == n) return M::H(n,int(s));
            return self(self,i+1,s)-self(self,i+1,s-(hi[i]-lo[i])-1);
        };
        return dfs(dfs,0,rem);
    }
    // Same model, huge sum. Do not allocate a factorial table up to sum.
    static M ranges_large(long long sum, const std::vector<long long> &hi) {
        int n = int(hi.size());
        assert(n < M::mod());
        if(!n) return sum == 0;
        auto dfs = [&](auto &&self, int i, long long s) -> M {
            if(s < 0) return 0;
            if(i == n) {
                // C(s+n-1,n-1), even when s+n-1 exceeds LLONG_MAX.
                M ways = M::ifac(n-1), base = s;
                for (int j = 1; j < n; ++j) ways *= base+j;
                return ways;
            }
            assert(hi[i] >= 0);
            M r = self(self,i+1,s);
            if(s > hi[i]) r -= self(self,i+1,s-hi[i]-1);
            return r;
        };
        return dfs(dfs,0,sum);
    }
    // Coefficients of f(x) in the binomial basis, given f(0),...,f(d).
    static std::vector<M> differences(std::vector<M> y) {
        for (int k = 1; k < int(y.size()); ++k)
            for (int j = int(y.size())-1; j >= k; --j) y[j] -= y[j-1];
        return y;
    }
    // Sum f(i) for 0 <= i < n using samples at 0,...,d.
    static M discrete_sum(std::vector<M> values, long long n) {
        if(n < 0) throw std::invalid_argument("negative upper bound");
        auto a = differences(std::move(values));
        M r = 0;
        for (int j = 0; j < int(a.size()); ++j) r += a[j]*M::choose(n,j+1);
        return r;
    }
    // Words over steps (dx,dy) ending in a prescribed pair of residue classes.
    static M residue_pair(long long n, const std::vector<std::pair<int,int>> &steps,
                          int d, int e, int r, int s) {
        if(n < 0 || d <= 0 || e <= 0 || (M::mod()-1)%d || (M::mod()-1)%e)
            throw std::invalid_argument("residue_pair: unavailable root");
        M g = M::primitive_root(), w = g.pow((M::mod()-1)/d), z = g.pow((M::mod()-1)/e);
        M a = 1, sum = 0;
        for (int i = 0; i < d; ++i, a *= w) {
            M b = 1;
            for (int j = 0; j < e; ++j, b *= z) {
                M t = 0;
                for (auto [x,y] : steps) t += a.pow(x)*b.pow(y);
                sum += t.pow(n)*a.pow(-1LL*r)*b.pow(-1LL*s);
            }
        }
        return sum/d/e;
    }
    static M moment(long long n, int d) {
        assert(n >= 0 && d >= 0 && d < M::mod());
        int power = d;
        d = int(std::min<long long>(n,d));
        std::vector<M> y(d+1); for (int i = 0; i <= d; ++i) y[i] = M(i).pow(power);
        auto c = differences(y);
        M r = 0;
        for (int i = 0; i <= d; ++i) r += c[i]*M::C_large(n,i)*M(2).pow(n-i);
        return r;
    }
    // Sum C(n,k) over k = r (mod d), d | P-1.
    static M residue(long long n, int d, int r) {
        assert(n >= 0 && d > 0 && (M::mod()-1)%d == 0);
        M w = M::primitive_root().pow((M::mod()-1)/d);
        M z = w.pow(-1LL*r), a = 1, b = 1, sum = 0;
        for (int j = 0; j < d; ++j, a *= w, b *= z) sum += b*(1+a).pow(n);
        return sum/d;
    }
    // k positions among n, distance between successive choices at least gap.
    static M spaced(int n, int k, int gap) {
        assert(n >= 0 && k >= 0 && gap >= 1);
        if(!k) return 1;
        long long limit = n-1LL*(gap-1)*(k-1);
        return limit < k ? M(0) : M::C(int(limit),k);
    }
    // Prime modulus. Remove fixed variables before comparing work estimates.
    static M ranges_auto(long long s, const std::vector<int> &lo, const std::vector<int> &hi) {
        if(lo.size() != hi.size()) throw std::invalid_argument("ranges: size mismatch");
        std::vector<long long> caps;
        long long l = 0, h = 0;
        for (auto [low,high] : std::views::zip(lo,hi)) {
            if(low > high) return 0;
            l += low;
            h += high;
            if(low != high) caps.push_back(1LL*high-low);
        }
        if(s < l || s > h) return 0;
        long long d = std::min(s-l,h-s);
        int n = int(caps.size());
        if(d == 0 || n == 1) return 1;
        if(n < M::mod()) {
            auto [small,large] = std::ranges::minmax(caps);
            if(small >= d) return M::C_large(d+n-1,n-1);
            if(small == large) {
                M r = 0;
                long long w = small+1;
                for (int j = 0; j <= d/w; ++j) {
                    long long u = d-j*w+n-1;
                    M t = M::C(n,j)*(u < std::min(2000000,M::mod()) ? M::C(int(u),n-1) : M::C_large(u,n-1));
                    r += j%2 ? -t : t;
                }
                return r;
            }
            if(n < 31 && (1LL<<n) <= d) return ranges_large(d,caps);
        }
        return DP<M>::ranges(s,lo,hi);
    }
    // Raney numbers, with p-ary trees and r ordered roots.
    static M raney(int n, int p, int r = 1) {
        if(n < 0 || p < 1 || r < 1 || 1LL*p*n+r >= M::mod()) throw std::invalid_argument("raney: invalid parameters");
        return M::C(p*n+r,n)*r/(p*n+r);
    }
    // Sum of all subarray sums.
    static M interval_sum(const std::vector<M> &a) {
        M ans = 0;
        for (int i = 0; i < int(a.size()); ++i) ans += a[i]*(i+1)*(int(a.size())-i);
        return ans;
    }
};

// Save one checkpoint per block instead of populating M's full factorial cache.
template <class M = mint> class BlockFactorials {
    int n, block;
    std::vector<M> checkpoint{M(1)};
public:
    explicit BlockFactorials(int n, int block = 1024) : n(n), block(block) {
        if (n < 0 || n >= M::mod() || block <= 0) throw std::invalid_argument("factorial bound");
        M f = 1;
        for (int i = 1; i <= n; ++i) {
            f *= i;
            if (i % block == 0) checkpoint.push_back(f);
        }
    }
    M fac(int x) const {
        if (x < 0 || x > n) throw std::out_of_range("factorial index");
        M f = checkpoint[x / block];
        for (int i = x - x % block + 1; i <= x; ++i) f *= i;
        return f;
    }
    M C(int x, int k) const {
        return k < 0 || k > x ? M(0) : fac(x) / (fac(k) * fac(x-k));
    }
};
} // namespace cp
