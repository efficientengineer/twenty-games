// node shot.js outdir WxH[t] : plays with real input and saves stills
const {chromium}=require('playwright');(async()=>{const[,,out,vp]=process.argv;const t=vp.endsWith('t'),[w,h]=vp.replace('t','').split('x').map(Number);
const b=await chromium.launch(),c=await b.newContext({viewport:{width:w,height:h},hasTouch:t,isMobile:t,deviceScaleFactor:1}),p=await c.newPage();const er=[];p.on('console',m=>m.type()==='error'&&er.push(m.text()));p.on('pageerror',e=>er.push(e.message));
await p.goto('file://'+require('path').join(__dirname,'..','index.html'));await p.waitForTimeout(400);const S=n=>p.screenshot({path:`${out}/${vp}-${n}.png`});await S('a-start');
const cd=t&&await c.newCDPSession(p),T=(ty,x,y)=>cd.send('Input.dispatchTouchEvent',{type:ty,touchPoints:ty==='touchEnd'?[]:[{x,y}]});
const D=(x,y)=>t?T('touchStart',x,y):p.mouse.move(x,y).then(()=>p.mouse.down()),M=(x,y)=>t?T('touchMove',x,y):p.mouse.move(x,y),U=()=>t?T('touchEnd'):p.mouse.up();
for(let i=0;i<4;i++){const x=w/2,y=h*.85;await D(x,y);await p.waitForTimeout(300);await M(x+(i%2?-60:60),t?y:h*.3);await p.waitForTimeout(900+i*250);await S('b-hold'+i);await U();await p.waitForTimeout(220);await S('c-fly'+i);
 for(let k=0;k<60;k++){const q=await p.evaluate(()=>st==='fly'&&balls.length?{x:(balls.find(b=>!b.done)||balls[0]).x*s+ox}:0);if(!q)break;if(!t)await M(q.x,y);else if(k===0){await D(x,y)}else{const j=await p.evaluate(()=>tx*s+ox);await T('touchMove',x+(q.x-j)/1.3,y);await T('touchEnd');await T('touchStart',x,y)}await p.waitForTimeout(40)}
 if(t)await U();await p.waitForTimeout(500)}
await S('d-after');console.log(JSON.stringify(await p.evaluate(()=>({score:S.score,shots:S.shots,wall:S.wall,st,log:S.log}))));
await D(w/2,h*.85);await p.waitForTimeout(6000);await S('e-dead0');await U();await p.waitForTimeout(1500);await S('f-over');
const ft=await p.evaluate(()=>new Promise(r=>{const a=[];let l=performance.now();const f=n=>{a.push(n-l);l=n;a.length<90?requestAnimationFrame(f):r(a.sort((x,y)=>x-y)[80])};requestAnimationFrame(f)}));
console.log('p90 frame',ft,'errors',er);await b.close()})();
