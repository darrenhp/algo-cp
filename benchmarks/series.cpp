#include "fps.hpp"
#include "sets.hpp"
#include <chrono>
#include <random>
#include <string>
using namespace comb;

int main(int argc, char **argv) {
    if(argc != 3) return 1;
    int k = std::stoi(argv[1]);
    if(k < 4 || k > 21) return 1;
    int n = 1<<k;
    std::string op = argv[2];
    std::mt19937 gen(197);
    Poly a(n), b(n); for (auto &x : a) x = gen();
    for (auto &x : b) x = gen();
    if(op == "sparse-exp" || op == "sparse-sqrt") {
        a.assign(n,0);
        a[1] = 1; a[9] = 3; a[n/2] = 4;
    }
    a[0] = op == "exp" || op == "sparse-exp" || op == "set-exp" ? 0 : 1;
    auto run = [&]() -> Poly {
        if(op == "mul") return a*b;
        if(op == "exp" || op == "sparse-exp") return a.exp(n);
        if(op == "sqrt" || op == "sparse-sqrt") return a.sqrt(n).value();
        if(op == "set-exp") return Sets<>::exp(a);
        if(op == "set-log") return Sets<>::log(a);
        if(op == "subset") return Sets<>::subset(a,b);
        throw std::invalid_argument("unknown operation");
    };
    using Clock = std::chrono::steady_clock;
    std::vector<double> times;
    mint checksum = 0;
    for (int i = 0; i < 6; ++i) {
        auto start = Clock::now();
        auto result = run();
        auto elapsed = std::chrono::duration<double,std::milli>(Clock::now()-start);
        if(i) times.push_back(elapsed.count());
        mint hash = 0;
        for (auto x : result) hash = hash*197+x;
        if(i && checksum != hash) return 2;
        checksum = hash;
    }
    std::sort(times.begin(),times.end());
    std::cout << op << " n=" << n << " median_ms=" << times[2] << " checksum=" << checksum << '\n';
}
