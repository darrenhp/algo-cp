# CP String · 字符串算法库

[打开 GitHub Pages](https://darrenhp.github.io/cp_string/) · [C++17 模板目录](snippets/)

按知识分类浏览，也可按六个学习阶段筛选。题单采用 Codeforces problemset.problems 在 2026-12-19 返回的评分。相关练习也包含前置题和拓展题。收藏与进度只保存在本地浏览器。

## [SA-IS 诱导排序](https://darrenhp.github.io/cp_string/#map/54)

`snippets/suffix_array.hpp` 同时提供倍增和 SA-IS。原构造器不变，两种构造方法返回相同的 sa、rank、height 和查询接口。

```cpp
cp::SuffixArray a("banana");                       // 倍增
auto b = cp::SuffixArray::sais("banana", true);   // SA-IS，并建立 RMQ
auto c = cp::SuffixArray::sais(std::vector<int>{2,0,1}, 2);
assert(a.sa == b.sa && b.lcp(1, 3) == 3);
```

字符串按无符号字节排序，整数序列取值为 [0, upper]。SA-IS 对有界字母表为线性时间，稀疏大值域需要先离散化。调用 lcp 或 interval 前需开启 RMQ 或另行调用 build_rmq()，该步骤额外使用 O(n log n) 时间和空间。

## [DP 专题](https://darrenhp.github.io/cp_string/#dp)

每篇给出一个建模任务、初始状态、转移、依赖顺序与边界样例。58 篇文章都提供对应任务的 DP 示例。代码区可切换到基础用法和各个头文件，DP 时间界与基础算法的复杂度分开标注。「复制可运行示例」将依赖和 main 合成一个文件，断言通过时没有输出。

| 结构 | 接口 | 遍历方向 |
| --- | --- | --- |
| [Border 树](https://darrenhp.github.io/cp_string/#dp/48) | `fold_up`、`fold_down`、`jump`、`common_border` | 前缀长度倒序汇总，正序继承 |
| [Trie](https://darrenhp.github.io/cp_string/#dp/49) | `tree_dp` | 倒序合并有效子树，可传背包数组 |
| [SAM](https://darrenhp.github.io/cp_string/#dp/47) | `dag_dp`、`link_tree::fold_up` | 分清字符边和后缀链接 |
| [AC 自动机](https://darrenhp.github.io/cp_string/#dp/24) | `fold_up`、`fold_down`、`layers`、`count_avoiding` | 失配树按 BFS 序处理，补全字符边后按读入长度分层 |
| [KMP](https://darrenhp.github.io/cp_string/#dp/16) | `max_matches`、`layers` | 保留接受态的出边，允许重叠 |
| [子序列自动机](https://darrenhp.github.io/cp_string/#dp/10) | `distinct_count`、`dag_dp` | 每个字符只选最早的可用位置 |
| [回文划分](https://darrenhp.github.io/cp_string/#dp/33) | `partition_dp`、`min_parts`、`count_parts` | 任意段代价用 Manacher，加一段的统一转移用 Eertree |

## 持久化与综合题

| 专题 | 直接入口 | 适用条件 |
|---|---|---|
| [大字符集 AC](https://darrenhp.github.io/cp_string/#dp/55) | `cp::SparseAC<long long>` | 整数或可排序词元，静态字典，未知符号回根 |
| [可持久化字符串](https://darrenhp.github.io/cp_string/#dp/56) | `cp::PersistentString tree(id, lift, join)` | 可从任意版本增删、替换和翻转，区间摘要合并须满足结合律 |
| [区间字典序后继](https://darrenhp.github.io/cp_string/#dp/57) | `cp::RangeSuccessor idx(sam, ids, samlib::endpos_tree(n))` | 单个静态小写文本，配合 sam.hpp 使用 |

[CF 1037H](https://codeforces.com/problemset/problem/1037/H) 的[完整输入输出代码](verify/cf1037h.cpp)可在文章末尾复制为单文件，也可执行 `node tests/examples.js --cf1037h > /tmp/security.cpp`。本地验证包含题面示例及随机区间暴力对拍，未提交在线评测。

[分支版本测试](tests/versions.cpp) 检查 5,000 次随机编辑后的历史文本与括号 DP、500 组整数模式集合和 20,000 次区间后继查询。Library Checker 的 aho_corasick 数据会分别验证稠密和稀疏两个实现。

## 从 2100 到 3000

1. 用 427D 对比 SA 和 SAM。手算 banana 的 height，再用链接树解释每种子串出现次数。
2. 用 128B 和 235C 练习路径计数、重复权重、按长度定位和去重。
3. 用 710F、1207G 和 163E 练习在线分组、版本树回溯、失配树区间统计。
4. 用 932G 练习回文等差链。用 914F 和 1037H 比较位集与出现位置索引。完成后再做 700E、906E 和 1043G。

## VS Code

安装 Compro Snippet from File，在工作区 settings.json 中填写本机绝对路径并重载窗口。

```json
{
  "compro-snippet-from-file.snippetDirectory": "/absolute/path/to/cp_string/snippets",
  "compro-snippet-from-file.snippetExtensions": ["hpp"]
}
```

命令面板运行 Compro Snippet from File 的 Insert snippet。请在全局作用域插入。每个头文件可独立编译。runs、substring_index 和 suffix_tree 的示例另用 suffix_array，online_ac 另用 aho_corasick，sam_lct_hook 另用 sam。模板使用 0 下标和左闭右开区间，默认字母表为小写英文。大多数接口在 cp 命名空间，SAM 工具箱使用 samlib，subsequence_automaton 保持原全局接口。随机哈希可能碰撞。哈希使用 128 位整数扩展，测试使用 GNU C++17。

## 开发与验证

```sh
python3 -m http.server 8000
CXX=g++ sh tests/check.sh
# 额外逐个编译、运行网页导出的 DP 示例与基础用法
CXX=g++ sh tests/check.sh --standalone
```

用浏览器访问 http://localhost:8000/ 。测试需要 Node.js 和 GCC，包括独立头文件语法检查、小串随机对拍、SAM 组件测试和网站调用示例。页面直接加载 snippets 下的源文件，无需构建。topics.js 以追加顺序分配链接编号，新增专题请追加至末尾，在 dp.js 提供同名讲解，并在 app.js 的 groups 登记编号。发布时将通过测试的版本推送至 gh-pages 分支根目录。

### 模板设计与验证范围

[接口速查数据](guide.js) 覆盖 33 个头文件。每个专题的「接口速查」介绍常用入口、扩展方式和边界条件。模板按需组合，独立使用无需安装整个库。带依赖的示例由 [programs.js](programs.js) 拼接。

| 需求 | 直接调用 | 自定义状态或转移 |
|---|---|---|
| 单模式匹配 | KMP.find_all、counts | scan 保留跨块状态，KmpDfa.layers 枚举每层转移 |
| 不同子序列 | distinct_count | dag_dp 只走每种字符最早的可行位置 |
| 回文划分 | Eertree.min_parts | 任意区间定价用 Manacher.partition_dp，统一费用可用 Eertree.partition_dp |
| 文本内出现 | SubstringIndex.count、first | visit_ranges 分段处理，occurrences 输出排序后的所有位置 |
| 后缀树 | longest_repeated | fold_up 汇总叶子，fold_down 继承祖先信息 |
| 异或区间统计 | XorTrie.kth、count_less | 通过 root 的两个版本作差访问子树频次 |

[接口回归测试](tests/review.cpp) 覆盖字面量与高位字节、分块 KMP、区间出现统计、动态 LCP、异或排名、编码恢复等。所有模板均运行网页示例。下列 8 道题另有 Library Checker 本地验证，不能据此推断所有扩展接口都通过了在线评测。

### 核心接口与复现

Trie、AC、PAM 和 SAM 的字符串入口按无符号字节解码。小写字母使用默认参数，全字节串使用模板参数 `<256, 0>`。多组数据可以先 `reserve(总输入长度)` 再反复 `clear()`，清空后旧编号失效。AC 和 SAM 支持 `scan` 分块读取，SAM 要同时保留状态和匹配长度。各专题的「接口速查」和「基础用法」包含更多说明。

`tests/core.cpp` 覆盖高位字节、分块扫描、稀疏转移、整数回文树、限长 border 和子串比较。
[Library Checker 题库](https://github.com/yosupo06/library-checker-problems) 本地验证使用版本 `3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8`。生成输入和参考输出后，从本仓库执行逐文件比较。无需向在线评测提交。

```sh
LC_DIR=/path/to/library-checker-problems
(cd "$LC_DIR" && CXX=g++ CXXFLAGS="-O2 -std=c++17" python3 generate.py -p suffixarray number_of_substrings aho_corasick eertree zalgorithm enumerate_palindromes lyndon_factorization runenumerate)
CXX=g++ sh verify/check.sh "$LC_DIR"

# 对同一串构造并统计不同子串数，取五次中位数。参数是串长、字母表大小（1 至 26）
g++ -std=c++17 -O2 -Isnippets verify/bench.cpp -o /tmp/cp_string_bench
/tmp/cp_string_bench 200000 26
/tmp/cp_string_bench 200000 1
```

## 参考与来源

- [OI Wiki 字符串](https://oi-wiki.org/string/) · [后缀数组](https://oi-wiki.org/string/sa/) · [后缀自动机](https://oi-wiki.org/string/sam/) · [回文树](https://oi-wiki.org/string/pam/)
- [hitonanode/cplib-cpp](https://hitonanode.github.io/cplib-cpp/) 与 [maspypy/library](https://maspypy.github.io/library/) 的封装和专题组织
- SAM、LCT 钩子、相应测试与子序列自动机整理自 darrenhp 的个人竞赛模板。题号、名称及评分来自 [Codeforces API](https://codeforces.com/apiHelp)。
