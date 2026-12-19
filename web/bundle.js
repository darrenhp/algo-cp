// Each independent snippet contains one guarded block per dependency, in order.
function combineHeaders(sources, compact = true) {
  const blocks = new Map(),
    includes = new Set();
  for (const raw of sources) {
    const source = raw.replace(/\r\n/g, "\n");
    const re = /^#ifndef (CP_DP_\w+_HPP)\n#define \1\n([\s\S]*?)^#endif\n/gm;
    if (source.replace(re, "").trim() || !source.trim())
      throw Error("无法识别头文件");
    for (const [, key, text] of source.matchAll(re)) {
      if (blocks.has(key) && blocks.get(key) !== text)
        throw Error("依赖版本冲突，请刷新页面");
      blocks.set(key, text);
    }
  }
  const bodies = [];
  for (const text of blocks.values()) {
    const body = text
      .replace(/^#include <[^>]+>$/gm, (line) => {
        includes.add(line);
        return "";
      })
      .trim()
      .replace(/^namespace cp \{\n/, "")
      .replace(/\n\} \/\/ namespace cp$/, "");
    bodies.push(
      compact
        ? body
            .replace(/\/\/[^\n]*/g, "")
            .split("\n")
            .map((x) => x.trimEnd())
            .filter(Boolean)
            .join("\n")
        : body,
    );
  }
  const code =
    [...includes].sort().join("\n") +
    "\n\nnamespace cp {\n" +
    bodies.join("\n\n") +
    "\n} // namespace cp\n";
  return {
    code,
    names: [...blocks.keys()].map((k) => k.slice(6, -4).toLowerCase()),
  };
}
const api = {
  knapsack: [
    "Knapsack<T>(W[, neg_inf])",
    "至多或恰好容量，支持 once、unlimited、bounded、group 和 reachable。",
  ],
  lis: ["lis_indices(a, strict=true)", "返回原数组下标。非降序列传 false。"],
  partition: [
    "partition_min(cost)",
    "cost 的长度为二的幂，返回所有集合的最小划分费用。",
  ],
  monotone_minima: [
    "monotone_minima(n, m, cost)",
    "cost(row,col) 的最左最优列不降。自定义比较用 monotone_argmin(n,m,better)。",
  ],
  smawk: [
    "smawk(n, m, cost)",
    "全单调矩阵返回最左最优列。smawk_argmin 接受 better(row,x,y)，x>y，严格更优才返回 true。",
  ],
  online_monge: [
    "monge_dp<T>(n, cost)",
    "cost(j,i) 按前驱、终点传参，返回含空前缀的最小费用表。",
  ],
  larsch: [
    "larsch_dp<T>(n, cost, &parent)",
    "省略第三参可只求费用。定制转移用 larsch(n,value,commit)，value(j,i) 求候选，commit(i,j) 按终点递增写入状态。",
  ],
  knuth: [
    "Knuth<T>(n, cost)",
    "cost(l,r) 为闭区间代价。字段 dp 和 opt 分别保存费用与切点。",
  ],
  aliens: [
    "aliens_search(k, lo, hi, solve)",
    "solve(p) 返回 {含罚金的最小值, 最少次数}。结果为 {原值, 支持罚金}。只要原值用 aliens。",
  ],
  minplus: [
    "minplus(a,b[, &arg]) / maxplus(a,b[, &arg])",
    "首列任意，第二列分别要求凸或凹。arg[k] 保存第一列最左最优下标。",
  ],
  convex_convolution: [
    "convex_minplus(a,b)",
    "两列均凸才用差分归并，返回长度 n+m−1 的费用表。",
  ],
  threshold_allocation: [
    "allocate_threshold(cap,k,delta)",
    "delta(i,t) 返回第 t 份的有符号整数边际成本，结果为分配向量，k 可达十亿量级。",
  ],
  allocation: [
    "allocate_convex<T>(cap,k,delta)",
    "delta(i,t) 从 t=1 开始，返回 {总增量成本, 分配向量}。",
  ],
  unimodal: [
    "argmin_unimodal(l,r,f)",
    "整数闭区间，返回最左最小点。只允许谷底出现平台。",
  ],
  squared_distance: [
    "squared_distance(f)",
    "输入有限 long long 数组，输出所有位置的平方距离变换。",
  ],
  isotonic: [
    "isotonic_l2(a[, weight])",
    "返回最小二乘非降拟合序列。可传正权重，计算类型 long double。",
  ],
  isotonic_l1: ["isotonic_l1(a)", "返回一组绝对误差最小的非降拟合序列。"],
  weighted_intervals: [
    "weighted_intervals(jobs)",
    "Job<X,T> 使用半开区间，返回 {最大收益, 按时间排列的原下标}。",
  ],
  monge_partition: [
    "monge_partition<T>(n,k,cost[, &cuts])",
    "返回最优值。可选输出 k+1 个边界，cost(j,i) 计算 [j,i)。",
  ],
  monge_k_edges: [
    "monge_k_edges(n,k,cost,lo,hi)",
    "返回恰好 k 段的最优值。整数边权，lo 和 hi 是罚金边界。",
  ],
  monge_check: [
    "monge_violation(n,cost)",
    "返回首个违规的相邻矩形左上角 (j,i)，没有反例时返回 nullopt。",
  ],
  weight_knapsack: [
    "weight_knapsack<T>(W,items)",
    "items 为 (正重量,价值) 数对。每件最多一次，返回所有容量上限的最优值。",
  ],
  segment_gains: [
    "segment_gains(a)",
    "用有符号类型，返回至多选 0 到 n 段的各个最大和。",
  ],
};
const presets = [
  ["恰好 k 段", ["monge_check", "monge_partition", "monge_k_edges"]],
  ["凸卷积背包", ["minplus", "weight_knapsack", "knapsack"]],
  ["保序拟合", ["isotonic", "isotonic_l1"]],
  ["预算分配", ["allocation", "threshold_allocation"]],
];
function mountBuilder(el, entries) {
  el.innerHTML = `<details class="panel builder"><summary>组合模板 · 自动去重</summary>
 <div class="flex">${presets.map(([title], i) => '<button data-preset="' + i + '">' + title + "</button>").join("")}<button data-preset="-1">清空</button></div>
 <div class="picks">${entries.map((e) => '<label><input type="checkbox" value="' + e.src + '">' + e.src + "</label>").join("")}</div>
 <div class="flex"><label><input id="compact" type="checkbox" checked> 精简注释</label><button class="primary" id="bundleCopy" disabled>复制组合代码</button><button id="bundleFile" disabled>下载 .hpp</button></div>
 <p id="summary" class="muted" aria-live="polite"></p><pre hidden id="combined"></pre></details>`;
  const inputs = [...el.querySelectorAll(".picks input")];
  const copy = el.querySelector("#bundleCopy"),
    download = el.querySelector("#bundleFile"),
    pre = el.querySelector("pre"),
    info = el.querySelector("#summary");
  let version = 0;
  async function update() {
    const id = ++version;
    const picked = inputs.filter((i) => i.checked).map((i) => i.value);
    pre.hidden = copy.disabled = download.disabled = true;
    copy.textContent = "复制组合代码";
    info.textContent = picked.length
      ? "正在合并…"
      : "选择预设或勾选头文件。合并结果可直接粘贴到提交代码的全局作用域。";
    if (!picked.length) return;
    try {
      const sources = await Promise.all(
        picked.map(async (name) => {
          const res = await fetch("snippets/" + name + ".hpp");
          if (!res.ok) throw Error(name + " 加载失败");
          return res.text();
        }),
      );
      if (id !== version) return;
      const { code, names } = combineHeaders(
        sources,
        el.querySelector("#compact").checked,
      );
      const extra = names.filter((x) => !picked.includes(x));
      info.textContent =
        "已选 " +
        picked.length +
        " 份 · 合并后 " +
        (code.split("\n").length - 1) +
        " 行" +
        (extra.length ? " · 自动加入 " + extra.join("、") : "");
      pre.textContent = code;
      pre.hidden = copy.disabled = download.disabled = false;
    } catch (error) {
      if (id === version) info.textContent = error.message;
    }
  }
  el.onchange = update;
  el.querySelectorAll("[data-preset]").forEach(
    (btn) =>
      (btn.onclick = () => {
        const names = presets[+btn.dataset.preset]?.[1] || [];
        inputs.forEach((i) => (i.checked = names.includes(i.value)));
        update();
      }),
  );
  copy.onclick = () => copySource(copy, pre);
  download.onclick = () => {
    const a = document.createElement("a");
    a.href = URL.createObjectURL(
      new Blob(["#pragma once\n" + pre.textContent], { type: "text/plain" }),
    );
    a.download = "cp_dp.hpp";
    a.click();
    setTimeout(() => URL.revokeObjectURL(a.href), 1000);
  };
  update();
}
async function copySource(button, pre) {
  try {
    await navigator.clipboard.writeText(pre.textContent);
    button.textContent = "已复制";
  } catch {
    getSelection().selectAllChildren(pre);
    button.textContent = "已选中，请手动复制";
  }
}

if (typeof module !== "undefined")
  module.exports = { combineHeaders, api, presets };
