// 运行前从 dist 启动静态服务。可选参数为站点根地址。
const {chromium}=require('playwright-core');
const assert=require('node:assert/strict');

// 同一组 GCD 数据分别验证左右端点、单点修改和窄屏显示。
async function checkProdRuns(page){
  const viewport=page.viewportSize();
  const groups=()=>page.locator('#runs-groups b').allTextContents();
  await page.evaluate(()=>location.hash='#/ds/sparse_table');
  await page.locator('#runs-output').waitFor();
  assert.deepEqual(await groups(),['{12, 1, 1}','{6, 2, 3}','{3, 4, 5}']);
  await page.locator('#runs-left').click();
  assert.deepEqual(await groups(),['{9, 3, 3}','{3, 0, 2}']);
  await page.locator('#runs-l').fill('3');
  assert.equal(await page.locator('#runs-groups .chosen b').textContent(),'{9, 3, 3}');
  await page.setViewportSize({width:390,height:844});
  await page.evaluate(()=>location.hash='#/ds/segtree');
  await page.locator('#runs-change').click();
  assert.deepEqual(await groups(),['{12, 1, 2}','{6, 3, 3}','{3, 4, 5}']);
  assert.equal(await page.locator('.example-deps a').textContent(),'ds/monoid.hpp');
  await page.locator('#runs-r').fill('1');
  assert.equal(await page.locator('#runs-array .chosen').count(),1);
  assert.match(await page.locator('#runs-output').textContent(),/prod\(0, 1\) = 12/);
  assert(await page.locator('.demo').evaluate(el=>el.scrollWidth<=el.clientWidth &&
    [...el.querySelectorAll('.chosen small')].every(s=>getComputedStyle(s).color===getComputedStyle(s.parentNode).color)));
  await page.locator('#runs-change').click();
  assert.equal(await page.locator('#runs-groups .chosen b').textContent(),'{12, 1, 1}');
  await page.setViewportSize(viewport);
}

// 比对树状数组的闭区间与半开区间，检查旧地址和树剖引用的源码。
async function checkFenwick(page) {
  const viewport=page.viewportSize();
  await page.evaluate(()=>location.hash='#/ds/range_bit');
  await page.waitForFunction(()=>location.hash==='#/ds/range_fenwick' &&
    document.querySelector('.source pre')?.textContent.includes('class RangeFenwick'));
  await page.evaluate(()=>location.hash='#/graph/hld');
  await page.locator('.source-files button').getByText('区间加与求和',{exact:true}).click();
  await page.waitForFunction(()=>document.querySelector('.sourcebar strong')?.textContent==='ds/range_fenwick.hpp' &&
    document.querySelector('.source pre')?.textContent.includes('class RangeFenwick'));
  await page.evaluate(()=>location.hash='#/ds/fenwick_extrema');
  await page.locator('#fw-array').waitFor();
  const answer=page.locator('#fw-answer');
  assert.equal(await answer.textContent(),'最小值 2，最大值 9');
  assert.equal(await page.locator('#fw-call').textContent(),'query(1, 3) = prod(1, 4)');
  await page.locator('#fw-change').click();
  assert.equal(await answer.textContent(),'最小值 1，最大值 6');
  assert.deepEqual(await page.locator('#fw-blocks b').allTextContents(),['{1, 1}','{2, 6}']);
  await page.setViewportSize({width:390,height:844});
  await page.locator('#fw-from').fill('5');
  assert.equal(await page.locator('#fw-array .chosen').count(),1);
  assert.equal(await answer.textContent(),'最小值 -3，最大值 -3');
  await page.locator('#fw-to').fill('7');
  await page.locator('#fw-from').fill('0');
  assert.equal(await page.locator('#fw-blocks b').textContent(),'{-3, 7}');
  assert(await page.locator('.demo').evaluate(el=>el.scrollWidth<=el.clientWidth));
  await page.setViewportSize(viewport);
}

// 数值版只需复制一个文件，检查通用版和取模版能直接跳过去。
async function checkLazySegTree(page) {
  const viewport=page.viewportSize();
  const jump=slug=>page.locator('.reading-top a[href="#/ds/'+slug+'"]');
  const loaded=slug=>page.waitForFunction(name=>
    document.querySelector('.sourcebar strong')?.textContent==='ds/'+name+'.hpp' &&
    !!document.querySelector('#copy:enabled'),slug);
  await page.evaluate(()=>location.hash='#/ds/lazy_segtree');
  await loaded('lazy_segtree');
  assert.equal(await page.locator('.example-deps a').textContent(),'ds/actions.hpp');
  await jump('range_segtree').click();
  await loaded('range_segtree');
  const src=await page.locator('.source pre').textContent();
  assert.match(src,/class RangeSegTree/);
  assert.doesNotMatch(src,/#include|#pragma once/);
  assert.equal(await page.evaluate(()=>algoCP.headers['ds/range_segtree.hpp'].count),0);
  const sample=page.locator('.attachment').filter({hasText:'CSES 1735'});
  await sample.locator('summary').click();
  assert.match(await sample.locator('pre').first().textContent(),/cp::RangeSegTree t\(a\)/);
  assert.equal(await sample.locator('pre').count(),5);
  await sample.locator('summary').click();
  const next=page.locator('#range-next'), back=page.locator('#range-back');
  const check=async (a,covered,values)=>{
    assert.deepEqual(await page.locator('#range-array b').allTextContents(),a.map(String));
    assert.equal(await page.locator('#range-array .chosen').count(),covered);
    assert.equal(await page.locator('#range-output').textContent(),'t.prod(0, 4) = {'+values+'}');
  };
  await next.waitFor();
  assert(await back.isDisabled());
  await check([1,2,3,4],0,'10, 1, 4');
  await next.click();
  await check([1,4,5,6],3,'16, 1, 6');
  await page.setViewportSize({width:390,height:844});
  assert(await page.locator('.paper pre').first().evaluate(el=>el.scrollWidth<=el.clientWidth));
  await next.click();
  await check([3,3,5,6],2,'17, 3, 6');
  await next.click();
  await check([3,3,-5,-6],2,'-5, -6, 3');
  await next.click();
  await check([3,3,0,-6],1,'0, -6, 3');
  await back.click();
  await check([3,3,-5,-6],2,'-5, -6, 3');
  await next.click();
  await next.click();
  await check([1,2,3,4],0,'10, 1, 4');
  assert(await page.locator('.demo').evaluate(el=>el.scrollWidth<=el.clientWidth &&
    document.documentElement.scrollWidth<=innerWidth));
  await jump('affine_sum').click();
  await loaded('affine_sum');
  assert.equal(await page.evaluate(()=>algoCP.headers['ds/affine_sum.hpp'].count),1);
  await jump('range_segtree').click();
  await loaded('range_segtree');
  await jump('lazy_segtree').click();
  await loaded('lazy_segtree');
  await page.setViewportSize(viewport);
}

// 检查博弈讲解中 SVG 的实际颜色、图示缩放和同页模板切换。
async function checkGameReader(page) {
  await page.evaluate(()=>location.hash=algoCP.items['game/cat-and-mouse'].url);
  const first=page.locator('.diagram-figure').first();
  await first.waitFor();
  const checks=await first.evaluate(figure=>{
    const svg=figure.querySelector('svg');
    // 由浏览器解析后的 sRGB 值计算相对亮度。
    function luminance(color){
      const [r,g,b]=color.match(/[\d.]+/g).map(n=>+n/255)
        .map(c=>c<=0.04045?c/12.92:((c+0.055)/1.055)**2.4);
      return 0.2126*r+0.7152*g+0.0722*b;
    }
    return ['win','lose','draw','accent'].map(state=>{
      const label=svg.querySelector('text[fill="var(--'+state+')"]');
      const shape=svg.querySelector('[fill="var(--'+state+'-bg)"]') ||
                  svg.querySelector('[fill="var(--'+state+'-soft)"]');
      const ink=getComputedStyle(label).fill, bg=getComputedStyle(shape).fill;
      return {state,ink,ratio:(luminance(bg)+0.05)/(luminance(ink)+0.05)};
    });
  });
  assert.equal(new Set(checks.map(c=>c.ink)).size,4);
  for(const {state,ratio} of checks)assert(ratio>=4.5,state+' contrast '+ratio);
  await first.locator('[data-zoom]').click();
  const dialog=first.locator('dialog[open]');
  await dialog.waitFor();
  await dialog.locator('[data-plus]').click();
  assert(await dialog.locator('.diagram-view').evaluate(v=>v.scrollWidth>v.clientWidth));
  await dialog.locator('[data-fit]').click();
  assert(await dialog.locator('.diagram-view').evaluate(v=>v.scrollWidth===v.clientWidth));
  await page.keyboard.press('Escape');
  await dialog.waitFor({state:'detached'});
  await page.locator('.example-files [data-cpp="game/weighted_graph_game.hpp"]').click();
  await page.waitForFunction(()=>document.querySelector('.sourcebar strong')?.textContent==='game/weighted_graph_game.hpp'
    && document.querySelector('#copy:enabled'));
  assert.match(await page.locator('.source pre').textContent(), /最大化方先走/);
  // 页签和依赖清单占用高度后，滚动到末尾仍要能看到最后一行。
  assert(await page.locator('.source').evaluate(box=>{
    const pre=box.querySelector('pre');
    return pre.clientHeight>0 && pre.getBoundingClientRect().bottom<=box.getBoundingClientRect().bottom;
  }));
  assert(await page.evaluate(()=>location.hash===algoCP.items['game/cat-and-mouse'].url));
}

// 在真实阅读页验证公式、插图和锚点。打开折叠内容，避免漏掉推导里的溢出。
async function checkGameLessons(page) {
  const saved=page.viewportSize();
  // 首次进入题库时暂缓筛选脚本，避免搜索框已经可输入，随后初始化却覆盖用户输入。
  let release;
  const hold=new Promise(resolve=>{release=resolve});
  const moduleURL='**/game/js/lab-play-problems.js*';
  await page.route(moduleURL,async route=>{await hold;await route.continue()},{times:1});
  try {
    await Promise.all([page.waitForRequest(moduleURL),page.evaluate(()=>location.hash='#/game/problem-index')]);
    assert.equal(await page.locator('#pm-search:enabled').count(),0);
  } finally { release() }
  await page.locator('#pm-search').fill('CF455B');
  assert.equal(await page.locator('#pm-tbody tr[data-platform]:visible').count(),1);
  await page.locator('#pm-reset').click();
  const visit=async slug=>{
    const key='game/'+slug;
    await page.evaluate(k=>location.hash=algoCP.items[k].url,key);
    await page.waitForFunction(k=>document.querySelector('.game-reader .paper h1')?.textContent===algoCP.items[k].title,key);
  };
  const slugs=await page.evaluate(()=>Object.keys(algoCP.items).filter(k=>k.startsWith('game/')).map(k=>k.slice(5)));
  for(const width of [1121,320]){
    await page.setViewportSize({width,height:840});
    for(const slug of slugs){
      await visit(slug);
      const issues=await page.locator('.paper').evaluate(async paper=>{
        const all=s=>[...paper.querySelectorAll(s)];
        all('.chapter details').forEach(d=>d.open=true);
        await document.fonts.ready;
        const issues=[];
        if(document.documentElement.scrollWidth>innerWidth)issues.push('页面横向溢出');
        if(all('h1').length!==1||all('.chapter .card').length)issues.push('重复标题或旧目录卡片');
        if(all('.katex-error,.katex [style*="#cc0000"]').length)issues.push('公式渲染错误');
        if(all('.katex span').some(el=>getComputedStyle(el).float!=='none'))issues.push('公式被浮动样式覆盖');
        const walker=document.createTreeWalker(paper,NodeFilter.SHOW_TEXT);
        for(let node;node=walker.nextNode();){
          if(!node.parentElement.closest('pre,code,.katex,svg')&&/[$]|\\[a-z]/.test(node.data))
            issues.push('未渲染的公式 '+node.data.slice(0,30));
        }
        const urls=new Set(Object.values(algoCP.items).map(item=>item.url));
        for(const a of all('.chapter a[href^="#"]')){
          if(!urls.has(a.hash))issues.push('无效章节 '+a.hash);
          if(a.matches('.pm-chapter-link')&&!a.textContent.includes(algoCP.items[a.hash.slice(2)]?.title))
            issues.push('题单标题未同步 '+a.hash);
        }
        for(const button of all('.chapter [data-cpp]')){
          if(!algoCP.headers[button.dataset.cpp]||!button.onclick)issues.push('模板跳转失效 '+button.dataset.cpp);
        }
        for(const svg of all('.diagram-scroll .diagram-svg')){
          const box=svg.getBoundingClientRect();
          if(+svg.dataset.panels>1&&box.width<500&&box.height<=box.width)
            issues.push('窄栏插图未换行');
          for(const label of svg.querySelectorAll('text')){
            const r=label.getBoundingClientRect();
            if(r.left<box.left-1||r.right>box.right+1||r.top<box.top-1||r.bottom>box.bottom+1)
              issues.push('图中文字越界 '+label.textContent);
          }
        }
        return issues;
      });
      assert.deepEqual(issues,[],slug+' @ '+width+'px '+issues.join('、'));
    }
  }
  await page.setViewportSize({width:1440,height:900});
  await visit('sg-algebra');
  const cells=page.locator('.sg-cells button');
  await cells.first().waitFor();
  const values=()=>cells.locator('strong').allTextContents();
  assert.deepEqual(await values(),['0','1','2','0','1','2','0']);
  const rule=page.locator('.game-demo select');
  await rule.selectOption('3');
  assert.deepEqual(await values(),['0','1','0','1','0','1','0']);
  await rule.selectOption('split');
  await cells.nth(3).click();
  assert.match(await page.locator('.game-demo output').textContent(),/mex \{0, 1, 2, 3\} = 4/);
  await cells.first().click();
  assert.match(await page.locator('.game-demo output').textContent(),/空堆.*必败/);
  await page.locator('.game-tools select').selectOption('1');
  assert(await page.locator('.chapter h2').nth(1).evaluate(el=>document.activeElement===el&&el.getBoundingClientRect().top>=0));
  await page.locator('.toggle-source').click();
  assert(await page.locator('.source').isHidden());
  await page.locator('.chapter .example-files [data-cpp]').first().click();
  assert(await page.locator('.source').isVisible());
  await visit('cat-and-mouse');
  const next=page.locator('.queue-controls button').last();
  for(let i=0;i<3;i++)await next.click();
  assert.deepEqual(await page.locator('.queue-nodes strong').allTextContents(),['负','胜','负','平','平']);
  assert(await next.isDisabled());
  await page.locator('.queue-controls button').first().click();
  assert.deepEqual(await page.locator('.queue-nodes strong').allTextContents(),['负','待定','待定','待定','待定']);
  await page.setViewportSize({width:390,height:844});
  const trigger=page.locator('.example-files [data-cpp="game/weighted_graph_game.hpp"]');
  await trigger.click();
  await page.locator('.source-files button').first().click();
  await page.locator('.back-lesson').click();
  assert(await trigger.evaluate(el=>el===document.activeElement&&el.getBoundingClientRect().bottom<innerHeight));
  await visit('zero-sum-lp');
  const output=page.locator('.game-demo output');
  await output.waitFor();
  assert.match(await output.textContent(),/-0\.50/);
  await page.locator('.game-demo input').evaluate(el=>{el.value=50;el.dispatchEvent(new Event('input'))});
  assert.match(await output.textContent(),/保证收益 0\.00/);
  assert(await page.locator('[data-payoff]').evaluate(dot=>{
    const top=dot.parentElement.querySelector('polyline').points[1];
    return dot.cx.baseVal.value===top.x && dot.cy.baseVal.value===top.y;
  }));
  await visit('problem-index');
  await page.locator('#pm-search').fill('CF455B');
  const rows=page.locator('#pm-tbody tr[data-platform]:visible');
  assert.equal(await rows.count(),1);
  await rows.locator('.pm-chapter-link').click();
  await page.waitForFunction(()=>location.hash==='#/game/cp-contest-advanced');
  await page.goBack();
  await page.waitForFunction(()=>document.querySelector('#pm-search')?.value==='CF455B');
  assert.equal(await rows.count(),1);
  await rows.locator('[data-cpp]').click();
  await page.waitForFunction(()=>document.querySelector('.sourcebar strong')?.textContent==='game/cp_advanced_games.hpp');
  await page.goBack();
  await page.waitForFunction(()=>document.querySelector('#pm-search')?.value==='CF455B');
  await page.locator('[data-pm-platform=AtCoder]').click();
  assert(await page.locator('#pm-empty').isVisible());
  await page.locator('#pm-reset').click();
  assert.equal(await rows.count(),await page.locator('#pm-tbody tr[data-platform]').count());
  await page.setViewportSize(saved);
  await page.evaluate(()=>location.hash='#/game/category/'+encodeURIComponent('II. 猫鼠追逐与有环图逆推专题'));
  await page.waitForFunction(()=>document.title==='图上博弈与追逃 · 博弈 · Algo CP');
  await page.evaluate(()=>location.hash='#/game');
  await page.waitForFunction(()=>document.title==='博弈 · Algo CP');
  assert.equal(await page.locator('.section-head h1').textContent(),'博弈');
  assert.equal(await page.locator('algo-navigation .strip a[aria-current]').textContent(),'博弈');
  await page.locator('.filters input').fill('博弈论真题索引');
  await page.locator('#buckets a[href="#/game/problem-index"]').waitFor();
  await page.locator('.filters input').fill('ABC255 G');
  await page.locator('#buckets a[href="#/game/cp-omnibus-complement-ulam"]').waitFor();
  await page.locator('#clear-filters').click();
}

(async()=>{
  const browser=await chromium.launch({channel:'chrome'});
  try {
    const page=await browser.newPage({viewport:{width:1920,height:1080}});
    const site=process.argv[2]||'http://127.0.0.1:8000/';
    page.setDefaultTimeout(site.startsWith('https://')?30000:9000);
    const errors=[];
    page.on('pageerror',e=>errors.push(e.message));
    await page.goto(site+'?test='+Date.now()+'#/ds/string_hash_monoid');
    await page.locator('#copy:enabled').waitFor();
    assert.match(await page.locator('.source pre').textContent(), /struct StringHashMonoid/);
    await page.locator('.attachment summary').first().click();
    assert.match(await page.locator('.attachment[open]').textContent(),/ImplicitTreap/);
    for(const [key,selector] of [
      ['ds/wavelet_matrix','#wm-result'],['string/54','.saisTrace'],['greedy/fuelCost','#frame'],
      ['comb/twelvefold','.twelve'],['graph/hld','.source-files'],['string/rolling_hash_2d','.source pre']
    ]){
      await page.evaluate(k=>location.hash=algoCP.items[k].url,key);
      await page.locator(selector).first().waitFor();
      if(key==='greedy/fuelCost')await page.locator('.demo #next').click();
      if(key==='comb/twelvefold')await page.locator('.demo [data-cell]').last().click();
    }
    await page.waitForFunction(()=>document.querySelector('.source pre')?.textContent.includes('struct RollingHash2D'));
    await page.evaluate(()=>location.hash=algoCP.items['string/path_hash'].url);
    const deps=page.locator('.example-deps a');
    await deps.first().waitFor();
    assert.deepEqual(await deps.allTextContents(),['graph/tree/hld.hpp','ds/segtree.hpp']);
    await deps.first().click();
    await page.waitForFunction(()=>document.querySelector('.sourcebar strong')?.textContent==='graph/tree/hld.hpp' &&
      document.querySelector('#copy:enabled')!==null);
    await page.evaluate(()=>location.hash='#/misc/category/'+encodeURIComponent('离线算法与莫队'));
    await page.waitForFunction(()=>document.title.startsWith('莫队 · 数据结构'));
    const mo=await page.evaluate(()=>algoCP.sections.ds['莫队'].map(key=>algoCP.items[key].url));
    assert.deepEqual(mo,['#/ds/mo','#/ds/mo_updates','#/ds/hilbert','#/ds/rollback_mo','#/ds/tree_mo','#/ds/tree_mo_updates']);
    for(const url of mo){
      await page.evaluate(hash=>location.hash=hash,url);
      await page.waitForFunction(hash=>location.hash===hash && document.querySelector('#copy:enabled') &&
        document.querySelector('.mobile-toc')?.textContent.includes('莫队') &&
        document.title.includes(Object.values(algoCP.items).find(i=>i.url===hash).title),url);
    }
    await checkProdRuns(page);
    await checkFenwick(page);
    await checkLazySegTree(page);
    await checkGameReader(page);
    await checkGameLessons(page);
    const counts=await page.evaluate(async()=>{
      const counts={};
      for(const group of ['ds','dp','comb','greedy','string']){
        const {mount}=await import('./experiments/'+group+'.js?v=4');
        counts[group]=0;
        for(const [key,item] of Object.entries(algoCP.items)){
          if(!key.startsWith(group+'/'))continue;
          const box=document.createElement('div');
          document.body.append(box);
          const id=group==='dp'?item.source?.split('/').pop():key.split('/')[1];
          mount(box,id,x=>x,k=>algoCP.items[k].title);
          if(box.childElementCount)counts[group]++;
          box.remove();
        }
      }
      return counts;
    });
    for(const count of Object.values(counts))assert(count>0);
    await page.evaluate(()=>location.hash='#/comb/sequence-index');
    const search=page.locator('.ref-search input'), cards=page.locator('.ref-item:visible');
    await search.fill('0，1，1，2，3，5，8');
    assert.equal(await cards.count(),1);
    await cards.locator('a[href="#/comb/fibonacci"]').click();
    await page.waitForFunction(()=>document.querySelectorAll('.ref-item').length>=11 && document.querySelector('#copy:enabled'));
    await page.evaluate(()=>location.hash='#/comb/binomial-index');
    await page.waitForFunction(()=>document.querySelectorAll('.ref-item').length>=42);
    await search.fill('Vandermonde');
    assert(await cards.count()>0);
    await search.fill('');
    await page.locator('.ref-tabs button').getByText('整除',{exact:true}).click();
    assert(await cards.count()>=3);
    await page.evaluate(()=>location.hash='');
    const homeSearch=page.locator('#home input[type=search]');
    assert.equal(await page.locator('#templates option[value="game"]').textContent(),'博弈');
    for(const term of ['博弈','博弈论']){
      await homeSearch.fill(term);
      assert.equal(await page.locator('#cards a[href="#/game"] b').textContent(),'博弈');
      assert(await page.locator('#list a[href^="#/code/game/"]').count()>0);
    }
    const nav=page.locator('algo-navigation');
    await nav.locator('.find').click();
    await nav.locator('dialog input').fill('博弈论入门');
    await nav.locator('#results a[href="#/game/overview"]').click();
    await page.locator('.game-reader .paper h1').waitFor();
    assert.equal(await page.locator('.game-reader .paper h1').textContent(),'博弈入门与选题指南');
    assert.equal(await page.locator('.crumbs a[href="#/game"]').textContent(),'博弈');
    await page.evaluate(()=>location.hash='');
    for(const [term,lesson,header] of [
      ['cp::FenwickMax','fenwick_extrema','fenwick'],
      ['FenwickMinMax','fenwick_extrema','fenwick'],
      ['区间最小值','fenwick_extrema','fenwick'],
      ['RangeBIT','range_fenwick','range_fenwick'],
      ['RangeSegTree','range_segtree','range_segtree'],
    ]){
      await homeSearch.fill(term);
      await page.locator('#related a[href="#/ds/'+lesson+'"]').waitFor();
      assert.equal(await page.locator('#list a[href="#/code/ds/'+header+'"]').count(),1);
    }
    for(const term of ['right_runs','left_runs','等值分段']){
      await homeSearch.fill(term);
      for(const name of ['sparse_table','segtree','lazy_segtree']){
        await page.locator('#related a[href="#/ds/'+name+'"]').waitFor();
        assert.equal(await page.locator('#list a[href="#/code/ds/'+name+'"]').count(),1);
      }
    }
    await homeSearch.fill('cp::AreaOfUnionOfRectangles');
    await page.locator('#related a[href="#/ds/rectangle_union"]').waitFor();
    assert.equal(await page.locator('#list a[href="#/code/ds/rectangle_union"]').count(),1);
    assert.deepEqual(errors,[]);
    console.log('课程交互测试通过',counts);
  } finally {await browser.close()}
})().catch(e=>{console.error(e);process.exitCode=1});
