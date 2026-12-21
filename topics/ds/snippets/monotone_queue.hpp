#pragma once
#include <cassert>
#include <deque>
#include <functional>
#include <utility>

// CUT begin
namespace cp {

// 单调队列。下标严格递增，左边界只向右移动。相等时保留最早的候选。
// 默认取最小值，取最大值用 MonotoneQueue<int, std::greater<int>>。
// 每个候选至多入队、出队各一次。best() 返回的引用只在下次修改前使用。
template <class T, class Compare = std::less<T>> class MonotoneQueue {
public:
    struct Entry {
        int index;
        T value;
    };

    MonotoneQueue() = default;
    explicit MonotoneQueue(Compare cmp) : better(std::move(cmp)) {}

    void push(int index, T value) {
        assert(q.empty() || q.back().index < index);
        while (!q.empty() && better(value, q.back().value))
            q.pop_back();
        q.push_back({index, std::move(value)});
    }

    // 删除下标 < left 的候选，保留 left 本身。
    void expire_before(int left) {
        while (!q.empty() && q.front().index < left)
            q.pop_front();
    }

    bool empty() const { return q.empty(); }
    const Entry &best() const {
        assert(!empty());
        return q.front();
    }
    void clear() { q.clear(); }

private:
    Compare better{};
    std::deque<Entry> q;
};

} // namespace cp
