#include "../../../include/comb/composition.hpp"
#include "../../../include/comb/evaluation.hpp"
#include "../../../include/comb/online.hpp"
#include "../../../include/comb/series.hpp"
#include <random>

using namespace cp;
int main() {
    std::mt19937 rng(127);
    using C = Composition<>;
    for (int n : {1,2,3,4,5,7,13,16,31,48,75,129}) {
        Poly f(n), g(n), x(n);
        for (int i = 0; i < n; ++i) f[i] = rng(), g[i] = rng(), x[i] = i+3;
        Evaluation<> e(x);
        assert(e.interpolate(e.eval(f)) == f);
        Poly y = Evaluation<>::geometric(f,2,5,n);
        mint t = 2;
        for (int i = 0; i < n; ++i, t *= 5) {
            mint z = 0;
            for (int j = n-1; j >= 0; --j) z = z*t + f[j];
            assert(y[i] == z);
        }
        Online<> online;
        Poly prod = f*g;
        for (int i = 0; i < n; ++i) assert(online.push(f[i],g[i]) == prod[i]);
        g[0] = 0;
        assert(Online<>::cdq(f,g) == (f*(Poly{1}-g).inv(n)).pre(n));
        Poly a{1}, r(n), p(n);
        for (int i = 0; i < n; ++i) {
            r = r + a*f[i];
            p[i] = (a*f)[n-1];
            a = (a*g).pre(n);
        }
        assert(C::project(f,g,n) == p);
        assert(C::compose(f,g,n) == r);
        if (n > 1) assert(C::compose(g,C::revert(g,n),n) == Poly({0,1}).pre(n));
    }
}
