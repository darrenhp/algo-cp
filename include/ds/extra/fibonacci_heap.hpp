#pragma once
#include <cassert>
#include <cmath>
#include <cstddef>
#include <functional>
#include <list>
#include <memory>
#include <tuple>
#include <utility>
#include <vector>

// 斐波那契堆与句柄减键 · 减键均摊 O(1)，弹出均摊 O(log n)
// 插入和合并只连接根链表。弹出最小值时按度数合并，减键引起的失衡通过级联剪切处理。
// 默认小根堆。弹出节点的句柄立即失效，合并后使用目标堆操作原有句柄。
namespace cp {
// 小根堆。句柄在减键和合并后有效，弹出该元素后失效。节点只属于一条链表。
template <class T, class Less = std::less<T>> class FibonacciHeap {
  public:
    struct Node {
        T value;
        Node *parent = nullptr;
        bool marked = false;
        std::list<Node *> children;
        typename std::list<Node *>::iterator pos;
    };
    using Handle = Node *;

  private:
    std::list<Node *> roots;
    Node *best = nullptr;
    int n = 0;
    [[no_unique_address]] Less less{};
    void promote(Node *x) {
        x->parent = nullptr;
        x->marked = false;
        if (!best || less(x->value, best->value))
            best = x;
    }
    void cut(Node *x) {
        auto p = x->parent;
        roots.splice(roots.end(), p->children, x->pos);
        promote(x);
        while (p->parent) {
            if (!p->marked) {
                p->marked = true;
                return;
            }
            auto q = p->parent;
            roots.splice(roots.end(), q->children, p->pos);
            promote(p);
            p = q;
        }
    }

  public:
    FibonacciHeap() = default;
    FibonacciHeap(const FibonacciHeap &) = delete;
    FibonacciHeap &operator=(const FibonacciHeap &) = delete;
    ~FibonacciHeap() {
        while (!roots.empty()) {
            Node *x = roots.front();
            roots.pop_front();
            roots.splice(roots.end(), x->children);
            delete x;
        }
    }
    bool empty() const { return n == 0; }
    int size() const { return n; }
    const T &top() const {
        assert(best);
        return best->value;
    }
    Handle push(T v) {
        auto x = std::make_unique<Node>();
        x->value = std::move(v);
        roots.push_front(x.get());
        x->pos = roots.begin();
        promote(x.get());
        ++n;
        return x.release();
    }
    void meld(FibonacciHeap &h) {
        if (&h == this || h.empty())
            return;
        roots.splice(roots.end(), h.roots);
        promote(h.best);
        n += h.n;
        h.best = nullptr;
        h.n = 0;
    }
    bool decrease(Handle x, T v) {
        if (!less(v, x->value))
            return false;
        x->value = std::move(v);
        if (!x->parent)
            promote(x);
        else if (less(x->value, x->parent->value))
            cut(x);
        return true;
    }
    void pop() {
        assert(best);
        auto x = best;
        roots.erase(x->pos);
        roots.splice(roots.end(), x->children);
        delete x;
        --n;
        best = nullptr;
        std::vector<Node *> rank;
        for (auto it = roots.begin(); it != roots.end();) {
            auto a = *it++;
            a->parent = nullptr;
            for (;;) {
                size_t d = a->children.size();
                if (rank.size() <= d)
                    rank.resize(d + 1);
                auto b = std::exchange(rank[d], nullptr);
                if (!b) {
                    rank[d] = a;
                    break;
                }
                if (less(b->value, a->value))
                    std::swap(a, b);
                a->children.splice(a->children.end(), roots, b->pos);
                b->parent = a;
                b->marked = false;
            }
        }
        for (auto v : roots)
            promote(v);
    }
};
} // namespace cp
