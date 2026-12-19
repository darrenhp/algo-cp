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
// flush(s, t): Calculate maxflow (if solution exists), -1 (otherwise)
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

    Cap flow(int s, int t) {
        assert(s != t);
        assert(0 <= s and s < N);
        assert(0 <= t and t < N);
        // A fresh feasibility reduction for every choice of terminals.
        mf.reset(N + 2);
        for (auto [u, v, lo, hi] : input) mf.arc(u, v, hi - lo);
        Cap sum = 0;
        for (int i = 0; i < N; i++) {
            if (in[i] > 0) mf.add_edge(N, i, in[i]), sum += in[i];
            if (in[i] < 0) mf.add_edge(i, N + 1, -in[i]);
        }
        int back = mf.arc(t, s, std::numeric_limits<Cap>::max());
        if (mf.flow(N, N + 1) < sum) return -1;
        Cap base = mf.get_edge(back).flow;
        mf.change_edge(back, 0, 0);
        return base + mf.flow(s, t, std::numeric_limits<Cap>::max() - base);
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
};
namespace cp {
template <class T = long long> using BoundedFlow = ::MaxFlowLowerBound<T>;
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
