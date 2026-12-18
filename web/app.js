const {topics,groups,icons,files}=data
const $=selector=>document.querySelector(selector)
const main=$('main')
const symbols=['sigma','chart-spline','blocks','braces','shuffle','network','hash']
const repo='https://github.com/darrenhp/cp_comb'
const favorites=new Set(JSON.parse(localStorage.getItem('favorites')||'[]'))
let category=-1, query='', band=0
const bands=['全部难度','≤ 1500','1600 – 1900','2000 – 2200','2300 – 2500','2600 +']
const rank=t=>[1500,1900,2200,2500,Infinity].findIndex(v=>t.level<=v)+1
function theme(dark){
    document.documentElement.classList.toggle('dark',dark)
    $('#theme').innerHTML=dark?icons.sun:icons.moon
}
theme(localStorage.getItem('theme')==='dark')
$('#theme').onclick=()=>{
    const dark=!document.documentElement.classList.contains('dark')
    theme(dark)
    localStorage.setItem('theme',dark?'dark':'light')
}
function bookmark(t){
    const saved=favorites.has(t.id)
    return `<button class="mark" data-save="${t.id}" aria-pressed="${saved}" aria-label="${saved?'取消收藏':'收藏'}${t.title}">${icons.bookmark}</button>`
}
function badge(t){return `<span class="level l${rank(t)}">CF ${t.level}</span>`}
function row(t){
    return `<div class="row"><a href="#${t.id}"><b>${t.title}</b><code>${t.file}.hpp</code><span class="time">${t.time}</span>${badge(t)}</a>${bookmark(t)}</div>`
}
function block(label,list,icon){
    return `<section><h2>${icons[icon]}${label}<small>${list.length}</small></h2><div class="rows">${list.map(row).join('')}</div></section>`
}
function side(){
    const entry=(i,name,icon,n)=>`<button data-category="${i}" class="${i===category?'active':''}">${icons[icon]}${name}<span>${n}</span></button>`
    $('aside').innerHTML=`<h3>目录</h3>${entry(-1,'全部算法','library-big',topics.length)}${entry(-2,'我的收藏','bookmark',favorites.size)}
    <hr><h3>知识分类</h3>${groups.map((g,i)=>entry(i,g,symbols[i],topics.filter(t=>t.group===i).length)).join('')}`
}
function filter(){
    side()
    const list=topics.filter(t=>(category===-1||category===t.group||category===-2&&favorites.has(t.id))
        && (!band||rank(t)===band)
        && query.toLowerCase().trim().split(/\s+/).every(w=>[t.title,t.tags,t.file+'.hpp',t.id,t.problem,t.example,groups[t.group]].join(' ').toLowerCase().includes(w)))
    $('#results').innerHTML=groups.map((g,i)=>{
        const items=list.filter(t=>t.group===i)
        return items.length?block(g,items,symbols[i]):''
    }).join('')||`<div class="empty">${category===-2&&!favorites.size?'还没有收藏，点击算法右侧的书签即可保存。':'未找到匹配的算法。'}<button class="primary" data-reset>查看全部算法</button></div>`
    $('#clear').hidden=!query
    $('kbd').hidden=!!query
}
function library(){
    main.innerHTML=`<div class="hero">
    <h1>组合数学算法库</h1>
    <p>面向算法竞赛的组合数学讲解与 C++ 模板</p>
    <div class="stats"><span>${icons['book-open']}${topics.length} 篇讲解</span><span>${icons['file-code-2']}${Object.keys(files).length} 个模板</span><span>${icons['code-xml']}C++17</span></div>
    </div>
    <div class="layout"><aside></aside><div class="catalog">
    <div class="filters"><label class="search">${icons.search}<input type="text" aria-label="搜索算法" placeholder="搜索算法、关键词或文件名…" autocomplete="off"><kbd>/</kbd><button id="clear" aria-label="清空搜索">${icons.x}</button></label>
    <label class="select">${icons['list-filter']}<select aria-label="按 CF 难度筛选">${bands.map((b,i)=>`<option value="${i}">${b}</option>`).join('')}</select>${icons['chevron-down']}</label></div>
    <div id="results"></div></div></div>`
    $('input').value=query
    $('select').value=band
    $('input').oninput=e=>{query=e.target.value;filter()}
    $('select').onchange=e=>{band=+e.target.value;filter()}
    $('#clear').onclick=()=>{query=$('input').value='';filter();$('input').focus()}
    filter()
}
function actions(t){
    return `<div class="actions"><a class="secondary" href="snippets/${t.file}.hpp" download>${icons.download}下载</a><button class="primary" data-copy="${t.file}">${icons.copy}复制完整模板</button></div>`
}
function article(t){
    const others=topics.filter(x=>x.file===t.file&&x!==t)
    main.innerHTML=`<article><div class="crumb"><a href="#library">算法库</a>${icons['chevron-right']}<a href="#library" data-group="${t.group}">${groups[t.group]}</a></div>
    <div class="heading"><h1>${t.title}</h1>${bookmark(t)}</div>
    <div class="meta">${badge(t)}${t.time}<code>${t.file}.hpp</code></div>
    <p class="lead">${t.problem}</p><h2>思路与推导</h2><p>${t.idea}</p><div class="formula">${t.formula}</div><p>${t.proof}</p>
    <h2>适用条件与复杂度</h2><p>${t.limit}</p>
    <h2>调用示例</h2><pre><code id="example"></code></pre><p>${t.result}</p>
    <div class="heading"><h2>C++17 模板</h2>${actions(t)}</div>
    <p class="note">下方展示模块源码，复制或下载会自动展开全部本地依赖。请在全局作用域插入。</p>
    <pre><code>${files[t.file].src}</code></pre>
    ${others.length?block('同一模板中的算法',others,'braces'):''}
    <a class="back" href="#library">返回算法库</a></article>`
    $('#example').textContent='#include "'+t.file+'.hpp"\nusing namespace comb;\n\nint main() {\n    assert(('+t.example+'));\n}'
    $('[data-group]').onclick=()=>{reset();category=t.group}
}
function roadmap(){
    main.innerHTML=`<article><h1>学习路线</h1><p>CF 分数仅用于估计入门难度。先掌握基本计数模型，再练习把同一问题改写成容斥、递推或生成函数。</p>
    ${bands.slice(1).map((b,i)=>block('CF '+b,topics.filter(t=>rank(t)===i+1).sort((a,b)=>a.level-b.level),'route')).join('')}
    <h2>继续深入</h2><p>学完拉格朗日反演后，可尝试复合逆、多变量系数提取与无标号树的轮换指标。用小规模枚举检查起始项，再证明生成函数方程。</p></article>`
}
function guide(){
    main.innerHTML=`<article><h1>使用指南</h1><h2>在比赛中复制</h2>
    <p>打开算法，点击「复制完整模板」。粘贴到 main 之前，在调用处使用 comb:: 前缀或引入命名空间。每份模板已包含标准库和本地依赖，重复插入由宏保护。</p>
    <pre><code>using namespace comb;
int main() {
    std::cout &lt;&lt; mint::C(10, 3) &lt;&lt; '\\n';
}</code></pre>
    <h2>配置 Compro Snippet from File</h2>
    <p>下载并解压<a href="${repo}/archive/refs/heads/main.zip">仓库 ZIP</a>，或克隆仓库。把下面的路径替换为 snippets 文件夹的绝对路径，合并到 VS Code 的 settings.json 中。</p>
    <pre><code>{
  "compro-snippet-from-file.snippetDirectory": "/path/to/cp_comb/snippets",
  "compro-snippet-from-file.snippetExtensions": ["hpp"]
}</code></pre>
    <p>重启 VS Code，打开命令面板执行 compro-snippet-from-file: Insert snippet，搜索文件名即可。若已有片段目录，也可以把 snippets 中的文件复制到其子目录。</p>
    <h2>作为头文件库</h2><p>将 include 加入编译器搜索路径，按需包含头文件。默认 mint 是 ModInt&lt;998244353&gt;。换模时同时检查阶乘上界和变换长度。FPS 的系数按次数递增排列，精度 n 表示保留前 n 项。</p>
    <h2>模板目录</h2>${Object.keys(files).map(f=>`<div class="module"><a href="#${topics.find(t=>t.file===f).id}">${f}.hpp</a>${actions({file:f})}</div>`).join('')}
    <h2>参考资料</h2><p>接口风格参考 <a href="https://hitonanode.github.io/cplib-cpp/">hitonanode / cplib-cpp</a>，专题划分参考 <a href="https://maspypy.github.io/library/">maspypy / library</a>。可在 <a href="https://judge.yosupo.jp/">Library Checker</a> 练习。</p>
    <p class="note">本地收藏仅保存在当前浏览器。本站使用 <a href="lucide-static-LICENSE.txt">Lucide</a>、<a href="katex-LICENSE.txt">KaTeX</a> 和 <a href="highlight.js-LICENSE.txt">highlight.js</a>。</p></article>`
}
function reset(){category=-1;query='';band=0}
let savedY=0
function render(){
    const id=location.hash.slice(1)||'library'
    const t=topics.find(t=>t.id===id)
    const page=['guide','roadmap'].includes(id)?id:'library'
    document.querySelectorAll('nav a').forEach(a=>a.classList.toggle('current',a.hash==='#'+page))
    document.title=(t?.title||$('.current').textContent)+' · CP Comb'
    if(t)article(t)
    else if(page==='guide')guide()
    else if(page==='roadmap')roadmap()
    else library()
    window.scrollTo(0,t||page!=='library'?0:savedY)
}
document.addEventListener('click',async e=>{
    const b=e.target.closest('button,a')
    if(!b)return
    if(b.matches('a')&&$('aside'))savedY=scrollY
    if(b.matches('nav a,.brand')&&b.hash==='#library'){
        reset();savedY=0
        if($('aside'))render()
    }
    if(b.hasAttribute('data-reset')){reset();library()}
    if(b.dataset.category){
        category=+b.dataset.category
        filter()
    }
    const id=b.dataset.save
    if(id){
        if(favorites.has(id))favorites.delete(id)
        else favorites.add(id)
        localStorage.setItem('favorites',JSON.stringify([...favorites]))
        if($('aside'))filter()
        else document.querySelectorAll('[data-save="'+id+'"]').forEach(x=>x.outerHTML=bookmark(topics.find(t=>t.id===id)))
    }
    if(b.dataset.copy){
        try{
            await navigator.clipboard.writeText(files[b.dataset.copy].code)
            $('#toast').textContent='已复制 '+b.dataset.copy+'.hpp（含依赖）'
        }catch{
            $('#toast').textContent='剪贴板不可用，请下载头文件'
        }
        $('#toast').classList.add('show')
        setTimeout(()=>$('#toast').classList.remove('show'),2400)
    }
})
document.addEventListener('keydown',e=>{
    if(e.key==='/'&&$('input')&&e.target!==$('input')){
        e.preventDefault();$('input').focus()
    }
    if(e.key==='Escape'&&$('input'))$('input').blur()
})
history.scrollRestoration='manual'
window.onhashchange=render
render()
