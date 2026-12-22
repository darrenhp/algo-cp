# CP String · 字符串算法库

[打开 GitHub Pages](https://darrenhp.github.io/algo-cp/string/) · [C++23 模板目录](../../include/string/)

按知识分类浏览，也可按六个学习阶段筛选。CF 题单采用 2026-12-19 的 Codeforces API 评分，新增的 CF 1536B 采用题面标注。相关练习也包含前置题和拓展题。收藏与进度只保存在本地浏览器。

## 多次查询与缓存

- [动态前缀权值](https://darrenhp.github.io/algo-cp/string/#dp/92) 和 [窗口内前缀计数](https://darrenhp.github.io/algo-cp/string/#dp/93) 共用 `border_tree.hpp` 与 `fail_index.hpp`。组合命令为 `node tools/bundle.js border_tree fail_index`。该组合无需附带 AC，单独选择 `fail_index` 时仍保留原来的 AC 依赖。
- [Border 树](https://darrenhp.github.io/algo-cp/string/#map/48) 默认线性建树。首次需要祖先表时自动花费 O(n log n) 时间与空间，之后每次 O(log n)。可用 `BorderTree::with_lifting(s)` 预建。长度参数不用减一。内存紧张时可用 `LinkTree::from_border(bo)` 另建 O(n) 空间的重链索引，在该索引上查询 LCA。
- [单文本 SAM 与区间排名](https://darrenhp.github.io/algo-cp/string/#dp/91) 的位置统计、重链索引和字典序 DP 分别按需建立。使用 `sam.hpp`，或在组合器选 `sam_index`。区间排名另选 `wavelet_matrix`。
- SAM 的 `order_view()` 和回文树的 `counts_view()` 返回只读引用。修改后重新获取。需要独立快照时用 `order()`、`counts()`。回文树每次追加后重新统计全部出现次数仍可能导致平方时间。
- AC 和 SparseAC 首次查询会冻结字典。直接访问 `order` 和 `fail` 前先 `build()`。冻结后插入会抛出 `std::logic_error`。可用 `clear()` 重置，或改用 OnlineAC。
- 延迟初始化会写入内部缓存。按单线程竞赛场景设计，勿直接改写公开的索引数组。已有本地 snippets 副本需要同步更新。

```cpp
#include "border_tree.hpp"
#include "sam.hpp"
#include "wavelet_matrix.hpp"

int main() {
  cp::BorderTree bo("ababa");
  assert(bo.common_border(3, 5) == 1);
  cp::SAMIndex<> s("banana");
  assert(s.count("ana") == 2 && s.last_pos("ana") == 3);
  cp::SAMRange<cp::StringWaveletMatrix> q(s);
  assert(q.kth_occurrence(1, 4, 2, 6, 0) == 3);
}
```

[缓存与接口回归测试](tests/api_cache.cpp) 覆盖退化长链、重复建表、追加和撤销，以及小串上所有模式与查询窗口。

## C++23 与视图

编译示例用 `g++ -std=c++23 -O2 -I../../include/string main.cpp`。部分模板需要标准库提供 `std::views::chunk_by`、`std::views::zip` 和 `std::ranges::to`。仍需 C++17 时可使用[升级前的快照](https://github.com/darrenhp/algo-cp/tree/d3e01c1/snippets)。

```cpp
#include "sam.hpp"
#include "rle.hpp"
int main() {
  std::string s = "aa-bb";
  auto letters = s | std::views::filter([](char c) { return c != '-'; });
  cp::SAM<> sam;
  auto ids = sam.insert(letters | std::views::reverse);
  assert(ids.size() == 4 && ids.front() == sam.go(0, 'b'));
  for (auto [ch, len] : cp::rle_view(letters)) assert(len == 2);
}
```

以上视图引用原串，遍历时需保持原串有效。SAM 的 char 输入按字母表映射，int 输入直接用作转移编号。字符串字面量直接用 insert，构造视图前可先转成 std::string_view 以排除结尾的零字符。更多用法见[范围接口测试](tests/ranges.cpp)。

## [SA-IS 诱导排序](https://darrenhp.github.io/algo-cp/string/#map/54)

`snippets/suffix_array.hpp` 同时提供倍增和 SA-IS。原构造器不变，两种构造方法返回相同的 sa、rank、height 和查询接口。

```cpp
cp::SuffixArray a("banana");                       // 倍增
auto b = cp::SuffixArray::sais("banana", true);   // SA-IS，并建立 RMQ
auto c = cp::SuffixArray::sais(std::vector<int>{2,0,1}, 2);
assert(a.sa == b.sa && b.lcp(1, 3) == 3);
```

字符串按无符号字节排序，整数序列取值为 [0, upper]。SA-IS 对有界字母表为线性时间，稀疏大值域需要先离散化。首次需要比较不同非空后缀时自动建立 O(n) 时间和空间的分块 RMQ。传入 true 或调用 build_rmq() 使用 O(n log n) 的稀疏表。若希望控制峰值内存，先构造不带表的 SA，再调用 [build_linear_rmq()](https://darrenhp.github.io/algo-cp/string/#dp/65)。两种实现的 lcp 和 compare 均为 O(1)，interval 为 O(log n)。

## 组合用法

[双向 LCE](https://darrenhp.github.io/algo-cp/string/#dp/66) 的正向索引可以直接交给 [Wavelet Matrix](https://darrenhp.github.io/algo-cp/string/#dp/67)。下例先扩展周期区间，再查第二个完整落入该区间的 aba。下标与出现序号均从 0 开始。

```cpp
#include "suffix_array.hpp"
#include "bidirectional_lce.hpp"
#include "wavelet_matrix.hpp"
int main() {
  cp::BidirectionalLCE<cp::SA> d("zababax");
  auto [L, R] = d.extend(2, 4); // [1,6)
  cp::StringWaveletMatrix w(d.fwd.sa);
  assert(w.kth_occurrence(d.fwd, 1, 4, L, R, 1) == 3);
}
```

[位并行 LCS](https://darrenhp.github.io/algo-cp/string/#dp/68) 可固定底串并复用掩码，用 prefix_lengths() 取回整行。[可撤销 KMP](https://darrenhp.github.io/algo-cp/string/#dp/69) 用 checkpoint 和 rollback 处理版本树。两者和上面的索引均有[随机对拍](tests/compact_indexes.cpp)。

## 动态字符串与周期查询

| 模板 | 适用操作 | 限制 |
|---|---|---|
| [DequeEertree](https://darrenhp.github.io/algo-cp/string/#dp/70) | 任一端增删，统计不同回文和总次数 | 按历史插入保留节点，适合小字符集 |
| [RollbackSAM](https://darrenhp.github.io/algo-cp/string/#dp/71) | 末尾增删，版本树回退，读取当前 SAM | 只支持默认无钩子核心，分支间不保证线性摊还 |
| [indexed_string](https://darrenhp.github.io/algo-cp/string/#dp/72) | 固定 KMP 或 AC，文本可持久化编辑、翻转和区间计分 | 每个树节点存两张状态表 |
| [StringWaveletMatrix.ipm](https://darrenhp.github.io/algo-cp/string/#dp/73) | 用等差数列返回全部出现 | 窗口严格短于模式长度的两倍 |
| [StringWaveletMatrix.min_period](https://darrenhp.github.io/algo-cp/string/#dp/74) | 查询任意静态子串的最小周期 | O(log² n)，允许不完整的末段 |

[动态结构对拍](tests/dynamic_indexes.cpp) 覆盖双端编辑、稠密和稀疏 SAM 回退、历史版本计分及短串穷举。双端回文树参考 [Wang、Yang、Zhu 的 surface 方法](https://arxiv.org/abs/2210.02292)，短窗口模型参考 [Internal Pattern Matching Queries in a Text and Applications](https://arxiv.org/abs/1311.6235)。这里使用稠密字符表和现有 Wavelet Matrix，复杂度按本库实现标注。

## 字典序、重复与大长度计数

- [Lyndon 树](https://darrenhp.github.io/algo-cp/string/#dp/75) 从 SA 的 rank 构造标准分解森林，支持自定义 fold。[区间最小后缀](https://darrenhp.github.io/algo-cp/string/#dp/76) 用双向 Wavelet Matrix 和短窗口 IPM，单次 O(log² n)。[研究背景](https://arxiv.org/abs/1601.08051)给出了更强的理论界。
- [平方串压缩枚举](https://darrenhp.github.io/algo-cp/string/#dp/77) 接受去重后的 runs，按半长和连续起点分组。回调参数 l、r 是起点范围，平方长度为 2h。
- [AC 与线性递推](https://darrenhp.github.io/algo-cp/string/#dp/78) 适用于多禁词。[自相关多项式](https://darrenhp.github.io/algo-cp/string/#dp/79) 用 Z 数组直接构造单禁词的生成函数，参见 [Guibas 与 Odlyzko 的论文](https://www.sciencedirect.com/science/article/pii/0097316581900054)。两者共用 Bostan–Mori 系数提取，默认朴素卷积。大阶递推可以引入 `hamming_ntt.hpp` 并调用 `cp::StringRecurrence<>::nth(a,c,n,cp::convolution998)`，单次求项 O(d log(d+1) log(n+2))，不含求递推系数的时间。
- [交叉验证](tests/advanced_strings.cpp) 穷举长度至 11 的二元串，比较最小后缀、Lyndon 标准切分、平方出现和禁词计数。

## [Border 树与经典应用](https://darrenhp.github.io/algo-cp/string/#map/48)

所有文章提供「经典应用与特殊性质」小节，可搜索题目线索，例如「互不重叠」「最短未出现」「首尾不能重叠」「带权前缀」。[应用索引](applications.js) 按稳定专题编号维护，每条可跳转至相关推导。

| 题目 | 转化与题解 | 完整程序 |
|---|---|---|
| [牛客 NC299150 字符串拓印](https://ac.nowcoder.com/acm/problem/299150) | [最长真 Border 的最短覆盖与最远覆盖端点](https://darrenhp.github.io/algo-cp/string/#dp/80) | [nc299150.cpp](verify/nc299150.cpp) |
| [牛客小白月赛 133 F 星纹共鸣](https://ac.nowcoder.com/acm/contest/135365/F) | [Border 树深度计分与 KMP 分层最优方案计数](https://darrenhp.github.io/algo-cp/string/#dp/81) | [nc135365f.cpp](verify/nc135365f.cpp) |

牛客题只标学习分档，未赋 CF 评分。点击题解的「完整程序」可复制含头文件和输入输出的单文件，或运行 `node tests/examples.js --nc299150` 和 `node tests/examples.js --nc135365f`。[小串验证](tests/border_apps.cpp) 检查所有长度不超过 14 的二元串的每个前缀，并对 1,200 组随机片段逐轮穷举所有选择。验证在本地完成。

经典性质的参考阅读包括 OI Wiki 的[前缀函数与 KMP](https://oi-wiki.org/string/kmp/)、[Z 函数](https://oi-wiki.org/string/z-func/)、[后缀数组](https://oi-wiki.org/string/sa/)、[后缀自动机](https://oi-wiki.org/string/sam/)、[AC 自动机](https://oi-wiki.org/string/ac-automaton/)、[回文树](https://oi-wiki.org/string/pam/)、[Manacher](https://oi-wiki.org/string/manacher/)、[Lyndon 分解](https://oi-wiki.org/string/lyndon/)和[字典树](https://oi-wiki.org/string/trie/)。

## [DP 专题](https://darrenhp.github.io/algo-cp/string/#dp)

- [Border 等差分组](https://darrenhp.github.io/algo-cp/string/#dp/86) 与 [回文等差链缓存](https://darrenhp.github.io/algo-cp/string/#dp/90) 讲解周期的对数分组界和跨轮 DP 复用。
- [固定块倍增](https://darrenhp.github.io/algo-cp/string/#dp/87) 支持 KMP 和 AC。[AC 模式去重](https://darrenhp.github.io/algo-cp/string/#dp/88) 与 [SAM 文档覆盖](https://darrenhp.github.io/algo-cp/string/#dp/89) 共用 LinkTree 虚树。

每篇给出一个建模任务、初始状态、转移、依赖顺序与边界样例。94 篇文章都提供对应任务的 DP 示例。代码区可切换到基础用法和各个头文件，DP 时间界与基础算法的复杂度分开标注。「复制可运行示例」将依赖和 main 合成一个文件，断言通过时没有输出。

| 结构 | 接口 | 遍历方向 |
| --- | --- | --- |
| [Border 树](https://darrenhp.github.io/algo-cp/string/#dp/48) | `fold_up`、`fold_down`、`jump`、`common_border` | 前缀长度倒序汇总，正序继承 |
| [Trie](https://darrenhp.github.io/algo-cp/string/#dp/49) | `tree_dp` | 倒序合并有效子树，可传背包数组 |
| [SAM](https://darrenhp.github.io/algo-cp/string/#dp/47) | `dag_dp`、`link_tree::fold_up` | 分清字符边和后缀链接 |
| [AC 自动机](https://darrenhp.github.io/algo-cp/string/#dp/24) | `fold_up`、`fold_down`、`layers`、`count_avoiding` | 失配树按 BFS 序处理，补全字符边后按读入长度分层 |
| [KMP](https://darrenhp.github.io/algo-cp/string/#dp/16) | `max_matches`、`layers` | 保留接受态的出边，允许重叠 |
| [子序列自动机](https://darrenhp.github.io/algo-cp/string/#dp/10) | `distinct_count`、`dag_dp` | 每个字符只选最早的可用位置 |
| [回文划分](https://darrenhp.github.io/algo-cp/string/#dp/33) | `partition_dp`、`min_parts`、`count_parts` | 任意段代价用 Manacher，加一段的统一转移用 Eertree |

## 持久化与综合题

| 专题 | 直接入口 | 适用条件 |
|---|---|---|
| [大字符集 AC](https://darrenhp.github.io/algo-cp/string/#dp/55) | `cp::SparseAC<long long>` | 整数或可排序词元，静态字典，未知符号回根 |
| [可持久化字符串](https://darrenhp.github.io/algo-cp/string/#dp/56) | `cp::PersistentString tree(id, lift, join)` | 可从任意版本增删、替换和翻转，区间摘要合并须满足结合律 |
| [区间字典序后继](https://darrenhp.github.io/algo-cp/string/#dp/57) | `cp::RangeSuccessor idx(sam, ids, cp::EndposTree(n))` | 单个静态小写文本，配合 sam.hpp 使用 |

[CF 1037H](https://codeforces.com/problemset/problem/1037/H) 的[完整输入输出代码](verify/cf1037h.cpp)可在文章末尾复制为单文件，也可执行 `node tests/examples.js --cf1037h > /tmp/security.cpp`。本地验证包含题面示例及随机区间暴力对拍，未提交在线评测。

[分支版本测试](tests/versions.cpp) 检查 5,000 次随机编辑后的历史文本与括号 DP、500 组整数模式集合和 20,000 次区间后继查询。Library Checker 的 aho_corasick 数据会分别验证稠密和稀疏两个实现。

## 完整题解与代码

在[训练题单](https://darrenhp.github.io/algo-cp/string/#practice)点击「查看完整题解」。每篇都可以复制带输入输出的单文件程序。题分采用仓库题单的记录。

| 题目 | 题分 | 推导与实现 | 输入输出 |
|---|---:|---|---|
| [CF 1536B](https://codeforces.com/problemset/problem/1536/B) | 1200 | [SAM 最短失配路径](https://darrenhp.github.io/algo-cp/string/#dp/83) | [cf1536b.cpp](verify/cf1536b.cpp) |
| [CF 126B](https://codeforces.com/problemset/problem/126/B) | 1700 | [第三次出现与 Border 树](https://darrenhp.github.io/algo-cp/string/#dp/82) | [cf126b.cpp](verify/cf126b.cpp) |
| [CF 835D](https://codeforces.com/problemset/problem/835/D) | 1900 | [回文树半长祖先与出现次数](https://darrenhp.github.io/algo-cp/string/#dp/85) | [cf835d.cpp](verify/cf835d.cpp) |
| [CF 873F](https://codeforces.com/problemset/problem/873/F) | 2400 | [反串 SA 与压缩后缀树叶权](https://darrenhp.github.io/algo-cp/string/#dp/84) | [cf873f.cpp](verify/cf873f.cpp) |
| [CF 1207G](https://codeforces.com/problemset/problem/1207/G) | 2700 | [版本树回滚，失配子树求和](https://darrenhp.github.io/algo-cp/string/#dp/59) | [cf1207g.cpp](verify/cf1207g.cpp) |
| [CF 163E](https://codeforces.com/problemset/problem/163/E) | 2800 | [启停模式，失配子树加](https://darrenhp.github.io/algo-cp/string/#dp/58) | [cf163e.cpp](verify/cf163e.cpp) |
| [CF 932G](https://codeforces.com/problemset/problem/932/G) | 2900 | [交错串与等差链计数](https://darrenhp.github.io/algo-cp/string/#dp/60) | [cf932g.cpp](verify/cf932g.cpp) |
| [CF 666E](https://codeforces.com/problemset/problem/666/E) | 3100 | [多文档区间最高词频](https://darrenhp.github.io/algo-cp/string/#dp/62) | [cf666e.cpp](verify/cf666e.cpp) |
| [CF 1037H](https://codeforces.com/problemset/problem/1037/H) | 3200 | [区间字典序后继](https://darrenhp.github.io/algo-cp/string/#dp/57) | [cf1037h.cpp](verify/cf1037h.cpp) |
| [CF 906E](https://codeforces.com/problemset/problem/906/E) | 3300 | [最少翻转与方案恢复](https://darrenhp.github.io/algo-cp/string/#dp/61) | [cf906e.cpp](verify/cf906e.cpp) |
| [CF 700E](https://codeforces.com/problemset/problem/700/E) | 3300 | [最长重复包含链](https://darrenhp.github.io/algo-cp/string/#dp/63) | [cf700e.cpp](verify/cf700e.cpp) |

CF 126B、1536B、835D、873F均可输入短串，直接枚举验证每一项贡献。CF 873F 可点击字符切换终点限制。CF 1536B 的小演示用二元字母表，完整程序按原题使用 26 个小写字母。专题分档反映所讲解法的难度。[对拍代码](tests/classics.cpp) 穷举长度至 12 的二元串，另验证两次出现互不相交的最长子串长度。

[多串统计与重复链测试](tests/sam_queries.cpp) 直接按文档枚举出现次数，并用所有子串上的最长路对拍重复包含链。CF 700E 页面可输入短串，点选状态查看能否延长链。CF 666E 的 document_index.hpp 依赖 sam.hpp，使用 Compro Snippet 时先插入 sam.hpp，再插入 document_index.hpp。

建议成对阅读 1207G 和 163E，在同一个失配树区间上交换更新与查询的方向。再对比 932G 和 906E，观察交错顺序、奇数切点、免费转移和前驱恢复的差异。

[高级接口测试](tests/advanced.cpp) 对拍稠密和稀疏 AC，穷举长度至 12 的二元串计数、长度至 7 的等长二元串对，并实际执行翻转检查恢复结果。可选运行 `CXX=g++ python3 tests/stress.py` 检查深链与长串。上述验证均在本地进行。

## 从 2100 到 3000

1. 用 427D 对比 SA 和 SAM。手算 banana 的 height，再用链接树解释每种子串出现次数。
2. 用 128B 和 235C 练习路径计数、重复权重、按长度定位和去重。
3. 用 710F、1207G 和 163E 练习在线分组、版本树回溯、失配树区间统计。
4. 用 932G 练习回文等差链。用 914F 和 1037H 比较位集与出现位置索引。完成后再做 700E、906E 和 1043G。

## 按需组合模板

在[模板库](https://darrenhp.github.io/algo-cp/string/#code)点「组合模板」，或从专题代码区进入。选中一个预设后可以继续增减组件。带「依赖」的选项由上层组件自动引入。精简模式去掉空行和整行注释，保留函数体和行尾提示。复制或下载的内容是 C++23 模板，不带 main。

本地命令与网站共用 [bundler.js](bundler.js)，可在项目根目录执行以下命令。

```sh
# 只导出后缀自动机核心
node tools/bundle.js sam_core --compact > /tmp/sam_core.hpp
# 组合 SAM、链接树和倍增。binary_lifting 会自动带上 link_tree
node tools/bundle.js sam_core binary_lifting > /tmp/locate.hpp
# 多文档索引，自动带上 SAM、链接树和线段树合并
node tools/bundle.js document_index > /tmp/docs.hpp
# 将所有入口和组件各自导出到一个新目录，重复依赖由头文件保护宏处理
node tools/bundle.js --compact --dir ./bundles
```

`include/string/` 保留原有文件路径和长名称。`modules/` 是维护 SAM 及可复用组件的源码。修改后运行 `node tools/bundle.js --write-sam` 更新兼容版 `snippets/sam.hpp`，测试会检查两者是否一致。命令行批量导出要求目标目录为空，以免覆盖用户文件。

| 场景 | 接口与说明 |
|---|---|
| 只构建 SAM | `cp::SAM<> sam(s)`，也可用 `sam.build(s)` 清空重建。需要前缀编号时用空构造再 `insert(s)` |
| 链接树汇总 | `sam.fold_up(f, op)` 和 `sam.fold_down(f, op)` 不建 HLD，反复查询可复用 `cp::LinkTree tree(sam)` |
| 公共树操作 | `cp::LinkTree::from_ac(ac)`、`from_pam(pam)`、`from_border(border)`，子树区间为 `subtree(v)`，越根跳转和跨树 LCA 返回 −1 |
| 多串最长公共子串 | `cp::longest_common_substring(words)` 在最短串上建 SAM，空集合或含空串时返回空串 |
| 乘积 DP | `cp::product_dp(a,b,init,merge)` 左侧为 SAM 或子序列自动机，右侧还可用 AC、KMP DFA。两边需同一稠密字母表，乘积表使用 O(VW) 空间 |
| 常用短名 | `cp::AC<>`、`cp::PAM<>`、`cp::Subseq<>`、`cp::SA::with_rmq(s)`、`cp::RH`、`cp::DRH` |

对照阅读 [SAM 与 AC 的乘积图](https://darrenhp.github.io/algo-cp/string/#dp/51) 与 [不同公共子序列计数](https://darrenhp.github.io/algo-cp/string/#dp/64)。左侧的转移必须严格前进，右侧可有环。仅统计满足条件的路径时，用 init 指定允许停止的状态，merge 根据题意过滤转移。

## VS Code

安装 Compro Snippet from File，在工作区 settings.json 中填写本机绝对路径并重载窗口。使用批量导出结果时，将路径末尾的 snippets 改为 bundles。

```json
{
  "compro-snippet-from-file.snippetDirectory": "/absolute/path/to/cp_string/snippets",
  "compro-snippet-from-file.snippetExtensions": ["hpp"]
}
```

命令面板运行 Compro Snippet from File 的 Insert snippet。请在全局作用域插入。每个头文件可独立编译。runs、substring_index 和 suffix_tree 的示例另用 suffix_array，online_ac 另用 aho_corasick，sam_lct_hook 另用 sam。模板使用 0 下标和左闭右开区间，默认字母表为小写英文。所有公开接口统一放在 `namespace cp`。旧代码请将 SAM 类型改为 `cp::SuffixAutomaton<>` 等，子序列自动机改为 `cp::SubsequenceAutomaton<>`。随机哈希可能碰撞。哈希使用 128 位整数扩展，测试使用 GNU C++23。

## 开发与验证

```sh
python3 -m http.server 8000 --directory ../../dist
CXX=g++ sh tests/check.sh
# 额外逐个编译、运行网页导出的 DP 示例与基础用法
CXX=g++ sh tests/check.sh --standalone
```

用浏览器访问 http://localhost:8000/ 。测试需要 Node.js 和 GCC，包括独立头文件语法检查、小串随机对拍、SAM 组件测试和网站调用示例。页面直接加载 snippets 和 modules 下的源文件，无需前端构建。topics.js 以追加顺序分配链接编号，新增专题请追加至末尾，在 dp.js 提供同名讲解，并在 app.js 的 groups 登记编号。发布时将通过测试的版本推送至 gh-pages 分支根目录。

### 模板设计与验证范围

[接口速查数据](guide.js) 覆盖 44 个头文件。每个专题的「接口速查」介绍常用入口、扩展方式和边界条件。模板按需组合，独立使用无需安装整个库。带依赖的示例由 [programs.js](programs.js) 拼接。

| 需求 | 直接调用 | 自定义状态或转移 |
|---|---|---|
| 单模式匹配 | KMP.find_all、counts | scan 保留跨块状态，KmpDfa.layers 枚举每层转移 |
| 不同子序列 | distinct_count | dag_dp 只走每种字符最早的可行位置 |
| 回文划分 | Eertree.min_parts | 任意区间定价用 Manacher.partition_dp，统一费用可用 Eertree.partition_dp |
| 文本内出现 | SubstringIndex.count、first | visit_ranges 分段处理，occurrences 输出排序后的所有位置 |
| 后缀树 | longest_repeated | fold_up 汇总叶子，fold_down 继承祖先信息 |
| 异或区间统计 | XorTrie.kth_xor、count_less_xor | 通过 root 的两个版本作差访问子树频次 |

[接口回归测试](tests/review.cpp) 覆盖字面量与高位字节、分块 KMP、区间出现统计、动态 LCP、异或排名、编码恢复等。所有模板均运行网页示例。下列 11 道题另有 Library Checker 本地验证，不能据此推断所有扩展接口都通过了在线评测。

### 核心接口与复现

Trie、AC、PAM 和 SAM 的字符串入口按无符号字节解码。小写字母使用默认参数，全字节串使用模板参数 `<256, 0>`。多组数据可以先 `reserve(总输入长度)` 再反复 `clear()`，清空后旧编号失效。AC 和 SAM 支持 `scan` 分块读取，SAM 要同时保留状态和匹配长度。各专题的「接口速查」和「基础用法」包含更多说明。

`tests/core.cpp` 覆盖高位字节、分块扫描、稀疏转移、整数回文树、限长 border 和子串比较。
[Library Checker 题库](https://github.com/yosupo06/library-checker-problems) 本地验证使用版本 `3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8`。生成输入和参考输出后，从本仓库执行逐文件比较。最短递推允许多解，使用题库生成的 checker 校验。无需向在线评测提交。

```sh
LC_DIR=/path/to/library-checker-problems
(cd "$LC_DIR" && CXX=g++ CXXFLAGS="-O2 -std=c++23" python3 generate.py -p suffixarray number_of_substrings aho_corasick eertree zalgorithm enumerate_palindromes lyndon_factorization runenumerate range_kth_smallest static_range_frequency find_linear_recurrence)
CXX=g++ sh verify/check.sh "$LC_DIR"

# 对同一串构造并统计不同子串数，取五次中位数。参数是串长、字母表大小（1 至 26）
g++ -std=c++23 -O2 -I../../include/string verify/bench.cpp -o /tmp/cp_string_bench
/tmp/cp_string_bench 200000 26
/tmp/cp_string_bench 200000 1
```

## 参考与来源

- [OI Wiki 字符串](https://oi-wiki.org/string/) · [后缀数组](https://oi-wiki.org/string/sa/) · [后缀自动机](https://oi-wiki.org/string/sam/) · [回文树](https://oi-wiki.org/string/pam/)
- [hitonanode/cplib-cpp](https://hitonanode.github.io/cplib-cpp/) 与 [maspypy/library](https://maspypy.github.io/library/) 的封装和专题组织
- SAM、LCT 钩子、相应测试与子序列自动机整理自 darrenhp 的个人竞赛模板。题号、名称及评分来自 [Codeforces API](https://codeforces.com/apiHelp)。
