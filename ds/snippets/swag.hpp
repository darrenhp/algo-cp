#pragma once
#include <cassert>
#include <stack>
#include <utility>
#include <vector>

namespace cp {

// 双栈聚合队列 · 均摊 O(1)
// 参考并致谢 hitonanode/cplib-cpp/data_structure/sliding_window_aggregation.hpp
// pop 前队列非空。构造时传单位元，运算须结合。
// cp::Swag<M> q; 使用 M::S、M::op 和 M::e()。
// cp::SwagQueue<int, int, +[](int x) { return x; },
// +[](int a, int b) {
// return a + b;
// }>
// q(0);
// q.push(3);
// q.push(5);
// q.pop();
// assert(q.fold_all() == 5);
// 参考 https://www.hackerrank.com/contests/tsg-live-4-programming-contest/challenges/tsg-live-4-procon-lcm-interval/submissions/code/1317888077
// 参考 https://github.com/NiMiLib/NoshiMochiLibrary/blob/queue_aggregation/lib/data_structure/sequence/queue_aggregation.hpp
template <typename T_VAL, typename T_PROD, T_PROD (*val2prod)(T_VAL), T_PROD (*op)(T_PROD, T_PROD)>
struct SwagQueue {
    std::stack<std::pair<T_VAL, T_PROD>, std::vector<std::pair<T_VAL, T_PROD>>> front_stack,
        back_stack;
    T_PROD ID_;

    SwagQueue(T_PROD id_prod) : ID_(id_prod) {}
    bool empty() const { return front_stack.empty() and back_stack.empty(); }
    int size() const { return front_stack.size() + back_stack.size(); }
    T_PROD fold_all() const {
        if (empty())
            return ID_;
        else if (front_stack.empty())
            return back_stack.top().second;
        else if (back_stack.empty())
            return front_stack.top().second;
        else
            return op(front_stack.top().second, back_stack.top().second);
    }
    void push(const T_VAL &x) {
        if (back_stack.empty())
            back_stack.emplace(x, val2prod(x));
        else
            back_stack.emplace(x, op(back_stack.top().second, val2prod(x)));
    }
    T_VAL pop() {
        if (front_stack.empty()) {
            front_stack.emplace(back_stack.top().first, val2prod(back_stack.top().first));
            back_stack.pop();
            while (!back_stack.empty()) {
                T_VAL t = back_stack.top().first;
                front_stack.emplace(t, op(val2prod(t), front_stack.top().second));
                back_stack.pop();
            }
        }
        T_VAL t = front_stack.top().first;
        front_stack.pop();
        return t;
    }
};

template <typename T> T swag_op_id(T x) {
    return x;
};
template <typename T> T swag_op_linear_merge(T l, T r) {
    return std::make_pair(l.first * r.first, l.second * r.first + r.second);
};

template <typename T>
struct LinearFunctionQueue
    : public SwagQueue<std::pair<T, T>, std::pair<T, T>, swag_op_id, swag_op_linear_merge> {
    LinearFunctionQueue()
        : SwagQueue<std::pair<T, T>, std::pair<T, T>, swag_op_id,
                     swag_op_linear_merge>::SwagQueue(std::pair<T, T>(1, 0)) {}
};

template <class M>
struct Swag : SwagQueue<typename M::S, typename M::S, swag_op_id<typename M::S>, M::op> {
    Swag() : Swag::SwagQueue(M::e()) {}
};

}
