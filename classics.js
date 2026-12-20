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
