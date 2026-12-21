// 网站复制与本地独立编译测试共用此依赖表和拼接逻辑。
const solutionTopics = { "126B": 82, "1536B": 83, "873F": 84, "835D": 85, NC299150: 80, NC135365F: 81, "1037H": 57, "163E": 58, "1207G": 59, "932G": 60, "906E": 61, "666E": 62, "700E": 63 };
function solutionFile(key) {
  return (key.startsWith("NC") ? key : "cf" + key).toLowerCase();
}
const extraHeaders = {
  lyndon_tree: "suffix_array",
  linear_recurrence: "aho_corasick",
  rollback_sam: "sam",
  document_index: "sam",
  fail_index: "aho_corasick",
  paired_palindrome: "eertree",
  range_successor: "sam",
  persistent_string: "brackets",
  sam_lct_hook: "sam",
  runs: "suffix_array",
  suffix_tree: "suffix_array",
  substring_index: "suffix_array",
  bidirectional_lce: "suffix_array",
  wavelet_matrix: "suffix_array",
  online_ac: "aho_corasick",
};
function dependency(t) {
  if (t.id === 92 || t.id === 93) return "fail_index";
  if (t.id === 91) return "wavelet_matrix";
  if (t.id === 88) return "aho_corasick";
  if (t.id === 81) return "border_tree";
  if (t.id === 79) return "z_function";
  if (t.id === 72) return "kmp_dfa";
  if (t.id === 64) return "product_dp";
  return t.title === "SAM 与 AC 的乘积图"
    ? "aho_corasick"
    : extraHeaders[t.file];
}
// 代码面板仍展示兼容版头文件，独立程序只打包本例所用的组件。
function exampleParts(t, usage = false) {
  if (t.file === "rollback_sam") return ["rollback_sam"];
  if (t.file !== "sam") return [dependency(t), t.file].filter(Boolean);
  if (usage) return ["sam_index"];
  if (t.id === 91) return ["sam_index", "wavelet_matrix"];
  if (t.id === 88) return ["link_tree", "aho_corasick"];
  if (t.id === 83) return ["sam_core"];
  if (t.id === 51) return ["sam_core", "aho_corasick", "product_dp"];
  if (t.id === 47) return ["substring_order"];
  if (t.id === 29) return ["sam_lcs"];
  return ["sam_core", "link_tree"];
}
async function program(t, load, usage = false) {
  const deps = exampleParts(t, usage);
  const headers = await bundle(deps, load);
  const includes = ["algorithm", "cassert", "cmath", "functional", "numeric", "ranges",
    "string", "unordered_map", "unordered_set", "vector"];
  return [
    ...includes.filter(h => !headers.includes("#include <" + h + ">")).map(h => "#include <" + h + ">"),
    headers,
    "int main() {",
    ...(usage ? examples[t.file] : dpExamples[t.title]).split("\n").map(line => "    " + line),
    "}", "",
  ].join("\n");
}

// 评测程序若通过专门索引使用 SAM，按该索引的实际依赖展开。
async function standaloneSolution(driver, load) {
  const include = /^#include "(?:\.\.\/modules\/)?([a-z_0-9]+)\.hpp"$/gm;
  const names = [...driver.matchAll(include)].map(m => m[1]);
  const deps = names.some(x => x === "range_successor" || x === "document_index")
    ? names.filter(x => x !== "sam") : names;
  return await bundle(deps, load) + driver.replace(include, "").trimStart();
}
