// Isolate the shared controls from each reader's styles and keyboard shortcuts.
(()=>{
  const {items,routes}=window.algoCP;
  const names={ds:'数据结构',graph:'图论',dp:'动态规划',geometry:'计算几何',string:'字符串',comb:'组合数学',greedy:'贪心',game:'博弈论',article:'专题文章',lab:'实验室'};
  function section(){
    const [,page,topic]=location.hash.split('/');
    return ['code','extra'].includes(page)?topic:page;
  }
  const url=path=>path;
  const host=document.createElement('algo-navigation');
  const root=host.attachShadow({mode:'open'});
  const $=s=>root.querySelector(s);
  root.innerHTML=`<style>
  :host{all:initial;display:block;position:sticky;top:-58px;z-index:80;color:#19352f;font:14px/1.5 system-ui,sans-serif;text-align:left;letter-spacing:normal}
  *{box-sizing:border-box}
  nav{background:#fff;border-bottom:1px solid #dce5df}
  .bar{display:flex;align-items:center;gap:22px;max-width:1280px;width:94%;min-height:58px;margin:auto}
  a,button{color:inherit;text-decoration:none;font:inherit;cursor:pointer;white-space:nowrap}
  button{background:none;border:0;padding:0}
  a:hover,button:hover{color:#008665}
  .brand{font-size:20px;font-weight:760;letter-spacing:-.7px}.brand b{padding:1px 6px;background:#08745b;border-radius:8px;color:white;margin-right:5px}
  .find{color:#47645a;display:flex;gap:24px;align-items:center;padding:6px 11px;border:1px solid #cdded7;border-radius:9px;margin-left:auto;background:#f7faf8}
  .topic,.cross{color:#067259;font-weight:600}.cross{background:#e0f4eb;border-radius:8px;padding:7px 10px}
  kbd{font:12px system-ui;color:#60756d}
  .float{position:fixed;bottom:18px;left:14px;padding:9px 14px;background:#124c40;color:white;border-radius:24px;box-shadow:0 2px 10px #0002;font-size:13px}
  .float:hover{color:#fff;background:#08745b}
  [hidden]{display:none!important}
  dialog{color:inherit;border:1px solid #c6dbd2;background:white;padding:0;box-shadow:0 20px 80px #092e2733;border-radius:16px;width:min(640px,94vw);max-height:82dvh;overscroll-behavior:contain;margin:8dvh auto auto}
  dialog::backdrop{background:#112e2966}
  .top{position:sticky;top:0;background:white;padding:16px;border-bottom:1px solid #e1eae6}
  .line{display:flex;align-items:center;gap:12px}
  input{font:16px system-ui;flex:1;min-width:0;background:#f4f8f5;color:inherit;padding:11px;border:1px solid #93b8aa;border-radius:8px}
  .topics{display:flex;flex-wrap:wrap;gap:6px;margin-top:12px}
  .topics a{font-size:13px;color:#08745b;border:1px solid #dce9e3;padding:5px 9px;border-radius:8px}
  .topics a:hover,.result:hover{background:#e8f6f0}
  #results{padding:4px 14px 14px}
  h3{font-size:13px;color:#507266;margin:12px 6px 4px}
  .result{display:flex;gap:12px;align-items:baseline;white-space:normal;padding:9px;border-radius:7px;font-size:15px;overflow-wrap:anywhere}
  .result span{flex:none;width:58px;font-size:12px;color:#08745b}
  @media(max-width:900px){.bar{gap:15px}.wide,kbd{display:none}.brand{font-size:17px}}
  @media(max-width:570px){.bar{gap:10px;min-height:50px;font-size:13px}.brand b,.mid{display:none}.cross,.find{padding:5px 7px}.brand{font-size:16px}.topics a{padding:4px 6px}}
  .subjects{border-top:1px solid #e7eee9;background:#fff}
  .strip{width:94%;max-width:1280px;margin:auto;display:grid;grid-template-columns:repeat(8,minmax(0,1fr))}
  .strip a{text-align:center;padding:11px 0;font-size:15px;font-weight:550;color:#35594f;border-bottom:3px solid transparent}
  .strip a:hover{background:#f2f8f5;color:#07765a}
  .strip a[aria-current]{color:#006448;border-color:#0a8869;background:#eaf7ef;font-weight:700}
  @media(max-width:690px){
    .strip{grid-template-columns:repeat(4,minmax(0,1fr));width:100%}
    .strip a{padding:7px 0;font-size:13px;border-bottom-width:2px}
  }
  @media(max-width:570px){:host{top:-50px}}
  </style>
  <nav aria-label="Algo CP 全站导航"><div class="bar">
    <a class="brand" href="#/"><b>⌘</b> Algo CP</a>
    <button class="topic">${names[section()]||'全部专题'} ▾</button>
    <a class="wide" href="${url('#templates')}">模板库</a>
    <a class="mid" href="${url('#/article')}">专题文章</a>
    <a class="mid" href="${url('#/lab')}">实验室</a>
    <a class="mid" href="#/saved">我的学习</a>
    <button class="find">全站搜索 <kbd>Alt K</kbd></button>
    <button class="cross" hidden></button>
  </div><div class="subjects"><div class="strip" role="navigation" aria-label="切换专题"></div></div></nav>
  <button hidden class="float">全站导航</button>
  <dialog aria-label="跨专题导航">
    <div class="top"><div class="line"><input type="search" placeholder="搜索算法、模板名或题号" aria-label="全站搜索"><button class="close">关闭</button></div>
    <div class="topics"></div></div><div id="results"></div>
  </dialog>`;
  document.body.prepend(host);
  const dialog=$('dialog'), input=$('input'), results=$('#results');
  for(const [key,title] of Object.entries({...names,templates:'模板库',saved:'我的学习'})){
    const a=document.createElement('a');
    a.href=key==='templates'?'#templates':'#/'+key;
    a.textContent=title;
    if(Object.hasOwn(window.algoCP.sections,key)){
      const tab=a.cloneNode(true);tab.dataset.group=key;$('.strip').append(tab);
    }
    $('.topics').append(a);
  }
  function current(){
    return Object.values(items).find(item=>item.url===location.hash);
  }
  function update(){
    $('.topic').textContent='导航 ▾';
    for(const tab of $('.strip').children){
      if(tab.dataset.group===section())tab.setAttribute('aria-current','page');
      else tab.removeAttribute('aria-current');
    }
    const n=current()?.related.length||0;
    $('.cross').hidden=!n;
    $('.cross').textContent='关联 '+n+' ↗';
    $('.float').textContent=n?'关联算法 · '+n:'全站导航';
  }
  function heading(text){
    const h=document.createElement('h3');h.textContent=text;results.append(h);
  }
  function result(key){
    const item=items[key], a=document.createElement('a'), tag=document.createElement('span');
    tag.textContent=names[key.split('/')[0]];
    a.href=url(item.url);a.className='result';
    a.append(tag,item.title);results.append(a);
  }
  const norm=s=>s.toLowerCase().replace(/[\s_.:-]/g,'');
  const entries=Object.entries(items).map(([key,item])=>[key,norm(item.title),norm([names[key.split('/')[0]],item.keywords,key].join(' '))]);
  function render(){
    results.replaceChildren();
    const q=norm(input.value).replace(/hpp$/,'');
    if(q){
      const hits=entries.filter(([,t,k])=>t.includes(q)||k.includes(q))
        .sort((a,b)=>Number(b[1].includes(q))-Number(a[1].includes(q)));
      heading(hits.length?'全站匹配 · '+hits.length:'未找到匹配项，试试 HLD、背包或凸包');
      hits.forEach(([key])=>result(key));
    }else{
      const item=current();
      if(item?.related.length){
        heading('与「'+item.title+'」相关');item.related.forEach(result);
      }
      for(const [,title,keys] of routes){
        if(item?.related.length && keys.some(k=>items[k]===item))continue;
        heading(title);keys.forEach(result);
      }
    }
    dialog.scrollTop=0;
  }
  function open(){
    input.value='';render();dialog.showModal();input.focus();
  }
  $('.topic').onclick=$('.find').onclick=$('.cross').onclick=$('.float').onclick=open;
  $('.close').onclick=()=>dialog.close();
  input.oninput=render;
  dialog.addEventListener('click',e=>{
    if(e.target.closest('a')||e.target===dialog)dialog.close();
  });
  dialog.addEventListener('keydown',e=>{
    e.stopPropagation();
    if(e.key==='Enter'&&e.target===input&&!e.isComposing){
      e.preventDefault();
      const first=results.querySelector('a');
      if(first){dialog.close();location.hash=first.hash}
    }
  });
  window.addEventListener('keydown',e=>{
    if(e.altKey&&e.code==='KeyK'){e.preventDefault();open()}
  });
  window.addEventListener('hashchange',()=>{dialog.close();update()});
  new IntersectionObserver(([entry])=>{$('.float').hidden=entry.isIntersecting}).observe($('.bar'));
  update();
})();
