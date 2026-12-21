const topics = {
  ds:['数据结构','区间查询 · 持久化 · 树状数组','M25 5L9 18L3 31M9 18L16 31M25 5L41 18L34 31M41 18L48 31'],
  graph:['图论','最短路 · 网络流 · 树上算法','M5 20L20 4L44 10L35 32L5 20L44 10M20 4L35 32'],
  dp:['动态规划','状态设计 · 转移 · 最优化','M3 32H47V4H33V13H18V23H3ZM18 23H47M33 13H47M18 23V32M33 13V32'],
  string:['字符串','后缀结构 · 自动机 · 匹配','M4 6H46M4 18H32M17 30H46M12 3V9M24 15V21M38 27V33'],
  number:['数论','同余方程 · 筛法 · 数论函数','M10 4L4 32M24 4L18 32M3 13H30M1 23H28M34 11H47L36 31'],
  comb:['组合数学','计数模型 · 生成函数 · 变换','M25 3L4 32H46ZM18 13H32M11 23H39M18 13L32 32M32 13L18 32'],
  greedy:['贪心','交换论证 · 反悔 · 收缩','M4 32V23H15V15H26V8H40M34 3L41 8L35 14'],
  game:['博弈论','SG 函数 · 策略 · 交互沙盒','M5 6H45V30H5ZM18 6V30M32 6V30M5 18H45M5 6L18 18M32 18L45 30'],
  geometry:['计算几何','凸包 · 半平面交 · 三维几何','M4 25L13 6L32 3L48 18L34 33ZM13 6L34 33L32 3L4 25']
};
const $=s=>document.querySelector(s);
const {items,routes}=window.algoCP;
$('#counts').textContent=Object.keys(topics).length+' 个专题 · '+catalog.length+' 份模板';
function drawRoute(index){
  const [,question,steps,labels]=routes[index];
  $('.route h2').textContent=question;
  $('.route ol').replaceChildren();
  [...$('.switches').children].forEach((b,i)=>b.setAttribute('aria-pressed',i===index));
  steps.forEach((key,i)=>{
    const item=items[key],li=document.createElement('li'),a=document.createElement('a');
    a.href=item.url;
    const tag=document.createElement('span');
    tag.textContent=topics[key.split('/')[0]]?.[0]||'专题文章';
    const title=document.createElement('b');
    title.textContent=item.title.split('（')[0];
    const note=document.createElement('em');note.textContent=labels[i];
    a.append(tag,title,note,'↗');li.append(a);$('.route ol').append(li);
  });
}
routes.forEach(([title],i)=>{
  const b=document.createElement('button');b.textContent=title;
  b.onclick=()=>drawRoute(i);$('.switches').append(b);
});
drawRoute(0);
const select=$('select'), input=$('input');
for(const [key,[name]] of Object.entries(topics))select.add(new Option(name,key));
for(const [key,name] of Object.entries({'rooted-tree':'图与树',array:'一维数组',geometry2d:'二维几何',geometry3d:'三维几何','number-theory':'数论',string:'字符串',calculator:'计算器'})){
  const a=document.createElement('a');a.href='#/lab/'+key;a.textContent=name+' ↗';$('#links .tools').append(a);
}
select.value=new URLSearchParams(location.search).get('topic')||'';
function normalize(s){return s.toLowerCase().replace(/[\s_-]/g,'')}
function render(){
  const q=normalize(input.value);
  const hits=catalog.filter(([key,file,desc,api])=>(!select.value||key===select.value)&&normalize([key,...topics[key].slice(0,2),file,desc,api].join(' ')).includes(q));
  $('#cards').replaceChildren();$('#list').replaceChildren();
  for(const [key,[name,sub,path]] of Object.entries(topics)){
    const count=hits.filter(x=>x[0]===key).length;
    if(!count)continue;
    const card=document.createElement('a');card.className='card';card.href='#/'+key;
    card.innerHTML='<span>'+count+' HPP ↗</span><svg viewBox="0 0 52 36" stroke="#08745b" stroke-width="2.4" stroke-linejoin="round" fill="none"><path d="'+path+'"/></svg><b>'+name+'</b><p>'+sub+'</p>';
    $('#cards').append(card);
  }
  $('#heading').textContent=q?'找到 '+hits.length+' 份模板':'算法专题';
  $('#links').hidden=!!q;
  $('.route').hidden=!!q&&window.innerWidth<=850;
  const related=$('#related');
  related.replaceChildren();
  function add(title,path){
    const a=document.createElement('a');a.href=path;a.textContent=title;related.append(a);
  }
  if(q){
    const term=q.replaceAll(':','');
    for(const [key,item] of Object.entries(items)){
      const group=key.split('/')[0];
      if(select.value&&group!==select.value)continue;
      if(normalize(item.title+' '+item.keywords).replaceAll(':','').includes(term))
        add((topics[group]?.[0]||'拓展')+' · '+item.title,item.url);
    }
  }
  related.hidden=!related.children.length;
  $('#templates h2').textContent='模板索引 · '+hits.length;
  for(const [key,file,desc,,dir] of hits){
    const row=document.createElement('div');row.className='row';
    const a=document.createElement('a');a.href='#/code/'+key+'/'+file.split('/').pop().slice(0,-4);a.textContent=file;
    const span=document.createElement('span');span.textContent=topics[key][0]+'　'+desc.slice(0,72);
    row.append(a,span);$('#list').append(row);
  }
  if(!hits.length)$('#list').textContent='没有匹配项，请清除筛选或换一个关键词。';
}
input.oninput=select.onchange=render;
document.addEventListener('keydown',e=>{if(e.key==='/'&&!$('#home').hidden&&document.activeElement!==input){e.preventDefault();input.focus()}});
render();
