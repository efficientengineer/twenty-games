// plays the real page with real mouse / touch / keys. usage: node play.js out-dir [maxTrays]
const {chromium}=require('playwright');const {plan}=require('./bots.js');const Eng=require('./engine.js');
const out=process.argv[2],max=+process.argv[3]||5;
const mirror=s=>{const g=Object.assign(Object.create(Eng.Game.prototype),s);g.cfg={...Eng.CFG};const f=p=>({...p,s:Eng.shape(p.s)});g.rack=s.rack.map(f);g.inc=s.inc.map(f);g.r=()=>.5;return g};
(async()=>{const b=await chromium.launch();
for(const [name,w,h,touch] of [['phone',390,844,1],['desk',1440,900,0],['phoneland',844,390,1]]){
  const c=await b.newContext({viewport:{width:w,height:h},hasTouch:!!touch,isMobile:!!touch,deviceScaleFactor:touch?2:1});const p=await c.newPage();const errs=[];p.on('pageerror',e=>errs.push(e.message));p.on('console',m=>m.type()=='error'&&errs.push(m.text()));p.on('request',r=>{if(!r.url().startsWith('file:'))errs.push('NET '+r.url())});
  const cdp=await c.newCDPSession(p);const T=(type,x,y)=>cdp.send('Input.dispatchTouchEvent',{type,touchPoints:type=='touchEnd'?[]:[{x,y}]});
  const dn=(x,y)=>touch?T('touchStart',x,y):p.mouse.move(x,y).then(()=>p.mouse.down()),mv=(x,y)=>touch?T('touchMove',x,y):p.mouse.move(x,y),up=()=>touch?T('touchEnd'):p.mouse.up();
  await p.goto('file://'+__dirname+'/../index.html');await p.evaluate(()=>start('free',77));await p.waitForTimeout(500);await p.screenshot({path:`${out}/${name}-0.png`});
  let shots=1;const stat=()=>p.evaluate(()=>({t:g.t,score:g.score,over:g.over,phase,stuck:g.stuck()}));
  for(let guard=0;guard<80;guard++){
    let s=await stat();if(s.over||s.t>=max)break;if(s.phase!='play'){await p.waitForTimeout(200);continue}
    const st=await p.evaluate(()=>({t:g.t,free:g.free,tray:g.tray,next:g.next,rack:g.rack.map(q=>({s:q.s.c,mine:q.mine})),inc:g.inc.map(q=>({s:q.s.c})),corked:0,used:g.used,snips:0,score:0}));
    const path=plan.planner(mirror(st)).path;if(!path.length){console.log('no path');break}const [i,m]=path[0];
    // rotate by tapping until the mask is reachable
    for(let r=0;r<4;r++){const ok=await p.evaluate(([i,m])=>{const q=g.rack[i];vcells(q);const c=cells(m),x=Math.min(...c.map(a=>a[0])),y=Math.min(...c.map(a=>a[1]));return norm(c).join()==norm(q.vc).join()},[i,m]);if(ok)break;
      const s=await p.evaluate(i=>slots[i],i);await dn(s[0]+s[2]/2,s[1]+s[3]/2);await up();await p.waitForTimeout(30)}
    const q=await p.evaluate(([i,m])=>{const s=slots[i],c=cells(m),x=Math.min(...c.map(a=>a[0])),y=Math.min(...c.map(a=>a[1])),o=g.rack[i];return{sx:s[0]+s[2]/2,sy:s[1]+s[3]/2,x:TX+(x+o.w/2)*C,y:TY+(y+o.h/2)*C,w:o.w*C,h:o.h*C,land}},[i,m]);
    let tx=q.x,ty=q.y;if(touch){if(q.land)tx+=q.w/2+34;else ty+=q.h/2+38}
    await dn(q.sx,q.sy);for(let k=1;k<=5;k++){await mv(q.sx+(tx-q.sx)*k/5,q.sy+(ty-q.sy)*k/5);await p.waitForTimeout(16)}
    if(s.t>0&&shots<4){await p.waitForTimeout(120);await p.screenshot({path:`${out}/${name}-${shots++}.png`})}
    const before=await p.evaluate(()=>g.free);await up();const after=await p.evaluate(()=>g.free);if((before&~after)!=m)console.log(name,'MISPLACED',m,before&~after);
    await p.waitForTimeout(60);if((await stat()).phase=='hold'){await p.waitForTimeout(330);if(s.t<2){for(const d of[0,200,250]){await p.waitForTimeout(d);await p.screenshot({path:`${out}/${name}-drop${s.t}-${d}.png`})}}}
  }
  console.log(name,JSON.stringify(await stat()));
  if(!(await stat()).over){await p.evaluate(()=>{while(!g.over){while(!g.stuck()){let d=0;g.rack.forEach((q,i)=>{if(!d)for(const m of q.s.all)if(!(m&~g.free)){g.place(i,m);d=1;break}});if(!d)break}dropTray()}held=hov=null})}
  await p.waitForTimeout(350);await p.screenshot({path:`${out}/${name}-over0.png`});await p.waitForTimeout(1500);await p.screenshot({path:`${out}/${name}-over1.png`});
  await p.keyboard.press('Enter');await p.waitForTimeout(200);console.log(name,'restart',(await stat()).over===false);
  if(!touch){await p.keyboard.press('1');await p.keyboard.press('ArrowLeft');await p.keyboard.press('r');await p.keyboard.press('Enter');console.log('keys used',await p.evaluate(()=>g.used))}
  const ft=await p.evaluate(()=>{const a=[];for(let i=0;i<200;i++){const t=performance.now();draw(.016);a.push(performance.now()-t)}a.sort((x,y)=>x-y);return[a[100],a[190]].map(x=>+x.toFixed(2))});console.log(name,'draw ms p50/p95',ft,'errors',errs);
  await c.close()}
await b.close()})();
