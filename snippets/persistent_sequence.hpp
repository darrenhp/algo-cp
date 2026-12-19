#pragma once
#include "treap.hpp"

// CUT begin
namespace cp {
// 可持久化隐式 Treap。复制对象 O(1)，修改时只复制共享路径，prod 不下传。
// 使用与位置无关的逐元素作用，A::op 可不交换。每个输入元素为 A::leaf(x)。
// using A = cp::AffineSumAction<>;
// cp::PersistentSequence<A> t({A::leaf(1), A::leaf(2)});
// auto old = t;
// t.reverse(0, 2);
// assert(old.get(0).sum == 1 && t.get(0).sum == 2);
template <class A> using PersistentSequence = ImplicitTreap<A, true>;
} // namespace cp
