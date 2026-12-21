#include "offline.hpp"
#include <cassert>
#include <random>
#include <iostream>

int main() {
    std::mt19937 gen(8821);
    auto rnd = [&](int n){ return int(gen()%n); };
    for (int trial=0;trial<1000;++trial) {
        int q=1+rnd(25), W=1+rnd(25), n=rnd(22);
        cp::TimeSegmentTree<std::pair<int,int>> timeline(q);
        cp::RollbackKnapsack<int> state(W);
        std::vector<std::vector<int>> dp(q,std::vector<int>(W+1));
        for (int i=0;i<n;++i) {
            int l=rnd(q),r=l+rnd(q-l+1),w=1+rnd(W+3),v=rnd(25)-6;
            timeline.add(l,r,{w,v});
            for (int t=l;t<r;++t)
                for (int j=W;j>=w;--j)
                    dp[t][j]=std::max(dp[t][j],dp[t][j-w]+v);
        }
        int calls=0;
        timeline.run(state,[](auto &s,auto item){s.once(item.first,item.second);},
            [&](const auto &s,int t){
                for (int j=0;j<=W;++j) assert(s[j]==dp[t][j]);
                ++calls;
            });
        assert(calls==q);
        for (int j=0;j<=W;++j) assert(state[j]==0);
    }
    std::cout<<"1000 time segment tree rounds passed\n";
}
