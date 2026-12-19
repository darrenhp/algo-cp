#include "rollback_knapsack.hpp"
#include <cassert>
#include <iostream>
#include <random>

int main() {
    std::mt19937 gen(17534);
    for (int trial = 0; trial < 1000; ++trial) {
        const int w = 1 + gen()%24;
        cp::RollbackKnapsack<int> a(w,-1000000);
        cp::Knapsack<int> ref(w,-1000000);
        std::vector<cp::Knapsack<int>> history;
        for (int q = 0; q < 80; ++q) {
            int x = 1+gen()%w, v = int(gen()%23)-11, k = gen()%8;
            switch (gen()%7) {
                case 0: a.unlimited(x,v); ref.unlimited(x,v); break;
                case 1: a.once(x,v); ref.once(x,v); break;
                case 2: a.bounded(x,v,k); ref.bounded(x,v,k); break;
                case 3:
                    a.group({{x,v},{1,2}});
                    ref.group({{x,v},{1,2}});
                    break;
                case 4:
                case 5:
                    assert(a.snapshot() == int(history.size()));
                    history.push_back(ref);
                    break;
                default:
                    if (!history.empty()) {
                        int id = gen()%history.size();
                        a.rollback(id);
                        ref = history[id];
                        history.erase(history.begin()+id,history.end());
                    }
            }
            for (int c=0;c<=w;++c) {
                assert(a.reachable(c)==ref.reachable(c));
                assert(a[c]==ref.f[c]);
            }
        }
    }
    std::cout<<"1000 nested rollback rounds passed\n";
}
