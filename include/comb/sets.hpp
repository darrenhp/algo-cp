#pragma once
#include <cassert>
#include <vector>
#include <bit>
#include "modint.hpp"
#include <stdexcept>
#include <limits>
#include <utility>

// 子集变换与位运算卷积
namespace cp {
template <class M = mint> struct Sets {
    using V = std::vector<M>;
    using Layers = std::vector<V>;
    enum Op { OR, AND, XOR };

    // 按掩码 0,1,... 依次输入，容量 n 可以不是 2 的幂。每位只保留当前块的左半段。
    template <bool Inverse = false> class OnlineSubset {
        V cache;
        std::size_t pos = 0;

      public:
        explicit OnlineSubset(std::size_t n) : cache(n) {}
        M push(M x) {
            assert(pos < cache.size());
            for (std::size_t h = 1; h < cache.size(); h *= 2) {
                auto j = h + (pos & (h - 1));
                if (pos & h) {
                    if constexpr (Inverse)
                        x -= cache[j];
                    else
                        x += cache[j];
                } else if (j < cache.size())
                    cache[j] = x;
            }
            ++pos;
            return x;
        }
    };
    using OnlineZeta = OnlineSubset<>;
    using OnlineMobius = OnlineSubset<true>;
    struct OnlineOr {
        OnlineZeta a, b;
        OnlineMobius inv;
        explicit OnlineOr(std::size_t n) : a(n), b(n), inv(n) {}
        M push(M x, M y) { return inv.push(a.push(x) * b.push(y)); }
    };

    static int bits(std::size_t n) {
        if(!std::has_single_bit(n) || n > (1u<<30))
            throw std::invalid_argument("Sets: expected 2^k entries, 0 <= k <= 30");
        return std::countr_zero(n);
    }
    template <class T> static void sums(std::vector<T> &a, bool upper, bool inverse) {
        bits(a.size());
        int n = int(a.size());
        for (int h = 1; h < n; h *= 2) {
            for (int l = 0; l < n; l += 2*h) {
                T *src = a.data()+l+(upper ? h : 0);
                T *dst = a.data()+l+(upper ? 0 : h);
                if(inverse) {
                    for (int j = 0; j < h; ++j) dst[j] -= src[j];
                } else {
                    for (int j = 0; j < h; ++j) dst[j] += src[j];
                }
            }
        }
    }
    static void subset_zeta(V &a) { sums(a,false,false); }
    static void subset_mobius(V &a) { sums(a,false,true); }
    static void superset_zeta(V &a) { sums(a,true,false); }
    static void superset_mobius(V &a) { sums(a,true,true); }

    static void transform(V &a, Op op = OR, bool inverse = false) {
        if(op != XOR) return sums(a,op==AND,inverse);
        bits(a.size());
        int n = int(a.size());
        for (int h = 1; h < n; h *= 2) {
            for (int l = 0; l < n; l += 2*h) {
                for (int i = l; i < l+h; ++i) {
                    M x = a[i], y = a[i+h];
                    a[i] = x+y;
                    a[i+h] = x-y;
                }
            }
        }
        if(inverse) {
            M scale = M(n).inv();
            for (M &x : a) x *= scale;
        }
    }
    // 两个等长的 2^n 数组的异或卷积，允许 2 不可逆。只用加减乘，O(3^n)。
    static V xor_no_division(V a,V b) {
        assert(!a.empty() && a.size()==b.size() && std::has_single_bit(a.size()));
        auto rec=[&](auto&&self,int l,int n)->void{
            if(n==1){ a[l]*=b[l];return; }
            int m=n/2;
            V x(m),y(m);
            for(int i=0;i<m;++i){
                x[i]=a[l+i]+a[l+m+i];
                y[i]=b[l+i]+b[l+m+i];
            }
            self(self,l,m); self(self,l+m,m);
            for(int i=0;i<m;++i){
                a[l+i]+=a[l+m+i];
                a[l+m+i]=x[i]; b[l+m+i]=y[i];
            }
            self(self,l+m,m);
            for(int i=0;i<m;++i) a[l+m+i]-=a[l+i];
        };
        rec(rec,0,a.size());
        return a;
    }
    static V convolve(V a, V b, Op op) {
        if(a.size() != b.size()) throw std::invalid_argument("Sets: size mismatch");
        transform(a,op); transform(b,op);
        for (auto &&[x,y] : std::views::zip(a,b)) x *= y;
        transform(a,op,true);
        return a;
    }
    static V selections(std::vector<long long> freq, Op op = OR) {
        if(op == XOR) throw std::invalid_argument("selections: use OR or AND");
        long long total = 0;
        for (auto count : freq) {
            if(count < 0 || count > std::numeric_limits<long long>::max()-total)
                throw std::invalid_argument("Sets: invalid frequencies");
            total += count;
        }
        sums(freq,op==AND,false);
        V r(freq.size());
        for (int i = 0; i < int(r.size()); ++i) r[i] = M(2).pow(freq[i])-1;
        transform(r,op,true);
        return r;
    }
    static Layers ranked_zeta(const V &a) {
        int k = bits(a.size()), n = int(a.size());
        Layers r(k+1); for (auto &row : r) row.resize(n);
        for (int i = 0; i < n; ++i) r[std::popcount(unsigned(i))][i] = a[i];
        for (auto &row : r) subset_zeta(row);
        return r;
    }
    class Workspace {
        friend struct Sets;
        std::vector<std::size_t> off;
        V x,y;
    public:
        void clear() { *this = Workspace{}; }
    };
    static V subset(const V &a, const V &b, Workspace &work) {
        if(a.size() != b.size()) throw std::invalid_argument("Sets: size mismatch");
        int k = bits(a.size()), n = int(a.size());
        auto &off = work.off;
        if(int(off.size()) != n+1) {
            off.resize(n+1);
            for (int s = 0; s < n; ++s) off[s+1] = off[s]+1+std::popcount(unsigned(s));
        }
        V &x = work.x, &y = work.y;
        x.assign(off[n],0); y.assign(off[n],0);
        for (int s = 0; s < n; ++s) {
            x[off[s+1]-1] = a[s];
            y[off[s+1]-1] = b[s];
        }
        for (int h = 1; h < n; h *= 2) {
            for (int l = 0; l < n; l += 2*h) {
                for (int s = l; s < l+h; ++s) {
                    auto i = off[s+h];
                    for (auto j = off[s]; j < off[s+1]; ++i, ++j) {
                        x[i] += x[j];
                        y[i] += y[j];
                    }
                }
            }
        }
        for (int s = 0; s < n; ++s) {
            int m = std::popcount(unsigned(s));
            M *u = x.data()+off[s], *v = y.data()+off[s];
            for (int i = 0; i <= std::min(m,k-m); ++i) {
                M sum = 0;
                for (int j = i; j <= m; ++j) sum += u[j]*v[m+i-j];
                u[i] = sum;
            }
        }
        for (int h = 1; h < n; h *= 2) {
            for (int l = 0; l < n; l += 2*h) {
                for (int s = l; s < l+h; ++s) {
                    int m = std::popcount(unsigned(s));
                    M *dst = x.data()+off[s+h], *src = x.data()+off[s]+1;
                    for (int i = 0; i < std::min(m,k-m); ++i) dst[i] -= src[i];
                }
            }
        }
        V ans(n); for (int s = 0; s < n; ++s) ans[s] = x[off[s]];
        return ans;
    }
    static V subset(const V &a, const V &b) {
        Workspace work;
        return subset(a,b,work);
    }
    static V subset_compact(const V &a, const V &b) { return subset(a,b); }
    static V exp(const V &a) {
        bits(a.size());
        if(a[0] != 0) throw std::invalid_argument("Sets::exp needs a[0]=0");
        V r{1};
        for (int h = 1; h < int(a.size()); h *= 2) {
            V b = subset(r,V(a.begin()+h,a.begin()+2*h));
            r.insert(r.end(),b.begin(),b.end());
        }
        return r;
    }
    static V log(const V &a) {
        bits(a.size());
        if(a[0] != 1) throw std::invalid_argument("Sets::log needs a[0]=1");
        V r{0}, inv{1};
        for (int h = 1; h < int(a.size()); h *= 2) {
            V b = subset(inv,V(a.begin()+h,a.begin()+2*h));
            r.insert(r.end(),b.begin(),b.end());
            if(2*h == int(a.size())) break;
            V t = subset(inv,b); for (M x : t) inv.push_back(-x);
        }
        return r;
    }
    static V from_derivatives(const V &a, const V &d) {
        int k = bits(a.size());
        if(int(d.size()) <= k) throw std::invalid_argument("Sets: missing derivatives");
        Layers r(k+1); for (int j = 0; j <= k; ++j) r[j] = {d[j]};
        for (int h = 1; h < int(a.size()); h *= 2, --k) {
            V b(a.begin()+h,a.begin()+2*h);
            for (int j = 0; j < k; ++j) {
                V high = subset(r[j+1],b);
                r[j].insert(r[j].end(),high.begin(),high.end());
            }
            r.pop_back();
        }
        return std::move(r[0]);
    }
    static V inv(const V &a) {
        V d(bits(a.size())+1); d[0] = a[0].inv();
        for (int j = 1; j < int(d.size()); ++j) d[j] = -j*d[0]*d[j-1];
        return from_derivatives(a,d);
    }
    static V pow(const V &a, long long m) {
        if(m < 0) throw std::invalid_argument("Sets::pow needs a nonnegative exponent");
        V d(bits(a.size())+1);
        M falling = 1;
        for (int j = 0; j < int(d.size()) && j <= m; ++j) {
            d[j] = falling*a[0].pow(m-j);
            falling *= m-j;
        }
        return from_derivatives(a,d);
    }
    static V compose(const V &f, const V &a) {
        int k = bits(a.size());
        V d(k+1);
        for (M c : f | std::views::reverse) {
            for (int j = k; j; --j) d[j] = a[0]*d[j]+j*d[j-1];
            d[0] = a[0]*d[0]+c;
        }
        return from_derivatives(a,d);
    }
private:
    static V derivative_weights(const V &a, V w) {
        Layers weights(1); weights[0] = std::move(w);
        for (int h = int(a.size())/2; h; h /= 2) {
            V b(a.begin()+h,a.begin()+2*h);
            Layers next(weights.size()+1,V(h));
            for (int j = 0; j < int(weights.size()); ++j) {
                const V &v = weights[j];
                V z = subset(V(v.rbegin(),v.rbegin()+h),b);
                for (int i = 0; i < h; ++i) {
                    next[j][i] += v[i];
                    next[j+1][i] += z[h-1-i];
                }
            }
            weights.swap(next);
        }
        V r; r.reserve(weights.size()); for (auto &row : weights) r.push_back(row[0]);
        return r;
    }
public:
    static V partitions(const V &a) {
        bits(a.size());
        if(a[0] != 0) throw std::invalid_argument("partitions: blocks must be nonempty");
        V w(a.size()); w.back() = 1;
        return derivative_weights(a,std::move(w));
    }
    static V project(const V &a, const V &w, int m) {
        int k = bits(a.size());
        if(w.size()!=a.size() || m < 0) throw std::invalid_argument("Sets::project: invalid size");
        if(!m) return {};
        V weights = derivative_weights(a,w);
        V d(k+1), r(m); d[0] = 1;
        for (M &x : r) {
            for (int j = 0; j <= k; ++j) x += d[j]*weights[j];
            for (int j = k; j; --j) d[j] = a[0]*d[j]+j*d[j-1];
            d[0] *= a[0];
        }
        return r;
    }
};

template <class M = mint> class SetFPS {
    using S = Sets<M>;
    using V = std::vector<M>;
    V a;
    static std::size_t length(int k) {
        if(k < 0 || k > 30) throw std::invalid_argument("SetFPS: dimension out of range");
        return std::size_t(1)<<k;
    }
    explicit SetFPS(V data) : a(std::move(data)) { S::bits(a.size()); }
    void check(const SetFPS &b) const {
        if(size() != b.size()) throw std::invalid_argument("SetFPS: dimension mismatch");
    }
public:
    using Workspace = typename S::Workspace;
    SetFPS multiply(const SetFPS &b, Workspace &work) const { return from_coeffs(S::subset(a,b.a,work)); }
    explicit SetFPS(int k = 0) : a(length(k)) {}
    static SetFPS from_coeffs(V data) { return SetFPS(std::move(data)); }
    static SetFPS one(int k) { SetFPS f(k); f[0] = 1; return f; }
    int bits() const { return S::bits(a.size()); }
    int size() const { return int(a.size()); }
    M &operator[](int mask) { return a[mask]; }
    const M &operator[](int mask) const { return a[mask]; }
    auto begin() { return a.begin(); }
    auto end() { return a.end(); }
    auto begin() const { return a.begin(); }
    auto end() const { return a.end(); }
    const V &coeffs() const & { return a; }
    V coeffs() && { return std::move(a); }
    friend bool operator==(const SetFPS &x, const SetFPS &y) { return x.a == y.a; }
    friend bool operator!=(const SetFPS &x, const SetFPS &y) { return !(x == y); }
    SetFPS &operator+=(const SetFPS &b) {
        check(b);
        for (int i = 0; i < size(); ++i) a[i] += b[i];
        return *this;
    }
    SetFPS &operator-=(const SetFPS &b) {
        check(b);
        for (int i = 0; i < size(); ++i) a[i] -= b[i];
        return *this;
    }
    friend SetFPS operator+(SetFPS x, const SetFPS &y) { x += y; return x; }
    friend SetFPS operator-(SetFPS x, const SetFPS &y) { x -= y; return x; }
    friend SetFPS operator*(const SetFPS &x, const SetFPS &y) {
        return from_coeffs(S::subset_compact(x.a,y.a));
    }
    friend SetFPS operator*(SetFPS x, M c) { for (M &v : x) v *= c; return x; }
    friend SetFPS operator*(M c, SetFPS x) { return std::move(x)*c; }
    SetFPS &operator*=(const SetFPS &b) { return *this = *this*b; }
    SetFPS inv() const { return from_coeffs(S::inv(a)); }
    SetFPS exp() const { return from_coeffs(S::exp(a)); }
    SetFPS log() const { return from_coeffs(S::log(a)); }
    SetFPS pow(long long m) const { return from_coeffs(S::pow(a,m)); }
    SetFPS compose(const V &f) const { return from_coeffs(S::compose(f,a)); }
    V project(const V &weights, int m) const { return S::project(a,weights,m); }
    V partitions() const { return S::partitions(a); }
};
}
