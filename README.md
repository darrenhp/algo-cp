# CP DS · 数据结构算法库

[在线网站](https://darrenhp.github.io/cp_ds/) · [训练题单](https://darrenhp.github.io/cp_ds/#road) · [离线网站](docs/index.html) · [63 份 C++20 模板](snippets/) · [下载模板包](https://darrenhp.github.io/cp_ds/cp-ds-snippets.zip) · [分段路线](ROADMAP.md) · [随机对拍](tests/random.cpp)

下载仓库后用浏览器打开 `docs/index.html`，搜索、筛选、源码和交互示例均可离线使用。整包下载需保留同目录下的 ZIP。收藏、主题、已掌握模板与练习进度保存在当前浏览器。

## 从 2100 到 3000

首页的「从题面选结构」按操作类型比较候选算法。点击线段树的叶子可以沿路径核对祖先区间和。训练题单按六档组织，收录 85 道去重后的相关练习与拓展题。CF 标签为建议学习难度，题目可能还需要额外建模。

| 阶段 | 练习 | 复盘问题 |
| --- | --- | --- |
| 1800–2199 | 树状数组二分、区间仿射、最大子段和、主席树 | 负频数会破坏哪一步？覆盖和加法应按什么顺序复合？ |
| 2200–2499 | 小波矩阵、整体二分、回滚莫队、CDQ、隐式 Treap | 同一个第 k 小问题，哪些解法能在线查询？哪些操作会改变元素的下标？ |
| 2500–2799 | Beats、树套树、Slope Trick | 更新何时能停在当前节点？预先知道哪些坐标可以节约内存？ |
| 2800+ | 历史最大值、分层位图、动态锦标赛树 | 是否丢失了中间状态？时间倒退时哪些证明会失效？ |

可从 `#chairman` 开始，拖动两个端点和排名，观察每层左右子树的计数差。再用 `#wavelet_matrix` 与 `#parallel_bs` 解决同一题。加入单点修改后，切换到 `#dynamic_kth`，检查整体二分如何保留修改与询问的先后次序。树剖、LCT、动态连通性等专题见 [CP Graph](https://darrenhp.github.io/cp_graph/)。

## 倍增与区间修改

| 题面 | 模板 | 关键约定 |
| --- | --- | --- |
| 从状态 v 出发，求第 k 步落点 | [BinaryLifting](snippets/binary_lifting.hpp) | 终止状态为 -1，支持 64 位无符号步数 |
| 同时累加权值或按先后顺序复合 | [Doubling](snippets/doubling.hpp) | 离开状态时计权，终止后不再累计 |
| 需要环、入环点和有向距离 | [CP Graph 的 FunctionalGraph](https://darrenhp.github.io/cp_graph/#functional_graph) | 每个点恰有一个后继 |
| 区间变换与区间聚合 | [通用懒线段树](snippets/lazy_segtree.hpp) | composition(f,g) 先执行 g 再执行 f |
| 区间变换与单点查询 | [对偶线段树](snippets/dual_segtree.hpp) | 按时间复合标记，无需区间合并 |
| 从任意历史版本区间加 | [可持久化懒线段树](snippets/persistent_lazy_segtree.hpp) | 初始数组全零，查询不分配新节点 |

在网站搜索 `lazy_segtree` 后可交换覆盖、加法和乘法的顺序，核对区间和与复合标记。搜索 `doubling` 可逐步观察转移块、落点与路径权值。

## 比赛使用

所有头文件平铺在 [snippets/](snippets/)，不依赖本地公共头。下载的头文件保留 `#pragma once`，网站复制的版本去掉这一行，便于直接贴到 main 前。点击「复制可运行示例」可以一起复制带断言的 main。

```cpp
#include "snippets/chairman.hpp"

int main() {
    Chairman<int> t({4, 1, 4, 2});
    assert(t.kth(1, 4, 1) == 2);
    assert(t.count_less(0, 4, 4) == 2);
}
```

下标和排名从 0 开始，序列使用左闭右开区间。KD 树按闭矩形报告点。各文件开头注明参数、边界和示例。KTT、凸包和李超树示例使用 GCC 与 Clang 的 `__int128`。

VS Code 的 Compro Snippet from File 可直接指向解压后的目录。

```json
{
  "compro-snippet-from-file.snippetDirectory": "/path/to/cp_ds/snippets",
  "compro-snippet-from-file.snippetExtensions": ["hpp"]
}
```

## 构建与校验

Python 3.9+，构建无需安装前端依赖。新增模板时在 `snippets/` 放置独立头文件，在 `web/catalog.json` 登记同名 id、讲解、题号和调用示例。同步更新头文件中的用法注释。构建时检查目录与清单一一对应。

```sh
python3 tools/build.py
CXX=clang++ python3 tools/build.py --test
CXX=g++ python3 tools/build.py --test
```

测试会逐份编译运行网页示例，再将所有头文件放进同一翻译单元执行随机对拍。[扩展测试](tests/extensions.cpp) 还会单独检查终止状态、非交换聚合、双向二分、历史分支和重复元素。练习链接供训练使用，示例只覆盖接口调用，未提交在线评测。

安装 Playwright 与 Chromium 后可选运行 `node tests/browser.cjs`，检查离线页面、筛选、剪贴板、下载和移动端布局。

## 来源

- 页面与离线构建方式改编自 [darrenhp/cp_graph](https://github.com/darrenhp/cp_graph/tree/9024ff78d339cac41d58acf0baa33e72885e81ea)。
- 部分实现改编自 [hitonanode/cplib-cpp](https://github.com/hitonanode/cplib-cpp/tree/d6b5225cd27427b4c99ac6d3579df42f0d4dd9f6)，头文件注明上游路径并保留 [MIT 许可](LICENSE.hitonanode)。其中 ACL 系列源自 [AtCoder Library](https://github.com/atcoder/ac-library)。
- 二维树状数组、可并堆和带修莫队改编自本地 darrenhp-ex。动态锦标赛树参考同目录的接口和 [CF 82094](https://codeforces.com/blog/entry/82094)。主席树、线段树合并、分块和隐式 Treap 等结合个人笔记重新实现。
