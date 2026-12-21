# algo-cp

算法竞赛工作区。用 VS Code 打开仓库根目录。

- C++23 编译器使用 Homebrew 的 `g++-16`。LLDB 调试前先将程序编译到 `build/Debug/outDebug`。
- CPH 和 CPH-NG 的起始模板为 `snippets/main.cpp`。Compro Snippet from File 从 `snippets/` 读取代码。
- 如果移动仓库，请在 `.vscode/settings.json` 中更新 `cph.general.defaultLanguageTemplateFileLocation` 和 `compro-snippet-from-file.snippetDirectory` 的绝对路径。
- 可选的外部参考库清单在 `config/git-list.txt`。运行 `bash tools/sync_repos.sh` 会将它们同步到 Git 忽略的 `tpl/`。运行前请检查脚本中的自动推送设置。
