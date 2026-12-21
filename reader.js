// All lesson types use the same route, saved state, directory and source panel.
(()=>{
const workspace=$('#workspace'),home=$('#home');
const groups=Object.fromEntries(Object.entries(topics).map(([id,[name]])=>[id,name]));
Object.assign(groups,{article:'专题文章',lab:'实验室'});
const groupOf=key=>key.split('/')[0];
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
    cache.set(file,fetch('library/'+file).then(response=>{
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
  if(Array.isArray(value))return new Set(value);
  const imported=new Set();
  const copy=(name,map)=>{
    const rows=read(name);
    if(Array.isArray(rows))for(const row of rows){
      const key=map(row);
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
    else if((match=text.match(/^(?:cses|cs):?(\d+)$/i)))url='https://cses.fi/problemset/task/'+match[1];
    else if((match=text.match(/^(?:luogu\/)?(P\d+)$/)))url='https://www.luogu.com.cn/problem/'+match[1];
    else if((match=text.match(/^at\/([\w-]+)\/(\w+)$/)))url='https://atcoder.jp/contests/'+match[1]+'/tasks/'+match[2];
    else if(group==='dp'&&(match=text.match(/^([a-z]+[0-9]+):([a-z0-9]+)$/i)))url='https://atcoder.jp/contests/'+match[1]+'/tasks/'+match[1]+'_'+match[2].toLowerCase();
    else if(group==='dp'&&/^[A-Z]$/.test(text))url='https://atcoder.jp/contests/dp/tasks/dp_'+text.toLowerCase();
    else if((match=text.match(/^lc:(\w+)$/))||(['graph','ds'].includes(group)&&/^[a-z_0-9]+$/.test(text)))url='https://judge.yosupo.jp/problem/'+(match?match[1]:text);
    return url?'<a href="'+url+'" target="_blank" rel="noopener">'+esc(text)+' ↗</a>':esc(text);
  });
  return '<h2>相关练习</h2><div class="chips">'+body.join(' ')+'</div>';
}
function codePanel(source){
  return '<section class="source"><div class="sourcebar"><strong>'+esc(sources.get(source).file)+'</strong><button id="copy" disabled>复制</button><a download="'+esc(source.split('/').pop())+'.hpp" href="library/'+source+'.hpp">下载</a></div><pre tabindex="0">正在加载代码…</pre></section>';
}
async function fillCode(source,token){
  const pre=$('.source pre');
  try{
    const code=await load(source+'.hpp');
    if(generation!==token)return;
    pre.textContent=code;
    import('./game/js/utils.js').then(({highlightCpp})=>{
      if(token!==generation)return;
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
function crumb(group,title){
  return '<div class="crumbs"><a href="#/">算法库</a> / <a href="#/'+group+'">'+groups[group]+'</a>'+(title?' / '+esc(title):'')+'</div>';
}
function directory(group,key){
  return '<aside class="directory"><select aria-label="切换专题">'+Object.entries(groups).map(([g,name])=>'<option value="'+g+'" '+(g===group?'selected':'')+'>'+name+'</option>').join('')+'</select><input type="search" aria-label="筛选目录" placeholder="筛选本专题"><div class="toc"></div></aside>';
}
function bindDirectory(group,key){
  $('.directory select').onchange=e=>{location.hash='/'+e.target.value};
  const search=$('.directory input'),toc=$('.directory .toc');
  const filter=()=>{
    const q=normalize(search.value);
    toc.innerHTML=byGroup(group).filter(([,item])=>normalize(item.title+' '+item.keywords).includes(q)).map(([id,item])=>
      '<a href="'+item.url+'" '+(id===key?'aria-current="page"':'')+'>'+esc(item.title)+(state.done.has(id)?' ✓':'')+'</a>').join('')||'没有匹配项';
    const active=toc.querySelector('[aria-current]');
    if(active)toc.scrollTop=active.offsetTop-(toc.clientHeight-active.offsetHeight)/2;
  };
  search.oninput=filter;filter();
}
const extensions={ds:'交互示例与组合器',graph:'训练路线与验证',comb:'建模与公式实验',string:'字符串实验与组合器',game:'博弈沙盒与题单',dp:'盲练与推导',greedy:'交换证明与实验',geometry:'几何实验与真题'};
function extension(group,key){
  if(!extensions[group])return '';
  return '<a class="extra" href="#/extra/'+group+(key?'/'+encodeURIComponent(key):'')+'">'+extensions[group]+' ↗</a>';
}
function listPage(group){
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
function lesson(key,row,token){
  const group=groupOf(key),item=items[key],source=item.source;
  const section=(title,value)=>value?'<h2>'+title+'</h2><p>'+esc(value)+'</p>':'';
  const sequence=byGroup(group).map(([id])=>id),index=sequence.indexOf(key);
  const previous=sequence[index-1],next=sequence[index+1];
  const hull=key==='geometry/convex_hull';
  const content='<h1>'+esc(item.title)+'</h1><div class="marks"></div>'+
    (row.cost||row.mathCost?'<div class="cost">'+(row.mathCost||esc(row.cost))+'</div>':'')+
    '<p class="lead">'+esc(row.lead)+'</p>'+section('思路与推导',row.idea)+
    (row.formula?'<div class="math">'+row.formula+'</div>':'')+
    section('证明与分析',row.proof)+section('接口与用法',row.details?.join('\n\n'))+
    (hull?'<h2>点击添加散点，观察凸包</h2><svg id="hull" viewBox="0 0 360 230"></svg><button id="reset">重置点集</button>':'')+
    (row.html?'<div class="chapter">'+row.html+'</div>':'')+
    section('适用条件与边界',row.note)+section('示例与提示',row.tip)+
    (row.example?'<h2>调用示例</h2><pre>'+esc(row.example)+'</pre>':'')+taskLinks(row.tasks,group)+related(key)+
    '<div class="next">'+(previous?link(previous,'← '+items[previous].title):'')+(next?link(next,items[next].title+' →'):'')+'</div>';
  workspace.innerHTML='<div class="reading-top">'+crumb(group,item.title)+extension(group,key)+'</div>'+
    '<div class="reading '+(source?'with-code':'')+'">'+directory(group,key)+'<article class="paper">'+content+'</article>'+(source?codePanel(source):'')+'</div>';
  bindMarks(key);bindDirectory(group,key);
  if(hull)initHull();
  if(source){
    fillCode(source,token);
    const jump=document.createElement('button');
    jump.className='jump-code';jump.textContent='查看代码 ↓';
    jump.onclick=()=>$('.source').scrollIntoView();
    $('.marks').after(jump);
  }
  if(row.html){
    const chapter=$('.chapter');
    for(const a of chapter.querySelectorAll('a[href^="#"]')){
      const id='game/'+a.getAttribute('href').slice(1);
      if(items[id])a.href=items[id].url;
      else a.onclick=e=>{e.preventDefault();document.getElementById(a.hash.slice(1))?.scrollIntoView()};
    }
    for(const b of chapter.querySelectorAll('[data-cpp]')){
      const target='game/'+b.dataset.cpp.split('/').pop().replace(/\.hpp$/,'');
      if(sources.has(target))b.onclick=()=>{location.hash='/code/'+target};
    }
    for(const b of chapter.querySelectorAll('[data-copy]'))b.onclick=async()=>{
      const code=b.closest('.code-block').querySelector('code');
      try{await navigator.clipboard.writeText(code.textContent);b.textContent='已复制'}catch{window.getSelection().selectAllChildren(code)}
    };
    window.renderMathInElement?.(chapter,{delimiters:[{left:'$$',right:'$$',display:true},{left:'$',right:'$',display:false}],throwOnError:false});
  }
}
function tool(group,title,path,key){
  document.title=title+' · Algo CP';
  workspace.innerHTML='<div class="reading-top">'+crumb(group,title)+(key?link(key,'返回讲解'):'')+'</div><iframe class="plugin" title="'+esc(title)+'"></iframe>';
  $('.plugin').src=path;
}
async function route(){
  const token=++generation;
  const hash=location.hash;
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
    if(group==='code'){
      const source=rest.join('/');
      if(!sources.has(source))throw Error('模板不存在');
      const {file,desc}=sources.get(source);
      document.title=file+' · Algo CP';
      workspace.innerHTML='<div class="section-page">'+crumb(groupOf(source),file)+'<h2>'+esc(file)+'</h2><p>'+esc(desc)+'</p><div class="chips">'+entries.filter(([,x])=>x.source===source).map(([id])=>link(id)).join('')+'</div>'+codePanel(source)+'</div>';
      return fillCode(source,token);
    }
    if(group==='extra'){
      const [topic,encoded]=rest;
      if(!Object.hasOwn(extensions,topic))throw Error('专题不存在');
      const origin=encoded?decodeURIComponent(encoded):null;
      if(origin&&(!items[origin]||groupOf(origin)!==topic))throw Error('讲解不存在');
      const target=origin?items[origin].legacy:topic+'/';
      return tool(topic,extensions[topic],target.replace('/','/?extended=1'),origin);
    }
    if(!item){
      if(!rest.length&&(Object.hasOwn(groups,group)||group==='saved'))return listPage(group);
      throw Error('找不到这个条目');
    }
    if(['article','lab'].includes(group))return tool(group,item.title,item.legacy);
    if(['game/interactive-lab','game/problem-index','game/cpp-library'].includes(key))return tool(group,item.title,item.legacy);
    document.title=item.title+' · Algo CP';
    workspace.textContent='正在加载讲解…';
    const data=await load(group+'.json');
    if(token===generation)lesson(key,data[key],token);
  }catch(e){
    if(token===generation)workspace.innerHTML='<p>'+esc(e.message)+'　<a href="#/">返回首页</a></p>';
  }
}
window.addEventListener('hashchange',route);
route();
})();
