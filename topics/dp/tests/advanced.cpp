#include "monge_k_edges.hpp"
#include "monge_partition.hpp"
#include "monge_check.hpp"
#include "threshold_allocation.hpp"
#include "weight_knapsack.hpp"
#include "segment_gains.hpp"
#include "monotone_minima.hpp"
#include "knapsack.hpp"
#include "unimodal.hpp"
#include <climits>
#include <iostream>
#include <random>
using namespace std;
using ll = long long;
using V = vector<ll>;
const ll inf = 1LL << 58;

int main() {
    // At penalty -7 every path ties, including counts skipped by both tie breakers.
    for (int k=1;k<=50;++k) {
        vector<int> cuts;
        auto flat=[](int l,int r){return 7LL+(r-l)*3;};
        assert(cp::monge_k_edges(50,k,flat,-7,-7,&cuts)==150+7*k);
        assert(cuts.front()==0 && cuts.back()==50 && int(cuts.size())==k+1);
        for(int i=0;i<k;++i) assert(cuts[i]<cuts[i+1]);
    }
    mt19937 gen(62026);
    auto rnd = [&](int n) { return int(gen()%n); };
    assert(cp::monge_violation(3, [](int j,int i){return i*j;}).first == 0);
    assert(cp::minplus<int>({}, {1}).empty());
    assert(cp::argmin_unimodal(LLONG_MIN, LLONG_MAX, [](ll x){return x;}) == LLONG_MIN);
    auto [value,price]=cp::aliens_search(0,LLONG_MIN,LLONG_MAX,[](ll p){
        return make_pair(min(0LL,p), int(p<0));
    });
    assert(value==0 && price==0);
    auto huge=cp::allocate_threshold({1000000000,1000000000},1700000000LL,
                                    [](int,int t){return t;});
    assert(huge==vector<int>({850000000,850000000}));
    for(int rep=0; rep<1200; ++rep) {
        int n=1+rnd(29);
        // Random Monge matrices from arbitrary nonnegative mixed differences.
        vector<V> w(n+1,V(n+1));
        for(int j=0;j<=n;++j) w[j][0]=rnd(20),w[0][j]=rnd(20);
        for(int j=1;j<=n;++j) for(int i=1;i<=n;++i)
            w[j][i]=w[j-1][i]+w[j][i-1]-w[j-1][i-1]-rnd(4);
        auto cost=[&](int j,int i){
            assert(0<=j && j<i && i<=n);
            return rep%4 ? w[j][i] : 0LL;
        };
        assert(cp::monge_violation(n,cost).first == -1);
        int next=1;
        V f(n+1);
        auto eval=[&](int j,int i){assert(j<next);return f[j]+cost(j,i);};
        cp::larsch(n,eval,[&](int i,int j){
            assert(i==next);
            int best=0;
            for(int x=1;x<i;++x) if(eval(x,i)<eval(best,i)) best=x;
            assert(j==best);
            f[i]=eval(j,i);
            ++next;
        });
        vector<int> parent;
        assert(cp::larsch_dp<ll>(n,cost,&parent)==f);
        for(int i=1;i<=n;++i) assert(f[parent[i]]+cost(parent[i],i)==f[i]);
        V dp(n+1,inf);
        dp[0]=0;
        for(int k=1;k<=n;++k) {
            V tmp(n+1,inf);
            for(int i=k;i<=n;++i) for(int j=k-1;j<i;++j)
                tmp[i]=min(tmp[i],dp[j]+cost(j,i));
            dp.swap(tmp);
            vector<int> cuts;
            assert(cp::monge_partition<ll>(n,k,cost,&cuts)==dp[n]);
            assert(cuts.front()==0 && cuts.back()==n && int(cuts.size())==k+1);
            ll sum=0;
            for(int i=0;i<k;++i) sum+=cost(cuts[i],cuts[i+1]);
            assert(sum==dp[n]);
            if(k==1 || k==n || rnd(5)==0) {
                assert(cp::monge_k_edges(n,k,cost,-100000,100000)==dp[n]);
                cuts.clear();
                assert(cp::monge_k_edges(n,k,cost,-100000,100000,&cuts)==dp[n]);
                assert(int(cuts.size())==k+1 && cuts.front()==0 && cuts.back()==n);
                sum=0;
                for(int i=0;i<k;++i) {
                    assert(cuts[i]<cuts[i+1]);
                    sum+=cost(cuts[i],cuts[i+1]);
                }
                assert(sum==dp[n]);
            }
        }
        V a(n),b(1+rnd(30));
        for(ll &x:a) x=rnd(40)-20;
        for(ll &x:b) x=rnd(7)-3;
        sort(b.begin(),b.end());
        partial_sum(b.begin(),b.end(),b.begin());
        vector<int> arg;
        auto c=cp::minplus(a,b,&arg);
        for(int k=0;k<int(c.size());++k) {
            pair<ll,int> best{inf,-1};
            for(int i=0;i<n;++i) if(0<=k-i && k-i<int(b.size()))
                best=min(best,make_pair(a[i]+b[k-i],i));
            assert(best==make_pair(c[k],arg[k]));
        }
        for(auto &x:a)x=-x;
        for(auto &x:b)x=-x;
        for(auto &x:c)x=-x;
        assert(cp::maxplus(a,b)==c);
        auto gains=cp::segment_gains(a);
        V end(n+1,-inf),best(n+1);
        for(auto x:a) for(int k=n;k>0;--k){
            end[k]=max(end[k],best[k-1])+x;
            best[k]=max(best[k],end[k]);
        }
        assert(gains==best);
        cp::Knapsack<ll> bag(n),exact(n,-inf);
        vector<pair<int,ll>> items;
        V slow(n+1,-inf);
        slow[0]=0;
        for(ll v:a) {
            int weight=1+rnd(n+2),count=rnd(6);
            items.emplace_back(weight,v);
            bag.once(weight,v);
            exact.bounded(weight,v,count);
            V old=slow;
            for(int i=0;i<=n;++i) if(old[i]!=-inf)
                for(int j=1;j<=count && i+j*weight<=n;++j)
                    slow[i+j*weight]=max(slow[i+j*weight],old[i]+j*v);
            assert(slow==exact.f);
        }
        assert(cp::weight_knapsack(n,items)==bag.f);
        exact.group({{1,7},{2,9}});
        for(int i=n;i>=1;--i) for(int j=1;j<=2 && j<=i;++j)
            if(slow[i-j]!=-inf)slow[i]=max(slow[i],slow[i-j]+(j==1?7:9));
        assert(slow==exact.f);
        vector<int> cap(n);
        V all;
        auto marginal=[&](int i,int t){return a[i]+t/3;};
        for(int i=0;i<n;++i){
            cap[i]=rnd(10);
            for(int t=1;t<=cap[i];++t)all.push_back(marginal(i,t));
        }
        sort(all.begin(),all.end());
        int k=rnd(all.size()+1);
        auto x=cp::allocate_threshold(cap,k,marginal);
        ll v=0;
        for(int i=0;i<n;++i){
            assert(0<=x[i] && x[i]<=cap[i]);
            for(int t=1;t<=x[i];++t)v+=marginal(i,t);
        }
        assert(accumulate(x.begin(),x.end(),0)==k && v==accumulate(all.begin(),all.begin()+k,0LL));
    }
    int calls=0;
    cp::larsch(200000,[&](int j,int i){++calls;return 1LL*(i-j)*(i-j);},
               [](int i,int j){assert(j==i-1);});
    assert(calls<200000*20);
    cout<<"1200 advanced rounds passed, "<<calls<<" LARSCH queries for 200000 rows\n";
}
