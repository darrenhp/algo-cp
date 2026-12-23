#pragma once
#include <cassert>
#include <cmath>
#include <numeric>
#include <utility>

#include <numbers>
namespace cp {
// H_n = 1 + 1/2 + … + 1/n，约定 H_0=0。大 n 采用欧拉求和公式，截断误差 O(n⁻¹⁰)。
inline long double harmonic_number(long long n) {
    assert(n>=0);
    if(n<128){
        long double sum=0;
        for(int i=int(n);i>0;--i) sum+=1.L/i;
        return sum;
    }
    long double x=1.L/n,z=x*x;
    return std::log((long double)n)+std::numbers::egamma_v<long double>+x/2
         + z*(-1.L/12+z*(1.L/120+z*(-1.L/252+z/240)));
}
// 补偿求和。依赖浮点运算顺序，不要使用 fast-math。
struct KahanSum {
    double sum = 0, error = 0;
    void add(double x) {
        double y = x-error, t = sum+y;
        error = (t-sum)-y;
        sum = t;
    }
};

// 自适应 Simpson 积分。在 [from,to] 上积分，返回 {是否在深度限制内收敛, 积分估计}。
template <class F>
std::pair<bool, double> integrate(F f, double from, double to, double eps = 1e-9, int depth = 24) {
    assert(eps > 0 && depth >= 0);
    auto rec = [&](auto &&self, double a, double b, double x, double y, double z,
                   double tol, int d) -> std::pair<bool, double> {
        double m = std::midpoint(a,b);
        double u = f(std::midpoint(a,m)), v = f(std::midpoint(m,b));
        double s = (b-a)*(x+4*y+z)/6;
        double t = (b-a)*(x+4*u+2*y+4*v+z)/12;
        if (std::abs(t-s) <= 15*tol) return {true, t+(t-s)/15};
        if (!d) return {};
        auto p = self(self,a,m,x,u,y,tol/2,d-1);
        if (!p.first) return {};
        auto q = self(self,m,b,y,v,z,tol/2,d-1);
        if (!q.first) return {};
        return {true, p.second+q.second};
    };
    return rec(rec,from,to,f(from),f(std::midpoint(from,to)),f(to),eps,depth);
}

// 最大化比值，feasible(x) 表示最优比值至少为 x。
template <class Check> double max_ratio(double l, double r, Check feasible) {
    for (int i = 0; i < 80; ++i) {
        double m = std::midpoint(l,r);
        if (feasible(m)) l = m;
        else r = m;
    }
    return l;
}
}
