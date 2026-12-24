// Playwright play-through: node shot.js outDir
const{chromium}=require('playwright');const out=process.argv[2]||'/tmp/o';require('fs').mkdirSync(out,{recursive:true});
(async()=>{const br=await chromium.launch();for(const[nm,w,h,touch]of (process.argv[3]?[process.argv.slice(3).map(v=>+v||v)]:[['phone',390,844,1],['desk',1440,900,0],['small',360,640,1]])){
 const cx=await br.newContext({viewport:{width:w,height:h},hasTouch:!!touch,isMobile:!!touch});const p=await cx.newPage();const errs=[];p.on('console',m=>m.type()==='error'&&errs.push(m.text()));p.on('pageerror',e=>errs.push(e.message));p.on('request',r=>/^http/.test(r.url())&&errs.push('NET '+r.url()));
 await p.goto('file://'+__dirname+'/index.html');await p.waitForTimeout(500);await p.screenshot({path:`${out}/${nm}0.png`});
 if(process.env.LIFE)await p.evaluate(v=>{store.life=v.l;store.kit=v.k;start(false)},{l:+process.env.LIFE,k:+process.env.KITN||0});const cdp=await cx.newCDPSession(p);let n=0;
 const st=()=>p.evaluate(()=>{const r={mode,turn:g.turn,score:g.score,S,cx:null};if(mode!=='aim')return r;let b=-1;const sv=aimT;for(let X=0;X<=360;X+=24)for(let Y=120;Y<560;Y+=55){setAim(ox+X*S,oy+Y*S,false);const q=preview(g,aimT);if(!q.n)continue;let c=0,t=600;for(const k of g.nodes)if(carries(q.n,k)){c++;t=Math.min(t,k.y)}const v=(q.n.mum?c+10:c*.3)+Math.max(0,(330-t)/60)**2*3;if(v>b){b=v;r.cx=[ox+X*S,oy+Y*S]}}aimT=sv;return r});
 for(;n<(+process.env.MAX||200);){const s=await st();if(s.mode==='over')break;if(s.mode!=='aim'){await p.waitForTimeout(60);continue}
  const t=s.cx||[w/2,h/2];const off=touch?52*s.S:0,X=t[0]+(Math.random()-.5)*6,Y=Math.min(h-3,t[1]+off);
  if(touch){const T=(type,x,y)=>cdp.send('Input.dispatchTouchEvent',{type,touchPoints:type==='touchEnd'?[]:[{x,y}]});await T('touchStart',w/2,h-100);await T('touchMove',X,Y);await p.waitForTimeout(120);if(n===3||n===14||n===28)await p.screenshot({path:`${out}/${nm}aim${n}.png`});await T('touchEnd')}
  else if(n%4===3){await p.keyboard.down('ArrowLeft');await p.waitForTimeout(150);await p.keyboard.up('ArrowLeft');await p.keyboard.press(' ')}
  else{await p.mouse.move(X,Y);await p.waitForTimeout(120);if(n===4||n===14||n===28)await p.screenshot({path:`${out}/${nm}aim${n}.png`});await p.mouse.down();await p.mouse.up()}
  n++;if(n===2||n===5||n===12){await p.waitForTimeout(430);await p.screenshot({path:`${out}/${nm}fly${n}.png`})}}
 await p.waitForTimeout(400);await p.screenshot({path:`${out}/${nm}dead.png`});await p.waitForTimeout(1300);await p.screenshot({path:`${out}/${nm}over.png`});
 const s=await st();console.log(nm,'shots',n,'turn',s.turn,'score',s.score,'errors',errs);
 const ft=await p.evaluate(()=>new Promise(r=>{let a=performance.now();for(let i=0;i<200;i++)draw();x.getImageData(0,0,1,1);r((performance.now()-a)/200)}));console.log(' draw ms',ft.toFixed(2));
 if(touch){await p.touchscreen.tap(w/2,h*.3)}else await p.keyboard.press(' ');await p.waitForTimeout(400);console.log(' restarted',(await st()).mode);await cx.close()}
await br.close()})();
