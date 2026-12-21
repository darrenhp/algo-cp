export const panels = [
`<div class="lab-panel" id="cat-mouse-lab">
        <div class="lab-controls">
          <span class="control-pair">
            <label for="cm-preset">预设图：</label>
            <select id="cm-preset" class="lab-select">
              <option value="lc913">经典 LeetCode 913 图（含 Draw 环）</option>
              <option value="trap">双环陷阱图（Cat 防守成环）</option>
              <option value="grid6">多分支网格陷阱（6 点环网）</option>
              <option value="line">树形通道 0-1-2-3-4（无环必分胜负）</option>
            </select>
          </span>
          <span class="control-pair">
            <label for="cm-turn">查看回合：</label>
            <select id="cm-turn" class="lab-select">
              <option value="0">Mouse 回合 (t=0)</option>
              <option value="1">Cat 回合 (t=1)</option>
            </select>
          </span>
          <div class="btn-group">
            <button type="button" class="btn primary" id="cm-step">单步逆推</button>
            <button type="button" class="btn" id="cm-play">自动演示 ▶</button>
            <button type="button" class="btn" id="cm-run">运行至收敛</button>
            <button type="button" class="btn" id="cm-reset">重置</button>
          </div>
        </div>
        <div class="lab-split">
          <div>
            <svg id="cm-svg" class="svg-stage" viewBox="0 0 480 300" role="img" aria-label="猫鼠追逐图与节点选择画布"></svg>
            <p style="margin-block-start:0.5rem;font-size:0.84rem;color:var(--text-secondary)">
              交互提示：点击图中节点切换 <strong>Mouse (M)</strong> 与 <strong>Cat (C)</strong> 位置（Shift+点击或右侧按钮切换目标）；绿圈 <strong>0</strong> 为鼠洞，绿色虚线边为 <code>best_strategy</code>。
            </p>
          </div>
          <div class="state-inspector" id="cm-inspector" aria-live="polite"></div>
        </div>
      </div>`,
`<div class="lab-panel" id="nimber-lab">
        <div class="lab-controls">
          <span class="control-pair">
            <label for="nim-a">a =</label>
            <input type="text" id="nim-a" class="lab-input mono" value="256" size="14">
          </span>
          <span class="control-pair">
            <label for="nim-b">b =</label>
            <input type="text" id="nim-b" class="lab-input mono" value="256" size="14">
          </span>
          <button type="button" class="btn primary" id="nim-calc">计算 a⊕b · a⊗b · a⁻¹ · √a · x²+x=a</button>
        </div>
        <div id="nim-output" class="state-inspector" aria-live="polite"></div>
        <h3 style="margin-block-start:1rem">Turning Corners SG 值表 $g(x,y) = x \\otimes y$（$0 \\le x,y &lt; 16$）</h3>
        <div id="nim-table-wrap"></div>
      </div>`,
`<div class="lab-panel" id="hackenbush-lab">
        <div class="lab-controls">
          <span class="control-pair">
            <label for="sur-l">Left 集合 $L$：</label>
            <input type="text" id="sur-l" class="lab-input mono" value="0, 0.5" size="12">
          </span>
          <span class="control-pair">
            <label for="sur-r">Right 集合 $R$：</label>
            <input type="text" id="sur-r" class="lab-input mono" value="1" size="12">
          </span>
          <button type="button" class="btn primary" id="sur-eval">求 $\\{L \\mid R\\}$ 值与温度</button>
        </div>
        <div id="sur-output" class="state-inspector" aria-live="polite"></div>

        <h3 style="margin-block-start:1.25rem">可点击 Hackenbush 树（点击任意边删除它及不连通悬空子树）</h3>
        <div class="lab-controls">
          <button type="button" class="btn" id="hb-reset">恢复默认混合树</button>
          <span id="hb-status" class="badge level-adv"></span>
        </div>
        <svg id="hb-svg" class="svg-stage" viewBox="0 0 480 240" role="img" aria-label="交互式 Hackenbush 树画布"></svg>
      </div>`,
`<div class="lab-panel" id="sg-moore-lab">
        <div class="lab-controls">
          <span class="control-pair">
            <label for="sg-sub-set">可取石子集合 S：</label>
            <input type="text" id="sg-sub-set" class="lab-input mono" value="1, 3, 4" size="14">
          </span>
          <button type="button" class="btn primary" id="sg-detect-btn">计算前 48 项并探测 SG 周期</button>
        </div>
        <div id="sg-period-out" class="state-inspector" aria-live="polite"></div>

        <div class="lab-controls" style="margin-block-start:1.1rem">
          <span class="control-pair">
            <label for="moore-piles">石子堆：</label>
            <input type="text" id="moore-piles" class="lab-input mono" value="5, 5, 5" size="14">
          </span>
          <span class="control-pair">
            <label for="moore-k">最多同时选 k =</label>
            <input type="number" id="moore-k" class="lab-input mono" value="2" min="1" max="10" style="inline-size:4.5rem">
          </span>
          <button type="button" class="btn primary" id="moore-check-btn">检验 Moore Nimₖ</button>
        </div>
        <div id="moore-out" class="state-inspector" aria-live="polite"></div>
      </div>`,
`<div class="lab-panel" id="nash-shapley-lab">
        <div class="lab-controls">
          <span class="control-pair">
            <label for="nash-preset">双矩阵预设：</label>
            <select id="nash-preset" class="lab-select">
              <option value="bos">性别之战 (2,1 / 0,0 / 0,0 / 1,2)</option>
              <option value="pd">囚徒困境 (3,3 / 0,5 / 5,0 / 1,1)</option>
              <option value="chicken">胆小鬼博弈 (0,0 / -1,1 / 1,-1 / -5,-5)</option>
            </select>
          </span>
          <span class="control-pair">
            <label>(R1,C1):</label>
            <input type="number" id="n-a00" class="lab-input mono" value="2" style="inline-size:3.2rem">
            <input type="number" id="n-b00" class="lab-input mono" value="1" style="inline-size:3.2rem">
          </span>
          <span class="control-pair">
            <label>(R1,C2):</label>
            <input type="number" id="n-a01" class="lab-input mono" value="0" style="inline-size:3.2rem">
            <input type="number" id="n-b01" class="lab-input mono" value="0" style="inline-size:3.2rem">
          </span>
          <span class="control-pair">
            <label>(R2,C1):</label>
            <input type="number" id="n-a10" class="lab-input mono" value="0" style="inline-size:3.2rem">
            <input type="number" id="n-b10" class="lab-input mono" value="0" style="inline-size:3.2rem">
          </span>
          <span class="control-pair">
            <label>(R2,C2):</label>
            <input type="number" id="n-a11" class="lab-input mono" value="1" style="inline-size:3.2rem">
            <input type="number" id="n-b11" class="lab-input mono" value="2" style="inline-size:3.2rem">
          </span>
          <button type="button" class="btn primary" id="nash-solve-btn">求安全水平与全部 Nash 均衡</button>
        </div>
        <div id="nash-out" class="state-inspector" aria-live="polite"></div>

        <div class="lab-controls" style="margin-block-start:1.1rem">
          <span class="control-pair">
            <label for="shapley-preset">三人联盟预设：</label>
            <select id="shapley-preset" class="lab-select">
              <option value="glove">手套博弈 (1左手 vs 2,3右手)</option>
              <option value="majority">多数表决简单博弈</option>
              <option value="airport">合作航道 / 核心非空算例</option>
            </select>
          </span>
          <span class="control-pair"><label>v(1)=</label><input type="number" id="sh-1" class="lab-input mono" value="0" style="inline-size:3.2rem"></span>
          <span class="control-pair"><label>v(2)=</label><input type="number" id="sh-2" class="lab-input mono" value="0" style="inline-size:3.2rem"></span>
          <span class="control-pair"><label>v(3)=</label><input type="number" id="sh-3" class="lab-input mono" value="0" style="inline-size:3.2rem"></span>
          <span class="control-pair"><label>v(12)=</label><input type="number" id="sh-12" class="lab-input mono" value="1" style="inline-size:3.2rem"></span>
          <span class="control-pair"><label>v(13)=</label><input type="number" id="sh-13" class="lab-input mono" value="1" style="inline-size:3.2rem"></span>
          <span class="control-pair"><label>v(23)=</label><input type="number" id="sh-23" class="lab-input mono" value="0" style="inline-size:3.2rem"></span>
          <span class="control-pair"><label>v(123)=</label><input type="number" id="sh-123" class="lab-input mono" value="1" style="inline-size:3.2rem"></span>
          <button type="button" class="btn primary" id="shapley-solve-btn">算 Shapley Value 与 Core</button>
        </div>
        <div id="shapley-out" class="state-inspector" aria-live="polite"></div>
      </div>`,
`<div id="play-bot-lab"></div>`,
`<div id="omnibus-lab"></div>`
];
