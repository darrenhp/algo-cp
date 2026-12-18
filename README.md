# String Lab · 字符串算法图谱

[打开 GitHub Pages](https://darrenhp.github.io/cp_string/) · [C++17 模板目录](snippets/)

图谱按学习阶段分为六档，默认打开 2100–2400。题单采用 Codeforces problemset.problems 在 2026-12-19 返回的评分。相关练习也包含前置题和拓展题。进度只保存在本地浏览器。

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

命令面板运行 Compro Snippet from File 的 Insert snippet。请在全局作用域插入。每个头文件可独立编译。runs 的调用示例另用 suffix_array，sam_lct_hook 的示例另用 sam。模板使用 0 下标和左闭右开区间，默认字母表为小写英文。大多数接口在 cp 命名空间，SAM 工具箱使用 samlib，subsequence_automaton 保持原全局接口。随机哈希可能碰撞。哈希使用 128 位整数扩展，测试使用 GNU C++17。

## 开发与验证

```sh
python3 -m http.server 8000
CXX=g++ sh tests/check.sh
```

用浏览器访问 http://localhost:8000/ 。测试需要 Node.js 和 GCC，包括独立头文件语法检查、小串随机对拍、SAM 组件测试和网站调用示例。页面直接加载 snippets 下的源文件，无需构建。topics.js 以追加顺序分配链接编号，新增专题请追加至末尾。发布时将通过测试的版本推送至 gh-pages 分支根目录。

## 参考与来源

- [OI Wiki 字符串](https://oi-wiki.org/string/) · [后缀数组](https://oi-wiki.org/string/sa/) · [后缀自动机](https://oi-wiki.org/string/sam/) · [回文树](https://oi-wiki.org/string/pam/)
- [hitonanode/cplib-cpp](https://hitonanode.github.io/cplib-cpp/) 与 [maspypy/library](https://maspypy.github.io/library/) 的封装和专题组织
- SAM、LCT 钩子、相应测试与子序列自动机整理自 darrenhp 的个人竞赛模板。题号、名称及评分来自 [Codeforces API](https://codeforces.com/apiHelp)。
