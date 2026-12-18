// 网站复制与本地独立编译测试共用此依赖表和拼接逻辑。
const extraHeaders = {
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
