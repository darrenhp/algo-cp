#pragma once
#include <array>
#include <cassert>
#include <utility>
#include <vector>

// CUT begin
namespace cp {

// 可持久化队列 · O(D) · hitonanode/cplib-cpp/data_structure/persistent_queue.hpp
// 版本 0 为空。D 是倍增最高位，只限制单个版本长度 ≤ 2^(D+1)。
// cp::persistent_queue<int> q;
// int a = q.push(0, 3);
// int b = q.push(a, 7);
// auto [c, x] = q.pop(b);
// assert(x == 3 && q.front(c) == 7 && q.front(a) == 3);
template <typename T, int D = 20> struct persistent_queue {
    static_assert(0 <= D && D <= 30);
    int now = 0;
    std::vector<T> data;
    std::vector<std::array<int, D + 1>> par;
    std::vector<int> back_id, size;

    persistent_queue() : data(1), par(1), back_id(1, 0), size(1, 0) {}

    bool empty(int t) const {
        assert(0 <= t && t <= now);
        return size[t] == 0;
    }
    T get(int t, int i) const {
        assert(0 <= t && t <= now && 0 <= i && i < size[t]);
        int v = back_id[t];
        int steps = size[t] - 1 - i;
        for (int d = 0; steps; ++d) {
            if (steps & 1) v = par[v][d];
            steps >>= 1;
        }
        return data[v];
    }
    T front(int t) const { return get(t, 0); }
    T back(int t) const {
        assert(!empty(t));
        return data[back_id[t]];
    }
    int fork(int t) {
        assert(0 <= t && t <= now);
        return version(back_id[t], size[t]);
    }
    std::pair<int, T> pop(int t) {
        T x = front(t);
        int id = version(back_id[t], size[t] - 1);
        return {id, x};
    }
    int push(int t, const T &x) {
        assert(0 <= t && t <= now && size[t] < (1LL << (D + 1)));
        int v = int(data.size());
        data.push_back(x);
        par.push_back({});
        par[v][0] = back_id[t];
        for (int d = 1; d <= D; ++d)
            par[v][d] = par[par[v][d - 1]][d - 1];
        return version(v, size[t] + 1);
    }

  private:
    int version(int tail, int len) {
        back_id.push_back(len ? tail : 0);
        size.push_back(len);
        return ++now;
    }
};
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

} // namespace cp
