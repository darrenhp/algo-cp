export function mount(main,id,esc,link){
const $ = s => main.querySelector(s);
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


const links = ids => ids.map(i=>link('comb/'+i)).join(' · ');
const demos = {'sos':setLab,'inversion':fixedPointLab,'twelvefold':twelveLab,
               'binomial':selectorLab,'bounded':experiment,'bounded-multi':experiment};
demos[id]?.(main);
}
