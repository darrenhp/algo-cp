#include "recurrence.hpp"
using namespace comb;

int main() {
    long long n;
    int k;
    std::cin >> n >> k;
    Poly run(k+1,1); run[0] = 0;
    Poly top = Poly{1}+run, bottom = Poly{1}-run*run;
    top *= top;
    Poly common = top.gcd(bottom);
    auto p = top.divmod(common).first, q = bottom.divmod(common).first;
    std::cout << Recurrence<>::coeff(p,q,n) << '\n';
}
