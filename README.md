# Algo CP

[算法库](https://darrenhp.github.io/algo-cp/) · [实验室](https://darrenhp.github.io/algo-cp/#/lab) · [第三方来源与许可](THIRD_PARTY_NOTICES.md)

面向 GNU C++23 的竞赛模板库。网站按知识点组织讲解，一个模板可以供多个专题复用。数学菜单包含数论、组合数学、多项式与生成函数、线性代数、概率论与期望。搜索算法收在「其他」，离线与分块、莫队收在「数据结构」，计算几何位于导航末尾。

[三库功能复核](docs/cross-review.md) · [两库补齐与复用表](docs/template-coverage.md) · [API 与区间约定](docs/api-review.md) · [cplib-cpp 功能对照](docs/cplib-review.md) · [maspypy 功能对照](docs/maspypy-review.md) · [suisen-cp 功能对照](docs/suisen-review.md)

## 使用模板

所有算法源码都在 [include/](include/)。从仓库根目录编译时用 `g++ -std=c++23 -Iinclude main.cpp`。类型采用 PascalCase，常见缩写如 HLD、FFT 保留大写。多数接口位于 `cp`，几何使用 `geo`。

```cpp
#include <bits/stdc++.h>
#include "ds/monoid.hpp"
#include "ds/segtree.hpp"
using namespace std;

int main() {
    vector<int> a{5, 2, 9, 1};
    cp::SegTree<cp::SumMonoid<int>> sums(a);
    auto bounds = cp::make_segtree<cp::MinMaxMonoid<int>>(a);
    auto [mn, mx] = bounds.prod(1, 3);
    cout << sums.prod(1, 3) << ' ' << mn << ' ' << mx << '\n'; // 11 2 9
}
```

若数组元素已经是节点类型，用构造函数即可。`make_segtree<M>(a)` 会逐项调用 `M::leaf`。也可以传入自己的转换函数，如 `cp::make_segtree<cp::SumMonoid<long long>>(a, [](int x) { return 1LL*x*x; })`。

使用 Compro Snippets 时，可以把构建产物 `dist/library` 设为片段目录，扩展名选 `hpp`。网页复制和片段目录都省略了标准库头，保留 PBDS 头和项目内的相对 `#include`。标准库和断言由自己的起始模板提供。手工拼接时按依赖顺序插入代码，去掉已经插入的本地引用。按文件使用时保持相对路径。代码面板列出直接依赖、全部依赖数和最长引用链，入口自身为第 0 层。

区间加、乘、赋值与求和、最值，搜索 [RangeSegTree](https://darrenhp.github.io/algo-cp/#/ds/range_segtree) 即可。只需一份 [range_segtree.hpp](include/ds/range_segtree.hpp)，用 `cp::RangeSegTree t(a)` 直接读数组。取模求和、区间二分和自定义标记的选法见[懒线段树](docs/api-review.md#懒线段树)。

调用示例需要额外模板时，示例上方会列出可点击的头文件。例如[树上字符串与路径回文](https://darrenhp.github.io/algo-cp/#/string/path_hash)还需要 HLD 和线段树。只用字符串哈希幺半群时可以省去这两项。

## 工程结构

| 目录 | 内容 |
| --- | --- |
| [include/](include/) | 唯一的算法头文件源码。内部辅助文件在 `graph/detail` 和 `string/modules` |
| [snippets/](snippets/) | 个人起始模板 `main.cpp` |
| [topics/](topics/) | 讲解、示例、专题测试、交互练习及其数据转换工具 |
| [web/](web/) | 统一的导航、二级分类、阅读器、代码面板和实验室界面 |
| [playground/](playground/) | 实验室计算模块与专题文章 |
| [scripts/](scripts/) | 构建、依赖检查、验证与发布 |
| [合集验证](.github/workflows/check.yml) | 主分支及拉取请求的构建和测试 |

## 构建与验证

需要 Python 3.9 及以上版本、Node.js 24、npm 和支持 C++23 的 GCC。首次构建时按锁文件安装依赖。

```sh
python3 scripts/build.py
python3 -m http.server 8000 --directory dist
```

打开 <http://localhost:8000/>。构建时 `scripts/dependencies.py` 检查缺失依赖和循环引用，`scripts/library.py` 转换讲解数据，`scripts/categories.py` 和 `scripts/subjects.py` 生成二级分类，`scripts/navigation.py` 校验导航。实验室部分绘图引擎和计算器依赖 CDN。

```sh
export CXX=g++
python3 scripts/test_review.py
python3 scripts/test_lessons.py
python3 scripts/test_package.py
"$CXX" -std=c++23 -O1 -D_GLIBCXX_ASSERTIONS -Iinclude scripts/test_extensions.cpp -o /tmp/algo-cp-extensions
/tmp/algo-cp-extensions
"$CXX" -std=c++23 -O1 -D_GLIBCXX_ASSERTIONS -Iinclude scripts/test_variants.cpp -o /tmp/algo-cp-variants
/tmp/algo-cp-variants
"$CXX" -std=c++23 -O1 -D_GLIBCXX_ASSERTIONS -Iinclude scripts/test_catalog.cpp -o /tmp/algo-cp-catalog
/tmp/algo-cp-catalog
"$CXX" -std=c++23 -O1 -D_GLIBCXX_ASSERTIONS -Iinclude scripts/test_supplements.cpp -o /tmp/algo-cp-supplements
/tmp/algo-cp-supplements
"$CXX" -std=c++23 -O1 -D_GLIBCXX_ASSERTIONS -Iinclude scripts/test_series_paths.cpp -o /tmp/algo-cp-series_paths
"$CXX" -std=c++23 -O1 -D_GLIBCXX_ASSERTIONS -Iinclude scripts/test_coverage.cpp -o /tmp/algo-cp-coverage
/tmp/algo-cp-series_paths
/tmp/algo-cp-coverage
"$CXX" -std=c++23 -O1 -D_GLIBCXX_ASSERTIONS -Iinclude scripts/test_cross.cpp -o /tmp/algo-cp-cross
/tmp/algo-cp-cross
"$CXX" -std=c++23 -O1 -D_GLIBCXX_ASSERTIONS -Iinclude scripts/test_boundaries.cpp -o /tmp/algo-cp-boundaries
/tmp/algo-cp-boundaries
"$CXX" -std=c++23 -O1 -D_GLIBCXX_ASSERTIONS -Iinclude scripts/test_graph_review.cpp -o /tmp/algo-cp-graph_review
/tmp/algo-cp-graph_review
"$CXX" -std=c++23 -O1 -D_GLIBCXX_ASSERTIONS -Iinclude scripts/test_reuse.cpp -o /tmp/algo-cp-reuse
/tmp/algo-cp-reuse
"$CXX" -std=c++23 -O0 -D_GLIBCXX_ASSERTIONS -Iinclude/game topics/game/tests/test_all.cpp -o /tmp/algo-cp-game
/tmp/algo-cp-game
"$CXX" -std=c++23 -O1 -DNDEBUG -Iinclude/game topics/game/tests/test_all.cpp -o /tmp/algo-cp-game-release
/tmp/algo-cp-game-release
node topics/dp/tests/integration/check.js
```

第一项执行讲解示例及随机对拍。第二项检查网页与模板包一致性、类名和头文件，按网页标明的依赖逐个编译补充讲解中的示例，再对模板做独立编译与正逆序全量组合编译。随后执行扩展模板随机对拍，最后运行跨专题例题。

可选浏览器验收需要 Chrome 和 playwright-core。在本地服务启动后运行 `node scripts/test_site.cjs`。

运行 `sh scripts/publish.sh` 将主站构建产物发布到该仓库的 `gh-pages` 分支。生成的网页、压缩包和缓存无需提交到主分支。

## 参考与致谢

感谢各上游作者。引用路径标在对应模板内，适用范围、版权声明、许可原文及待核实的来源见 [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)。分发第三方代码时一并保留适用声明。
