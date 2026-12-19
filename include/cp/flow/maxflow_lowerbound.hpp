#ifndef CPG_FLOW_MAXFLOW_LOWERBOUND_HPP
#define CPG_FLOW_MAXFLOW_LOWERBOUND_HPP
// hitonanode/cplib-cpp/flow/maxflow_lowerbound.hpp
#include "maxflow.hpp"

#include <cassert>
#include <limits>
#include <vector>

// MaxFlow with lower bound
// https://snuke.hatenablog.com/entry/2016/07/10/043918
// https://ei1333.github.io/library/graph/flow/maxflow-lower-bound.cpp
// All s-t values are nonnegative. Rebuild from the original bounds each time.
namespace cp {
template <typename Cap> struct MaxFlowLowerBound {
    using Maxflow = mf_graph<Cap>;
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

    typename Maxflow::edge get_edge(int i) {
        Cap lo = input.at(i).lo;
        auto ret = mf.get_edge(i);
        ret.cap += lo;
        ret.flow += lo;
        return ret;
    }

    std::vector<typename Maxflow::edge> edges() {
        std::vector<typename Maxflow::edge> result;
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
        // Saturated super-terminal edges cannot carry any further s-t augmentation.
        Cap base = mf.get_edge(back).flow;
        mf.change_edge(back, 0, 0);
        return base;
    }
};
template <class T = long long> using BoundedFlow = MaxFlowLowerBound<T>;
} // namespace cp
#endif

/*
MIT License

Copyright (c) 2019 Ryotaro Sato

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/
