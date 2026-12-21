#pragma once
#include <vector>

// 共享数组的单向链表 · 头插均摊 O(1)
// 多条链表共用数据池，每条链表仅保留头下标。
// 同类型共用内存，节点只增不删。插入可能使元素引用失效。
// 参考并致谢 hitonanode/cplib-cpp/data_structure/light_forward_list.hpp
namespace cp {
template <typename T> struct LightForwardList {
    static std::vector<unsigned> ptr;
    static std::vector<T> val;
    unsigned head;
    LightForwardList() : head(0) {}
    void push_front(T x) {
        ptr.push_back(head), val.push_back(x);
        head = ptr.size() - 1;
    }
    struct Iterator {
        unsigned p;
        Iterator operator++() { return {p = ptr[p]}; }
        T &operator*() { return val[p]; }
        bool operator!=(const Iterator &rhs) { return p != rhs.p; }
    };
    Iterator begin() { return {head}; }
    Iterator end() { return {0}; }
};
template <typename T> std::vector<unsigned> LightForwardList<T>::ptr = {0};
template <typename T> std::vector<T> LightForwardList<T>::val = {T()};
} // namespace cp
