# CP Comb · 组合数学算法库

[算法库](https://darrenhp.github.io/cp_comb/) · [学习路线](https://darrenhp.github.io/cp_comb/#roadmap) · [使用指南](https://darrenhp.github.io/cp_comb/#guide) · [独立模板](snippets/)

中文竞赛组合数学讲解与 C++17 模板。CF 分段是学习顺序的粗略建议。模板按常用操作组织，同一类的多篇讲解共用一份实现。

## 使用模板

### Compro Snippet from File

将 [snippets](snippets/) 整个目录复制到现有片段库，或在 VS Code 的 settings.json 中合并以下设置，把路径换成实际绝对路径。

```json
{
  "compro-snippet-from-file.snippetDirectory": "/path/to/cp_comb/snippets",
  "compro-snippet-from-file.snippetExtensions": ["hpp"]
}
```

重新打开 VS Code，执行 `compro-snippet-from-file: Insert snippet`，选择文件并插入到全局作用域。每个文件包含标准头和已展开的本地依赖，有宏保护，允许多个片段共用同一个 ModInt。网站的复制按钮使用相同内容。

### 直接包含

用 GCC 或 Clang 加 `-std=c++17 -Iinclude`，仅包含需要的模块。一个翻译单元内选择 include 或 snippets 其中一套。

```cpp
#include "counting.hpp"
#include "sequences.hpp"

int main() {
    using namespace comb;
    mint::reserve(200000);
    std::cout << mint::C(10, 3) << '\n';              // 120
    std::cout << Counting<>::bounded(5, 3, 2) << '\n'; // 3
    std::cout << Sequences<>::bell(5)[5] << '\n';      // 52
}
```

| 头文件 | 入口与用途 |
| --- | --- |
| [modint](include/modint.hpp) | ModInt&lt;P&gt;、mint，四则运算、负指数、try_inv、模平方根、原根、阶乘缓存、排列组合、Lucas |
| [counting](include/counting.hpp) | Counting，反射法、Narayana、错排、不动点、有界隔板、二项式反演 |
| [paths](include/paths.hpp) | Paths，障碍格路径 |
| [sequences](include/sequences.hpp) | Sequences，两类斯特林数、Bell 数、整数拆分 |
| [sets](include/sets.hpp) | Sets，子集和、位运算卷积、不交子集卷积 |
| [ntt](include/ntt.hpp) | NTT，原地变换和卷积 |
| [fps](include/fps.hpp) | FPS、Poly，微积分、逆、对数、指数、幂、开方、除法和平移 |
| [lagrange](include/lagrange.hpp) | Lagrange，隐式树方程系数提取 |
| [recurrence](include/recurrence.hpp) | Recurrence，Berlekamp–Massey、Bostan–Mori |
| [interpolation](include/interpolation.hpp) | Interpolation，连续整数点插值和幂和 |
| [trees](include/trees.hpp) | Trees，Prüfer、Cayley、加权矩阵树、LGV 用行列式 |
| [burnside](include/burnside.hpp) | Burnside，项链与手链 |
| [prime_power](include/prime_power.hpp) | PrimePower&lt;P,Q&gt;，模小素数幂 Q 的组合数 |
| [mobius](include/mobius.hpp) | Mobius，矩形 gcd 计数 |

默认 mint 为 ModInt&lt;998244353&gt;。阶乘表要求下标小于素数模数，Lucas 适合小素数，超大 n 和小 k 用 C_large。多项式按升幂存储，精度 n 截断到 xⁿ 之前。卷积补零长度必须整除 P−1，默认最多 2²³，FPS 中间乘积也受此限制。使用其他模数时按题目核对可逆性与变换长度。

## 维护与发布

需要 Node.js 24、npm 和 GCC 或 Clang。

```sh
npm ci
npm run build
npm test
python3 -m http.server 8000 --directory dist
```

- 修改 [include](include/) 和 [web/topics.txt](web/topics.txt)，运行构建同步 snippets、tests/examples.cpp 和 dist。提交前检查生成文件。
- 每篇讲解一行，以竖线分隔，字段依次为锚点、模块、标题、参考分、复杂度、问题、思路、公式、推导、限制、断言表达式、样例解释、搜索关键词。以 # 开头的行划分主题。
- 测试包括各头文件独立编译、讲解示例运行、随机对拍和恒等式检查。尚未进行在线评测。
- 在本地运行 `bash scripts/publish.sh` 会重新构建、测试并将静态产物推送到 origin 的 gh-pages 分支。GitHub Pages 的发布源为该分支根目录。脚本使用当前工作区内容，不修改 main 分支。

接口组织参考 [hitonanode/cplib-cpp](https://hitonanode.github.io/cplib-cpp/)，专题参考 [maspypy/library](https://maspypy.github.io/library/)。页面使用 KaTeX、highlight.js 与 Lucide。
