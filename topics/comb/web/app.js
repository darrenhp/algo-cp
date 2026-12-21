const {topics,groups,icons,files,models,identities,problems,decisions}=data
for(const t of topics)t.time=data.times[t.time]
const $=selector=>document.querySelector(selector)
const main=$('main')
const symbols=['sigma','chart-spline','blocks','braces','shuffle','network','hash','binary','layers','boxes','triangle']
const groupOrder=groups.map((_,i)=>i)
groupOrder.splice(1,0,groupOrder.splice(groups.indexOf('组合数与求和变换'),1)[0])
const repo='https://github.com/darrenhp/cp_comb'
const favorites=new Set(JSON.parse(localStorage.getItem('favorites')||'[]'))
let category=-1, query='', band=0
const bands=['全部难度','≤ 1500','1600 – 1900','2000 – 2200','2300 – 2500','2600 – 2800','2900 +']
const rank=t=>[1500,1900,2200,2500,2800,Infinity].findIndex(v=>t.level<=v)+1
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
function badge(t){return `<span class="level l${rank(t)}" title="估计入门难度，非官方评级">CF ${t.level}</span>`}
function row(t){
    return `<div class="row"><a href="#${t.id}"><b>${t.title}</b><code>${t.file}.hpp</code><span class="time">${t.time}</span>${badge(t)}</a>${bookmark(t)}</div>`
}
function block(label,list,icon){
    return `<section><h2>${icons[icon]}${label}<small>${list.length}</small></h2><div class="rows">${list.map(row).join('')}</div></section>`
}
function side(){
    const entry=(i,name,icon,n)=>`<button data-category="${i}" class="${i===category?'active':''}">${icons[icon]}${name}<span>${n}</span></button>`
    const offset=$('aside').scrollLeft
    $('aside').innerHTML=`<h3>目录</h3>${entry(-1,'全部算法','library-big',topics.length)}${entry(-2,'我的收藏','bookmark',favorites.size)}
    <hr><h3>知识分类</h3>${groupOrder.map(i=>entry(i,groups[i],symbols[i],topics.filter(t=>t.group===i).length)).join('')}`
    $('aside').scrollLeft=offset
}
const searchText=new Map(topics.map(t=>[t,[t.title,t.tags,t.file+'.hpp',t.id,t.problem,t.example,groups[t.group],...identities.filter(i=>i.id===t.id).map(i=>i.signal),...models.filter(m=>m.links.includes(t.id)).map(m=>m.title)].join(' ').toLowerCase()]))
function filter(){
    const keys=query.toLowerCase().trim().split(/\s+/)
    side()
    const list=topics.filter(t=>(category===-1||category===t.group||category===-2&&favorites.has(t.id))
        && (!band||rank(t)===band)
        && keys.every(w=>searchText.get(t).includes(w)))
    $('#results').innerHTML=groupOrder.map(i=>{
        const g=groups[i]
        const items=list.filter(t=>t.group===i)
        return items.length?block(g,items,symbols[i]):''
    }).join('')||`<div class="empty">${category===-2&&!favorites.size?'还没有收藏，点击算法右侧的书签即可保存。':'未找到匹配的算法。'}<button class="primary" data-reset>查看全部算法</button></div>`
    $('#clear').hidden=!query
    $('kbd').hidden=!!query
}
function library(){
    main.innerHTML=`<div class="hero">
    <h1>组合数学算法库</h1>
    <p>面向算法竞赛的组合数学讲解与 C++ 模板 · <a class="entry" href="#decide">按题面选算法</a> · <a class="entry" href="#select">按规模估算 →</a></p>
    <div class="stats"><span>${icons['book-open']}${topics.length} 篇讲解</span><span>${icons['file-code-2']}${Object.keys(files).length} 个模板</span><span>${icons['code-xml']}C++23</span></div>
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
const readings={
    'run-transform':['Zhuang · The Run Theorem and Its Applications','https://www.people.brandeis.edu/~gessel/homepage/students/zhuangthesis.pdf#page=51'],
    macmahon:['An Invitation to Formal Power Series · §9','https://link.springer.com/article/10.1365/s13291-022-00256-6'],
    cluster:['Goulden–Jackson 簇方法及其扩展','https://sites.math.rutgers.edu/~zeilberg/mamarim/mamarimhtml/kadosh/cgj.html'],
    good:['Lagrange–Good inversion · §II.3','https://emis.de/ft/13586#page=8'],
    dissymmetry:['Combinatorial Species and Tree-like Structures','https://bergeron.math.uqam.ca/wp-content/uploads/2013/11/book.pdf'],
    rothe:['U. Abel · A Binomial Identity','https://www.math.bas.bg/mathmod/Proceedings_CTF/CTF-2013/files_CTF-2013/05-Abel.pdf']
}
readings.abel=readings.rothe
readings.species=readings.dissymmetry
function dependencyLinks(file){
    const deps=files[file].deps
    if(!deps.length)return ''
    const names=deps.map(dep=>'<a href="#'+topics.find(t=>t.file===dep).id+'">'+dep+'.hpp</a>')
    return '<p class="note">复制时自动包含 '+names.join('、')+'</p>'
}
function templatePanel(file){
    return `<section class="source-panel" aria-label="C++23 模板">
    <div class="heading"><h2>${icons['file-code-2']}${file}.hpp</h2></div>
    <p class="note">展示模块源码。复制或下载包含全部依赖，请在全局作用域插入。</p>
    ${dependencyLinks(file)}<pre tabindex="0"><code>${files[file].src}</code></pre></section>`
}
const wideReader=matchMedia('(min-width: 1200px)')
function placeSource(){
    const panel=main.querySelector('.source-panel')
    if(!panel)return
    const actions=main.querySelector('[data-copy]')?.closest('.actions')
    if(wideReader.matches){
        main.append(panel)
        if(actions)panel.querySelector('.heading').append(actions)
    }else{
        main.querySelector('.source-slot').after(panel)
        if(actions)main.querySelector('.action-slot').after(actions)
    }
}
wideReader.addEventListener('change',placeSource)
function mountReader(id,back,label,items){
    const toc=document.createElement('div')
    toc.className='reader-toc'
    toc.innerHTML=`<a class="return" href="#${back[0]}">← ${back[1]}</a><h3>${label}</h3>`+
        items.map(([key,title])=>`<a href="#${key}" ${key===id?'aria-current="page"':''}>${title}</a>`).join('')
    main.prepend(toc)
    main.querySelector('.source-panel').insertAdjacentHTML('beforebegin','<template class="source-slot"></template>')
    main.querySelector('[data-copy]')?.closest('.actions').insertAdjacentHTML('beforebegin','<template class="action-slot"></template>')
    placeSource()
    const current=toc.querySelector('[aria-current]')
    if(current)toc.scrollTop=current.offsetTop-(toc.clientHeight-current.offsetHeight)/2
}
function article(t){
    const others=topics.filter(x=>x.file===t.file&&x!==t)
    main.innerHTML=`<article><div class="crumb"><a href="#library">算法库</a>${icons['chevron-right']}<a href="#library" data-group="${t.group}">${groups[t.group]}</a></div>
    <div class="heading"><h1>${t.title}</h1>${bookmark(t)}</div>
    <div class="meta">${badge(t)}${t.time}<code>${t.file}.hpp</code></div>
    <div class="quick-actions">${actions(t)}<button class="secondary" data-run="${t.file}">${icons['code-xml']}复制可运行示例</button></div>
    <div class="tags"><a href="#api-${t.file}">${t.file}.hpp 接口文档</a><a href="#pitfalls">易错点与反例</a></div>
    <p class="lead">${t.problem}</p><h2>思路与推导</h2><p>${t.idea}</p><div class="formula">${t.formula}</div><p>${t.proof}</p>
    <h2>适用条件与复杂度</h2><p>${t.limit}</p>
    <h2>从题面选方法</h2>
    ${decisions.map((d,i)=>d.links.includes(t.id)?'<details class="direction"><summary>'+d.signal+'</summary>'+decisionCard(d)+'<a href="#decide-'+i+'">比较相近题面</a></details>':'').join('')}
    <h2>调用示例</h2><pre><code id="example"></code></pre><p>${t.result}</p>
    ${minimal(t)}${statusLine(t)}${pathLinks(t)}${related(t)}
    ${readings[t.id]?'<p>延伸阅读 · <a href="'+readings[t.id][1]+'">'+readings[t.id][0]+'</a></p>':''}
    ${templatePanel(t.file)}
    ${others.length?block('同一模板中的算法',others,'braces'):''}
    <a class="back" href="#library">返回算法库</a></article>`
    $('#example').textContent='#include "'+t.file+'.hpp"\nusing namespace cp;\n\nint main() {\n    assert(('+t.example+'));\n}'
    mountReader(t.id,['library','返回算法库'],groups[t.group],
        topics.filter(x=>x.group===t.group).map(x=>[x.id,x.title]))
    $('[data-group]').onclick=()=>{reset();category=t.group}
}
function roadmap(){
    main.innerHTML=`<article><h1>学习路线</h1><p>遇到新题时，先看<a href="#model">建模案例</a>或查<a href="#transforms">组合数变形</a>。</p><p>CF 分数仅用于估计入门难度。先掌握基本计数模型，再练习把同一问题改写成容斥、递推或生成函数。</p>
    ${bands.slice(1).map((b,i)=>block('CF '+b,topics.filter(t=>rank(t)===i+1).sort((a,b)=>a.level-b.level),'route')).join('')}
    <h2>继续深入</h2><p>先理解二元 Bostan–Mori 的奇偶抽取，再学习转置与复合逆。可参阅 <a href="https://arxiv.org/abs/2404.05177">Kinoshita 与 Li 的论文</a>。</p></article>`
}
function guide(){
    main.innerHTML=`<article><h1>使用指南</h1><p><a href="#bundle">选择多个模板，合并复制或下载 →</a></p><h2>在比赛中复制</h2>
    <p>使用 <code>-std=c++23</code> 或 <code>-std=gnu++23</code>，标准库需支持 <code>std::views::zip</code>。若比赛仅提供 C++17，可用<a href="${repo}/tree/80b6a73/snippets">旧版独立模板</a>。</p>
    <p>打开算法，点击「复制完整模板」。粘贴到 main 之前，在调用处使用 cp:: 前缀或引入命名空间。每份模板已包含标准库和本地依赖，重复插入由宏保护。</p>
    <pre><code>using namespace cp;
int main() {
    std::cout &lt;&lt; mint::C(10, 3) &lt;&lt; '\\n';
}</code></pre>
    <h2>配置 Compro Snippet from File</h2>
    <p>下载并解压<a href="cp-comb-snippets.zip" download>独立模板压缩包</a>，或克隆仓库。把下面的路径替换为 snippets 文件夹的绝对路径，合并到 VS Code 的 settings.json 中。</p>
    <pre><code>{
  "compro-snippet-from-file.snippetDirectory": "/path/to/cp_comb/snippets",
  "compro-snippet-from-file.snippetExtensions": ["hpp"]
}</code></pre>
    <p>重启 VS Code，打开命令面板执行 compro-snippet-from-file: Insert snippet，搜索文件名即可。若已有片段目录，也可以把 snippets 中的文件复制到其子目录。</p>
    <h2>作为头文件库</h2><p>将 include 加入编译器搜索路径，按需包含头文件。默认 mint 是 ModInt&lt;998244353&gt;。直接调用 NTT::transform 前用 supports(n) 检查长度。NTT::multiply 与 FPS 乘法在原模数不支持所需长度时自动使用三模重构，补零长度至多 2²⁴。换模时仍需检查阶乘上界和分母可逆性。FPS 的系数按次数递增排列，精度 n 表示保留前 n 项。</p>
    <h2>按对象选择接口</h2>
    <p>在同一批横坐标上反复求值时，用 <a href="#product-tree">ProductTree</a> 保存乘积树。单次求值可以直接调用多项式的方法。</p>
    <pre><code>Poly f{1, 2, 3}, xs{0, 1, 2};
auto ys = f.eval(xs);  // 1, 6, 17
auto g = Poly::interpolate(xs, ys);
ProductTree&lt;&gt; tree(xs);
auto slopes = tree.eval(f.diff());</code></pre>
    <p><a href="#setfps">SetFPS</a> 的下标是集合掩码，乘号要求两块不交。允许重叠时用 Sets 的 OR 卷积。若只关心按块数分类的无序划分，可以直接求出整行。</p>
    <pre><code>SetFPS&lt;&gt; a(2);  // 两个元素，四个系数
a[1] = 2; a[2] = 3; a[3] = 5;
auto all = a.exp();           // all[3] = 11
auto by_k = a.partitions();   // 0, 5, 6
auto ordered = a * a;         // ordered[3] = 12</code></pre>
    <div class="template-browser"><div class="module-tools"><div class="heading"><h2>模板目录</h2><a class="primary" href="cp-comb-snippets.zip" download>下载全部独立模板</a></div>
    <label class="search">${icons.search}<input type="search" aria-label="搜索模板接口" placeholder="输入文件名、类名、函数名或中文专题"></label>
    <section id="bundle"></section></div><div id="module-list"></div></div>
    <h2>参考资料</h2><p>接口风格参考 <a href="https://hitonanode.github.io/cplib-cpp/">hitonanode / cplib-cpp</a>，专题划分参考 <a href="https://maspypy.github.io/library/">maspypy / library</a>。Min_25 筛可结合 <a href="https://oi-wiki.org/math/number-theory/min-25/">OI Wiki</a> 阅读。可在 <a href="https://judge.yosupo.jp/">Library Checker</a> 练习。</p>
    <p class="note">本地收藏仅保存在当前浏览器。本站使用 <a href="lucide-static-LICENSE.txt">Lucide</a>、<a href="katex-LICENSE.txt">KaTeX</a> 和 <a href="highlight.js-LICENSE.txt">highlight.js</a>。</p></article>`
    const input=$('[aria-label="搜索模板接口"]')
    const modules=Object.entries(files).map(([id,file])=>{
        const articles=topics.filter(t=>t.file===id)
        const words=[id+'.hpp',...file.names,...articles.map(t=>t.title+' '+t.tags)].join(' ').toLowerCase()
        return {id,file,articles,words}
    })
    function draw(){
        const keys=input.value.toLowerCase().split(/[^a-z0-9_\u3400-\u9fff]+/).filter(Boolean)
        const owner=input.value.toLowerCase().match(/(?:^|::)(\w+)::[^:]*$/)?.[1]
        const qualified=modules.some(m=>m.file.types.includes(owner))
        $('#module-list').innerHTML=modules.filter(m=>(!qualified||m.file.types.includes(owner))&&keys.every(w=>m.words.includes(w))).map(({id,file,articles})=>
            '<div class="module"><div><a href="#api-'+id+'">'+id+'.hpp · API</a><div class="note">'+
            file.lines+' 行 · '+(file.deps.length?'已展开 '+file.deps.length+' 个依赖':'仅依赖标准库')+
            '</div></div><label class="pick"><input type="checkbox" data-pick="'+id+'" '+(selection.has(id)?'checked':'')+'> 加入组合</label>'+actions({file:id})+'<details><summary>相关教程与依赖</summary>'+
            links(articles.map(t=>t.id))+dependencyLinks(id)+'</details></div>'
        ).join('')||'<p>没有匹配的模板，请尝试较短的函数名。</p>'
    }
    input.oninput=draw
    draw()
    bundlePanel(draw)
}
const topicById=Object.fromEntries(topics.map(t=>[t.id,t]))
const platforms={cf:'Codeforces',dp:'AtCoder DP',cses:'CSES',lc:'Library Checker'}
const addresses={cf:'https://codeforces.com/problemset/problem/',cses:'https://cses.fi/problemset/task/',dp:'https://atcoder.jp/contests/dp/tasks/dp_',lc:'https://judge.yosupo.jp/problem/'}
function links(ids){
    return '<div class="tags">'+ids.map(id=>`<a href="#${id}">${topicById[id].title}</a>`).join('')+'</div>'
}
function practiceRows(list){
    return list.map(p=>`<div class="task"><a href="${addresses[p.site]+p.id}" target="_blank" rel="noopener">${p.site==='cf'?p.id.replace('/','')+' · ':''}${p.name} ${icons['external-link']}</a>
    <span>${platforms[p.site]}${p.cases?' · 官方数据本地通过 '+p.cases+' 组':''}</span>
    ${p.hint?'<details><summary>解题提示</summary>'+p.hint+'</details>':''}${links(p.links)}</div>`).join('')
}
function practice(){
    const verified=problems.filter(p=>p.cases)
    main.innerHTML=`<article><h1>专题题单</h1><p>共 ${problems.length} 道练习。题名打开原题，专题标签返回讲解。关联表示可以练习该思路，提交时请按题目调整输入、模数与复杂度。</p>
    <p class="lead">${verified.length} 道 Library Checker 题已在本地运行全部 ${verified.reduce((n,p)=>n+p.cases,0)} 组官方数据。<a href="${repo}/tree/main/verify">查看验证记录与复现方法</a></p>
    <div class="picker"><select id="platform" aria-label="选择平台"><option value="">全部平台</option><option value="verified">已验证 · Library Checker</option>${Object.entries(platforms).map(([k,v])=>`<option value="${k}">${v}</option>`).join('')}</select>
    <select id="group" aria-label="选择专题"><option value="">全部专题</option>${groups.map((g,i)=>`<option value="${i}">${g}</option>`).join('')}</select></div><div id="tasks"></div></article>`
    function update(){
        const group=$('#group').value,site=$('#platform').value
        const matches=problems.filter(p=>(!site||p.site===site||(site==='verified'&&p.cases))&&(!group||p.links.some(id=>topicById[id].group===+group)))
        $('#tasks').innerHTML=matches.length?'<p class="note">匹配 '+matches.length+' 道题</p>'+practiceRows(matches):'<p>该平台暂无此专题练习，可切换到全部平台。</p>'
    }
    $('#group').onchange=$('#platform').onchange=update
    update()
}
function identityRows(list, inArticle=false){
    return list.map(t=>`<div class="identity"><b>${t.signal}</b><div class="formula">${t.formula}</div><p>${t.note} ${inArticle?'<a href="#transforms">全部变形</a>':'<a href="#'+t.id+'">相关讲解</a>'}</p></div>`).join('')
}
function related(t){
    const eq=identities.filter(i=>i.id===t.id)
    const cases=models.filter(m=>m.links.includes(t.id))
    const tasks=problems.filter(p=>p.links.includes(t.id))
    return (t.file==='sets'?'<p><a href="#set-lab">集合反演实验 · 从候选人到精确团队数</a></p>':'')+
        (['inversion','upper-binomial','derange'].includes(t.id)?'<p><a href="#fixed-lab">反演实验 · 对比恰好数、至少数与钦定数</a></p>':'')+
        (eq.length?`<h2>常用变形</h2>${identityRows(eq,true)}`:'')+
        (cases.length?'<h2>建模案例</h2>'+cases.map(m=>`<p><a href="#model-${models.indexOf(m)}">${m.title}</a></p>`).join(''):'')+
        (tasks.length?'<h2>配套练习</h2>'+practiceRows(tasks):'')
}
function decisionCard(d) {
    return '<div class="reason"><p><b>先做小规模</b>'+d.baseline+'</p><p><b>如何提速</b>'+d.method+
        '</p><p><b>换个条件</b>'+d.trap+'</p></div>'+links(d.links)+
        '<p><a href="#model-'+d.model+'">关联案例 · '+models[d.model].title+'</a></p>'
}
function decisionsPage(box,id){
    const selected=decisions[Number(id.split('-')[1])]
    if(selected){
        document.title=selected.signal+' · CP Comb'
        box.innerHTML='<p><a href="#decide">全部题面</a> / '+selected.family+'</p><h2>'+selected.signal+'</h2>'+
            decisionCard(selected)+'<h2>相近题面</h2>'+decisions.map((d,i)=>d!==selected&&d.family===selected.family?
                '<p><a href="#decide-'+i+'">'+d.signal+'</a></p>':'').join('')
        return
    }
    const families=[...new Set(decisions.map(d=>d.family))]
    box.innerHTML='<h2>题目里哪个条件最关键？</h2><div class="case-filter"><label class="search">'+icons.search+
        '<input type="search" aria-label="搜索决策索引" placeholder="跨类别搜索禁位、连续段、反演…"></label>'+
        '<div class="picker"><select aria-label="选择题面">'+families.map(f=>'<option>'+f+'</option>').join('')+
        '</select></div></div><div id="directions"></div>'
    const input=box.querySelector('input'), select=box.querySelector('select')
    function update(){
        const q=input.value.trim().toLowerCase()
        select.parentElement.hidden=!!q
        const matches=decisions.flatMap((d,i)=>{
            const text=[d.family,d.signal,d.method,d.trap,d.baseline,...d.links.map(x=>topicById[x].title+' '+topicById[x].tags)].join(' ').toLowerCase()
            if(q ? !q.split(/\s+/).every(w=>text.includes(w)) : d.family!==select.value)return []
            return ['<details class="direction"><summary>'+d.signal+'</summary>'+decisionCard(d)+
                '<a class="note" href="#decide-'+i+'">打开此条决策</a></details>']
        })
        $('#directions').innerHTML=matches.join('')||'<p>没有匹配的题面，试试更短的关键词。</p>'
        if(matches.length===1) $('#directions details').open=true
    }
    input.oninput=select.onchange=update
    update()
}
function caseIndex(box){
    const families=[...new Set(models.map(m=>m.family))]
    box.innerHTML=`<p><a href="#decide">打开决策索引</a>，从限制条件选择方法，对照朴素解和容易出错的变式。</p><h2>拿到题先问什么？</h2>
    <ol class="questions">
    <li><b>什么算同一个方案？</b> 把两个对象交换一次。若答案不变，检查是否需要去重、除去标号或按轨道计数。</li>
    <li><b>哪里让选择互相牵制？</b> 先去掉一个限制。若剩下的选择彼此独立，再考虑如何用差分、反演或首个违规点把限制加回来。</li>
    <li><b>中间状态保留什么？</b> 若两个方案落入同一个状态，试着接上相同的后缀。合法性或贡献不同，就不能合并。</li>
    <li><b>先算多小的例子？</b> 用空集、一个元素、两个相同元素检验边界。写出朴素转移和复杂度，再判断要压哪一维。</li>
    </ol>
    <h2>从一句话选反演方向</h2>
    <p>固定目标 S，把真实结果记为 T。先把“恰好”放宽成能独立选择的条件，再看哪些 T 被算了进去。</p>
    <p><a href="#model-20">并集不超出 S</a> 要求每个人的技能都在 S 内。汇总的是 T ⊆ S，用子集反演。<a href="#model-21">交集至少包含 S</a> 要求每个人都有 S 的全部技能。汇总的是 T ⊇ S，用超集反演。</p>
    <p>如果只问满足几个条件，试试<a href="#model-24">按集合大小合并</a>。若还要知道满足了哪几个，就保留掩码。可用<a href="#set-lab">集合反演实验</a>逐步核对。</p>
    <h2>按题面找模型</h2>
    <div class="case-filter"><label class="search">${icons.search}<input type="search" placeholder="搜索技能、限制、递推…" aria-label="搜索建模案例"></label>
    <div class="picker"><select aria-label="按思考方法筛选"><option value="">全部方法</option>${families.map(s=>'<option>'+s+'</option>').join('')}</select></div></div>
    <div id="case-list"></div>`
    function draw(){
        const query=box.querySelector('input').value.trim().toLowerCase()
        const family=box.querySelector('select').value
        $('#case-list').innerHTML=models.map((a,i)=>{
            const text=[a.title,a.method,a.question,a.first,a.next,a.trap,a.challenge,...a.links.map(id=>topicById[id].title)].join(' ').toLowerCase()
            if((family&&a.family!==family)||!text.includes(query))return ''
            return `<a class="case" href="#model-${i}"><div><b>${a.title}</b><span>${a.family} · ${a.method}</span></div>${icons['chevron-right']}</a>`
        }).join('')||'<p>没有匹配的案例，试试关键词“集合”或切换到全部方法。</p>'
    }
    box.querySelector('input').oninput=draw
    box.querySelector('select').onchange=draw
    draw()
}

// Classroom-sized example. Keep the mask table and the independent enumeration separate.
function setLab(box){
    const name=['∅','A','B','AB','C','AC','BC','ABC']
    const people=[1,2,3,4,5,1,0,7]
    box.innerHTML=`<h2>技能组队 · 是并集还是交集？</h2>
    <p>每个人都有一组技能。点击人名决定谁在候选名单里，再从名单中任选非空团队。两名仅有 A 的人可以分别被选。</p>
    <div class="lab-people">${people.map((v,i)=>`<button aria-pressed="${i<5}">${i+1} 号 · ${name[v]}</button>`).join('')}</div>
    <div class="picker"><select id="operation" aria-label="团队技能合并方式"><option value="OR">合起来具备 · OR</option><option value="AND">人人都具备 · AND</option></select>
    <select id="mask" aria-label="目标技能">${name.map((t,i)=>`<option value="${i}" ${i===3?'selected':''}>恰好为 ${t}</option>`).join('')}</select></div>
    <div id="lab-table"></div>`
    const buttons=[...box.querySelectorAll('.lab-people button')]
    function draw(){
        const target=+$('#mask').value, upper=$('#operation').value==='AND'
        const enabled=people.filter((v,i)=>buttons[i].ariaPressed==='true')
        const freq=Array(8).fill(0), brute=Array(8).fill(0)
        for(const x of enabled)freq[x]++
        for(let s=1;s<1<<enabled.length;s++){
            let mask=upper?7:0
            enabled.forEach((x,i)=>{if(s>>i&1)mask=upper?mask&x:mask|x})
            brute[mask]++
        }
        function stages(input,sign){
            const a=input.slice(), history=[input]
            for(let b=1;b<8;b*=2){
                for(let i=0;i<8;i++)if(Boolean(i&b)!==upper)a[i]+=sign*a[i^b]
                history.push(a.slice())
            }
            return history
        }
        const forward=stages(freq,1), eligible=forward[3], relaxed=eligible.map(c=>2**c-1)
        const backward=stages(relaxed,-1), exact=backward[3]
        const direction=upper?'超集':'子集'
        const rule=upper?'先只要求人人具备目标中的每种技能，允许大家还具备其他公共技能。':'先只要求所有成员都没有目标之外的技能，允许团队尚未凑齐目标。'
        const allowed=enabled.filter(x=>upper?(x&target)===target:(x&target)===x)
        const row=(title,a)=>`<tr><th>${title}</th>${a.map((v,i)=>`<td class="${i===target?'focus-cell':''}">${v}</td>`).join('')}</tr>`
        const terms=name.flatMap((t,i)=>{
            if(upper?(i&target)!==target:(i&target)!==i)return []
            const odd=(i^target).toString(2).split('1').length%2===0
            return [{i,odd}]
        }).sort((a,b)=>Number(b.i===target)-Number(a.i===target))
        const signed=(fn)=>terms.map(({i,odd},j)=>(odd?' − ':j?' + ':'')+fn(i)).join('')
        $('#lab-table').innerHTML=`<h2>放宽一个条件</h2><p>${rule}满足单人限制的有 ${allowed.length} 人${allowed.length?'（'+allowed.map(x=>name[x]).join('、')+'）':''}，因此有 2<sup>${allowed.length}</sup>−1 = ${relaxed[target]} 个非空团队。</p>
        <div class="fixed-summary" aria-live="polite"><div>放宽后<b>${relaxed[target]}</b></div><div>反演后<b>${exact[target]}</b></div><div>独立枚举<b>${brute[target]}</b></div></div>
        <h2>恢复精确集合</h2><p>用 F 表示放宽后的非空团队数。对目标的每个${direction}，相差一位就换一次符号。</p>
        <div class="formula">${signed(i=>'F('+name[i]+')')}<br>${signed(i=>relaxed[i])} = ${exact[target]}</div>
        <h2>逐位追踪</h2><p>每次只处理一个技能位。${upper?'把有该位的值传给没有该位的格子。':'把没有该位的值传给有该位的格子。'}先加得到候选人数，算完选法后沿同方向减。</p>
        <div class="scroll"><table class="lab-grid"><thead>${row('掩码',name)}</thead><tbody>
        ${row('原始人数',freq)}
        ${['A','B','C'].map((t,i)=>row('加 '+t,forward[i+1])).join('')}
        ${row('非空选法',relaxed)}
        ${['A','B','C'].map((t,i)=>row('减 '+t,backward[i+1])).join('')}
        ${row('枚举核对',brute)}</tbody></table></div>
        <h2>对应模板</h2><pre><code>using S = cp::Sets&lt;&gt;;
auto ans = S::selections({${freq.join(', ')}}, S::${upper?'AND':'OR'});
std::cout &lt;&lt; ans[${target}];  // ${exact[target]}</code></pre>
        <p>试试加入 7 号再选空集。没有技能的人也能组成非空团队，空集掩码与空团队含义不同。</p>
        ${links(['sos','subset-mobius','superset-mobius','mask-choice','ranked','subset'])}`
    }
    for(const b of buttons)b.onclick=()=>{b.ariaPressed=b.ariaPressed==='true'?'false':'true';draw()}
    box.onchange=draw
    draw()
}

function modeling(id){
    const tab=id.startsWith('decide')?'decide':['select','twelve','pitfalls','transforms','experiment','fixed-lab','set-lab'].includes(id)?id:'model'
    main.innerHTML=`<article><h1>建模与转换</h1><p>先定义什么算一个方案，再找唯一的拆分方式。最后检查边界、规模与取模条件。</p>
    <div class="tabs">${[['model','建模案例'],['decide','决策索引'],['select','规模估算'],['pitfalls','易错点与反例'],['twelve','十二重计数'],['transforms','组合数变形'],['experiment','分配实验'],['fixed-lab','二项式反演'],['set-lab','集合反演']].map(([key,label])=>`<a class="${key===tab?'active':''}" href="#${key}">${label}</a>`).join('')}</div><div id="lesson"></div></article>`
    const box=$('#lesson')
    if(tab==='select')return selectorLab(box)
    if(tab==='twelve')return twelveLab(box)
    if(tab==='pitfalls')return pitfalls(box)
    if(tab==='decide'){decisionsPage(box,id);return}
    if(tab==='set-lab'){setLab(box);return}
    if(tab==='fixed-lab'){fixedPointLab(box);return}
    if(tab==='experiment'){experiment(box);return}
    if(tab==='transforms'){
        box.innerHTML=`<label class="search">${icons.search}<input type="search" aria-label="筛选公式" placeholder="按特征搜索，如负整数、交错、余数"></label><div id="eq"></div>`
        const draw=()=>{
            const q=$('input').value.trim().toLowerCase()
            $('#eq').innerHTML=identityRows(identities.filter(i=>[i.signal,i.note,topicById[i.id].title,topicById[i.id].tags].join(' ').toLowerCase().includes(q)))||'<p>未找到变形，试试更短的关键词。</p>'
        }
        $('input').oninput=draw
        draw()
        return
    }
    const index=Number(id.split('-')[1])
    const m=models[index]
    if(!m){caseIndex(box);return}
    const d=m.demo
    document.title=m.title+' · CP Comb'
    box.innerHTML=`<h2>${m.title}</h2><p class="lead">${m.question}</p><h2>${m.method}</h2><p>${m.first}</p>
    <h2>从模型得到答案</h2><p>${m.next}</p><h2>容易出错的地方</h2><p>${m.trap}</p>
    ${d?`<h2>完整程序与样例</h2><p>${d.format}${d.header==="prime_power"||d.file==="triangle"?"":" 计数或期望默认对 998244353 取模。"}</p>
    <section class="source-panel" aria-label="完整程序"><div class="heading"><h2>${icons['file-code-2']}${d.file}.cpp</h2>
    <div class="actions"><a class="secondary" href="examples/${d.file}.cpp" download>${icons.download}下载 .cpp</a>
    <button class="primary" data-demo="${index}">${icons.copy}复制完整程序</button></div>
    </div><p class="note">复制或下载包含模板依赖和 main 函数。</p><pre tabindex="0"><code>${d.source}</code></pre></section><div class="io-pair"><div>样例输入<pre>${d.input.replaceAll("&","&amp;").replaceAll("<","&lt;")}</pre></div><div>样例输出<pre>${d.output}</pre></div></div>`:''}
    <h2>换一个条件再想</h2><p>${m.challenge}</p>
    <details class="explain"><summary>展开解答</summary><p>${m.answer}</p></details>
    <h2>对应算法</h2>${links(m.links)}
    ${m.links.some(id=>['mask-choice','superset-mobius'].includes(id))?'<p><a href="#set-lab">在技能组队实验中逐位检查</a></p>':''}
    ${index===1?'<p><a href="#experiment">修改参数并对照三种算法</a></p>':''}
    ${m.links.includes('inversion')?'<p><a href="#fixed-lab">逐项对照钦定数和恰好数</a></p>':''}
    <h2>迁移练习</h2>${practiceRows(problems.filter(p=>p.links.some(x=>m.links.includes(x))).slice(0,3))||'<p>改变规模限制，比较上面几种算法的适用范围。</p>'}
    <a href="#model" class="back">全部建模案例</a>`
    mountReader(id,['model','全部建模案例'],m.family,
        models.flatMap((x,i)=>x.family===m.family?[['model-'+i,x.title]]:[]))
}
function choose(n,k){
    if(k>n||k<0)return 0
    let r=1
    for(let i=1;i<=k;i++)r=r*(n-i+1)/i
    return r
}
function fixedPointLab(box){
    box.innerHTML=`<h2>一个排列会被数几次？</h2>
    <p>如果排列的第 i 位恰好是 i，就称它为不动点。选出 k 个位置并强制它们不动时，其他位置仍可能不动。</p>
    <div class="sliders">
      <label>排列长度 n <output></output><input type="range" min="1" max="10" value="4"></label>
      <label>目标数量 k <output></output><input type="range" min="0" max="4" value="2"></label>
    </div>
    <div id="fixed-results"></div>`
    const [size,target]=box.querySelectorAll('input')
    function update(){
        const n=+size.value
        target.max=n
        const k=+target.value
        size.previousElementSibling.value=n
        target.previousElementSibling.value=k
        const fac=[1],derange=[1]
        for(let i=1;i<=n;i++){
            fac.push(i*fac[i-1])
            derange.push(i*derange[i-1]+(i%2?-1:1))
        }
        let marked=0,tail=0,exact=0,rows='',terms=[]
        for(let t=k;t<=n;t++){
            const count=choose(n,t)*derange[n-t]
            const copies=choose(t,k)
            tail+=count
            marked+=copies*count
            const forced=choose(n,t)*fac[n-t]
            const sign=(t-k)%2?-1:1
            exact+=sign*copies*forced
            terms.push((sign<0?' − ':t===k?'':' + ')+copies+'×'+forced)
            rows+=`<tr><td>${t}</td><td>${count}</td><td>${copies}</td><td>${copies*count}</td></tr>`
        }
        $('#fixed-results').innerHTML=`<div class="fixed-summary" aria-live="polite">
          <div>恰好 ${k} 个<b>${exact}</b></div><div>至少 ${k} 个<b>${tail}</b></div><div>钦定 ${k} 个<b>${marked}</b></div></div>
          <p>恒等排列有 ${n} 个不动点。统计“至少”时算一次，枚举标记集合时算 C(${n}, ${k}) = ${choose(n,k)} 次。</p>
          <h2>按实际不动点数 t 分组</h2>
          <div class="scroll"><table><thead><tr><th>t</th><th>排列数</th><th>标记方法</th><th>钦定贡献</th></tr></thead><tbody>${rows}</tbody></table></div>
          <p>第二列首行给出恰好数，第二列求和得到至少数。最后一列求和得到钦定数，也等于 C(${n},${k}) × ${n-k}! = ${marked}。</p>
          <h2>从钦定数反推恰好数</h2>
          <p>对 j 从 ${k} 到 ${n}，先算 Aⱼ = C(${n},j) × (${n}−j)!，再乘 C(j,${k}) 并交替加减。</p>
          <div class="formula">${terms.join('')} = ${exact}</div>
          <p>独立验算时，先选出全部不动点，剩余部分必须错排。C(${n},${k}) × D(${n-k}) = ${choose(n,k)} × ${derange[n-k]} = ${choose(n,k)*derange[n-k]}。</p>
          ${links(['inversion','upper-binomial','derange'])}`
    }
    box.oninput=update
    update()
}

function experiment(box){
    box.innerHTML=`<p>把相同物品放进不同盒子。每个盒子允许为空，且有相同上限。调整参数，观察哪些违规集合会被容斥扣掉。</p>
    <div class="sliders">${[['物品总数',0,14,6],['盒子个数',1,6,3],['每盒上限',0,8,3]].map(([name,min,max,value])=>`<label>${name} <output></output><input type="range" min="${min}" max="${max}" value="${value}"></label>`).join('')}</div>
    <div id="calculation"></div>`
    function update(){
        const [s,k,b]=[...box.querySelectorAll('input')].map(x=>{
            x.previousElementSibling.value=x.value
            return +x.value
        })
        const examples=[]
        let count=0
        function enumerate(left,parts){
            if(parts.length===k){
                if(!left){count++;if(examples.length<5)examples.push('('+parts.join(', ')+')')}
                return
            }
            for(let x=0;x<=Math.min(left,b);x++)enumerate(left-x,[...parts,x])
        }
        enumerate(s,[])
        let total=0,terms=[]
        for(let j=0;j<=Math.min(k,Math.floor(s/(b+1)));j++){
            const r=s-j*(b+1),v=choose(k,j)*choose(r+k-1,k-1)
            total+=j%2?-v:v
            terms.push(`<tr><td>${j}</td><td>${r}</td><td>C(${k},${j}) × C(${r+k-1},${k-1})</td><td>${j%2?'−':'+'}${v}</td></tr>`)
        }
        let a=[1]
        for(let i=0;i<k;i++){
            const f=Array(a.length+b).fill(0)
            a.forEach((v,j)=>{for(let t=0;t<=b;t++)f[j+t]+=v})
            a=f
        }
        $('#calculation').innerHTML=`<p class="lead">枚举得到 <b>${count}</b> 种，容斥得到 <b>${total}</b> 种，生成函数得到 <b>${a[s]||0}</b> 种。</p>
        <h2>逐个枚举</h2><p>${examples.join('、')||'总容量不足，没有合法分配。'}${count>5?' 等。':''}</p>
        <h2>指定 j 个盒子违规</h2><p>每个违规盒子先分走 ${b+1} 个，剩余物品自由分配。每多指定一个盒子，符号翻转一次。</p>
        <div class="scroll"><table><thead><tr><th>j</th><th>剩余量</th><th>组合数乘积</th><th>贡献</th></tr></thead><tbody>${terms.join('')}</tbody></table></div>
        <h2>逐盒相乘</h2><p>每盒的多项式从常数项到 ${b} 次项系数均为 1。相乘 ${k} 次后，各列表示对应总量的方案数。取第 ${s} 次项${s>=a.length?'，超出次数时系数为零':''}。</p>
        <div class="coeff">${a.map((v,i)=>`<span class="${i===s?'active':''}"><small>${i}</small>${v}</span>`).join('')}</div>${links(['ranges','negative','stars'])}`
    }
    box.oninput=update
    update()
}

function reset(){category=-1;query='';band=0}
let savedY=0
let revision=0
async function render(){
    const ticket=++revision
    const id=location.hash.slice(1)||'library'
    const t=topics.find(t=>t.id===id)
    const api=id.startsWith('api-')&&Object.hasOwn(files,id.slice(4))?id.slice(4):null
    const page=api||id==='bundle'?'guide':['guide','roadmap','practice'].includes(id)?id:/^(model(-[0-9]+)?|decide(-[0-9]+)?|transforms|experiment|fixed-lab|set-lab|pitfalls|select|twelve)$/.test(id)?'model':'library'
    document.querySelectorAll('nav a').forEach(a=>a.classList.toggle('current',a.hash==='#'+page))
    document.title=(t?.title||$('.current').textContent)+' · CP Comb'
    const key=api||t?.file||(/^model-\d+$/.test(id)&&models[id.slice(6)]?.demo.header)
    const reading=!!(api||t||key)
    document.body.classList.toggle('reading',reading)
    main.className='wrap '+(reading?'reader':page+'-page')
    const needed=[]
    if(key&&!files[key].code)needed.push(key)
    if((id==='transforms'||t&&identities.some(i=>i.id===t.id))&&!identities[0].formula)needed.push('formulas')
    if(needed.length){
        main.innerHTML='<p class="note">正在加载讲解与公式…</p>'
        try { await Promise.all(needed.map(loadModule)) }
        catch {
            if(ticket===revision){
                main.innerHTML='<p>加载失败，请检查连接。</p><button class="primary">重新加载</button>'
                main.querySelector('button').onclick=render
            }
            return
        }
        if(ticket!==revision)return
    }
    if(api)reference(api)
    else if(t)article(t)
    else if(page==='model')modeling(id)
    else if(page==='practice')practice()
    else if(page==='guide')guide()
    else if(page==='roadmap')roadmap()
    else library()
    if(id==='bundle')return $('.template-browser').scrollIntoView()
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
        if($('.filters').getBoundingClientRect().top<0)$('.filters').scrollIntoView()
    }
    const id=b.dataset.save
    if(id){
        if(favorites.has(id))favorites.delete(id)
        else favorites.add(id)
        localStorage.setItem('favorites',JSON.stringify([...favorites]))
        if($('aside'))filter()
        else document.querySelectorAll('[data-save="'+id+'"]').forEach(x=>x.outerHTML=bookmark(topics.find(t=>t.id===id)))
    }
    if(b.dataset.minimal||b.dataset.copy||b.dataset.run||b.dataset.demo){
        try{
            const demo=models[b.dataset.demo]?.demo
            const topic=topicById[b.dataset.minimal]
            const file=topic?.file||b.dataset.copy||b.dataset.run||demo.header
            const example=demo?demo.body:b.dataset.run?'\n'+$('#example').textContent.split('\n').slice(1).join('\n'):''
            if(!files[file].code&&window.ClipboardItem){
                const blob=loadModule(file).then(()=>new Blob([files[file].code],{type:'text/plain'}))
                await navigator.clipboard.write([new ClipboardItem({'text/plain':blob})])
            }else{
                if(!files[file].code)await loadModule(file)
                await navigator.clipboard.writeText(topic?callExample(topic):files[file].code+example)
            }
            $('#toast').textContent=topic?'已复制调用示例（需引入模板）':(demo||b.dataset.run)?'已复制完整示例（含 main）':'已复制 '+file+'.hpp（含依赖）'
        }catch{
            $('#toast').textContent='剪贴板不可用，请使用下载按钮'
        }
        $('#toast').classList.add('show')
        setTimeout(()=>$('#toast').classList.remove('show'),2400)
    }
})
document.addEventListener('keydown',e=>{
    if(e.key==='/'&&$('.search input')&&e.target!==$('input')){
        e.preventDefault();$('input').focus()
    }
    if(e.key==='Escape'&&$('input'))$('input').blur()
})
history.scrollRestoration='manual'
window.onhashchange=render
render()
