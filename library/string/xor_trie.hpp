#pragma once
#include "../ds/persistent_trie.hpp"

// 32 位异或区间统计。与数据结构共用前缀版本和节点池，下标从 0 开始，区间 [l,r)。
namespace cp {
using XorTrie = PersistentTrie<32>;
}
