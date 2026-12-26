// The walk, picture by picture: the clock is turned by hand. node tools/walk.mjs out size [pictures] [ms between] [bite] -> out.jpg-ready pngs out-<n>.png
import {createRequire} from 'module';const {chromium}=createRequire(import.meta.url)('playwright');const [out,k='0',n='8',ms='33',how='']=process.argv.slice(2);
const b=await chromium.launch({args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader','--ignore-gpu-blocklist']});
const p=await (await b.newContext({viewport:{width:900,height:600}})).newPage();p.on('pageerror',e=>console.log(e.message));p.on('console',m=>/error/i.test(m.text())&&console.log(m.text()));
await p.addInitScript(()=>{localStorage.wild3=0;localStorage.wild0=8;let q=[],t=1000;const now=()=>t;performance.now=now;window.requestAnimationFrame=f=>q.push(f);window.tick=(ms,n=1)=>{for(let i=0;i<n;i++){t+=ms;const r=q;q=[];r.forEach(f=>f(t))}}});
await p.goto('file://'+process.cwd()+'/build/index.html');for(let i=0;i<40&&!await p.evaluate(()=>{tick(16);return window.READY});i++)await p.waitForTimeout(100);
await p.evaluate(k=>{X.start(8,0,1);X.land(0);X.size(0,k,[30,200,800,4000][k]);tick(16.7,200)},+k);await p.keyboard.down('KeyW');await p.evaluate(()=>tick(16.7,60));await p.evaluate(()=>X.orbit(1.35,1));await p.evaluate(()=>tick(16.7,2));
if(how==='stop')await p.keyboard.up('KeyW');if(how==='turn'){await p.keyboard.up('KeyW');await p.keyboard.down('KeyD')}
if(how==='bite'){await p.keyboard.up('KeyW');await p.evaluate(()=>{document.getElementById('c').dispatchEvent(new MouseEvent('mousedown',{button:0,bubbles:true}));tick(16.7,45)});await p.evaluate(()=>window.dispatchEvent(new MouseEvent('mouseup',{button:0,bubbles:true})))}
const v=[];for(let i=0;i<+n;i++){await p.evaluate(ms=>tick(ms/2,2),+ms);await p.screenshot({path:`${out}-${i}.png`});v.push(await p.evaluate(()=>X.stat(7)/10))}console.log(how||'walk',v.join(' '));await b.close();
