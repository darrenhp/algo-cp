function initHull(){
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
}
