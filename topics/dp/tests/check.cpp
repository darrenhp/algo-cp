#include "aliens.hpp"
#include "allocation.hpp"
#include "convex_convolution.hpp"
#include "knapsack.hpp"
#include "knuth.hpp"
#include "lis.hpp"
#include "monotone_minima.hpp"
#include "online_monge.hpp"
#include "partition.hpp"
#include "smawk.hpp"
#include "unimodal.hpp"
#include <iostream>
#include <random>
using namespace std;

int main() {
    mt19937 gen(23017);
    auto rnd = [&](int n) { return int(gen() % n); };
    for (int test = 0; test < 1000; ++test) {
        int n = rnd(24) + 1, m = rnd(24) + 1;
        vector<int> a(n), b(m);
        for (int &x : a) x = rnd(100) - 50;
        for (int &x : b) x = rnd(100) - 50;
        auto cost = [&](int i, int j) { return a[i] + b[j] + (i-j)*(i-j); };
        vector<int> best(n);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j)
                if (cost(i,j) < cost(i,best[i])) best[i] = j;
        assert(cp::monotone_minima(n,m,cost) == best);
        assert(cp::smawk(n,m,cost) == best);
        auto w = [&](int j, int i) { return a[j] + (i-j)*(i-j); };
        vector<int> dp(n+1, 1000000);
        dp[0] = 0;
        for (int i = 1; i <= n; ++i)
            for (int j = 0; j < i; ++j) dp[i] = min(dp[i], dp[j]+w(j,i));
        assert(cp::monge_dp<int>(n,w) == dp);

        for (bool strict : {false,true}) {
            auto ids = cp::lis_indices(a,strict);
            vector<int> len(n,1);
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < i; ++j)
                    if (a[j]+strict <= a[i]) len[i] = max(len[i],len[j]+1);
            assert(int(ids.size()) == *max_element(len.begin(),len.end()));
            for (int i = 1; i < int(ids.size()); ++i)
                assert(ids[i-1] < ids[i] && a[ids[i-1]]+strict <= a[ids[i]]);
        }
        cp::Knapsack<int> bag(n);
        vector<int> f(n+1);
        for (int i = 0; i < m; ++i) {
            int t = rnd(4), wt = rnd(30)+1, v = b[i], cnt = rnd(8);
            if (!t) bag.once(wt,v), cnt=1;
            if (t==1) bag.unlimited(wt,v), cnt=n;
            if (t==2) bag.bounded(wt,v,cnt);
            if (t==3) bag.group({{wt,v},{1,2}}), cnt=1;
            auto old = f;
            for (int j = 1; j <= n; ++j) {
                if (t==3) f[j] = max(f[j],old[j-1]+2);
                for (int k = 1; k <= cnt && k*wt <= j; ++k)
                    f[j] = max(f[j],old[j-k*wt]+k*v);
            }
            assert(f == bag.f);
        }
        vector<int> s(n+1);
        for (int i = 0; i < n; ++i) s[i+1] = s[i]+rnd(5);
        auto sum = [&](int l,int r){ return s[r+1]-s[l]; };
        cp::Knuth<int> kn(n,sum);
        vector<vector<int>> slow(n,vector<int>(n));
        for (int d = 1; d < n; ++d) for (int l = 0,r = d; r < n; ++l,++r) {
            slow[l][r] = 100000;
            for (int k = l; k < r; ++k)
                slow[l][r] = min(slow[l][r],slow[l][k]+slow[k+1][r]+sum(l,r));
        }
        assert(kn.dp == slow);

        sort(a.begin(),a.end());
        sort(b.begin(),b.end());
        a.insert(a.begin(),0);
        b.insert(b.begin(),0);
        partial_sum(a.begin(),a.end(),a.begin());
        partial_sum(b.begin(),b.end(),b.begin());
        vector<int> c(n+m+1,100000);
        for (int i = 0; i <= n; ++i)
            for (int j = 0; j <= m; ++j) c[i+j] = min(c[i+j],a[i]+b[j]);
        assert(cp::convex_minplus(a,b)==c);
        int k = rnd(n+m+1);
        auto alloc = cp::allocate_convex<int>({n,m},k,[&](int i,int t){
            auto &v = i ? b : a;
            return v[t]-v[t-1];
        });
        assert(alloc.first==c[k] && alloc.second[0]+alloc.second[1]==k);
        auto solve = [&](long long p){
            pair<long long,int> opt{0,0};
            for (int i = 1; i <= n+m; ++i) opt = min(opt,make_pair(c[i]+p*i,i));
            return opt;
        };
        assert(cp::aliens(k,-60,60,solve)==c[k]);
        assert(cp::argmin_unimodal(0,n+m,[&](int x){return c[x];})==
               min_element(c.begin(),c.end())-c.begin());

        vector<int> val(1<<rnd(9));
        for (int &x : val) x = rnd(100)-50;
        auto ref = val;
        ref[0] = 0;
        for (int mask = 1; mask < int(val.size()); ++mask)
            for (int t = mask; t; t = (t-1)&mask)
                ref[mask] = min(ref[mask],val[t]+ref[mask^t]);
        assert(cp::partition_min(val)==ref);
    }
    cout << "1000 randomized rounds passed\n";
}
