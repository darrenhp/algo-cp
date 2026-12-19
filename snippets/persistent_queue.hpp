#pragma once
#include <array>
#include <cassert>
#include <utility>
#include <vector>

// CUT begin
namespace cp {

// 可持久化队列 · O(D) · hitonanode/cplib-cpp/data_structure/persistent_queue.hpp
// 初始版本为 0，禁止空队出队。操作数小于 2^(D+1)，取 D=20 可处理百万次操作。
// cp::persistent_queue<int, 20> q;
// int a = q.push(0, 3);
// int b = q.push(a, 7);
// assert(q.pop(b).second == 3 && q.pop(a).second == 3);
// Fully persistent queue
template <typename T, int D> struct persistent_queue {
    int now;

    std::vector<T> data;                     // Elements on each node of tree
    std::vector<std::array<int, D + 1>> par; // binary-lifted parents
    std::vector<int> back_id;                // back_id[t] = leaf id of the tree at time t
    std::vector<int> size;                   // size[t] = size of the queue at time t

    persistent_queue() : now(0), data(1), par(1), back_id(1, 0), size(1, 0) {}

    // Complexity: O(lgD)
    // return: (curret_time, popped element)
    std::pair<int, T> pop(int t) {
        now++;
        assert(now < 1 << (D + 1));
        int r = back_id[t], len = size[t] - 1;
        back_id.emplace_back(r);
        size.emplace_back(len);
        for (int d = 0; d <= D; d++) {
            if ((len >> d) & 1) r = par[r][d];
        }
        return std::make_pair(now, data[r]);
    }

    // Complexity: O(lgD)
    // return: curret_time
    int push(int t, const T &dat) {
        now++;
        assert(now < 1 << (D + 1));
        int newid = data.size();
        data.emplace_back(dat);
        par.push_back({});
        par.back()[0] = back_id[t];
        back_id.emplace_back(newid);
        size.emplace_back(size[t] + 1);
        for (int d = 1; d <= D; d++)
            par[newid][d] = par[par[newid][d - 1]][d - 1];
        return now;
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
