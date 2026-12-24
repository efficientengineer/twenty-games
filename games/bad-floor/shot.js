// node shot.js outDir : plays with real mouse, touch and keys, saves stills, reports errors and frame time
const {chromium}=require('playwright'),out=process.argv[2]||'.';
(async()=>{const b=await chromium.launch();
for(const [w,h,m,nm] of [[390,844,1,'p'],[1440,900,0,'d']].filter(a=>!process.argv[3]||a[3]===process.argv[3])){const c=await b.newContext({viewport:{width:w,height:h},hasTouch:!!m,isMobile:!!m});const p=await c.newPage();p.on('console',e=>e.type()==='error'&&console.log(nm,'ERR',e.text()));p.on('pageerror',e=>console.log(nm,'ERR',e.message));
 await p.goto('file://'+__dirname+'/index.html');await p.evaluate(()=>{window.ft=[];let l=performance.now();const d=draw;window.dt=[];draw=x=>{const a=performance.now();d(x);dt.push(performance.now()-a)};(function f(n){ft.push(n-l);l=n;requestAnimationFrame(f)})(l)});
 let shots=0,t0=Date.now(),hold=0;while(Date.now()-t0<110000){
  const a=await p.evaluate(()=>{if(S.over)return{over:1};let r=null,bn=0;for(let f=0;f<4;f++)for(let c=0;c<6;c++){const n=S.rows[f][c]?count(S,f,c):0;if(n>bn&&(n>1||f>1)){bn=n;r={x:X0+(c+.5)*B,y:fy(f)-.3*B,f,c,n}}}return r&&{...r,t:S.t}});
  if(a&&a.over)break;if(a){if(m)await p.touchscreen.tap(a.x,a.y);else if(a.f%2)await p.keyboard.press(['123456','qwerty','asdfgh','zxcvbn'][a.f][a.c]);else await p.mouse.click(a.x,a.y);
   if(a.n>1&&shots<6){await p.waitForTimeout(110);await p.screenshot({path:`${out}/${nm}${shots++}.png`})}}
  await p.waitForTimeout(140)}
 console.log(nm,await p.evaluate(()=>{const s=a=>{a=a.slice(5).sort((x,y)=>x-y);return[a[a.length>>1].toFixed(1),a[a.length*.99|0].toFixed(1)]};return JSON.stringify({score:S.score,t:S.t,out:S.out,frame:s(ft),draw:s(dt)})}));
 await p.waitForTimeout(500);await p.screenshot({path:`${out}/${nm}_door.png`});await p.waitForTimeout(1900);await p.screenshot({path:`${out}/${nm}_over.png`});
 if(m)await p.touchscreen.tap(w/2-40,h/2+3.5*w/7+20);else await p.keyboard.press('Space');await p.waitForTimeout(400);console.log(nm,'restarted',await p.evaluate(()=>!S.over&&S.t));
}await b.close()})();
