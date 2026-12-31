// All lesson types use the same route, saved state, directory and source panel.
(()=>{
const workspace=$('#workspace'),home=$('#home');
const groups=topicNames;
const groupOf=key=>items[key]?.subject||key.split('/')[0];
const entries=Object.entries(items);
const links=new Map(entries.map(([key,item])=>[item.url,key]));
const sources=new Map(catalog.map(([group,file,desc])=>[group+'/'+file.split('/').pop().slice(0,-4),{file,desc}]));
const esc=value=>String(value??'').replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
const link=(key,title)=>'<a href="'+items[key].url+'">'+esc(title||items[key].title)+'</a>';
const byGroup=group=>entries.filter(([key])=>groupOf(key)===group);
const cache=new Map();
let generation=0;
function load(file){
  if(!cache.has(file)){
    cache.set(file,fetch('library/'+file+'?v=api26').then(response=>{
      if(!response.ok)throw Error('无法读取 '+file);
      return file.endsWith('.json')?response.json():response.text();
    }).catch(e=>{cache.delete(file);throw e}));
  }
  return cache.get(file);
}
function read(key){
  try{return JSON.parse(localStorage.getItem(key))}catch{return null}
}
function savedSet(kind){
  const value=read('algo-cp.v1.'+kind);
  if(Array.isArray(value))return new Set(value.map(id=>id==='ds/window_min'?'ds/monotone_queue':id));
  const imported=new Set();
  const copy=(name,map)=>{
    const rows=read(name);
    if(Array.isArray(rows))for(const row of rows){
      const key=map(row==='window_min'?'monotone_queue':row);
      if(Object.hasOwn(items,key))imported.add(key);
    }
  };
  for(const [group,prefix] of [['graph','graphkit.'],['ds','cpds.']])copy(prefix+kind,id=>group+'/'+id);
  const strings=new Map(byGroup('string').map(([key,item])=>[item.title,key]));
  if(kind==='saved'){
    copy('favorites',id=>strings.get(id)||'comb/'+id);
  }else{
    copy('learned',id=>strings.get(id));
    copy('greedy-read',id=>'greedy/'+id);
    const dp=read('cpdp-progress-v2')?.done||read('cpdp-v1');
    if(Array.isArray(dp))for(const title of dp)if(items['dp/'+title])imported.add('dp/'+title);
  }
  return imported;
}
const state={saved:savedSet('saved'),done:savedSet('done')};
function controls(key){
  return ['saved','done'].map(kind=>{
    const on=state[kind].has(key);
    return '<button aria-pressed="'+on+'" data-mark="'+kind+'">'+(kind==='saved'?(on?'★ 已收藏':'☆ 收藏'):(on?'✓ 已掌握':'标记掌握'))+'</button>';
  }).join('');
}
function taskLinks(tasks,group){
  if(!tasks)return '';
  const labels=tasks.split(/[,\s]+/).filter(Boolean);
  const body=labels.map(text=>{
    let match,url;
    if((match=text.match(/^(?:cf[:/]?)?(\d+)\/?([A-Z]\d?)$/i)))url='https://codeforces.com/problemset/problem/'+match[1]+'/'+match[2].toUpperCase();
    else if((match=text.match(/^(?:cses|cs)[:\/]?(\d+)$/i)))url='https://cses.fi/problemset/task/'+match[1];
    else if((match=text.match(/^(?:luogu\/)?(P\d+)$/)))url='https://www.luogu.com.cn/problem/'+match[1];
    else if((match=text.match(/^at\/([\w-]+)\/(\w+)$/)))url='https://atcoder.jp/contests/'+match[1]+'/tasks/'+match[2];
    else if(group==='dp'&&(match=text.match(/^([a-z]+[0-9]+):([a-z0-9]+)$/i)))url='https://atcoder.jp/contests/'+match[1]+'/tasks/'+match[1]+'_'+match[2].toLowerCase();
    else if(group==='dp'&&/^[A-Z]$/.test(text))url='https://atcoder.jp/contests/dp/tasks/dp_'+text.toLowerCase();
    else if((match=text.match(/^lc:(\w+)$/))||(['graph','ds'].includes(group)&&/^[a-z_0-9]+$/.test(text)))url='https://judge.yosupo.jp/problem/'+(match?match[1]:text);
    return url?'<a href="'+url+'" target="_blank" rel="noopener">'+esc(text)+' ↗</a>':esc(text);
  });
  return '<h2>相关练习</h2><div class="chips">'+body.join(' ')+'</div>';
}
const {entries:headerNames,headers}=window.algoCP;
function headerPath(source){return headerNames[source]||source}
function codePanel(source,game=false){
  const path=headerPath(source),info=headers[path];
  const deps=info?.direct.length?'<div class="includes"><details><summary>依赖 '+info.count+' 个文件 · 最深 '+info.depth+' 层</summary>'+
    info.direct.map(name=>'<a href="#/header/'+esc(name)+'">'+esc(name)+'</a>').join('')+
    '<a href="templates.zip" download>下载完整模板包 ↓</a></details></div>':'';
  const back=game?'<button type="button" class="back-lesson">返回讲解 ↑</button>':'';
  return '<section class="source"><div class="sourcebar"><strong>'+esc(path)+'</strong>'+back+'<button id="copy" disabled>复制</button><a href="THIRD_PARTY_NOTICES.md" target="_blank">许可</a><a download="'+esc(path.split('/').pop())+'" href="library/'+esc(path)+'">下载</a></div>'+deps+'<pre tabindex="0">正在加载代码…</pre></section>';
}
async function fillCode(source,token){
  const pre=$('.source pre');
  const active=()=>generation===token && pre.isConnected;
  try{
    const code=await load(headerPath(source));
    if(!active())return;
    pre.textContent=code;
    import('./game/js/utils.js?v=api18').then(({highlightCpp})=>{
      if(!active())return;
      const rich=document.createElement('code');
      rich.innerHTML=highlightCpp(code);
      if(rich.textContent===code.trim())pre.replaceChildren(rich);
    }).catch(()=>{});
    const button=$('#copy');button.disabled=false;
    button.onclick=async()=>{
      try{await navigator.clipboard.writeText(code);button.textContent='已复制'}
      catch{window.getSelection().selectAllChildren(pre);button.textContent='请手动复制'}
    };
  }catch(e){pre.textContent=e.message}
}
function mountSource({source,files,game},token){
  if(!files)return fillCode(source,token);
  const controls=document.createElement('div');
  controls.className='source-files';
  controls.setAttribute('role','group');
  controls.setAttribute('aria-label','选择要查看和复制的文件');
  const buttons=files.map(([label,path],index)=>{
    const button=document.createElement('button');
    button.textContent=label;
    button.title=path;
    button.onclick=()=>{
      if(button.getAttribute('aria-pressed')==='true')return;
      buttons.forEach((b,i)=>b.setAttribute('aria-pressed',String(i===index)));
      const panel=$('.source');
      panel.outerHTML=codePanel(path,game);
      $('.source').prepend(controls);
      fillCode(path,token);
    };
    controls.append(button);
    return button;
  });
  buttons[0].click();
}
// 放大矢量图。保留原图的阅读位置，窄屏可以横向滚动或缩放到窗口宽度。
function showDiagram(figure){
  const svg=figure.querySelector('svg');
  const dialog=document.createElement('dialog');
  dialog.className='diagram-dialog';
  dialog.setAttribute('aria-label',svg.getAttribute('aria-label'));
  dialog.innerHTML='<div class="diagram-actions"><button type="button" data-fit>适应宽度</button>'+
    '<button type="button" data-minus aria-label="缩小图示">−</button>'+
    '<button type="button" data-plus aria-label="继续放大">＋</button>'+
    '<button type="button" data-close autofocus>关闭</button></div>'+
    '<div class="diagram-view" tabindex="0"></div>';
  const view=dialog.querySelector('.diagram-view');
  // 复制静态 SVG 时给箭头及其引用换一组 ID，避免与正文重名。
  view.innerHTML=svg.outerHTML.replaceAll('arrow-', 'zoom-arrow-');
  const image=view.firstElementChild;
  const minus=dialog.querySelector('[data-minus]'),plus=dialog.querySelector('[data-plus]');
  // 按视窗中心缩放，边界处保留可见的图像范围。
  function resize(width){
    const center=(view.scrollLeft+view.clientWidth/2)/image.getBoundingClientRect().width;
    width=Math.max(view.clientWidth,Math.min(3000,width));
    image.style.width=width+'px';
    view.scrollLeft=center*width-view.clientWidth/2;
    minus.disabled=width<=view.clientWidth;
    plus.disabled=width>=3000;
  }
  dialog.querySelector('[data-fit]').onclick=()=>resize(view.clientWidth);
  minus.onclick=()=>resize(image.clientWidth/1.3);
  plus.onclick=()=>resize(image.clientWidth*1.3);
  dialog.querySelector('[data-close]').onclick=()=>dialog.close();
  dialog.onclick=e=>{if(e.target===dialog)dialog.close()};
  dialog.onclose=()=>dialog.remove();
  figure.append(dialog);
  dialog.showModal();
  // 手机竖屏打开双栏图时，先完整显示左半幅。
  resize(Math.max(view.clientWidth,Math.min(1020,view.clientWidth*2)));
  view.scrollLeft=0;
}
function crumb(group,title,category=''){
  return '<div class="crumbs"><a href="#/">算法库</a> / <a href="#/'+group+'">'+groups[group]+'</a>'+
    (category?' / <a href="'+categoryUrl(group,category)+'">'+esc(category)+'</a>':'')+(title?' / '+esc(title):'')+'</div>';
}
const {sections}=window.algoCP;
const listState=new Map();
const categoryUrl=(group,name)=>'#/'+group+'/category/'+encodeURIComponent(name);
function directory(group,key){
  return '<aside class="directory"><button class="mobile-toc" aria-expanded="false">目录 · '+esc(items[key].category)+' ▾</button>'+
    '<input type="search" aria-label="筛选目录" placeholder="筛选本专题"><div class="toc"></div></aside>';
}
function bindDirectory(group,key){
  const search=$('.directory input'),toc=$('.directory .toc'),toggle=$('.mobile-toc');
  function center(){
    const active=toc.querySelector('[aria-current]');
    if(active)toc.scrollTop=active.offsetTop-(toc.clientHeight-active.offsetHeight)/2;
  }
  toggle.onclick=()=>{
    const expanded=$('.directory').classList.toggle('expanded');
    toggle.setAttribute('aria-expanded',expanded);
    if(expanded)center();
  };
  function renderToc(){
    const q=normalize(search.value);
    toc.innerHTML=Object.entries(sections[group]).map(([name,ids])=>{
      const hits=ids.filter(id=>normalize(items[id].title+' '+items[id].keywords).includes(q));
      if(!hits.length)return '';
      return '<details '+(q||ids.includes(key)?'open':'')+'><summary>'+esc(name)+' <small>'+hits.length+'</small></summary>'+
        hits.map(id=>'<a href="'+items[id].url+'" '+(id===key?'aria-current="page"':'')+'>'+esc(items[id].title)+(state.done.has(id)?' ✓':'')+'</a>').join('')+'</details>';
    }).join('')||'没有匹配项';
    center();
  }
  search.oninput=renderToc;renderToc();
}
function badge(item){
  const text=item.rating?'CF '+item.rating:item.band;
  return text?'<small class="level" title="建议学习难度">'+esc(text)+'</small>':'';
}
function categoryPage(group,active){
  const categories=sections[group],title=groups[group];
  if(active&&!Object.hasOwn(categories,active))throw Error('找不到这个分类');
  const ids=Object.values(categories).flat();
  const bands=[...new Set(ids.map(id=>items[id].band).filter(Boolean))];
  const rank=b=>b.startsWith('基础')?1:b.startsWith('中高')?2:b.startsWith('原著')?3:parseInt(b.match(/\d+/)?.[0]||'0');
  bands.sort((a,b)=>rank(a)-rank(b));
  const saved=listState.get(group)||{};
  document.title=(active?active+' · ':'')+title+' · Algo CP';
  workspace.innerHTML='<section class="section-page"><div class="section-head"><h1>'+title+'</h1>'+extension(group)+'</div>'+
    '<div class="category-layout"><aside class="category-panel"><strong>知识分类</strong><div class="category-links" id="category-links"></div><button class="all-categories" aria-expanded="false" aria-controls="category-links">展开 ▾</button></aside>'+
    '<div class="library-content"><div class="filters"><input type="search" aria-label="搜索讲解" placeholder="搜索算法、模板或题号">'+
    (bands.length?'<select aria-label="筛选难度" id="band"><option value="">全部难度</option>'+bands.map(b=>'<option>'+esc(b)+'</option>').join('')+'</select>':'')+
    '<select aria-label="筛选进度" id="progress"><option value="">全部进度</option><option value="saved">已收藏</option><option value="done">已掌握</option><option value="todo">尚未掌握</option></select></div>'+
    '<div class="stats"><span class="summary" aria-live="polite"></span><button id="clear-filters">清空筛选</button></div><div id="buckets"></div></div></div></section>';
  const search=$('.filters input'),mode=$('#progress'),band=$('#band');
  search.value=saved.q||'';mode.value=saved.mode||'';if(band)band.value=saved.band||'';
  function update(){
    const q=normalize(search.value).replaceAll(':','');
    listState.set(group,{q:search.value,mode:mode.value,band:band?.value});
    const hits=new Set(ids.filter(id=>{
      const item=items[id];
      return (!band?.value||item.band===band.value)&&normalize(item.title+' '+item.keywords).replaceAll(':','').includes(q)&&
        (!mode.value||(mode.value==='todo'?!state.done.has(id):state[mode.value].has(id)));
    }));
    const visible=(active?categories[active]:ids).filter(id=>hits.has(id));
    const choices=[['',ids],...Object.entries(categories)];
    $('.category-links').innerHTML=choices.map(([name,keys])=>'<a href="'+(name?categoryUrl(group,name):'#/'+group)+'" '+
      (name===active?'aria-current="page"':'')+'>'+esc(name||'全部分类')+'<small>'+keys.filter(id=>hits.has(id)).length+'</small></a>').join('');
    $('.summary').textContent=(active||'全部分类')+' · '+visible.length+' 个条目　已掌握 '+visible.filter(id=>state.done.has(id)).length;
    $('#clear-filters').hidden=!(search.value||mode.value||band?.value);
    $('#buckets').innerHTML=Object.entries(categories).map(([name,keys])=>{
      const rows=keys.filter(id=>hits.has(id));
      if(!rows.length||(active&&name!==active))return '';
      return '<section class="bucket"><h2><a href="'+categoryUrl(group,name)+'">'+esc(name)+'</a><small>'+rows.length+'</small></h2>'+
        rows.map(id=>{
          const item=items[id];
          return '<a class="lesson-entry" href="'+item.url+'"><b>'+(state.saved.has(id)?'★ ':'')+esc(item.title)+(state.done.has(id)?' ✓':'')+'</b><code>'+
            esc(item.source?item.source.split('/').pop()+'.hpp':'')+'</code>'+badge(item)+'</a>';
        }).join('')+'</section>';
    }).join('')||'<p>没有匹配项，请调整筛选条件。</p>';
    const current=$('.category-links [aria-current]');
    if(current)current.parentElement.scrollLeft=current.offsetLeft-12;
  }
  $('.all-categories').onclick=e=>{
    const expanded=$('.category-panel').classList.toggle('expanded');
    e.currentTarget.setAttribute('aria-expanded',expanded);
    e.currentTarget.textContent=expanded?'收起 ▴':'展开 ▾';
    if(!expanded)update();
  };
  search.oninput=mode.onchange=update;
  if(band)band.onchange=update;
  $('#clear-filters').onclick=()=>{search.value=mode.value='';if(band)band.value='';update()};
  update();
}
function extension(group,key){
  if(key==='ds/lazy_segtree'||key==='ds/affine_sum')
    return '<a class="extra" href="#/ds/range_segtree">单文件数值版 ↗</a>';
  if(key==='ds/range_segtree')
    return '<div class="chips"><a class="extra" href="#/ds/lazy_segtree">自定义规则 ↗</a><a class="extra" href="#/ds/affine_sum">取模求和 ↗</a></div>';
  if(group==='game')return '<a class="extra" href="#/lab/game">博弈实验室 ↗</a>';
  if(group==='geometry'){
    const space=items[key]?.category==='空间几何';
    return '<div class="chips"><a class="extra" href="#/lab/'+(space?'geometry3d':'geometry2d')+'">'+(space?'三维':'二维')+'实验室 ↗</a>'+
      (key?'':'<a class="extra" href="#/lab/geometry3d">三维实验室 ↗</a><a class="extra" href="geometry/MODULES.md" download>接口文档</a>')+'</div>';
  }
  const tool={number:'number-theory',graph:'rooted-tree',ds:'array',string:'string'}[group];
  return tool?'<a class="extra" href="#/lab/'+tool+'">'+esc(items['lab/'+tool].title)+' ↗</a>':'';
}
function listPage(group){
  if(Object.hasOwn(sections,group))return categoryPage(group,'');
  const personal=group==='saved';
  const records=personal?entries.filter(([id])=>state.saved.has(id)||state.done.has(id)):byGroup(group);
  const title=personal?'我的学习':groups[group];
  document.title=title+' · Algo CP';
  workspace.innerHTML='<div class="section-page"><div class="crumbs"><a href="#/">算法库</a> / '+title+'</div>'+
    '<div class="section-head"><h1>'+title+'</h1>'+extension(group)+'</div>'+
    '<div class="chips subjects">'+Object.entries(groups).map(([g,name])=>'<a href="#/'+g+'" class="'+(g===group?'selected':'')+'">'+name+'</a>').join('')+'</div>'+
    '<div class="filters"><input type="search" aria-label="搜索讲解" placeholder="输入算法名、接口或题号"><select aria-label="筛选进度"><option value="">全部条目</option><option value="saved">已收藏</option><option value="done">已掌握</option><option value="todo">尚未掌握</option></select></div>'+
    '<div class="summary"></div><div class="lesson-list"></div></div>';
  const search=$('.filters input'),filter=$('.filters select');
  function update(){
    const q=normalize(search.value).replaceAll(':',''),mode=filter.value;
    const hits=records.filter(([id,item])=>normalize(item.title+' '+item.keywords).replaceAll(':','').includes(q)&&
      (!mode||(mode==='todo'?!state.done.has(id):state[mode].has(id))));
    $('.summary').textContent=hits.length+' 个条目　·　已掌握 '+records.filter(([id])=>state.done.has(id)).length+' / '+records.length;
    $('.lesson-list').innerHTML=hits.map(([id,item])=>'<a href="'+item.url+'"><span>'+(state.saved.has(id)?'★ ':'')+esc(item.title)+(state.done.has(id)?' ✓':'')+'</span><code>'+esc(personal?groups[groupOf(id)]:item.source?.split('/').pop()||'')+'</code> ↗</a>').join('')||'<p>暂无条目，请调整筛选或在讲解页收藏算法。</p>';
  }
  search.oninput=filter.onchange=update;update();
}
function bindMarks(key){
  const actions=$('.marks');
  actions.innerHTML=controls(key);
  actions.onclick=e=>{
    const kind=e.target.dataset.mark;if(!kind)return;
    const values=state[kind];
    if(values.has(key))values.delete(key);else values.add(key);
    actions.innerHTML=controls(key);
    try{localStorage.setItem('algo-cp.v1.'+kind,JSON.stringify([...values]))}
    catch{actions.append('本次记录仅在当前页面有效')}
    const current=$('.directory [aria-current]');
    if(current)current.textContent=items[key].title+(state.done.has(key)?' ✓':'');
  };
}
function related(key){
  const item=items[key];
  const peers=entries.filter(([id,other])=>item.source&&item.source===other.source&&id!==key).map(([id])=>id);
  const ids=[...new Set([...item.related,...peers])].filter(id=>id!==key);
  return ids.length?'<h2>关联算法与工具</h2><div class="chips">'+ids.map(id=>link(id,groups[groupOf(id)]+' · '+items[id].title)).join('')+'</div>':'';
}
const highlight=esc;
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

function panels(row){
  if(!row.panels?.length)return '';
  const sample=([input,output])=>(input?'<h4>输入</h4><pre>'+esc(input)+'</pre>':'')+'<h4>输出</h4><pre>'+esc(output)+'</pre>';
  return '<h2>例题与延伸阅读</h2>'+row.panels.map(p=>
    '<details class="attachment"><summary>'+esc(p.title)+'</summary>'+
    (p.url?.startsWith('https://')?'<a target="_blank" rel="noopener" href="'+esc(p.url)+'">打开原题 ↗</a>':'')+
    (p.text?'<p>'+esc(p.text)+'</p>':'')+
    (p.code?'<button type="button" data-sample>复制示例</button><pre>'+esc(p.code)+'</pre>':'')+
    (p.cases||[]).map(sample).join('')+'</details>').join('');
}
function loadExperiment(group){
  if(!['ds','dp','comb','string','greedy','game'].includes(group))return;
  return import('./experiments/'+group+'.js?v=4').catch(error=>{
    console.warn('无法加载专题演示',error);
    return null;
  });
}
function mountExperiment(key,item,demo){
  const [group,slug]=key.split('/');
  const box=workspace.querySelector(group==='game'?'[data-game-example]':'.demo');
  if(box)demo.mount(box,group==='dp'?item.source?.split('/').pop():slug,esc,link);
}
function referenceSheet(rows,key){
  if(!rows?.length)return '';
  const labels=[...new Set(rows.map(r=>r.signal))];
  return '<section class="reference"><div class="ref-search"><input type="search" aria-label="筛选公式" placeholder="搜关键词、公式或数列前几项"><output aria-live="polite"></output></div>'+
    '<div class="ref-tabs">'+['全部',...labels].map((s,i)=>'<button type="button" aria-pressed="'+(!i)+'">'+esc(s)+'</button>').join('')+'</div>'+
    rows.map(r=>'<section class="ref-item"><h3>'+esc(r.title)+'</h3>'+
      (r.terms?'<div class="ref-terms">'+esc(r.terms.split(',').join('  ·  '))+'</div>':'')+
      '<div class="math">'+r.formula+'</div><p>'+esc(r.note)+'</p>'+
      (r.key!==key?link(r.key,items[r.key].title+' →'):'')+'</section>').join('')+
    '<p class="ref-empty" hidden>没有匹配的条目，试试缩短输入或切换到全部。</p></section>';
}
function bindReference(rows){
  if(!rows?.length)return;
  const box=workspace.querySelector('.reference'),input=box.querySelector('input');
  const tabs=[...box.querySelectorAll('button')],cards=[...box.querySelectorAll('.ref-item')];
  const clean=s=>s.toLowerCase().replace(/[，、·,\s]+/g,',').replace(/^,|,$/g,'');
  const index=rows.map((r,i)=>clean([r.terms,r.title,r.signal,r.note,items[r.key].title,cards[i].querySelector('annotation')?.textContent].join(' ')));
  let filter='';
  function apply(){
    const q=clean(input.value);
    let count=0;
    cards.forEach((el,i)=>{
      el.hidden=!!((filter&&rows[i].signal!==filter)||!index[i].includes(q));
      if(!el.hidden)++count;
    });
    box.querySelector('output').textContent=count+' / '+rows.length;
    box.querySelector('.ref-empty').hidden=!!count;
  }
  tabs.forEach((btn,i)=>btn.onclick=()=>{
    filter=i?btn.textContent:'';
    tabs.forEach(t=>t.setAttribute('aria-pressed',String(t===btn)));apply();
  });
  input.oninput=apply;apply();
}
// 同一专题内切换章节时沿用阅读偏好。窄屏的源码一直排在正文下方。
let wideReading=false;
function gameReadingTools(source){
  const reading=$('.reading'),tools=$('.game-tools');
  const headings=[...reading.querySelectorAll('.paper h2')];
  if(headings.length>1){
    const select=document.createElement('select');
    select.setAttribute('aria-label','跳到本页小节');
    select.add(new Option('本页目录',''));
    headings.forEach((heading,i)=>{
      // 公式的可见文本、MathML 和 TeX 注释只保留一份。
      const title=heading.cloneNode(true);
      title.querySelectorAll('.katex-mathml').forEach(node=>node.remove());
      const label=title.textContent.trim().replace(/^\d+\.\d+\s+/,'');
      select.add(new Option((i+1)+' · '+label,i));
      heading.tabIndex=-1;
    });
    select.onchange=()=>{
      if(!select.value)return;
      const target=headings[Number(select.value)];
      select.selectedIndex=0;
      target.focus({preventScroll:true});
      target.scrollIntoView({block:'start'});
    };
    tools.append(select);
  }
  if(!source)return;
  // 窄屏上的源码在全文之后。切换文件会替换整个代码面板，返回位置留在文章这边。
  let origin=tools.querySelector('.jump-code');
  reading.addEventListener('click',e=>{
    const jump=e.target.closest('.jump-code,[data-cpp]');
    if(jump)origin=jump;
    if(e.target.closest('.back-lesson')){
      origin.focus({preventScroll:true});
      origin.scrollIntoView({block:'center'});
    }
  });
  const toggle=document.createElement('button');
  toggle.className='toggle-source';
  function show(visible){
    wideReading=!visible;
    reading.classList.toggle('wide-reading',wideReading);
    toggle.textContent=visible?'收起源码':'展开源码';
    toggle.setAttribute('aria-expanded',String(visible));
  }
  show(!wideReading);
  toggle.onclick=()=>show(wideReading);
  tools.append(toggle);
}
function lesson(key,row,token){
  const group=groupOf(key),item=items[key],source=item.exampleFile||item.source;
  const section=(title,value)=>value?'<h2>'+title+'</h2><p>'+esc(value)+'</p>':'';
  const sequence=sections[group][item.category],index=sequence.indexOf(key);
  const previous=sequence[index-1],next=sequence[index+1];
  const hull=key==='geometry/convex_hull';
  const km=key==='graph/kuhn_munkres';
  const game=group==='game';
  const tools=badge(item)+'<div class="marks"></div>';
  const content='<h1>'+esc(item.title)+'</h1>'+(game?'<div class="game-tools">'+tools+'</div>':tools)+
    (row.cost||row.mathCost?'<div class="cost">'+(row.mathCost||esc(row.cost))+'</div>':'')+
    '<p class="lead">'+esc(row.lead)+'</p>'+(km?kmGuide(row):section('思路与推导',row.idea))+
    (row.formula?'<div class="math">'+row.formula+'</div>':'')+
    referenceSheet(row.reference,key)+section('证明与分析',row.proof)+section('接口与用法',row.details?.join('\n\n'))+
    (hull?'<h2>点击添加散点，观察凸包</h2><svg id="hull" viewBox="0 0 360 230"></svg><button id="reset">重置点集</button>':'')+
    (row.html?'<div class="chapter">'+row.html+'</div>':'')+
    section('适用条件与边界',row.note)+section('示例与提示',row.tip)+
    (row.example?'<h2>调用示例</h2>'+
      (row.exampleDeps?.length?'<div class="includes example-deps">示例另需 '+
        row.exampleDeps.map(name=>'<a href="#/header/'+esc(name)+'">'+esc(name)+'</a>').join(' · ')+'</div>':'')+
      '<pre>'+esc(row.example)+'</pre>':'')+'<div class="demo"></div>'+panels(row)+taskLinks(row.tasks,group)+
    (row.wiki?'<p><a href="https://oi-wiki.org/'+(row.wiki.includes('/')?'':'math/number-theory/')+esc(row.wiki)+'/" target="_blank" rel="noopener">延伸阅读 · OI Wiki ↗</a></p>':'')+related(key)+
    '<div class="next">'+(previous?link(previous,'← '+items[previous].title):'')+(next?link(next,items[next].title+' →'):'')+'</div>';
  workspace.innerHTML='<div class="reading-top">'+crumb(group,'',item.category)+extension(group,key)+'</div>'+
    '<div class="reading '+(game?'game-reader ':'')+(source?'with-code':key==='game/problem-index'?'problem-page':'')+'">'+directory(group,key)+'<article class="paper">'+content+'</article>'+(source?codePanel(source,game):'')+'</div>';
  bindReference(row.reference);bindMarks(key);bindDirectory(group,key);
  for(const button of workspace.querySelectorAll('[data-sample]')){
    button.onclick=async()=>{
      const code=button.nextElementSibling;
      try{await navigator.clipboard.writeText(code.textContent);button.textContent='已复制'}
      catch{window.getSelection().selectAllChildren(code)}
    };
  }
  if(hull)initHull();
  if(km){
    $('.km-controls').onchange=updateKmDemo;
    updateKmDemo();
  }
  if(source){
    mountSource({source,files:item.files,game},token);
    const jump=document.createElement('button');
    jump.className='jump-code';jump.textContent='查看代码 ↓';
    jump.onclick=()=>$('.source').scrollIntoView();
    $('.marks').after(jump);
  }
  if(row.html){
    const chapter=$('.chapter');
    for(const figure of chapter.querySelectorAll('.diagram-figure')){
      const zoom=figure.querySelector('[data-zoom]');
      if(!zoom)continue;
      figure.querySelector('.diagram-svg').onclick=zoom.onclick=()=>showDiagram(figure);
    }
    for(const a of chapter.querySelectorAll('a[href^="#"]:not([href^="#/"])')){
      const id='game/'+a.getAttribute('href').slice(1);
      if(items[id])a.href=items[id].url;
      else a.onclick=e=>{e.preventDefault();document.getElementById(a.hash.slice(1))?.scrollIntoView()};
    }
    // 同章有多个模板时直接切换源码，窄屏滚动到代码区，保留当前讲解和目录。
    for(const b of chapter.querySelectorAll('[data-cpp]')){
      const target='game/'+b.dataset.cpp.split('/').pop().replace(/\.hpp$/,'');
      if(!sources.has(target))continue;
      const tab=item.files?.findIndex(([,path])=>path===headerPath(target))??-1;
      b.onclick=()=>{
        if(tab>=0)$('.source-files').children[tab].click();
        else if(target!==source){location.hash='/code/'+target;return}
        // 从宽版讲解打开模板时，保留当前示例在视口中的位置。
        if(wideReading && matchMedia('(min-width:1121px)').matches){
          const y=b.getBoundingClientRect().top;
          $('.toggle-source').click();
          window.scrollBy(0,b.getBoundingClientRect().top-y);
        }
        const panel=$('.source');
        if(getComputedStyle(panel).position!=='sticky')panel.scrollIntoView({block:'start'});
        panel.querySelector('pre').focus({preventScroll:true});
      };
    }
    for(const b of chapter.querySelectorAll('[data-copy]'))b.onclick=async()=>{
      const code=b.closest('.code-block').querySelector('code');
      try{await navigator.clipboard.writeText(code.textContent);b.textContent='已复制'}catch{window.getSelection().selectAllChildren(code)}
    };
    window.renderMathInElement?.(chapter,{delimiters:[{left:'$$',right:'$$',display:true},{left:'$',right:'$',display:false}],throwOnError:false});
  }
  if(game)gameReadingTools(source);
}
function tool(group,title,path,key){
  document.title=title+' · Algo CP';
  workspace.innerHTML='<div class="reading-top">'+crumb(group,title)+(key?link(key,'返回讲解'):'')+'</div><iframe class="plugin" title="'+esc(title)+'"></iframe>';
  $('.plugin').src=path;
}
let detachLab;
async function route(){
  detachLab?.();
  detachLab=undefined;
  const token=++generation;
  const hash=location.hash;
  const moved=window.algoCP.aliases[hash];
  if(moved){location.replace(moved);return}
  if(hash==='#/ds/window_min'||hash==='#/code/ds/window_min'){
    location.replace(hash.replace('window_min','monotone_queue'));
    return;
  }
  const start=['','#/','#templates'].includes(hash);
  home.hidden=!start;workspace.hidden=start;
  window.scrollTo(0,0);
  workspace.replaceChildren();
  if(start){
    document.title='Algo CP · 竞赛算法库';
    if(hash==='#templates')$('#templates').scrollIntoView();
    return;
  }
  try{
    const [,group,...rest]=hash.split('/');
    const key=links.get(hash),item=items[key];
    if(group==='lab' && (item || !rest.length)){
      document.title=(item?.title||'实验室')+' · Algo CP';
      workspace.textContent='正在打开实验室…';
      const lab=await import('./lab.js?v=api16');
      if(token===generation)detachLab=lab.mount(workspace,rest[0]||'rooted-tree',items);
      return;
    }
    if(group==='header'){
      const path=rest.join('/');
      if(!Object.hasOwn(headers,path))throw Error('模板不存在');
      document.title=path+' · Algo CP';
      workspace.innerHTML='<div class="section-page">'+crumb(rest[0],path)+codePanel(path)+'</div>';
      return fillCode(path,token);
    }
    if(group==='code'){
      const source=rest.join('/');
      if(!sources.has(source))throw Error('模板不存在');
      const {file,desc}=sources.get(source);
      document.title=file+' · Algo CP';
      workspace.innerHTML='<div class="section-page">'+crumb(groupOf(source),file)+'<h2>'+esc(file)+'</h2><p>'+esc(desc)+'</p><div class="chips">'+entries.filter(([,x])=>x.source===source).map(([id])=>link(id)).join('')+'</div>'+codePanel(source)+'</div>';
      return fillCode(source,token);
    }
    if(Object.hasOwn(sections,group)&&rest[0]==='category'&&rest.length===2)
      return categoryPage(group,decodeURIComponent(rest[1]));
    if(!item){
      if(!rest.length&&(Object.hasOwn(groups,group)||group==='saved'))return listPage(group);
      throw Error('找不到这个条目');
    }
    if(group==='article')return tool(group,item.title,item.article);
    document.title=item.title+' · Algo CP';
    workspace.textContent='正在加载讲解…';
    const subject=key.split('/')[0];
    // 演示与讲解并行下载。题库的筛选脚本必须在搜索框首次可输入时就绪。
    const pendingDemo=loadExperiment(subject);
    const [data,matrix]=await Promise.all([
      load(subject+'.json'),
      key==='game/problem-index'?import('./game/js/lab-play-problems.js?v=api26'):null
    ]);
    if(token!==generation)return;
    lesson(key,data[key],token);
    matrix?.initProblemMatrix();
    const demo=await pendingDemo;
    if(demo&&token===generation)mountExperiment(key,item,demo);
  }catch(e){
    if(token===generation)workspace.innerHTML='<p>'+esc(e.message)+'　<a href="#/">返回首页</a></p>';
  }
}
window.addEventListener('hashchange',route);
route();
})();
