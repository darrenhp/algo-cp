#pragma once
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <functional>
#include <type_traits>
#include <vector>

// CUT begin
namespace cp {

// 可并左偏堆 · O(log n) · darrenhp-ex/meldable_heap.hpp
// 根编号 0 为空，默认大根堆。第二模板参数为 true 时保留旧版本，否则合并消耗输入。
// cp::Meldable_Heap<int, true> h;
// int a = h.push(0, 3);
// int b = h.push(0, 8);
// int c = h.meld(a, b);
// assert(h.top(c) == 8 && h.size(a) == 1);
// 可合并堆 (左偏堆, Meldable Heap / Leftist Heap)
// - 基于 dist 维护左偏性质, O(log N) 合并/插入/弹出
template <typename VAL, bool PERSISTENT, typename Comp = std::less<VAL>> struct Meldable_Heap {
    struct Node {
        int l, r;            // 左右儿子索引, 0 为空
        VAL x;               // 节点值
        uint32_t size, dist; // 子树大小, 到最近叶子的距离
    };
    std::vector<Node> pool = {{}}; // pool[0] 为 dummy, 实际节点从 1 开始

    int new_node(const VAL &x) {
        pool.push_back({0, 0, x, 1, 1});
        return int(pool.size()) - 1;
    }
    int clone(int a) {
        if (!a || !PERSISTENT) return a;
        pool.push_back(pool[a]);
        return int(pool.size()) - 1;
    }

    int meld(int a, int b) {
        if (!a) return b;
        if (!b) return a;
        a = clone(a);
        b = clone(b);
        if (Comp{}(pool[a].x, pool[b].x)) std::swap(a, b);
        pool[a].r = meld(pool[a].r, b);
        int ld = pool[a].l ? pool[pool[a].l].dist : 0;
        int rd = pool[a].r ? pool[pool[a].r].dist : 0;
        if (ld < rd) std::swap(pool[a].l, pool[a].r);
        pool[a].dist = std::min(ld, rd) + 1;
        pool[a].size = 1;
        if (pool[a].l) pool[a].size += pool[pool[a].l].size;
        if (pool[a].r) pool[a].size += pool[pool[a].r].size;
        return a;
    }
    int push(int a, const VAL &x) { return meld(a, new_node(x)); }
    int pop(int a) {
        assert(a);
        return meld(pool[a].l, pool[a].r);
    }
    VAL top(int a) {
        assert(a);
        return pool[a].x;
    }
    uint32_t size(int a) { return a ? pool[a].size : 0; }
    bool empty(int a) { return !a; }

    std::vector<VAL> get_all(int a) {
        std::vector<VAL> res;
        auto dfs = [&](auto &dfs, int a) -> void {
            if (!a) return;
            res.push_back(pool[a].x);
            dfs(dfs, pool[a].l);
            dfs(dfs, pool[a].r);
        };
        dfs(dfs, a);
        std::sort(std::begin(res), std::end(res));
        if constexpr (std::is_same_v<Comp, std::less<VAL>>)
            std::reverse(std::begin(res), std::end(res));
        return res;
    }
};

// 通用懒标记可合并堆
// - 仿 ACL lazy_segtree 设计: 通过 MAP + mapping/composition/id 支持保序懒标记
// - 节点存实际值 x, lazy 待下传到子树; push 后再比较/合并
// - 全体操作通过 apply 完成, meld 时自动维护懒标记
template <typename VAL, bool PERSISTENT, typename Comp, typename MAP, VAL (*mapping)(MAP, VAL),
          MAP (*composition)(MAP, MAP), MAP (*id)()>
struct Lazy_Meldable_Heap {
    struct Node {
        int l, r;
        VAL x;    // 当前实际值 (已应用所有祖先懒标记)
        MAP lazy; // 待下传至子树的懒标记
        uint32_t size, dist;
    };
    std::vector<Node> pool = {{}};

    int new_node(const VAL &x) {
        pool.push_back({0, 0, x, id(), 1, 1});
        return int(pool.size()) - 1;
    }
    int clone(int a) {
        if (!a || !PERSISTENT) return a;
        pool.push_back(pool[a]);
        return int(pool.size()) - 1;
    }
    // 对节点 a 应用懒标记 f (同时更新 a.x 和累加到 a.lazy)
    void apply_lazy(int a, MAP f) {
        pool[a].x = mapping(f, pool[a].x);
        pool[a].lazy = composition(f, pool[a].lazy);
    }
    // 将节点 a 的懒标记下传到左右儿子
    void push(int a) {
        if (pool[a].l) {
            pool[a].l = clone(pool[a].l);
            apply_lazy(pool[a].l, pool[a].lazy);
        }
        if (pool[a].r) {
            pool[a].r = clone(pool[a].r);
            apply_lazy(pool[a].r, pool[a].lazy);
        }
        pool[a].lazy = id();
    }
    // 对堆 a 全体应用映射 f
    int apply(int a, MAP f) {
        if (!a) return a;
        a = clone(a);
        apply_lazy(a, f);
        return a;
    }

    int meld(int a, int b) {
        if (!a) return b;
        if (!b) return a;
        // 根值已包含标记，只需下传胜者的标记
        if (Comp{}(pool[a].x, pool[b].x)) std::swap(a, b);
        a = clone(a);
        push(a);
        pool[a].r = meld(pool[a].r, b);
        int ld = pool[a].l ? pool[pool[a].l].dist : 0;
        int rd = pool[a].r ? pool[pool[a].r].dist : 0;
        if (ld < rd) std::swap(pool[a].l, pool[a].r);
        pool[a].dist = std::min(ld, rd) + 1;
        pool[a].size = 1;
        if (pool[a].l) pool[a].size += pool[pool[a].l].size;
        if (pool[a].r) pool[a].size += pool[pool[a].r].size;
        return a;
    }
    int push(int a, const VAL &x) { return meld(a, new_node(x)); }
    int pop(int a) {
        assert(a);
        a = clone(a);
        push(a); // 下传懒标记到左右儿子
        return meld(pool[a].l, pool[a].r);
    }
    VAL top(int a) {
        assert(a);
        return pool[a].x;
    }
    uint32_t size(int a) { return a ? pool[a].size : 0; }
    bool empty(int a) { return !a; }

    std::vector<VAL> get_all(int a) {
        std::vector<VAL> res;
        auto dfs = [&](auto &dfs, int a) -> void {
            if (!a) return;
            push(a); // 遍历时确保子树值正确
            res.push_back(pool[a].x);
            dfs(dfs, pool[a].l);
            dfs(dfs, pool[a].r);
        };
        dfs(dfs, a);
        std::sort(std::begin(res), std::end(res));
        if constexpr (std::is_same_v<Comp, std::less<VAL>>)
            std::reverse(std::begin(res), std::end(res));
        return res;
    }
};

/*
 * API 说明
 * ========
 *
 * 1. Meldable_Heap<VAL, PERSISTENT, Comp = std::less<VAL>>
 *    - int new_node(x)           创建包含 x 的单节点堆, 返回根索引 (从 1 开始)
 *    - int meld(a, b)            合并堆 a 和 b, 返回新根
 *    - int push(a, x)            向堆 a 插入 x, 等价于 meld(a, new_node(x))
 *    - int pop(a)                弹出堆顶, 返回剩余部分的根 (只剩一个元素时返回 0)
 *    - VAL top(a)                查询堆顶元素
 *    - uint32_t size(a)          返回堆的元素个数 (a 为 0 时返回 0)
 *    - bool empty(a)             判断堆是否为空
 *    - vector<VAL> get_all(a)    取出堆中所有元素并排序返回
 *
 *    约定: 堆根索引用 int 表示, 0 代表空堆。pool[0] 为 dummy 节点。
 *    非持久化模式下 meld/pop 会破坏传入的堆结构, 调用方需自行用返回值更新根索引。
 *
 * 2. Lazy_Meldable_Heap<VAL, PERSISTENT, Comp, MAP, mapping, composition, id>
 *    所有 Meldable_Heap 接口 +
 *    - int apply(a, f)           对堆 a 全体应用映射 f (持久化时返回新根)
 *
 *    模板参数:
 *      VAL          值类型
 *      PERSISTENT   true=持久化, meld/pop/apply 不影响原堆
 *      Comp         比较器, 默认 std::less<VAL> (大根堆), std::greater<VAL> (小根堆)
 *      MAP          懒标记类型
 *      mapping      VAL mapping(MAP f, VAL x)   — 将映射 f 作用到值 x
 *      composition  MAP composition(MAP g, MAP f) — 组合映射 (先 f 后 g, 即 g∘f)
 *      id           MAP id()                     — 恒等映射
 *
 * 3. 常见懒标记定义
 *
 *    // 加法 (全体加 add)
 *    using MAP = int;
 *    int mapping(int f, int x) { return x + f; }
 *    int composition(int g, int f) { return f + g; }
 *    int id() { return 0; }
 *
 *    // 仿射变换: x → x * mul + add (支持加法和乘法)
 *    using MAP = pair<long long, long long>;  // {mul, add}
 *    long long mapping(MAP f, long long x) { return x * f.first + f.second; }
 *    MAP composition(MAP g, MAP f) {
 *        return {f.first * g.first, f.second * g.first + g.second};
 *    }
 *    MAP id() { return {1, 0}; }
 *
 * 4. 使用示例
 *
 *    // 加法懒标记小根堆
 *    using AddHeap = Lazy_Meldable_Heap<int, false, std::greater<int>,
 *                                        int, mapping_add, composition_add, id_add>;
 *    AddHeap ah;
 *    int h = ah.push(0, 5);
 *    h = ah.apply(h, 3);           // 全体加 3, 堆顶实际值 = 8
 *    h = ah.push(h, 2);            // h: {8, 2}
 *    int v = ah.top(h);            // v = 2
 *
 *    // 仿射懒标记大根堆 (支持乘法和加法)
 *    using AffineHeap = Lazy_Meldable_Heap<long long, false, std::less<long long>,
 *                                           MAP, mapping_affine,
 *                                           composition_affine, id_affine>;
 *    AffineHeap mh;
 *    int r = mh.push(0, 10);
 *    r = mh.apply(r, {2, 3});      // x → 2x + 3, 堆顶 = 23
 */

} // namespace cp
