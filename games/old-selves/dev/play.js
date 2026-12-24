// a bot steers the real page; saves shots of key moments. node play.js out seed trait bot w h
const {chromium}=require('playwright'),fs=require('fs');const [,,out,seed,trait,bot,w,h]=process.argv;(async()=>{const b=await chromium.launch(),cx=await b.newContext({viewport:{width:+w,height:+h}}),p=await cx.newPage();p.on('console',m=>console.log(m.type(),m.text()));p.on('pageerror',e=>console.log('ERR',e.message));
await p.goto('file://'+require('path').resolve(__dirname,'../index.html'));await p.evaluate(()=>{window.CORE={newGame,step,P,W,H,DT,RSTEPS,ROUNDS,TAU,rng,stepPos,lenSteps,tailSteps,inPoly,area,bodyHit,startRound}});
await p.addScriptTag({content:'{'+fs.readFileSync(__dirname+'/bots.js','utf8')+'}'});
await p.evaluate(([seed,trait,bot])=>{const B=BOT.bots[bot],m=B.init();want=()=>g.a+Math.max(-1,Math.min(1,B.act(g,m)))*P.TURN*DT*2;sv.skin=+trait;begin(false,+seed);
 window.costs=[];window.ivs=[];const d0=draw;let l=0;draw=(a,t)=>{const z=performance.now();d0(a,t);costs.push(performance.now()-z);ivs.push(t-l);l=t}},[seed,trait,bot]);
const names={};const shot=async n=>{if(names[n])return;names[n]=1;await p.screenshot({path:`${out}/${n}.png`})};
for(let k=0;k<4000;k++){const s=await p.evaluate(()=>({mode,i:g.i,r:g.round,rw,fx:Math.min(...fx.map(f=>f.t)),k:Math.max(0,...log.filter(x=>x))}));
 if(s.mode=='end')break;if(s.rw>.1&&s.rw<.5)await shot('rewind'+s.r);if(s.fx<.45)await shot('ring'+s.r);if(s.i>380&&s.i<460)await shot('mid'+s.r);await p.waitForTimeout(40)}
await p.waitForTimeout(1200);await p.screenshot({path:`${out}/end.png`});
console.log(await p.evaluate(()=>{const q=a=>{a.sort((x,y)=>x-y);return[a[a.length>>1].toFixed(2),a[a.length*.95|0].toFixed(2),a[a.length*.99|0].toFixed(2)]};return JSON.stringify({score:g.score,log,dead:g.dead,round:g.round,draw:q(costs),frame:q(ivs)})}));await b.close()})()
