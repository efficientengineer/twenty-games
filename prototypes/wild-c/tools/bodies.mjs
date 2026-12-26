// The four bodies from the front, the side, and biting. node tools/bodies.mjs out-prefix -> -<size>-<view>.png
import {createRequire} from 'module';const {chromium}=createRequire(import.meta.url)('playwright');const out=process.argv[2];
const b=await chromium.launch({args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader','--ignore-gpu-blocklist']});
const one=async k=>{const p=await (await b.newContext({viewport:{width:640,height:400}})).newPage();p.on('pageerror',e=>console.log(e.message));await p.addInitScript(()=>{localStorage.wild3=0;localStorage.wild0=8});await p.goto('file://'+process.cwd()+'/build/index.html');await p.waitForFunction('window.READY',null,{timeout:9000});await p.waitForTimeout(300);await p.mouse.click(320,140);await p.waitForTimeout(400);
 await p.evaluate(([k,m])=>{X.size(0,k,m)},[k,[5,200,800,4000][k]]);await p.keyboard.down('KeyW');await p.waitForTimeout(k>1?3000:1200);
 for(const [n,a,j] of [['front',2.5,0],['side',1.5,0],['bite',2.2,1]]){if(j){await p.evaluate(()=>document.getElementById('c').dispatchEvent(new MouseEvent('mousedown',{button:0,bubbles:true})));await p.waitForTimeout(k>1?2500:900)}await p.evaluate(a=>X.orbit(a,1),a);await p.waitForTimeout(350);await p.screenshot({path:`${out}-${k}-${n}.png`})}await p.context().close()};
await Promise.all([one(0),one(1)]);await Promise.all([one(2),one(3)]);await b.close();
