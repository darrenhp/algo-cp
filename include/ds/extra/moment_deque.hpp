#pragma once
#include <deque>

// 维护二阶矩的双端队列 · 两端操作 O(1)
// 在队首插入会让旧下标整体加一，按二项式展开更新二阶矩与一阶矩。
// 下标从 0 开始。m0、m1、m2 分别累计 a、ia、i²a，注意溢出。
// 参考并致谢 hitonanode/cplib-cpp/utilities/momentum_deque.hpp
namespace cp {
template <typename T> struct MomentDeque {
    std::deque<T> deq;
    T m0, m1, m2;
    MomentDeque() : m0(0), m1(0), m2(0) {}

    bool empty() const { return deq.empty(); }
    int size() const { return int(deq.size()); }
    T front() const { return deq.front(); }
    T back() const { return deq.back(); }
    void push_back(T x) {
        m0 += x;
        long long i = size();
        m1 += x * i;
        m2 += x * i * i;
        deq.push_back(x);
    }
    void pop_back() {
        T x = back();
        deq.pop_back();
        long long i = size();
        m0 -= x;
        m1 -= x * i;
        m2 -= x * i * i;
    }
    void push_front(T x) {
        m2 += m1 * 2 + m0;
        m1 += m0;
        m0 += x;
        deq.push_front(x);
    }
    void pop_front() {
        T x0 = front();
        m2 -= m1 * 2 - m0 + x0;
        m1 -= m0 - x0;
        m0 -= x0;
        deq.pop_front();
    }
};
} // namespace cp
