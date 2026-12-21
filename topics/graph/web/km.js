// The example has only diagonal edges. Each can be selected independently.
function kmGuide(x) {
  return `<section class="km-guide">
    <h2>同一张图，三种选法</h2>
    <p>${esc(x.idea)}</p>
    <div class="km-demo">
      <div class="km-controls">
        <label>L1 — R1
          <select id="km-weight" aria-label="第二条边的权值">
            <option value="-5">负权 −5</option><option value="0">零权 0</option>
            <option value="4">正权 +4</option><option value="missing">删除这条边</option>
          </select>
        </label>
        <label><input type="checkbox" id="km-isolated"> 左右各加一个孤立点</label>
      </div>
      <div aria-live="polite" aria-atomic="true">
        <table aria-label="三种 KM 接口在当前图上的结果">
          <thead><tr><th>目标与接口</th><th>匹配数</th><th>总权</th></tr></thead>
          <tbody id="km-results"></tbody>
        </table>
        <p id="km-why"></p>
      </div>
    </div>
    <h2>三种模式如何处理边</h2>
    <dl class="km-rules">
      <dt><code>max_weight()</code> · 允许少选</dt>
      <dd>缺边、负权边和零权边在内部都按 0 分处理。求解后删掉这些配对，左右两侧都恢复为 <code>-1</code>。因此所有边都非正时返回空匹配，总权为 0。</dd>
      <dt><code>perfect()</code> · 必须配满较小侧</dt>
      <dd>只沿真实边增广，零权和负权都按原值参与。矩形图必须选满 <code>min(n, m)</code> 条边。无解返回 <code>std::nullopt</code>。旧接口 <code>work()</code> 与它相同。</dd>
      <dt><code>max_cardinality()</code> · 先比数量，再比总权</dt>
      <dd>缺边按 0 分补齐，每条真实边加同一笔奖励 <code>B = min(n, m) × 2⁶⁴</code>。每个匹配最多选 min(n, m) 条 long long 权值的边，非空图中任意两个匹配的总权差都小于 B，所以多选一条一定更优。条数相同时奖励抵消。返回时剔除补边，按原权计算总和。</dd>
    </dl>
    <h2>如何避免 bad_optional_access</h2>
    <p>直接调用 <code>add(u, v, w)</code>。若写成 <code>if (w &gt; 0)</code> 才加边，可能删掉配满所必需的边。这时 <code>work().value()</code> 会因结果为空而抛异常。下例假设题目要求无解输出 −1。</p>
    <pre><code>${highlight(`auto r = g.perfect();
if (!r) {
    std::cout << -1 << '\\n';
    return;
}
std::cout << r->weight << '\\n';`)}</code></pre>
    <p>另两种接口直接返回 <code>Result</code>，用 <code>r.weight</code> 取总权。若题目要求从 1 编号、未匹配输出 0，输出 <code>r.match_l[u] + 1</code> 即可。</p>
  </section>`;
}

function updateKmDemo() {
  const value = $("#km-weight").value;
  const missing = value === "missing";
  const w = missing ? 0 : Number(value);
  const isolated = $("#km-isolated").checked;
  const full = !missing && !isolated;
  const row = (goal, method, count, weight) =>
    `<tr><th scope="row">${goal}<code>${method}()</code></th><td>${count}</td><td>${weight}</td></tr>`;
  $("#km-results").innerHTML =
    row("总权最大", "max_weight", w > 0 ? 2 : 1, 10 + Math.max(0, w)) +
    row("配满较小侧", "perfect", full ? 2 : "无解", full ? 10 + w : "nullopt") +
    row("匹配数优先", "max_cardinality", missing ? 1 : 2, 10 + w);
  const reason = missing
    ? "删边后只剩一条真实边。补上的零分位置不会计入匹配数。"
    : w < 0
      ? "只求总权时选 10。优先匹配数时两条都选，总权为 10 − 5 = 5。"
      : w === 0
        ? "零权边也是真实边。多选它不改变总权，但匹配数从 1 变成 2。"
        : "两条边都能增加总权，且不争用端点，可以同时选。";
  const feasibility = isolated
    ? "两侧现在各有 3 个点，孤立点无法配对，perfect() 无解。"
    : missing
      ? "两侧各有 2 个点，perfect() 需要两条边，因此无解。"
      : "要配满两侧，就必须选这两条边。";
  $("#km-why").textContent = reason + feasibility;
}
