# Algo CP

竞赛算法库、中文讲解与交互式调试工具。

[在线首页](https://darrenhp.github.io/algo-cp/) · [计算几何](https://darrenhp.github.io/algo-cp/#/geometry) · [模板包](https://darrenhp.github.io/algo-cp/templates.zip)

`topics/` 下的 ds、graph、dp、geometry、string、comb、greedy、game 保留各自的源码、文档、验证程序和提交历史。`playground/` 包含调试工具和专题文章。旧仓库的工作流随源码保留在各自目录，主仓库不会自动执行它们。

### 本地构建

需要 Python 3.9+、Node.js 24 和 npm。在仓库根目录执行

```sh
python3 scripts/build.py
python3 -m http.server 8000 --directory dist
```

打开 http://localhost:8000/ 。首次构建会安装组合数学站的锁定依赖。构建脚本重建根目录下的 `dist/`，可将该目录单独发布到任意静态站子路径。部分实验室依赖 CDN。

### 应用架构

- `web/index.html` 是统一入口。首页、专题列表、讲解、模板和「我的学习」共享同一文档。可直接分享 [重链剖分](https://darrenhp.github.io/algo-cp/#/graph/hld) 和 [凸包](https://darrenhp.github.io/algo-cp/#/geometry/convex_hull) 等链接。
- `scripts/library.py` 将专题源数据转换为按专题加载的 JSON，并按需展开本地 C++ 依赖。`scripts/navigation.py` 生成全站索引、关联关系以及旧版讲解链接的跳转规则。
- `web/reader.js` 负责路由、目录、阅读器和代码面板。收藏与掌握状态保存在当前浏览器的 `algo-cp.v1.saved` 和 `algo-cp.v1.done`。首次使用时尝试读取能匹配的旧记录，不修改旧字段。旧版练习题状态仍由专用训练界面管理。
- 实验室、独立长文、博弈工具和各专题的扩展界面在主应用内嵌入，保留原有脚本与样式。它们与统一阅读器分别维护。

### 专题与分类

顶部横幅可直接切换八个专题。专题页可按知识分类、学习进度及原有难度分档筛选。手机上点击「展开」可查看全部分类。阅读页的上一篇和下一篇按同一分类内的顺序排列。

构建时 `scripts/categories.py` 从各专题的原始目录与数据中提取分类。新增讲解时请同步更新对应目录。构建会检查每个条目是否恰好归入一个二级分类。

### 维护说明

- 首页及计算几何界面位于 `web/`，几何页根据 `topics/geometry/MODULES.md` 和头文件生成，下载和复制时已展开本地依赖。
- 模板包按专题存放。原有命名空间和头文件布局保持兼容。`snippets/main.cpp` 是起始模板，与各专题源码分开维护。
- 运行 `CXX=g++-16 sh topics/geometry/tests/check.sh` 验证几何库。其余专题的测试方法见各目录 README。
- 正式站点由本仓库的 GitHub Pages 发布，部署不依赖旧仓库。

### 全站导航与发布

首页可切换四条跨专题学习路线。各专题用顶部「全站搜索」或 Alt + K 打开导航，带有关联的讲解可以直接跳到相关算法。索引由 `scripts/navigation.py` 在构建时生成。

运行 `sh scripts/publish.sh` 将构建结果推送到本仓库的 `gh-pages` 分支。GitHub Pages 的来源应设为该分支的根目录。发布脚本不会更改仓库可见性。
