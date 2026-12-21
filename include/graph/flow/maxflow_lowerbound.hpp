#ifndef CPG_FLOW_MAXFLOW_LOWERBOUND_HPP
#define CPG_FLOW_MAXFLOW_LOWERBOUND_HPP
// 参考并致谢 hitonanode/cplib-cpp/flow/maxflow_lowerbound.hpp
#include "maxflow.hpp"

#include <cassert>
#include <limits>
#include <vector>

// 参考 https://snuke.hatenablog.com/entry/2016/07/10/043918
// 参考并致谢 https://ei1333.github.io/library/graph/flow/maxflow-lower-bound.cpp
// 上下界可行流与最值 · O(V²E)
// 处理每条边同时具有最低与最高流量的网络。
// 顶点从 0 开始编号。上下界 [lo,hi] 均可取到。
namespace cp {
template <typename Cap> struct MaxFlowLowerBound {
    using Maxflow = Dinic<Cap>;
    int N;
    Maxflow mf;
    std::vector<Cap> in;
    MaxFlowLowerBound(int N = 0) : N(N), mf(N + 2), in(N) {}

    struct Input {
        int u, v;
        Cap lo, hi;
    };
    std::vector<Input> input;
    void reset(int n) { *this = MaxFlowLowerBound(n); }

    int arc(int u, int v, Cap lo, Cap hi) { return add_edge(u, v, lo, hi); }
    int add_edge(int from, int to, Cap cap_lo, Cap cap_hi) {
        assert(0 <= from and from < N);
        assert(0 <= to and to < N);
        assert(0 <= cap_lo and cap_lo <= cap_hi);
        in[from] -= cap_lo;
        in[to] += cap_lo;
        input.push_back({from, to, cap_lo, cap_hi});
        return (int)input.size() - 1;
    }

    bool feasible() { return prepare(-1, -1) >= 0; }
    Cap flow(int s, int t) {
        Cap base = start(s, t);
        if (base < 0) return -1;
        return base + mf.flow(s, t, std::numeric_limits<Cap>::max() - base);
    }
    Cap min_flow(int s, int t) {
        Cap base = start(s, t);
        if (base < 0) return -1;
        return base - mf.flow(t, s, base);
    }
    bool exact(int s, int t, Cap k) {
        assert(k >= 0);
        Cap base = start(s, t);
        if (base < 0) return false;
        if (base > k) return mf.flow(t, s, base - k) == base - k;
        return mf.flow(s, t, k - base) == k - base;
    }

    typename Maxflow::Edge get_edge(int i) {
        Cap lo = input.at(i).lo;
        auto ret = mf.get_edge(i);
        ret.cap += lo;
        ret.flow += lo;
        return ret;
    }

    std::vector<typename Maxflow::Edge> edges() {
        std::vector<typename Maxflow::Edge> result;
        for (int i = 0; i < int(input.size()); ++i) result.push_back(get_edge(i));
        return result;
    }

  private:
    Cap start(int s, int t) {
        assert(0 <= s && s < N && 0 <= t && t < N && s != t);
        return prepare(s, t);
    }
    Cap prepare(int s, int t) {
        static_assert(std::numeric_limits<Cap>::is_signed);
        mf.reset(N + 2);
        for (auto [u, v, lo, hi] : input) mf.arc(u, v, hi - lo);
        Cap sum = 0;
        for (int i = 0; i < N; i++) {
            if (in[i] > 0) {
                mf.arc(N, i, in[i]);
                sum += in[i];
            }
            if (in[i] < 0) mf.arc(i, N + 1, -in[i]);
        }
        int back = s < 0 ? -1 : mf.arc(t, s, std::numeric_limits<Cap>::max());
        if (mf.flow(N, N + 1) < sum) return -1;
        if (back < 0) return 0;
        Cap base = mf.get_edge(back).flow;
        mf.change_edge(back, 0, 0);
        return base;
    }
};
template <class T = long long> using BoundedFlow = MaxFlowLowerBound<T>;
}
#endif
