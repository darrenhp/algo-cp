# algo-cp

算法竞赛工作区。用 VS Code 打开仓库根目录。

- C++23 编译器使用 Homebrew 的 `g++-16`。LLDB 调试前先将程序编译到 `build/Debug/outDebug`。
- CPH 和 CPH-NG 的起始模板为 `snippets/main.cpp`。Compro Snippet from File 从 `snippets/` 读取代码。
- 如果移动仓库，请在 `.vscode/settings.json` 中更新 `cph.general.defaultLanguageTemplateFileLocation` 和 `compro-snippet-from-file.snippetDirectory` 的绝对路径。
- 可选的外部参考库清单在 `config/git-list.txt`。运行 `bash tools/sync_repos.sh` 会将它们同步到 Git 忽略的 `tpl/`。运行前请检查脚本中的自动推送设置。

## 竞赛算法库第一版

[在线首页](https://darrenhp.github.io/algo-cp-tools/algo-cp/) · [计算几何](https://darrenhp.github.io/algo-cp-tools/algo-cp/geometry/) · [模板包](https://darrenhp.github.io/algo-cp-tools/algo-cp/templates.zip)

`topics/` 下的 ds、graph、dp、geometry、string、comb、greedy、game 保留各自的源码、文档、验证程序和提交历史。`playground/` 包含调试工具和专题文章。旧仓库的工作流随源码保留在各自目录，主仓库不会自动执行它们。

### 本地构建

需要 Python 3.9+、Node.js 24 和 npm。在仓库根目录执行

```sh
python3 scripts/build.py
python3 -m http.server 8000 --directory dist
```

打开 http://localhost:8000/ 。首次构建会安装组合数学站的锁定依赖。构建脚本重建根目录下的 `dist/`，可将该目录单独发布到任意静态站子路径。部分实验室依赖 CDN。

### 维护说明

- 首页及计算几何界面位于 `web/`，几何页根据 `topics/geometry/MODULES.md` 和头文件生成，下载和复制时已展开本地依赖。
- 模板包按专题存放。原有命名空间和头文件布局保持兼容。VS Code 的 `snippets/main.cpp` 是起始模板，与各专题源码分开维护。
- 运行 `CXX=g++-16 sh topics/geometry/tests/check.sh` 验证几何库。其余专题的测试方法见各目录 README。
- 当前临时发布位置是 algo-cp-tools 的独立子目录。迁移到正式站点并核对旧链接之前请保留原发布仓库。

### 全站导航与发布

首页可切换四条跨专题学习路线。各专题用顶部「全站搜索」或 Alt + K 打开导航，带有关联的讲解可以直接跳到相关算法。索引由 `scripts/navigation.py` 在构建时生成。

运行 `sh scripts/publish.sh` 将构建结果推送到本仓库的 `gh-pages` 分支。GitHub Pages 的来源应设为该分支的根目录。发布脚本不会更改仓库可见性。
