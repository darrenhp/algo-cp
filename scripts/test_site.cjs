// 运行前从 dist 启动静态服务。可选参数为站点根地址。
const {chromium}=require('playwright-core');
const assert=require('node:assert/strict');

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

(async()=>{
  const browser=await chromium.launch({channel:'chrome'});
  try {
    const page=await browser.newPage({viewport:{width:1920,height:1080}});
    page.setDefaultTimeout(9000);
    const errors=[];
    page.on('pageerror',e=>errors.push(e.message));
    await page.goto((process.argv[2]||'http://127.0.0.1:8000/')+'?test='+Date.now()+'#/ds/string_hash_monoid');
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
    await checkGameReader(page);
    const counts=await page.evaluate(async()=>{
      const counts={};
      for(const group of ['ds','dp','comb','greedy','string']){
        const {mount}=await import('./experiments/'+group+'.js?v=1');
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
    await page.locator('#home input[type=search]').fill('cp::AreaOfUnionOfRectangles');
    await page.locator('#related a[href="#/ds/rectangle_union"]').waitFor();
    assert.equal(await page.locator('#list a[href="#/code/ds/rectangle_union"]').count(),1);
    assert.deepEqual(errors,[]);
    console.log('课程交互测试通过',counts);
  } finally {await browser.close()}
})().catch(e=>{console.error(e);process.exitCode=1});
