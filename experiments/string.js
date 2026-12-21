export function mount(main,id,esc,link){
const $ = s => main.querySelector(s);
function borderTrace(step) {
  const parent = [0, 0, 0, 1, 2, 3],
    f = parent.map(() => 1);
  const coords = [
    [45, 86],
    [150, 42],
    [150, 130],
    [255, 42],
    [255, 130],
    [360, 42],
  ];
  let from, to;
  for (let i = 5; i > 5 - step; --i) {
    from = i;
    to = parent[i];
    f[to] += f[i];
  }
  const edges = coords
    .map(([x, y], i) => {
      if (i === 0) return "";
      const [px, py] = coords[parent[i]];
      return `<line x1="${x}" x2="${px}" y1="${y}" y2="${py}" stroke="${i === from ? "#dc8f4e" : "#80b7aa"}" stroke-width="${i === from ? 4 : 2}"/>`;
    })
    .join("");
  const nodes = coords
    .map(
      ([x, y], i) =>
        `<g transform="translate(${x} ${y})"><circle r="21" fill="${i === from ? "#ba6226" : i === to ? "#087c68" : "var(--paper)"}" stroke="var(--accent)"/><text y="5" fill="${i === from || i === to ? "white" : "var(--ink)"}">${i}</text><text y="39" fill="var(--sub)">f=${f[i]}</text></g>`,
    )
    .join("");
  return `<div class="trace"><strong>ababa · 从长前缀向上汇总</strong>
 <svg viewBox="0 0 410 185" role="img" aria-label="Border 树，节点表示前缀长度，当前计数 ${f.join("、")}">${edges}${nodes}</svg>
 <output aria-live="polite">${step ? `f[${to}] += f[${from}]　→　f[${to}] = ${f[to]}` : "初始时，每个前缀在自身末尾出现一次。"}</output>
 <div class="options"><button class="pill" data-step="${step - 1}" ${step ? "" : "disabled"}>上一步</button><span>${step} / 5</span><button class="primary" data-step="${(step + 1) % 6}">${step === 5 ? "重新演示" : "下一步"}</button></div></div>`;
}

// 短串演示直接枚举 endpos 分组，方便逐步核对 C++ 中的 SAM 状态。
function chainStates(s) {
  const positions = new Map();
  for (let r = 1; r <= s.length; ++r) for (let l = 0; l < r; ++l) {
    const w = s.slice(l, r);
    if (!positions.has(w)) positions.set(w, []);
    positions.get(w).push(r - 1);
  }
  const groups = new Map();
  for (const [word, ends] of positions) {
    const key = ends.join(",");
    if ((groups.get(key)?.word.length ?? 0) < word.length)
      groups.set(key, { word, ends });
  }
  const rows = [...groups.values()].sort((a, b) => a.word.length - b.word.length);
  for (const row of rows) {
    const { word, ends } = row;
    let parent;
    for (let i = 1; i < word.length; ++i) {
      const next = positions.get(word.slice(i));
      if (next.length > ends.length) {
        parent = groups.get(next.join(","));
        break;
      }
    }
    const path = parent?.path ?? [];
    const tail = path.at(-1);
    const start = tail ? word.slice(0, -1).indexOf(tail) : -1;
    row.parent = parent?.word ?? "根";
    row.tail = tail;
    row.start = start;
    row.path = !tail || start >= 0 ? [...path, word] : path;
  }
  return rows;
}

function chainTrace() {
  return `<section class="trace chainTrace">
    <h4>手算一次重复包含链</h4>
    <form class="options"><input aria-label="演示字符串" value="ababa" required maxlength="16" pattern="[a-z]{1,16}" title="输入 1 到 16 个小写英文字母" spellcheck="false"/>
    <button type="submit" class="primary">重新计算</button></form>
    <div class="options">${["aaaaa","ababa","abracadabra"].map(s => `<button type="button" class="pill" data-chain-word="${s}">${s}</button>`).join("")}</div>
    <div class="chainSteps"></div>
  </section>`;
}
function setupChain(box) {
  const field = box.querySelector("input"), pane = box.querySelector(".chainSteps");
  function run(s) {
    const rows = chainStates(s);
    const best = rows.reduce((a,b) => a.path.length >= b.path.length ? a : b);
    pane.innerHTML = `<p>最长链 · ${best.path.join(" → ")}</p>
      <div class="traceTable"><table><thead><tr><th>代表串</th><th>链接父串</th><th>最优长度</th><th>链尾</th></tr></thead>
      <tbody>${rows.map((row,i) => `<tr><td><button class="pill" data-chain-id="${i}">${row.word}</button></td><td>${row.parent}</td><td>${row.path.length}</td><td>${row.path.at(-1)}</td></tr>`).join("")}</tbody></table></div>
      <div class="chainDetail" aria-live="polite"></div>`;
    function select(i) {
      const row = rows[i], { word, tail, start, ends } = row;
      for (const b of pane.querySelectorAll("[data-chain-id]"))
        b.setAttribute("aria-pressed", Number(b.dataset.chainId) === i);
      const explain = !tail ? "父状态是根，作为链的第一项。" :
        start < 0 ? `删去末字符后找不到 ${tail}，只能继承父状态的链。` :
        `${tail} 在代表串内的起点为 ${start} 和 ${word.length - tail.length}，两次出现允许重叠，可以接到链尾。`;
      pane.querySelector(".chainDetail").innerHTML =
        `<p><b>${word}</b> 的结束下标为 {${ends.join(", ")}}。 ${explain}</p><output>${row.path.join(" → ")}</output>`;
    }
    pane.onclick = e => {
      const b = e.target.closest("[data-chain-id]");
      if (b) select(Number(b.dataset.chainId));
    };
    select(rows.indexOf(best));
  }
  box.querySelector("form").onsubmit = e => {
    e.preventDefault();
    if (/^[a-z]{1,16}$/.test(field.value)) run(field.value);
  };
  for (const b of box.querySelectorAll("[data-chain-word]"))
    b.onclick = () => run(field.value = b.dataset.chainWord);
  run(field.value);
}

// 用短串直接枚举，独立于模板核对边界和每一项贡献。
const classicCases = {
  82: ["aaaa", "abcdabc", "fixprefixsuffix"],
  83: ["abba", "aaaa", "aabba"],
  84: ["ababa", "aaaa", "abcab"],
  85: ["abba", "abacaba", "aaaa"],
};

function classicRows(id, s, mask) {
  const ends = new Map(), rows = [];
  for (let r = 1; r <= s.length; ++r) {
    for (let l = 0; l < r; ++l) {
      const word = s.slice(l, r);
      if (!ends.has(word)) ends.set(word, []);
      ends.get(word).push(r - 1);
    }
  }
  if (id === 82) {
    let result = "";
    for (let b = s.length - 1; b; --b) {
      const word = s.slice(0,b);
      if (!s.endsWith(word)) continue;
      const starts = ends.get(word).map(e => e + 1 - b);
      const inner = starts.slice(1,-1);
      rows.push([word, starts.join(", "), inner.join(", ") || "无"]);
      if (inner.length && !result) result = word;
    }
    return {head: ["真 Border","全部起点","内部起点"], rows, answer: result || "Just a legend"};
  }
  if (id === 83) {
    const q = [""];
    for (const prefix of q) {
      for (const c of "ab") {
        const word = prefix + c, found = ends.has(word);
        rows.push([prefix || "空串", c, word, found ? "已出现" : "缺边"]);
        if (!found) return {head: ["已匹配","尝试字符","候选","结果"], rows, answer: word};
        q.push(word);
      }
    }
  }
  if (id === 84) {
    let answer = 0;
    for (const [word, pos] of ends) {
      const allowed = pos.filter(i => mask[i] === 0);
      const score = word.length * allowed.length;
      rows.push([word, pos.join(", "), allowed.join(", ") || "无", score]);
      answer = Math.max(answer, score);
    }
    rows.sort((a,b) => b[3]-a[3]);
    return {head: ["子串","结束下标","允许结束","贡献"], rows, answer};
  }
  const counts = Array(s.length).fill(0);
  const level = w => !w || w !== [...w].reverse().join("") ? 0 : 1 + level(w.slice(0,w.length >> 1));
  for (const [word, pos] of ends) {
    const k = level(word);
    if (!k) continue;
    rows.push([word, word.slice(0,word.length >> 1) || "空", k, pos.length]);
    for (let i = 0; i < k; ++i) counts[i] += pos.length;
  }
  return {head: ["回文","左半","最高等级","次数"], rows, answer: counts.join(" ")};
}

function classicTrace(id) {
  const words = classicCases[id];
  if (!words) return "";
  const binary = id === 83;
  return `<section class="trace chainTrace classicTrace">
    <h4>短串验证 · ${binary ? "仅用字母 a、b，原题使用 26 个字母" : "按原串下标从 0 开始"}</h4>
    <form class="options"><input aria-label="输入短串" value="${words[0]}" required maxlength="16" pattern="${binary ? "[ab]" : "[a-z]"}{1,16}" spellcheck="false">
    <button type="submit" class="primary">重新计算</button></form>
    <div class="options">${words.map(w => `<button class="pill" data-word="${w}">${w}</button>`).join("")}</div>
    <div class="classicMask"></div><div class="classicTable"></div>
  </section>`;
}

function setupClassic(id, box) {
  const field = box.querySelector("input");
  let word, mask;
  function renderTable() {
    const {head, rows, answer} = classicRows(id, word, mask);
    if (id === 84) {
      box.querySelector(".classicMask").innerHTML = `<p>点击字符切换该结束位置。1 表示禁用。</p>
        <div class="options">${[...word].map((c,i) => `<button class="pill" data-pos="${i}" aria-pressed="${!!mask[i]}">${i} · ${c} (${mask[i]})</button>`).join("")}</div>`;
    }
    box.querySelector(".classicTable").innerHTML = `<output aria-live="polite">答案　${esc(String(answer))}</output>
      <div class="traceTable"><table><thead><tr>${head.map(h => `<th>${h}</th>`).join("")}</tr></thead>
      <tbody>${rows.map(row => `<tr>${row.map(v => `<td>${esc(String(v))}</td>`).join("")}</tr>`).join("") || '<tr><td colspan="3">没有非空真 Border</td></tr>'}</tbody></table></div>`;
  }
  function run(s) {
    if (!(id === 83 ? /^[ab]{1,16}$/ : /^[a-z]{1,16}$/).test(s)) return;
    word = field.value = s;
    mask = Array(s.length).fill(0);
    if (id === 84 && word === "ababa") mask[2] = 1;
    renderTable();
  }
  box.querySelector("form").onsubmit = e => { e.preventDefault(); run(field.value); };
  box.onclick = e => {
    const button = e.target.closest("button");
    if (!button) return;
    const {word: sample, pos} = button.dataset;
    if (sample) run(sample);
    if (pos !== undefined) {
      mask[pos] ^= 1;
      renderTable();
      box.querySelector(`[data-pos="${pos}"]`).focus({preventScroll:true});
    }
  };
  run(field.value);
}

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


id = Number(id);
if (id === 54) main.innerHTML = saisGuide();
else if (id === 48) main.innerHTML = borderTrace(0);
else if (id === 63) {main.innerHTML = chainTrace(); setupChain($('.chainTrace'));}
else if (classicCases[id]) {main.innerHTML = classicTrace(id);setupClassic(id,$('.classicTrace'));}
main.onclick = e => {
  const button = e.target.closest('button');
  if(!button)return;
  const d=button.dataset;
  if(d.sais || d.wordChoice){
    const box=button.closest('.saisTrace');
    box.outerHTML=saisTrace(d.wordChoice||box.dataset.word, Number(d.sais||0));
  }
  if(d.step)button.closest('.trace').outerHTML=borderTrace(+d.step);
};
}
