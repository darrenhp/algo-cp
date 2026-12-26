// 在推导旁重算小局面，题目和正文保持同一套规则。
export function mount(box) {
  const demos = {sg: takeStones, matrix: matchingPennies, retrograde: graphQueue};
  demos[box.dataset.gameExample](box);
}

// 每种合法走法贡献一个后继值。拆堆时先合并这一步产生的两个局面。
function takeStones(box) {
  box.innerHTML = '<label>走法 <select aria-label="取石规则"><option value="2">取 1 或 2 颗</option>'+
    '<option value="3">取 1 或 3 颗</option><option value="split">任意取或分两堆</option></select><span>选一堆查看下方的 SG 值</span></label>'+
    '<div class="sg-cells" role="group" aria-label="选择石子数，查看一步后继"></div>'+
    '<output aria-live="polite"></output>';
  const rule = box.querySelector('select'), row = box.querySelector('.sg-cells');
  const output = box.querySelector('output');
  let size = 4;
  const cells = Array.from({length: 7}, (_, i) => {
    const button = document.createElement('button');
    button.type = 'button';
    button.onclick = () => { size = i; render(); };
    row.append(button);
    return button;
  });
  function render() {
    const sg = [], moves = [];
    cells.forEach((cell, n) => {
      const options = [];
      if (rule.value === 'split') {
        for (let i = 0; i < n; i++) options.push([i, sg[i]]);
        for (let i = 1; 2*i <= n; i++) options.push([i+'+'+(n-i), sg[i]^sg[n-i]]);
      } else {
        for (const take of [1, Number(rule.value)]) {
          if (take <= n) options.push([n-take, sg[n-take]]);
        }
      }
      const seen = new Set(options.map(([, x]) => x));
      let g = 0;
      while (seen.has(g)) g++;
      moves.push(options);
      sg.push(g);
      cell.innerHTML = '<span>'+n+' 颗</span><strong>'+g+'</strong>';
      cell.setAttribute('aria-label', n+' 颗，SG 值为 '+g);
      cell.setAttribute('aria-pressed', String(n === size));
    });
    const options = moves[size], win = options.find(([, g]) => g === 0);
    const reachable = options.map(([to, g]) => to+' → '+g).join('，');
    const values = [...new Set(options.map(([, g]) => g))].sort((a,b) => a-b);
    output.innerHTML = '<span>'+(options.length?'剩余颗数 → SG 值　'+reachable:'空堆，没有合法走法。')+'</span>'+
      '<strong>mex {'+values.join(', ')+'} = '+sg[size]+'</strong>　'+
      (win?'必胜，留 '+win[0]+' 颗。':'必败。');
  }
  rule.onchange = render;
  render();
}

// 对固定的行策略，列方只需在两列里选行方收益较小的一列。
function matchingPennies(box) {
  box.innerHTML = '<label>选第一行的概率 <b></b><input type="range" min="0" max="100" step="1" value="75"></label>'+
    '<div class="matrix-payoffs"><span>第一列 <b></b></span><span>第二列 <b></b></span></div>'+
    '<output aria-live="polite"></output>';
  const slider = box.querySelector('input'), [prob, left, right] = box.querySelectorAll('b');
  const marker = box.closest('.chapter').querySelector('[data-payoff]');
  function render() {
    const p = Number(slider.value), gain = (2*p-100)/100;
    prob.textContent = p+'%';
    left.textContent = gain.toFixed(2);
    right.textContent = (-gain).toFixed(2);
    // 与收益图共用坐标。横轴 0% 到 100%，纵轴从上到下为 +1 到 −1。
    marker.setAttribute('cx', 40 + 3*p);
    marker.setAttribute('cy', 98 + 62*Math.abs(gain));
    box.querySelector('output').textContent = '保证收益 '+(-Math.abs(gain)).toFixed(2)+'　'+
      (gain === 0?'两列相等，保证收益最高。':'列方会选第'+(gain>0?'二':'一')+'列。');
  }
  slider.oninput = render;
  render();
}

// 一列表示一个局面。逐个弹出队首，在出边的反方向传播已经确定的胜负。
function graphQueue(box) {
  const edges = {T: [], A: ['B','T'], B: ['A'], C: ['A','D'], D: ['C']};
  const nodes = Object.keys(edges);
  box.innerHTML = '<div class="queue-nodes">'+nodes.map(u=>'<div><b>'+u+'</b><small>' +
    (u==='T'?'终点':'→ '+edges[u].join('、'))+'</small><strong></strong></div>').join('')+'</div>'+
    '<div class="queue-controls"><button type="button">重置</button><button type="button">下一步</button><b></b></div>'+
    '<output aria-live="polite"></output>';
  const [reset, next] = box.querySelectorAll('button');
  const state = box.querySelectorAll('strong');
  let queue, pending, result;
  function show(message) {
    const done = queue.length===0;
    nodes.forEach((u, i) => {
      const outcome = result[u] || (done?'平':'待定');
      state[i].textContent = outcome;
      state[i].dataset.outcome = outcome;
    });
    next.disabled = done;
    box.querySelector('.queue-controls b').textContent = '队列　'+(queue.join('，') || '空');
    box.querySelector('output').textContent = message+(done?' 队列清空，尚未确定的 C、D 判平。':'');
  }
  reset.onclick = () => {
    queue = ['T'];
    result = {T:'负'};
    pending = Object.fromEntries(nodes.map(u => [u, edges[u].length]));
    show('T 无路可走，标成负态并入队。');
  };
  next.onclick = () => {
    const v = queue.shift(), messages = [];
    for (const u of nodes) {
      if (result[u] || !edges[u].includes(v)) continue;
      if (result[v] === '负') {
        result[u] = '胜';
        messages.push(u+' 能走到负态，判胜。');
      } else if (--pending[u] === 0) {
        result[u] = '负';
        messages.push(u+' 的所有后继都赢，判负。');
      } else {
        messages.push(u+' 还有 '+pending[u]+' 条出边未排除。');
        continue;
      }
      queue.push(u);
    }
    show('弹出 '+v+'。'+(messages.join('') || '没有需要更新的前驱。'));
  };
  reset.onclick();
}
