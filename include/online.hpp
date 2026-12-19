#pragma once
#include "fps.hpp"

namespace cp {
template <class M = mint> struct Online {
    using F = FPS<M>;
    using Kernel = typename NTT<M>::Kernel;
    F a, b, c;
    std::vector<Kernel> left, right;
private:
    static void add(F &out, int end, const F &stream, int h, const Kernel &kernel) {
        auto z = kernel(F(stream.end()-h,stream.end()));
        if(out.size() < end+z.size()) out.resize(end+z.size());
        for (int j = 0; j < int(z.size()); ++j) out[end+j] += z[j];
    }
public:
    // Partition known lags into [h,2h). Flush one input block every h steps.
    class Fixed {
        F input, output, weights;
        std::vector<Kernel> blocks;
    public:
        explicit Fixed(F w) : weights(std::move(w)) {}
        M push(M x) {
            input.push_back(x);
            int end = input.len();
            for (int h = 1, j = 0; h < weights.len() && end%h == 0; h *= 2, ++j) {
                if(j == int(blocks.size()))
                    blocks.emplace_back(F(weights.begin()+h,weights.begin()+std::min(2*h,weights.len())),h);
                add(output,end,input,h,blocks[j]);
            }
            return output.at_or_zero(end-1)+x*weights.at_or_zero(0);
        }
        void reset() { input.clear(); output.clear(); }
    };
    // Return coefficient i immediately after receiving a[i], b[i].
    M push(M x, M y) {
        int i = a.len();
        a.push_back(x); b.push_back(y);
        c.resize(2*i+1);
        c[i] += x*b[0];
        if(i) c[i] += a[0]*y;
        int end = i+1;
        for (int h = 1, j = 0; h <= end/2 && end%h == 0; h *= 2, ++j) {
            if(end == 2*h) {
                left.emplace_back(F(a.begin()+h,a.end()),h);
                right.emplace_back(F(b.begin()+h,b.end()),h);
            }
            add(c,end,b,h,left[j]);
            if(end != 2*h) add(c,end,a,h,right[j]);
        }
        return c[i];
    }
    // f[i] = seed[i] + sum_{j<i} f[j]*kernel[i-j]
    static F cdq(F seed, const F &kernel) {
        auto solve = [&](auto &&self, int l, int r) -> void {
            if(r-l <= 1) return;
            int m = (l+r)/2;
            self(self,l,m);
            F z = F(seed.begin()+l,seed.begin()+m)*kernel.pre(r-l);
            for (int i = m; i < r; ++i) seed[i] += z[i-l];
            self(self,m,r);
        };
        solve(solve,0,seed.len());
        return seed;
    }
};
} // namespace cp
