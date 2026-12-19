// 网站复制与本地独立编译测试共用此依赖表和拼接逻辑。
const solutionTopics = { "1037H": 57, "163E": 58, "1207G": 59, "932G": 60, "906E": 61, "666E": 62, "700E": 63 };
const extraHeaders = {
  document_index: "sam",
  fail_index: "aho_corasick",
  paired_palindrome: "eertree",
  range_successor: "sam",
  persistent_string: "brackets",
  sam_lct_hook: "sam",
  runs: "suffix_array",
  suffix_tree: "suffix_array",
  substring_index: "suffix_array",
  online_ac: "aho_corasick",
};
function dependency(t) {
  return t.title === "SAM 与 AC 的乘积图"
    ? "aho_corasick"
    : extraHeaders[t.file];
}
function program(t, load, usage = false) {
  const deps = [dependency(t), t.file].filter(Boolean);
  const includes = [
    "algorithm",
    "cassert",
    "cmath",
    "functional",
    "numeric",
    "string",
    "unordered_map",
    "unordered_set",
    "vector",
  ];
  return Promise.all(deps.map(load)).then((headers) =>
    [
      ...includes.map((h) => "#include <" + h + ">"),
      ...headers.map((h) => h.replace(/^#pragma once\s*/m, "")),
      "int main() {",
      ...(usage ? examples[t.file] : dpExamples[t.title])
        .split("\n")
        .map((line) => "    " + line),
      "}",
      "",
    ].join("\n"),
  );
}

// 展开评测程序引用的本库头文件，保留标准库 include 和完整输入输出。
async function standaloneSolution(driver, load) {
  const include = /^#include "([a-z_0-9]+)\.hpp"$/gm;
  const headers = new Map();
  for (const [, name] of driver.matchAll(include)) {
    if (!headers.has(name))
      headers.set(name, (await load(name)).replace(/^#pragma once\s*/m, ""));
  }
  return driver.replace(include, (_, name) => headers.get(name));
}
