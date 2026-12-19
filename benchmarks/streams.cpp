#include "online.hpp"
#include "composition.hpp"
#include <chrono>
#include <random>
#include <string>
using namespace cp;

int main(int argc, char **argv) {
    if(argc != 3) return 1;
    int k = std::stoi(argv[1]);
    if(k < 2 || k > 19) return 1;
    int n = 1<<k;
    std::mt19937 gen(716);
    Poly a(n),b(n); for (auto &x : a) x = gen();
    for (auto &x : b) x = gen();
    b[0] = 0;
    std::string op = argv[2];
    using Clock = std::chrono::steady_clock;
    std::vector<double> ms;
    mint hash = 0;
    for (int i = 0; i < 4; ++i) {
        auto start = Clock::now();
        Poly r;
        if(op == "compose") r = Composition<>::compose(a,b,n);
        else if(op == "project") r = Composition<>::project(a,b,n);
        else if(op == "online") {
            Online<> z;
            for (int j = 0; j < n; ++j) r.push_back(z.push(a[j],b[j]));
        } else return 2;
        if(i) ms.push_back(std::chrono::duration<double,std::milli>(Clock::now()-start).count());
        for (auto x : r) hash = hash*197+x;
    }
    std::sort(ms.begin(),ms.end());
    std::cout << op << " median_ms=" << ms[1] << " checksum=" << hash << '\n';
}
