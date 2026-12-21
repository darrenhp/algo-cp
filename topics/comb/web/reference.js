const pending=new Map()
function loadModule(id){
    if(!pending.has(id))pending.set(id,fetch(id==='formulas'?data.formulas:files[id].url).then(async response=>{
        if(!response.ok)throw Error(id)
        if(id==='formulas'){
            const formulas=await response.json()
            identities.forEach((item,i)=>item.formula=formulas[i])
            return
        }
        const {articles,...content}=await response.json()
        for(const [key,value] of Object.entries(articles))Object.assign(topicById[key],value)
        Object.assign(files[id],content)
    }).catch(e=>{pending.delete(id);throw e}))
    return pending.get(id)
}
const callExample=t=>'using namespace cp;\nassert(('+t.example+'));'
const minimal=t=>`<button class="secondary" data-minimal="${t.id}">${icons.copy}仅复制调用</button>`
function pathLinks(t){
    return '<h2>学习路径</h2>建议先看'+(t.prev.length?links(t.prev):' · 可从本篇开始<br>')+
        '接下来学'+(t.next.length?links(t.next):' · <a href="#practice">选一道练习</a>')
}
const brute=new Set('corridor online semi-online twelvefold unlabeled-boxes connected-subgraphs component-dist independent-poly matching-poly chromatic tree-edge linear-sieve automaton bounded-multi bracelet-inventory'.split(' '))
const multiChecks=new Set('box-product box-inv multi-bostan matrix-block holonomic-fast spectral-bostan'.split(' '))
const timed=new Set(['online','compose','projection'])
function statusLine(t){
    const count=problems.filter(p=>p.links.includes(t.id)).reduce((a,p)=>a+p.cases,0)
    return `<p class="note">独立示例已测试 · ${multiChecks.has(t.id)?'<a href="'+repo+'/blob/main/tests/multivariate.cpp">已做小规模对拍</a>':brute.has(t.id)?'<a href="'+repo+'/blob/main/tests/coverage.cpp">已做小规模对拍</a>':'对拍未标注'} · ${count?'关联题官方数据本地通过 '+count+' 组':'未关联官方验证'} · ${t.id==='spectral-bostan'?'<a href="'+repo+'/blob/main/benchmarks/rational.cpp">已测 4096 阶</a>':timed.has(t.id)?'<a href="'+repo+'/blob/main/benchmarks/streams.cpp">已测 32768 项</a>':'性能未标注'}</p>`
}
function reference(id){
    const file=files[id], list=topics.filter(t=>t.file===id)
    document.title=id+'.hpp · CP Comb'
    main.innerHTML=`<article><a href="#guide">← 模板目录</a><h1>${id}.hpp</h1>
    <p class="lead">${file.description}</p>${actions({file:id})}${dependencyLinks(id)}
    <h2>常用调用与约束</h2><p>以下调用放在函数体内，需先引入模板。启用断言时可直接检查示例结果。</p>
    ${list.map(t=>`<section class="contract"><h3><a href="#${t.id}">${t.title} →</a></h3>
    ${t.time}<p>${t.limit}</p><pre><code></code></pre>${minimal(t)}<p>${t.result}</p>${statusLine(t)}</section>`).join('')}
    ${templatePanel(id)}</article>`
    mountReader('api-'+id,['guide','模板目录'],'模板接口',Object.keys(files).map(key=>['api-'+key,key+'.hpp']))
    main.querySelectorAll('.contract code').forEach((el,i)=>el.textContent=callExample(list[i]))
}
function pitfalls(box){
    const traps=[
        ['允许空盒时，能直接除以 k! 去掉盒子标号吗？','3 个相同球放入 2 个相同盒，允许空盒时有 3+0 和 2+1 两种。换成 4 个球，不同盒有 5 种，直接除以 2 会得到 2.5。等量的两盒交换后不产生新方案。','unlabeled-boxes'],
        ['子集和能代替恰好命中吗？','只有一人会技能 A。允许使用 A、B 时有一个非空团队，但覆盖恰好 A、B 的团队数为零。','subset-mobius'],
        ['合数模下可以先算阶乘再除吗？','C(4,2) 模 8 等于 6，分母 4 在模 8 下没有逆元。先分离素因子再对单位部分求逆。','primepower'],
        ['单位根过滤能处理任意周期吗？','模 7 的非零乘法群阶为 6，不存在四阶单位根。可改为维护四个余数的循环卷积。','roots']
    ]
    const rows=traps.map(([q,a,id])=>[q,a,[id]]).concat(decisions.map(d=>[d.signal,d.trap,d.links]),models.map(m=>[m.title,m.trap,m.links]))
    box.innerHTML='<label class="search"><input type="search" aria-label="搜索易错点" placeholder="搜索反例、条件或算法"></label><div id="traps"></div>'
    const draw=()=>$('#traps').innerHTML=rows.filter(([q,a,ids])=>[q,a,...ids.map(i=>topicById[i].title)].join(' ').toLowerCase().includes($('input').value.trim().toLowerCase())).map(([q,a,ids])=>`<details class="direction"><summary>${q}</summary><p>${a}</p>${links(ids)}</details>`).join('')||'没有匹配的易错点'
    $('input').oninput=draw
    draw()
}
function twelveLab(box){
    const rows=['都可区分','仅盒子可区分','仅物品可区分','都不可区分']
    const formulas=[
        'kⁿ · 每件物品独立选盒。','下降幂 k 的 n 次 · 每放一件少一个可选盒。','k! S(n,k) · 先划分成 k 块，再为块分配盒号。',
        'C(n+k−1,n) · 用 k−1 块隔板切成 k 段。','C(k,n) · 选出占用的盒子。','C(n−1,k−1) · 在相邻物品之间选切口。',
        'Σ(j≤k) S(n,j) · 按非空盒数分类。','[n≤k] · 所有物品各自成块。','S(n,k) · 恰好划成 k 个非空集合。',
        'p≤k(n) · 各盒大小从大到小排列，得到至多 k 份的整数拆分。','[n≤k] · 只有 n 个 1 和若干个 0。','p≤k(n−k) · 每份先减一，允许出现零。'
    ]
    box.innerHTML=`<h2>改变标号与容量</h2><div class="sliders">${['物品 n','盒子 k'].map((s,i)=>`<label>${s} <output></output><input type="range" min="0" max="${i?6:8}" value="${i?3:4}"></label>`).join('')}</div>
    <p>点击数字查看计数方法。零个盒子只能容纳零件物品，空分配计作一种。</p>
    <table class="twelve"><thead><tr><th>区分方式</th><th>任意</th><th>至多一件</th><th>至少一件</th></tr></thead><tbody></tbody></table>
    <p class="lead" id="reason"></p>${links(['twelvefold','unlabeled-boxes','stirling2','partitions'])}`
    let chosen=2
    function draw(){
        const [n,k]=[...box.querySelectorAll('input')].map(x=>+(x.previousElementSibling.value=x.value))
        const fac=n=>n<2?1:n*fac(n-1)
        const C=(n,r)=>r<0||r>n?0:fac(n)/fac(r)/fac(n-r)
        const s=Array(k+1).fill(0), p=Array(n+1).fill(0)
        s[0]=p[0]=1
        for(let i=1;i<=n;i++){
            for(let j=k;j;j--)s[j]=s[j-1]+j*s[j]
            s[0]=0
        }
        for(let i=1;i<=k;i++)for(let j=i;j<=n;j++)p[j]+=p[j-i]
        const a=[k**n,C(k,n)*fac(n),fac(k)*s[k],k?C(n+k-1,n):+(n===0),C(k,n),k?C(n-1,k-1):+(n===0),s.reduce((a,b)=>a+b),+(n<=k),s[k],p[n],+(n<=k),p[n-k]||0]
        $('.twelve tbody').innerHTML=rows.map((row,i)=>`<tr><th>${row}</th>${a.slice(i*3,i*3+3).map((v,j)=>`<td><button aria-pressed="${chosen===3*i+j}" data-cell="${3*i+j}">${v}</button></td>`).join('')}</tr>`).join('')
        $('#reason').textContent=rows[Math.floor(chosen/3)]+' · '+['任意','至多一件','至少一件'][chosen%3]+'。'+(k?formulas[chosen]:'只有 n=0 时有解。')+' 本例为 '+a[chosen]+' 种。'
    }
    box.oninput=draw
    box.onclick=e=>{if(e.target.hasAttribute('data-cell')){chosen=+e.target.dataset.cell;draw();$('[data-cell="'+chosen+'"]').focus()}}
    draw()
}
function estimate(kind,n,k,m,seconds,memory){
    const budget=memory*1048576
    const result=(method,ids,work=0,bytes=0)=>{
        const note=bytes>budget?'预计超出内存，请缩小状态或改用分块。':work>seconds*2e7?'时间预算偏紧，先测最坏输入。':'粗估在预算内，仍需实测。'
        return `<p class="lead">${method}</p>${work?`<p>约 ${work.toPrecision(3)} 个操作单位 · 主要数组约 ${(bytes/1048576).toFixed(2)} MiB。${note}</p>`:''}${links(ids)}`
    }
    if(kind==='sets'){
        if(n>=31n)return result('掩码至少需要 31 位，超过当前数组接口限制。先尝试压缩等价元素。',['mask-choice'])
        const b=Number(n), size=2**b
        return result('不交子集卷积。若允许两边重叠，改用 OR 卷积。重复计算可复用 Workspace。',['compact-subset','set-work','fwt'],(b+1)**2*size,(4*b+28)*size+8)
    }
    const powers=[]
    let r=m
    for(let p=2;p*p<=r;p++)if(r%p===0){
        let q=1
        while(r%p===0){q*=p;r/=p}
        powers.push(q)
    }
    if(r>1)powers.push(r)
    if(kind==='mul'){
        if(!n||!k)return result('空数组的卷积为空。',['ntt'])
        if(n+k-1n>2n**30n)return result('结果超过模板长度上限，请分块。',['ntt'])
        const a=Number(n), b=Number(k), len=2**Math.ceil(Math.log2(a+b-1))
        if(Math.min(a,b)<=24)return result('短边至多 24 项，模板直接相乘。',['ntt'],a*b,8*(a+b))
        const direct=powers.length===1&&r===m&&(m-1)%len===0
        if(!direct&&len>2**24)return result('直接变换不可用，补齐后又超过三模卷积上限 2²⁴。请分块。',['crt'])
        return result('补齐至 '+len+' 项，'+(direct?'使用单模 NTT。':'使用三模 NTT 重构。'),direct?['ntt','ntt-double']:['crt','ntt'],(direct?3:9)*len*Math.log2(len)/2,(direct?16:32)*len)
    }
    if(k>n)return result('k 大于 n，直接返回 0。',['binomial'])
    if(powers.length===1&&r===m){
        const p=BigInt(m)
        let size=0,work=0
        const limit=Math.min(1000000,Math.floor(budget/32))
        for(;k;k/=p,n/=p){
            const a=Number(n%p), b=Number(k%p), short=Math.min(b,a-b)
            if(short<0)return result('Lucas 某位下标超过上标，直接返回 0。',['lucas'])
            if(short>32&&a<=limit)size=Math.max(size,a+1)
            else work+=short
        }
        return result('ModInt&lt;'+m+'&gt;::choose(n,k,'+limit+')。逐位做 Lucas，'+(size?'较大位使用阶乘缓存。':'用短乘积免建表。'),['auto-choose','lucas'],2*(size+work)+1,size*16)
    }
    const limit=Math.min(1000000,Math.floor(budget/(8*powers.length)))
    const size=powers.filter(q=>q<=limit).reduce((sum,q)=>sum+q,0)
    return result('素数幂分解为 '+powers.join(' × ')+'。用 BinomialMod('+m+','+limit+').C(n,k)，超过建表门槛的因子走短乘积。',['runtime-binomial','small-side'],size+powers.filter(q=>q>limit).length*(1+Number(k<n-k?k:n-k)),8*size)
}
function selectorLab(box){
    box.innerHTML=`<h2>按约束估算</h2><div class="constraints"><label>任务<select id="kind"><option value="bin">单次组合数</option><option value="mul">多项式相乘</option><option value="sets">不交子集卷积</option></select></label>
    ${['上标 n','下标 k','模数','时限（秒）','内存（MiB）'].map((label,i)=>`<label><span>${label}</span><input inputmode="decimal" value="${[100000,3000,998244353,2,256][i]}"></label>`).join('')}</div>
    <div id="estimate" aria-live="polite"></div><p class="note">按 64 位环境、每个模数元素 4 字节和每秒约 2000 万个操作单位粗估。分别用乘积项数、蝶形次数、分层卷积的规模衡量工作量。未计分配器、缓存及全部临时副本，不能保证通过时限。</p>`
    const inputs=[...box.querySelectorAll('input')]
    function draw(){
        const kind=$('#kind').value
        const labels={bin:['上标 n','下标 k'],mul:['左侧项数','右侧项数'],sets:['集合位数','']}
        inputs[1].parentElement.hidden=kind==='sets'
        inputs[2].parentElement.hidden=kind==='sets'
        labels[kind].forEach((x,i)=>inputs[i].previousElementSibling.textContent=x)
        const [n,k,m,s,b]=inputs.map(x=>x.value.trim())
        const valid=x=>/^\d{1,19}$/.test(x)&&BigInt(x)<2n**63n
        $('#estimate').innerHTML=valid(n)&&(kind==='sets'||valid(k)&&valid(m)&&+m>=2&&+m<2**31)&&+s>0&&+b>0&&Number.isFinite(+s + +b)
            ?estimate(kind,BigInt(n),kind==='sets'?0n:BigInt(k),+m,+s,+b)
            :'<p>请输入非负 64 位有符号整数、2 至 2147483647 的整数模数，以及正数时限和内存。</p>'
    }
    box.oninput=draw
    draw()
}
