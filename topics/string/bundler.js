// 网站和命令行共用这份依赖图。sam 是兼容版聚合入口，不重复读取生成文件。
const modulesCP = {
  sam_core: "SAM 核心 · 匹配与 DP",
  sam_index: "单文本 SAM · 位置与排名",
  sam_hooks: "节点数据与组合 Hook",
  link_tree: "链接树 · HLD / LCA",
  binary_lifting: "树上倍增",
  merge_segtree: "可合并线段树",
  substring_order: "第 k 小子串",
  sam_lcs: "多串最长公共子串",
  product_dp: "自动机乘积 DP",
};
const samParts = ["sam_core", "sam_hooks", "link_tree", "binary_lifting", "merge_segtree", "substring_order", "sam_index", "sam_lcs", "product_dp"];
const requirements = {
  xor_trie: ["persistent_trie"],
  rolling_hash: ["string_hash_monoid"],
  rolling_hash_2d: ["rolling_hash"],
  dynamic_hash: ["string_hash_monoid", "segtree"],
  lyndon_tree: ["suffix_array"],
  rollback_sam: ["sam_core"],
  sam: samParts,
  sam_index: ["sam_core", "link_tree", "substring_order"],
  binary_lifting: ["link_tree"],
  sam_lcs: ["sam_core"],
  substring_order: ["sam_core"],
  sam_lct_hook: ["sam_core"],
  document_index: ["sam_core", "link_tree", "merge_segtree"],
  range_successor: ["sam_core", "merge_segtree"],
  online_ac: ["aho_corasick"],
  paired_palindrome: ["eertree"],
  runs: ["suffix_array"],
  suffix_tree: ["suffix_array"],
  substring_index: ["suffix_array"],
  bidirectional_lce: ["suffix_array"],
};
function resolveParts(names) {
  const visiting = new Set(), done = new Set();
  function visit(key) {
    if (!/^[a-z][a-z0-9_]*$/.test(key)) throw Error("无效组件名 " + key);
    if (done.has(key)) return;
    if (visiting.has(key)) throw Error("组件依赖成环 " + key);
    visiting.add(key);
    if (Object.hasOwn(requirements, key)) requirements[key].forEach(visit);
    visiting.delete(key);
    if (key !== "sam") done.add(key);
  }
  // 单独选择 fail_index 仍附带 AC，配合 BorderTree 时无需引入 AC。
  if (names.includes("fail_index") && !names.includes("border_tree")) visit("aho_corasick");
  names.forEach(visit);
  return [...done];
}
function partPath(key) {
  if (["persistent_trie", "string_hash_monoid", "segtree"].includes(key)) return "../ds/" + key + ".hpp";
  return (Object.hasOwn(modulesCP, key) ? "modules/" : "snippets/") + key + ".hpp";
}
async function bundle(names, load, compact = false) {
  const keys = resolveParts(names);
  const sources = await Promise.all(keys.map(key => load(key)));
  const includes = new Set();
  const parts = sources.map((text, i) => {
    const key = keys[i];
    // DocumentIndex 在单独 include 时走兼容版，在组合时已精确展开三项依赖。
    if (key === "document_index")
      text = text.replace(/#ifndef CP_STRING_SAM_HPP\n#include "sam.hpp"\n#endif\n/, "");
    const lines = [];
    for (const line of text.split("\n")) {
      if (/^#include </.test(line)) { includes.add(line); continue; }
      const local = line.match(/^#include "(?:\.\.\/ds\/)?([a-z0-9_]+)\.hpp"$/);
      if (local) {
        if (!keys.slice(0, i).includes(local[1])) throw Error(key + " 缺少依赖 " + local[1]);
        continue;
      }
      if (line === "#pragma once" || (compact && /^\s*(\/\/.*)?$/.test(line))) continue;
      lines.push(line);
    }
    const body = lines.join("\n").trim();
    if (!text.startsWith("#pragma once")) return body;
    const guard = "CP_STRING_" + key.toUpperCase() + "_HPP";
    return `#ifndef ${guard}\n#define ${guard}\n${body}\n#endif`;
  });
  return [...includes, "", parts.join(compact ? "\n" : "\n\n"), ""].join("\n");
}
async function fullSAM(load) {
  return "#ifndef CP_STRING_SAM_HPP\n#define CP_STRING_SAM_HPP 1\n" +
    "// 由 modules/ 生成。修改组件后运行 node tools/bundle.js --write-sam。\n" +
    samParts.map(name => '#include "modules/'+name+'.hpp"\n').join("") + "#endif // CP_STRING_SAM_HPP\n";
}
if (typeof module !== "undefined") module.exports = { modulesCP, requirements, resolveParts, partPath, bundle, fullSAM };
