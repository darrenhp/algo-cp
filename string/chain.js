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
