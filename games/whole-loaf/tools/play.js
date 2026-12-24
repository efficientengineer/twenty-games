// node tools/play.js touch|mouse|keys outDir [skill 0-1] : plays with real input events and takes stills
const{chromium}=require('playwright'),path=require('path');const[,,mode='touch',out='.',skill='1']=process.argv;
(async()=>{const br=await chromium.launch();const vp=mode==='touch'?{width:390,height:844}:{width:1440,height:900};
const cx=await br.newContext({viewport:vp,deviceScaleFactor:mode==='touch'?2:1,hasTouch:mode==='touch',isMobile:mode==='touch'});const p=await cx.newPage();const errs=[];p.on('pageerror',e=>errs.push(e.message));p.on('console',m=>m.type()==='error'&&errs.push(m.text()));
await p.goto('file://'+path.join(__dirname,'../index.html'));await p.waitForTimeout(500);await p.screenshot({path:`${out}/${mode}-start.png`});
await p.evaluate(()=>{window.ft=[];let l=performance.now();(function f(t){ft.push(t-l);l=t;requestAnimationFrame(f)})(l);const d=draw;window.dt=[];draw=function(){const a=performance.now();d();dt.push(performance.now()-a)}});
const c=await cx.newCDPSession(p);let tx=200,ty=700,down=0;const T=(type,x,y)=>c.send('Input.dispatchTouchEvent',{type,touchPoints:type==='touchEnd'?[]:[{x,y}]});
let held={},shots={},over=0,runs=[];const t0=Date.now();
while(Date.now()-t0<130000){const s=await p.evaluate(()=>({m:S.m,mode:S.mode,st:S.stage,x:S.b.x,y:S.b.y,buns:S.buns,l:S.loaf,n:S.nest,per:panic,sc,ox,oy,dpr,shown,score:S.score,got:S.bunsGot,left:S.left,t:S.t,lastN}));
 const key=s.mode==='go'?(s.m>0?(s.per>5?'swarm':'carry')+s.st:'empty'+s.st):s.mode+(s.shown?'end':'freeze');if(!shots[key]){shots[key]=1;await p.screenshot({path:`${out}/${mode}-${key}.png`})}
 if(s.mode!=='go'){if(s.shown){runs.push([s.mode,Math.round(s.score),s.left.length,Math.round(s.t)]);if(over++)break;await p.waitForTimeout(500);if(mode==='touch'){if(down){await T('touchEnd');down=0}await T('touchStart',30,60);await T('touchEnd')}else if(mode==='mouse'){await p.mouse.click(30,450)}else await p.keyboard.press('Space');await p.waitForTimeout(100)}else await p.waitForTimeout(50);continue}
 let g=s.m>0?s.n:s.l;if(s.m>0&&s.per<3&&s.got%4<2){let d=170;for(const b of s.buns){const e=Math.hypot(b.x-s.x,b.y-s.y);if(e<d){d=e;g=b}}}
 let dx=g.x-s.x,dy=g.y-s.y,d=Math.hypot(dx,dy)||1;dx/=d;dy/=d;const tap=s.m>0&&s.per>=3&&+skill>Math.random();
 if(mode==='touch'){if(tap){if(down){await T('touchEnd');down=0}await T('touchStart',tx,ty);await T('touchEnd')}if(!down){tx=200;ty=700;await T('touchStart',tx,ty);down=1}await T('touchMove',tx+dx*40,ty+dy*40);}
 else if(mode==='mouse'){await p.mouse.move((s.ox+(s.x+dx*60)*s.sc)/s.dpr,(s.oy+(s.y+dy*60)*s.sc)/s.dpr);if(tap)await p.mouse.click((s.ox+(s.x+dx*60)*s.sc)/s.dpr,(s.oy+(s.y+dy*60)*s.sc)/s.dpr)}
 else{const w={ArrowRight:dx>.38,ArrowLeft:dx<-.38,ArrowDown:dy>.38,ArrowUp:dy<-.38};for(const k in w)if(w[k]!==!!held[k]){held[k]=w[k];await p.keyboard[w[k]?'down':'up'](k)}if(tap)await p.keyboard.press('Space')}
 await p.waitForTimeout(110)}
console.log(mode,'runs',JSON.stringify(runs),'errors',errs,await p.evaluate(()=>{const q=(a,f)=>+a.sort((x,y)=>x-y)[a.length*f|0].toFixed(1);return{frame50:q(ft,.5),frame95:q(ft,.95),draw50:q(dt,.5),draw95:q(dt,.95)}}));await br.close()})();
