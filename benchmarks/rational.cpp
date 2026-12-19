#include "recurrence.hpp"
#include <chrono>
#include <random>
using namespace cp;
int main() {
    std::mt19937 rng(927);
    Poly p(4096), q(4097);
    for (auto &x : p) x = rng();
    for (auto &x : q) x = rng();
    q[0] = 1;
    for (bool inverse : {false,true}) {
        using Clock = std::chrono::steady_clock;
        mint check = 0;
        std::vector<double> times;
        for (int i = 0; i <= 5; ++i) {
            auto start = Clock::now();
            check += inverse ? q.inv(131072).back() : Recurrence<>::coeff(p,q,1000000000000LL+i);
            if(i) times.push_back(std::chrono::duration<double,std::milli>(Clock::now()-start).count());
        }
        std::sort(times.begin(),times.end());
        std::cout << (inverse ? "inverse " : "rational ") << times[2] << " ms checksum " << check << '\n';
    }
}
