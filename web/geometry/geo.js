const $=s=>document.querySelector(s);
const groups={
 '基础与精确计算':'point2d line linear triangle triangle_centers exact geometry',
 '凸包与半平面':'convex_hull convex_polygon calipers rotating_calipers support_lines halfplane dynamic_hull inscribed_polygon minkowski_sum',
 '圆与切线':'circle circle_geometry circle_union minimum_enclosing_circle',
 '多边形与扫描线':'polygon simple_polygon sweep arrangement rectangle_union polygon_union line_section',
 '点集与优化':'closest_pair kd_tree manhattan delaunay optimization',
 '空间几何':'point3d space polyhedron'
};
const examples={
 'convex_hull.cpp':'散点排序与严格凸包','calipers.cpp':'对踵点与最大面积四边形','cut_circle.cpp':'半平面裁剪与最小覆盖圆',
 '600D.cpp':'两圆交面积','1036E.cpp':'线段上的格点去重','87E.cpp':'闵可夫斯基和与凸包定位','598F.cpp':'直线与多边形的相交长度','744D.cpp':'垂直平分线与半平面交'
};
const rows=catalog.filter(x=>x[0]==='geometry');
const files=new Map(rows.map(([,file,desc])=>[file,desc]));
let active='';
for(const name of ['全部',...Object.keys(groups)]){
 const btn=document.createElement('button');btn.textContent=name;
 btn.onclick=()=>{active=name==='全部'?'':name;$('input').value='';render();$('#modules').scrollIntoView()};
 $('#groups').append(btn);
}
function render(){
 const q=$('input').value.toLowerCase();
 $('#list').replaceChildren();
 for(const b of $('#groups').children)b.classList.toggle('selected',b.textContent===(active||'全部'));
 for(const [,file,desc,api] of rows){
   const name=file.split('.')[0],group=Object.keys(groups).find(g=>groups[g].split(' ').includes(name));
   if((active&&active!==group)||![file,group,desc,api,...notes[name]||[]].join(' ').toLowerCase().includes(q))continue;
   const row=document.createElement('div');row.className='row';
   const link=document.createElement('a');link.href='#'+file;link.textContent=file;
   const span=document.createElement('span');span.textContent=desc||notes[name]?.[0]||group;
   row.append(link,span);$('#list').append(row);
 }
 if(!$('#list').children.length)$('#list').textContent='没有匹配的模块。';
}
$('input').oninput=()=>{active='';render()};
for(const [file,title] of Object.entries(examples)){
 const match=file.match(/^(\d+)([A-Z])/);
 const p=document.createElement('p');
 p.innerHTML='<a href="#'+file+'">'+title+'</a>'+(match?'<a href="https://codeforces.com/problemset/problem/'+match[1]+'/'+match[2]+'">CF '+match[1]+match[2]+' ↗</a>':'');
 $('#problems').append(p);
}
async function show(){
 const file=location.hash.slice(1),panel=$('#detail');
 panel.hidden=!files.has(file)&&!Object.hasOwn(examples,file);
 if(panel.hidden)return;
 panel.innerHTML='<h2></h2><p></p><ul></ul><button>复制完整代码</button>　<a download>下载单文件</a><pre>加载中…</pre>';
 panel.querySelector('h2').textContent=file;
 panel.querySelector('p').textContent=files.get(file)||examples[file];
 for(const text of notes[file.split('.')[0]]||[]){
   const li=document.createElement('li');li.textContent=text;panel.querySelector('ul').append(li);
 }
 panel.querySelector('a').href=file;panel.scrollIntoView();
 const pre=panel.querySelector('pre'),btn=panel.querySelector('button');
 btn.disabled=true;
 try{
   const res=await fetch(file);if(!res.ok)throw Error();
   pre.textContent=await res.text();btn.disabled=false;
   btn.onclick=async()=>{try{await navigator.clipboard.writeText(pre.textContent);btn.textContent='已复制'}catch{window.getSelection().selectAllChildren(pre);btn.textContent='请手动复制选中内容'}};
 }catch{pre.textContent='加载失败，请通过 HTTP 打开网站或直接下载单文件。'}
}
window.onhashchange=show;render();show();

const svg=$('#hull');
let pts;
function draw(){
 const sorted=pts.slice().sort(([a,b],[c,d])=>a-c||b-d);
 function chain(points){
   const h=[];
   for(const p of points){
     while(h.length>=2){
       const a=h.at(-2),b=h.at(-1);
       if((b[0]-a[0])*(p[1]-a[1])>(b[1]-a[1])*(p[0]-a[0]))break;
       h.pop();
     }
     h.push(p);
   }
   return h.slice(0,-1);
 }
 const hull=chain(sorted).concat(chain(sorted.reverse()));
 svg.innerHTML='<defs><pattern id="dots" width="16" height="16" patternUnits="userSpaceOnUse"><circle cx="8" cy="8" r="1" fill="#a9c6bc"/></pattern></defs><rect width="360" height="230" fill="url(#dots)"/><polygon points="'+hull.join(' ')+'" stroke="#08745b" stroke-width="2" fill="#cdece1aa"/>'+
 pts.map(p=>'<circle cx="'+p[0]+'" cy="'+p[1]+'" r="5" stroke="#16493e" fill="'+(hull.includes(p)?'#efbc63':'white')+'"/>').join('')+'<text x="12" y="224" font-size="12" fill="#16493e">'+pts.length+' 个点　'+hull.length+' 个凸包顶点</text>';
}
$('#reset').onclick=()=>{pts=[[35,97],[78,38],[205,17],[319,85],[254,183],[95,169],[152,121],[204,75],[116,91]];draw()};
svg.onclick=e=>{
 const p=new DOMPoint(e.clientX,e.clientY).matrixTransform(svg.getScreenCTM().inverse());
 if(p.y<210&&!pts.some(([x,y])=>Math.hypot(p.x-x,p.y-y)<4)){pts.push([Math.round(p.x),Math.round(p.y)]);draw()}
};
$('#reset').click();
