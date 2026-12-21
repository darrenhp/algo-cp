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
