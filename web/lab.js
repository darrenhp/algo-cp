import {markup,css,libraries} from './lab/controls.js?v=api15';

const api=window.AlgoCPTools;
const tools={
  'rooted-tree':['RootedTreeTab','图与树','从边表、父节点或矩阵生成图，拖动节点调整布局。','graph/hld','graph/tree_mo'],
  array:['ArrayTab','一维数组','观察数组结构，逐步跟踪滑动窗口的候选元素。','ds/monotone_queue','ds/fenwick'],
  string:['StringTab','字符串','对照字符位置，检查匹配和前后缀信息。','string/6','string/24'],
  'number-theory':['NumberTheoryTab','数论','比较区间内的素数、欧拉函数与莫比乌斯函数。','number/sieve','number/phi','number/mobius'],
  geometry2d:['Geometry2DTab','二维几何','输入坐标，核对点、线段和多边形的位置关系。','geometry/convex_hull'],
  geometry3d:['Geometry3DTab','三维几何','旋转视角，检查空间中的点、线和面。','geometry/space','geometry/polyhedron'],
  game:[null,'博弈','切换实验，调整参数并观察局面变化。','game/overview','game/problem-index'],
  calculator:['CalculatorTab','计算器','验证表达式、方程和复杂度估算。','number/inverse','comb/binomial']
};
const drafts=new Map(),scripts=new Map();
function library(src){
  if(!scripts.has(src))scripts.set(src,new Promise((resolve,reject)=>{
    const script=document.createElement('script');
    script.src=src;
    script.onload=resolve;
    script.onerror=()=>{scripts.delete(src);script.remove();reject(Error(src))};
    document.head.append(script);
  }));
  return scripts.get(src);
}
async function dependencies(id){
  if(id==='geometry3d'){
    await library('vendor/three/three.min.js');
    await library('vendor/three/OrbitControls.js');
  }
  if(id==='calculator')await Promise.allSettled(libraries.filter(s=>/\/(mathjs|algebrite|numeric|nerdamer)@/.test(s)).map(library));
}
async function render(model,output,mode){
  if(mode!=='preview'){
    const engine=mode==='mermaid'?'mermaid':'viz.js';
    output.textContent='正在加载绘图引擎…';
    try{
      for(const src of libraries.filter(s=>s.includes('/'+engine+'@')))await library(src);
      if(mode==='mermaid')window.mermaid.initialize({startOnLoad:false,securityLevel:'strict'});
      if(output.getRootNode().querySelector('#rt-renderer')?.value!==mode)return '';
      return api.renderers[mode+'Renderer'].render(model,output);
    }catch{
      output.textContent='引擎加载失败，可切换到即时预览。';
      return '';
    }
  }
  const ids=model.getAllNodeIds(),tree=model.graphType==='rooted-tree';
  // During typing a partial edge list can contain cycles or several components.
  const children=model.getChildrenMap();
  const seen=new Set(),stack=tree?[model.root]:[];
  while(stack.length){
    const id=stack.pop();
    if(seen.has(id))continue;
    seen.add(id);
    for(const next of children[id]||[])stack.push(next);
  }
  const valid=tree && seen.size===ids.length && model.edges.length===ids.length-1;
  const layout=valid?api.utils.treeLayout.computeLayout(model.root,children):{};
  const rows=Object.values(layout);
  const width=Math.max(540,tree?130*Math.max(1,...rows.map(p=>p.x))+130:ids.length*36);
  const height=tree?Math.max(320,110*Math.max(1,...rows.map(p=>p.y))+100):width*.78;
  const points=new Map(),labels=new Map(),paths=[];
  const svg=document.createElementNS('http://www.w3.org/2000/svg','svg');
  svg.setAttribute('viewBox',[0,0,width,height].join(' '));
  svg.setAttribute('xmlns',svg.namespaceURI);
  svg.style.cssText='display:block;width:100%;touch-action:none;font:15px system-ui';
  svg.setAttribute('aria-label','图形预览');
  function add(tag,attrs,parent=svg){
    const node=document.createElementNS(svg.namespaceURI,tag);
    for(const [k,v] of Object.entries(attrs))node.setAttribute(k,v);
    parent.append(node);
    return node;
  }
  const arrow=add('marker',{id:'arrow',orient:'auto',refX:8,refY:4,markerWidth:8,markerHeight:8});
  add('path',{d:'M0 0L8 4L0 8Z',fill:'#60877a'},arrow);
  const maxX=Math.max(0,...rows.map(p=>p.x)),maxY=Math.max(1,...rows.map(p=>p.y));
  ids.forEach((id,i)=>{
    const p=layout[id],angle=2*Math.PI*i/ids.length-Math.PI/2;
    const x=p?(maxX?65+p.x*(width-130)/maxX:width/2):width*(.5+.37*Math.cos(angle));
    const y=p?50+p.y*(height-100)/maxY:height*(.5+.37*Math.sin(angle));
    points.set(id,{x,y});
  });
  for(const edge of model.edges){
    const line=add('path',{stroke:'#60877a','stroke-width':1.8,fill:'none','marker-end':model.isDirected()?'url(#arrow)':'none'});
    const text=add('text',{'text-anchor':'middle',fill:'#935b13',stroke:'white','stroke-width':6,'paint-order':'stroke'});
    text.textContent=model.getEdgeLabel(edge);
    paths.push({line,text,a:points.get(edge.from),b:points.get(edge.to)});
  }
  function draw(){
    labels.forEach((node,id)=>{
      const {x,y}=points.get(id);
      node.setAttribute('transform','translate('+x+','+y+')');
    });
    for(const {line,text,a,b} of paths){
      const dx=b.x-a.x,dy=b.y-a.y,len=Math.hypot(dx,dy)||1;
      line.setAttribute('d',a===b?'M'+(a.x-17)+' '+(a.y-14)+'c-45 -44 79 -44 34 0':
        'M'+a.x+' '+a.y+'L'+(b.x-23*dx/len)+' '+(b.y-23*dy/len));
      text.setAttribute('x',(a.x+b.x)/2);
      text.setAttribute('y',(a.y+b.y)/2-(a===b?39:4));
    }
  }
  for(const id of ids){
    const node=add('g',{cursor:'grab','text-anchor':'middle'});
    labels.set(id,node);
    const root=tree && id===model.root;
    add('circle',{r:21,fill:root?'#08745b':'#e7f7ed',stroke:'#08745b','stroke-width':2},node);
    add('text',{y:5,fill:root?'white':'#103f37','font-weight':700},node).textContent=id;
    const extra=model.getNodeLabel(id).slice(String(id).length+2);
    if(extra)add('text',{y:40,fill:'#254f46',stroke:'white','stroke-width':4,'paint-order':'stroke'},node).textContent=extra;
    node.onpointerdown=e=>node.setPointerCapture(e.pointerId);
    node.onpointermove=e=>{
      if(!node.hasPointerCapture(e.pointerId))return;
      const p=new DOMPoint(e.clientX,e.clientY).matrixTransform(svg.getScreenCTM().inverse());
      points.get(id).x=Math.max(25,Math.min(width-25,p.x));
      points.get(id).y=Math.max(25,Math.min(height-42,p.y));
      draw();
    };
    node.onpointerup=()=>output.parentNode.querySelector('#rt-code-output').textContent=svg.outerHTML;
  }
  draw();
  output.replaceChildren(svg);
  return svg.outerHTML;
}
api.renderers.preview={render};

function queueDemo(el,tab){
  const box=document.createElement('details');
  box.className='queue';
  box.innerHTML='<summary>单调队列 · 滑动窗口最小值</summary><label>窗口长度 <input type="number" min="1" value="3"></label> <button>上一步</button> <button>下一步</button><p aria-live="polite"></p><div></div>';
  el.querySelector('.arr-viz h2').after(box);
  const [back,next]=box.querySelectorAll('button'),size=box.querySelector('input');
  const message=box.querySelector('p'),line=box.querySelector('div');
  let step=0;
  function update(){
    line.replaceChildren();
    try{
      const values=api.parsers.arrayParsers.parseArray(el.querySelector('#arr-input-text').value);
      const k=size.valueAsNumber;
      if(!Number.isInteger(k)||k<1||k>values.length)throw Error('窗口长度应在 1 到数组长度之间');
      step=Math.min(step,values.length);
      const q=[];
      let head=0;
      for(let i=0;i<step;i++){
        if(head<q.length && q[head]<=i-k)head++;
        while(q.length>head && values[q.at(-1)]>=values[i])q.pop();
        q.push(i);
      }
      back.disabled=!step;next.disabled=step===values.length;
      message.textContent='已处理 '+step+' / '+values.length+(step>=k?'　最小值 '+values[q[head]]:'　窗口尚未填满');
      for(const i of q.slice(head)){
        const tag=document.createElement('span');
        tag.textContent='a['+(i+tab.base)+'] = '+values[i];
        line.append(tag);
      }
    }catch(e){message.textContent=e.message;back.disabled=next.disabled=true}
  }
  back.onclick=()=>{step--;update()};next.onclick=()=>{step++;update()};
  el.addEventListener('input',()=>{step=0;update()});
  el.addEventListener('click',e=>{if(!box.contains(e.target))update()});
  update();
}
function setup(el,id){
  el.querySelectorAll('[id$="-clear-btn"]').forEach(b=>b.textContent='恢复示例');
  if(id==='calculator'){
    const card=el.querySelector('[data-panel=general] .calc-card');
    const second=document.createElement('section');
    second.className='calc-card calc-input';
    second.innerHTML='<h2>代入求值与数值计算</h2>';
    const result=card.querySelector('#calc-gen-result');
    while(result.nextSibling)second.append(result.nextSibling);
    card.after(second);
  }
  if(id==='string'){
    const input=el.querySelector('.str-input');
    input.prepend(el.querySelector('.str-text-top'));
    el.querySelector('.str-main').replaceWith(el.querySelector('.str-viz'));
  }
  if(id==='array'){
    const input=el.querySelector('.arr-input');
    input.append(el.querySelector('.arr-model-tabs'));
  }
  if(id==='number-theory'){
    const tip=el.querySelector('.nt-tip');
    const details=document.createElement('details');
    details.innerHTML='<summary>使用说明与函数含义</summary>';
    tip.replaceWith(details);
    details.append(tip);
  }
  if(id!=='rooted-tree')return;
  const picker=el.querySelector('#rt-renderer');
  picker.prepend(new Option('即时预览','preview',true,true));
  picker.value='preview';
  const fields=el.querySelector('.rt-attrs');
  const details=document.createElement('details');
  details.className='fields';
  details.innerHTML='<summary>编辑节点和边的属性</summary>';
  fields.replaceWith(details);
  details.append(fields);
  el.querySelector(".rt-input").append(details);
  const input=el.querySelector('#rt-node-attrs-text');
  fields.prepend(input.previousElementSibling,input);
  el.querySelector('.rt-viz h2').textContent='图形预览';
  const save=document.createElement('button');
  save.textContent='下载 SVG';
  save.onclick=()=>{
    const svg=el.querySelector('#rt-graph-output svg');
    if(!svg)return;
    const a=document.createElement('a');
    a.href=URL.createObjectURL(new Blob([svg.outerHTML],{type:'image/svg+xml'}));
    a.download='graph.svg';a.click();setTimeout(()=>URL.revokeObjectURL(a.href),1000);
  };
  picker.parentNode.append(save);
}
export function mount(workspace,id,items){
  const [type,title,hint,...related]=tools[id];
  const host=document.createElement('algo-lab');
  const root=host.attachShadow({mode:'open'});
  workspace.replaceChildren(host);
  root.innerHTML='<style>'+css+'</style><link rel="stylesheet" href="game/vendor/katex/katex.min.css">'+
    '<aside><h1>实验室</h1><nav aria-label="实验工具">'+Object.entries(tools).map(([key,[,name]])=>
      '<a href="#/lab/'+key+'" '+(key===id?'aria-current="page"':'')+'>'+name+'</a>').join('')+
    '</nav><select aria-label="切换实验工具">'+Object.entries(tools).map(([key,[,name]])=>
      '<option value="'+key+'" '+(key===id?'selected':'')+'>'+name+'</option>').join('')+'</select></aside>'+
    '<main><header><div><h2>'+title+'</h2><p>'+hint+'</p></div><div class="lessons"></div></header><section role="status">正在加载工具…</section></main>';
  root.querySelector('aside select').onchange=e=>location.hash='/lab/'+e.target.value;
  for(const key of related){
    const a=document.createElement('a');
    a.href=items[key].url;a.textContent=items[key].title+' ↗';
    root.querySelector('.lessons').append(a);
  }
  const status=root.querySelector('[role=status]');
  let active=true,timer,restore,observer;
  if(id==='game'){
    import('./game-lab.js?v=api15').then(({mountGame})=>{
      if(!active)return;
      const slot=document.createElement('slot');
      status.replaceWith(slot);
      restore=mountGame(host);
    }).catch(error=>{status.textContent='无法载入博弈实验室';console.error(error)});
    return ()=>{active=false;restore?.()};
  }
  function fit(el,tab){
    const wide=matchMedia('(min-width:1800px) and (min-aspect-ratio: 2/1)');
    const panel=el.querySelector('.rt-input,.arr-input,.str-input,.geom-input,.nt-input');
    const options=el.querySelector('.fields,.arr-model-tabs,.str-model-tabs,.geom-results-section,.nt-cols-section');
    if(panel && options){
      const mark=document.createComment('settings');
      options.before(mark);
      const side=document.createElement('section');
      side.className='settings';
      const label=document.createElement('h2');
      label.textContent=({array:'显示模式',string:'算法选择','rooted-tree':'节点与边','number-theory':'显示选项'})[id]||'几何数据';
      side.append(label);
      let wasOpen=options.open;
      const sync=()=>{
        if(wide.matches){
          panel.after(side);
          side.append(options);
          if(options.tagName==='DETAILS'){wasOpen=options.open;options.open=true}
        }else{
          if(options.tagName==='DETAILS')options.open=wasOpen;
          mark.after(options);
          side.remove();
        }
      };
      sync();
      wide.addEventListener('change',sync);
      restore=()=>{wide.removeEventListener('change',sync);mark.replaceWith(options);side.remove()};
    }
    if(id==='geometry3d'){
      observer=new ResizeObserver(()=>tab.resize());
      observer.observe(tab.graphOutput);
    }
  }
  async function start(){
    try{
      if(!drafts.has(id))await dependencies(id);
      if(!active)return;
      if(drafts.has(id)){
        const {el,tab}=drafts.get(id);
        status.replaceWith(el);
        fit(el,tab);
        if(id==='geometry3d')tab.render();
        return;
      }
      const template=document.createElement('template');
      template.innerHTML=markup;
      const el=template.content.querySelector('#tab-'+id);
      el.classList.add('active');
      setup(el,id);
      status.after(el);
      const tab=new api.tabs[type](el);
      if(id==='array')queueDemo(el,tab);
      if(id==='rooted-tree')el.querySelector('#rt-input-text').oninput=()=>{
        clearTimeout(timer);
        if(tab.autoRenderChk.checked)timer=setTimeout(()=>{timer=undefined;tab.parse()},250);
      };
      fit(el,tab);
      drafts.set(id,{el,tab});
      status.remove();
    }catch(e){
      if(!active)return;
      console.error(e);
      status.parentNode.querySelector('.tab-content')?.remove();
      status.textContent='工具加载失败，请检查网络或浏览器图形支持。';
      const retry=document.createElement('button');
      retry.textContent='重试';retry.onclick=()=>{retry.remove();start()};status.append(retry);
    }
  }
  start();
  return ()=>{
    active=false;
    observer?.disconnect();
    restore?.();
    if(timer){
      clearTimeout(timer);
      timer=undefined;
      drafts.get(id)?.tab.parse();
    }
    if(id==='geometry3d'&&drafts.has(id))api.renderers.geometry3dThreeRenderer.dispose(drafts.get(id).tab.graphOutput);
  };
}
