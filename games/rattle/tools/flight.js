const {chromium}=require('playwright');(async()=>{const b=await chromium.launch(),p=await b.newPage({viewport:{width:390,height:844}});p.on('pageerror',e=>console.log(e.message));await p.goto('file:///home/claude/twenty-games/games/rattle/index.html');
const cd=await p.context().newCDPSession(p);await p.evaluate(()=>{sv.un=127;sv.type=6;start();for(let i=0;i<5;i++)newRow(S);drop=0});await p.waitForTimeout(300);
await p.mouse.move(195,640);await p.mouse.down();await p.mouse.move(255,560);await p.waitForFunction(()=>S.nr>=13,null,{polling:'raf'});await p.screenshot({path:'/tmp/s/w0.png'});await p.mouse.up();
for(let i=1;i<=8;i++){const x=await p.evaluate(()=>balls[0].x*s+ox);await p.mouse.move(x,700);await p.screenshot({path:`/tmp/s/w${i}.png`});await p.waitForTimeout(i>4?150:20)}
await p.evaluate(()=>{S.wall=[1,1];S.hp.fill(1);S.mt.fill(0);st='idle'});await p.mouse.move(195,560);await p.mouse.down();await p.waitForTimeout(260);await p.mouse.up();
for(let i=1;i<200;i++){const q=await p.evaluate(()=>st==='fly'?balls[0].x*s+ox:0);if(!q)break;await p.mouse.move(q,700);await p.waitForTimeout(15)}
for(let i=0;i<3;i++){await p.screenshot({path:`/tmp/s/x${i}.png`});await p.waitForTimeout(170)}
await p.waitForTimeout(1500);await p.screenshot({path:'/tmp/s/x3.png'});
await cd.send('Emulation.setCPUThrottlingRate',{rate:4});await p.evaluate(()=>{start();for(let i=0;i<5;i++)newRow(S)});await p.waitForTimeout(300);await p.mouse.move(195,560);await p.mouse.down();
console.log(await p.evaluate(()=>new Promise(r=>{let n=0,t=0,m=0;const f=()=>{const a=performance.now();draw();const d=performance.now()-a;t+=d;m=Math.max(m,d);++n<60?requestAnimationFrame(f):r({avgDraw4x:t/n,max:m,nr:S.nr})};f()})));await b.close()})()
