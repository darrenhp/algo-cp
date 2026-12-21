// 小例子记录两轮诱导排序。递归与顶层使用同一个算法，仅顶层保存快照。
function saisSteps(a, frames = []) {
  const n = a.length;
  if (n === 1) return [0];
  const small = Array(n).fill(false);
  small[n - 1] = true;
  for (let i = n - 2; i >= 0; i--)
    small[i] = a[i] === a[i + 1] ? small[i + 1] : a[i] < a[i + 1];
  const lms = (i) => i > 0 && small[i] && !small[i - 1];
  const pos = a.map((_, i) => i).filter(lms);
  const start = Array(Math.max(...a) + 2).fill(0);
  for (const x of a) start[x + 1]++;
  for (let i = 1; i < start.length; i++) start[i] += start[i - 1];
  const sa = Array(n).fill(-1);
  const save = (name, note) =>
    frames.push({ name, note, sa: [...sa], small, pos });
  save(
    "识别 LMS 位置",
    "从右向左比较相邻后缀。前一位为 L、当前为 S 的位置标为 LMS，包括末尾的哨兵。",
  );
  function induce(order, round) {
    sa.fill(-1);
    let tail = [...start];
    for (let i = order.length - 1; i >= 0; i--) {
      const j = order[i];
      sa[--tail[a[j] + 1]] = j;
    }
    save(
      round + " · LMS 入桶",
      "按顺序 [" +
        order.join(", ") +
        "] 从后往前放到桶尾。下表的桶行表示各排名所属的首字符。",
    );
    const head = [...start];
    for (let i = 0; i < n; i++) {
      const j = sa[i] - 1;
      if (j >= 0 && !small[j]) sa[head[a[j]]++] = j;
    }
    save(
      round + " · 诱导 L 型",
      "从左往右扫 SA。已知后缀 i 时，若 i−1 是 L 型，就把它写入对应桶头。刚写入的后缀可以继续诱导。",
    );
    tail = [...start];
    for (let i = n - 1; i >= 0; i--) {
      const j = sa[i] - 1;
      if (j >= 0 && small[j]) sa[--tail[a[j] + 1]] = j;
    }
    save(
      round + " · 诱导 S 型",
      "反向扫描，把 S 型前驱写入桶尾，覆盖先前占位的 LMS。",
    );
  }
  induce(pos, "第一轮");
  const sorted = sa.filter(lms),
    names = [];
  let name = 0;
  for (let i = 0; i < sorted.length; i++) {
    if (i) {
      let x = sorted[i - 1],
        y = sorted[i];
      for (let d = 0; ; d++) {
        if (
          a[x + d] !== a[y + d] ||
          small[x + d] !== small[y + d] ||
          lms(x + d) !== lms(y + d)
        ) {
          name++;
          break;
        }
        if (d > 0 && lms(x + d)) break;
      }
    }
    names[sorted[i]] = name;
  }
  const reduced = pos.map((i) => names[i]);
  const recur = name + 1 < pos.length;
  const order = recur ? saisSteps(reduced).map((i) => pos[i]) : sorted;
  save(
    "命名与缩串",
    "按原文位置给 LMS 块写下编号 [" +
      reduced.join(", ") +
      "]。" +
      (recur
        ? "编号重复，递归排序缩串的后缀，再映回原位置。"
        : "编号互异，可直接确定顺序。") +
      "最终 LMS 顺序为 [" +
      order.join(", ") +
      "]。",
  );
  induce(order, "第二轮");
  frames.at(-1).note +=
    "去掉最小的哨兵后缀，得到 SA = [" + sa.slice(1).join(", ") + "]。";
  return sa;
}
function saisTrace(word = "banana", step = 0) {
  const s = word + "$",
    frames = [];
  saisSteps(
    [...s].map((c) => (c === "$" ? 0 : c.charCodeAt(0) - 96)),
    frames,
  );
  const f = frames[step];
  const row = (name, values, active = []) =>
    `<tr><th>${name}</th>${values.map((v, i) => `<td class="${active.includes(i) ? "marked" : ""}">${v}</td>`).join("")}</tr>`;
  const indexes = [...s].map((_, i) => i);
  return `<div class="trace saisTrace" data-word="${word}">
 <div class="options">${["banana", "mississippi"].map((x) => `<button class="pill" data-word-choice="${x}" aria-pressed="${x === word}">${x}</button>`).join("")}</div>
 <div class="traceTable"><table>${row("下标", indexes)}${row("字符", [...s])}${row(
   "类型",
   f.small.map((x) => (x ? "S" : "L")),
   f.pos,
 )}${row("桶", [...s].sort())}${row(
   "SA",
   f.sa.map((x) => (x < 0 ? "·" : x)),
   indexes.filter((i) => step && frames[step - 1].sa[i] !== f.sa[i]),
 )}</table></div>
 <div aria-live="polite"><h4>${f.name}</h4><p>${f.note}</p></div>
 <div class="options"><button class="pill" data-sais="${step - 1}" ${step ? "" : "disabled"}>上一步</button><span>${step + 1} / ${frames.length}</span><button class="primary" data-sais="${(step + 1) % frames.length}">${step === frames.length - 1 ? "重新演示" : "下一步"}</button></div></div>`;
}
function saisGuide() {
  return `<h3>从 LMS 块到完整后缀</h3>
 <p>先在末端添加比所有字符都小的唯一哨兵 $，它属于 S 型。如果后缀 i 比后缀 i+1 小，就标记 S，否则标记 L。相邻字符相同时继承右边的类型。每个字符的桶中，L 型排在 S 型之前，因为跳过相同首字符的连续段后，L 型首先遇到更小的字符，S 型首先遇到更大的字符。</p>
 <h4>第一轮能确定什么？</h4><p>第一次诱导只需排好 LMS 子串，每块从一个 LMS 位置延伸到下一个 LMS 位置，包含两端。比较时要检查字符、类型和结束边界。若两块相同，第一轮无法确定后面更长部分的大小关系。</p>
 <h4>为什么要递归？</h4><p>在 mississippi$ 中，位置 1 和 4 开始的块都是 issi。把所有块按字典序命名，再按原文顺序读出编号，得到 [2, 2, 1, 0]。比较缩串的两个 2，后者下一位是 1，比前者下一位的 2 小，因此原位置 4 的后缀排在位置 1 前面。</p>
 <h4>分步演示</h4><p>类型行高亮 LMS 位置，SA 行高亮这一步改写的排名。先看 banana，再切换到有重复块的 mississippi。</p>${saisTrace()}
 <h4>线性复杂度从哪里来？</h4><p>相邻位置不可能同时为 LMS。递归规模至多减半，每块只和相邻排名的块比较，所有比较的总长为 O(n)。在有界字母表上，T(n) ≤ T(n/2) + O(n)，各层工作量构成等比级数。</p>`;
}
