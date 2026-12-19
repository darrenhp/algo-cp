#include "isotonic.hpp"
#include "isotonic_l1.hpp"
#include "squared_distance.hpp"
#include "weighted_intervals.hpp"
#include <climits>
#include <cmath>
#include <iostream>
#include <random>
using namespace std;

int main() {
    using V = vector<long long>;
    assert(cp::squared_distance({LLONG_MAX, LLONG_MIN, LLONG_MAX}) ==
           V({LLONG_MIN+1, LLONG_MIN, LLONG_MIN+1}));
    mt19937 rng(312456);
    auto pick = [&](int n) { return int(rng()%n); };
    for (int rep = 0; rep < 1000; ++rep) {
        int n = pick(11);
        V a;
        vector<long double> w;
        vector<cp::Job<int,int>> jobs;
        for (int i = 0; i < n; ++i) {
            a.push_back(pick(25)-12);
            w.push_back(rep%2 ? 1 : 1+pick(6));
            int l = pick(9);
            jobs.push_back({l,l+1+pick(5),pick(18)-4});
        }
        auto g = cp::squared_distance(a);
        auto x = cp::isotonic_l1(a);
        auto y = cp::isotonic_l2({a.begin(),a.end()}, rep%2 ? vector<long double>{} : w);
        assert(is_sorted(x.begin(),x.end()) && is_sorted(y.begin(),y.end()));
        long double s1=0, s2=0, opt1=1e18, opt2=1e18;
        for (int i = 0; i < n; ++i) {
            long long best = a[i];
            for (int j = 0; j < n; ++j) best = min(best,a[j]+(i-j)*(i-j));
            assert(g[i]==best);
            s1 += abs(x[i]-a[i]);
            s2 += w[i]*(y[i]-a[i])*(y[i]-a[i]);
        }
        int best_jobs = 0;
        for (int mask = 0; mask < (1<<n); ++mask) {
            bool ok = true;
            int val = 0;
            for (int i = 0; i < n; ++i) if (mask>>i&1) {
                val += jobs[i].weight;
                for (int j = 0; j < i; ++j) if (mask>>j&1)
                    if (max(jobs[i].l,jobs[j].l)<min(jobs[i].r,jobs[j].r)) ok=false;
            }
            if (ok) best_jobs = max(best_jobs,val);

            // Enumerate all flat blocks. Test block medians and weighted means.
            long double p=-1e9,q=-1e9,u=0,v=0;
            for (int l=0,r=0; r<n; ++r) if ((mask>>r&1) || r==n-1) {
                V b(a.begin()+l,a.begin()+r+1);
                sort(b.begin(),b.end());
                long double med=b[(b.size()-1)/2], sum=0, mass=0;
                for (int j=l;j<=r;++j) sum+=a[j]*w[j], mass+=w[j];
                long double mean=sum/mass;
                if (med<p) u=1e18;
                if (mean<q) v=1e18;
                p=med; q=mean;
                for (int j=l;j<=r;++j) {
                    u+=abs(a[j]-med);
                    v+=w[j]*(a[j]-mean)*(a[j]-mean);
                }
                l=r+1;
            }
            opt1=min(opt1,u); opt2=min(opt2,v);
        }
        assert(s1==opt1 && abs(s2-opt2)<1e-8);
        auto [score,ids]=cp::weighted_intervals(jobs);
        assert(score==best_jobs);
        int end=-1;
        for (int i:ids) {
            assert(jobs[i].l>=end);
            end=jobs[i].r;
            score-=jobs[i].weight;
        }
        assert(score==0);
    }
    cout << "1000 optimization rounds passed\n";
}
