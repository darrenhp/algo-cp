// Isolate the shared controls from each reader's styles and keyboard shortcuts.
(()=>{
  const {items,routes}=window.algoCP;
  const names={ds:'数据结构',graph:'图论',dp:'动态规划',string:'字符串',number:'数论',comb:'组合数学',greedy:'贪心',game:'博弈论',geometry:'计算几何',article:'专题文章',lab:'实验室'};
  function section(){
    const [,page,topic]=location.hash.split('/');
    return ['code','extra'].includes(page)?topic:page;
  }
  const host=document.createElement('algo-navigation');
  const root=host.attachShadow({mode:'open'});
  const $=s=>root.querySelector(s);
  root.innerHTML=`<style>
  :host{all:initial;display:block;position:sticky;top:0;z-index:80;color:#19352f;font:14px/1.5 system-ui,sans-serif;text-align:left;letter-spacing:normal}
  *{box-sizing:border-box}
  nav{background:#fff;border-bottom:1px solid #dce5df}
  .bar{display:flex;align-items:center;gap:clamp(10px,2vw,30px);max-width:1360px;width:96%;height:58px;margin:auto}
  a,button{color:inherit;text-decoration:none;font:inherit;cursor:pointer;white-space:nowrap}
  button{background:none;border:0;padding:0}
  a:hover,button:hover{color:#008665}
  .brand{font-size:20px;font-weight:760;letter-spacing:-.7px}.brand b{padding:1px 6px;background:#08745b;border-radius:8px;color:white;margin-right:5px}
  .bar>*{flex:none}
  .bar .strip{position:relative;flex:1;min-width:0;display:flex;align-items:stretch;overflow-x:auto;scrollbar-width:none;height:100%;overscroll-behavior-x:contain}
  .strip::-webkit-scrollbar{display:none}
  .strip a,.lab{display:flex;align-items:center;justify-content:center;color:#304f45;font-size:15px;font-weight:550}
  .strip a{flex:1 0 auto;padding:0 12px;box-shadow:inset 0 -3px transparent}
  .strip a:hover,.strip a[aria-current]{background:#eef8f2;color:#006448}
  .strip a[aria-current]{box-shadow:inset 0 -3px #0a8869;font-weight:700}
  .lab{gap:5px;color:#08745b}
  .lab[aria-current]{text-decoration:underline;text-underline-offset:6px}
  .find{display:flex;align-items:center;gap:8px;padding:7px 11px;border:1px solid #cdded7;border-radius:9px;background:#f7faf8}
  kbd{font:12px system-ui;color:#60756d}
  .strip.left{mask-image:linear-gradient(to right,transparent,#000 16px)}
  .strip.right{mask-image:linear-gradient(to left,transparent,#000 16px)}
  .strip.left.right{mask-image:linear-gradient(to right,transparent,#000 16px,#000 calc(100% - 16px),transparent)}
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
  @media(max-width:1120px){
    .bar{gap:10px}.strip a{padding:0 9px;font-size:14px}kbd{display:none}
    .brand{font-size:18px}.find{padding:7px}
  }
  @media(max-width:960px){
    .find span,.lab svg{display:none}
    .strip a{padding:0 10px}.bar{height:52px;gap:8px}
  }
  @media(max-width:780px){
    .brand span{display:none}.brand b{margin:0}.lab{font-size:14px}
    .topics a{padding:4px 6px}
  }
  </style>
  <nav aria-label="Algo CP 全站导航"><div class="bar">
    <a class="brand" href="#/" aria-label="Algo CP 首页"><b>⌘</b><span>Algo CP</span></a>
    <div class="strip" aria-label="切换专题"></div>
    <a class="lab" href="#/lab"><svg aria-hidden="true" width="17" height="17" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linejoin="round"><path d="M8 3h8M10 3v7L4 19q-1 2 2 2h12q3 0 2-2l-6-9V3M7 15h10"/></svg>实验室</a>
    <button class="find" aria-label="全站搜索" title="全站搜索 (Alt K)"><svg aria-hidden="true" width="18" height="18" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2"><circle cx="10" cy="10" r="7"/><path d="M15 15l6 6"/></svg><span>搜索</span><kbd>Alt K</kbd></button>
  </div></nav>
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
  const strip=$('.strip');
  function edges(){
    strip.classList.toggle('left',strip.scrollLeft>1);
    strip.classList.toggle('right',strip.scrollLeft+strip.clientWidth<strip.scrollWidth-1);
  }
  function update(){
    const active=section();
    for(const tab of [...strip.children,$('.lab')]){
      const group=tab.dataset.group||'lab';
      if(group===active)tab.setAttribute('aria-current','page');
      else tab.removeAttribute('aria-current');
    }
    const selected=strip.querySelector('[aria-current]');
    if(selected){
      strip.scrollLeft=selected.offsetLeft+(selected.offsetWidth-strip.clientWidth)/2;
    }else strip.scrollLeft=0;
    edges();
  }
  strip.addEventListener('scroll',edges,{passive:true});
  new ResizeObserver(update).observe(strip);
  function heading(text){
    const h=document.createElement('h3');h.textContent=text;results.append(h);
  }
  function result(key){
    const item=items[key], a=document.createElement('a'), tag=document.createElement('span');
    tag.textContent=names[key.split('/')[0]];
    a.href=item.url;a.className='result';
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
  $('.find').onclick=open;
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
  update();
})();
