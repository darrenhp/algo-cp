import {panels} from './game/js/lab-markup.js';
import {initGame} from './game/js/lab-interactive.js';

const experiments=['猫鼠追逐','Nimber 运算','超现实数与删边','SG 与 Moore Nim','均衡与联盟','人机对弈','硬币、谎言与追逃'];
export function mountGame(host){
  const frame=document.createElement('div');
  frame.className='game-room';
  frame.innerHTML='<div class="game-picker" role="group" aria-label="博弈实验"></div><div class="game-stage"></div>';
  host.append(frame);
  const picker=frame.firstElementChild,stage=frame.lastElementChild;
  let close,current=-1;
  function select(index){
    if(current===index)return;
    close?.();
    current=index;
    [...picker.children].forEach((b,i)=>b.setAttribute('aria-pressed',String(i===index)));
    stage.innerHTML=panels[index];
    const panel=stage.firstElementChild;
    if(index===0){
      const form=panel.firstElementChild;
      form.insertAdjacentHTML('afterbegin','<h3>初始局面</h3>');
      const inspector=panel.querySelector('#cm-inspector');
      form.append(inspector);
      const plot=panel.querySelector('.lab-split');
      plot.insertAdjacentHTML('afterbegin','<h3>状态图</h3>');
    }
    if(index===1 || index===2){
      const nodes=[...panel.children];
      const left=document.createElement('section'),right=document.createElement('section');
      left.append(...nodes.slice(0,2));right.append(...nodes.slice(2));
      panel.append(left,right);
    }
    window.renderMathInElement?.(panel,{delimiters:[{left:'$',right:'$',display:false}],throwOnError:false});
    close=initGame(index);
  }
  experiments.forEach((title,i)=>{
    const button=document.createElement('button');
    button.textContent=title;
    button.onclick=()=>select(i);
    picker.append(button);
  });
  select(0);
  return ()=>close?.();
}
