#include "fps.hpp"
#include <chrono>
#include <string>
using namespace cp;

// Consecutive Fibonacci polynomials, F[i+1] = x*F[i]+F[i-1].
// Build directly with binomial coefficients to keep setup linear.
Poly fibonacci(int n) {
    Poly a(n);
    for (int i = 0; 2*i < n; ++i) a[n-1-2*i] = mint::C(n-1-i,i);
    return a;
}
int main(int argc, char **argv) {
    if(argc != 2) return 1;
    int n = std::stoi(argv[1]);
    if(n < 2 || n > 1000000) return 1;
    mint::reserve(n);
    Poly a = fibonacci(n+1), b = fibonacci(n);
    using Clock = std::chrono::steady_clock;
    for (int ext : {0,1}) {
        std::vector<double> times;
        for (int i = 0; i < 4; ++i) {
            auto start = Clock::now();
            Poly g,x,y;
            if(ext) std::tie(g,x,y) = a.xgcd(b);
            else g = a.gcd(b);
            auto ms = std::chrono::duration<double,std::milli>(Clock::now()-start).count();
            if(g != Poly{1}) return 2;
            if(ext) {
                Poly t = x*a+y*b; t.trim();
                if(t != g) return 3;
            }
            if(i) times.push_back(ms);
        }
        std::sort(times.begin(),times.end());
        std::cout << n << (ext ? " xgcd " : " gcd ") << times[1] << " ms\n";
    }
}
