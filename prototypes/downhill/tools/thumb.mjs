import {createRequire} from 'module';import fs from 'fs';const {chromium}=createRequire(import.meta.url)('playwright');
const G=new URL('..',import.meta.url).pathname,N=+(process.argv[2]||1256),only=process.argv[3];
// node tools/thumb.mjs [size] [names]: Poki's still pictures, posed in the real game, into store/. az: where the camera stands, 0 is down the hill
const V={"thumb": {"ramp": 10, "ds": 2, "up": 3.6, "grab": 1, "fov": 0.63, "snow": 22, "wear": 0, "sun": [0.55, 0.6, 0.75], "cam": [3.5, 2.6, -0.75], "at": [-0.02, 0.66, 0], "a": 1.1, "roll": -0.25, "left": 72, "lap": 0}, "thumb-day": {"ramp": 10, "ds": 2, "up": 3.6, "grab": 1, "fov": 0.63, "snow": 22, "wear": 0, "sun": [0.55, 0.6, 0.75], "cam": [3.5, 2.3, -0.6], "at": [-0.02, 0.66, 0], "a": 0.8, "roll": -0.25, "left": 200, "lap": 0}};
const b=await chromium.launch({args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader','--allow-file-access-from-files']});const p=await b.newPage({viewport:{width:N,height:N}});p.on('pageerror',e=>console.log('ERR',e.message));
await p.route('**/js/draw.js',r=>{let s=fs.readFileSync(G+'js/draw.js','utf8');const a=s.replace("  const f=1/Math.tan(fv/2)","  if(window.CAM){const q=CAM;fv=q.fov;for(let i=0;i<3;i++)eye[i]=q.e[i];at=q.a}\n  const f=1/Math.tan(fv/2)").replace("const ro=(menu==='run'?p.roll||0:0)","const ro=window.CAM?.roll??0").replace(",sun=nrm([-.62,.24+.42*dk,-.5])",",sun=nrm(window.CAM?.sun||[-.62,.24+.42*dk,-.5])");if(!a.includes('window.CAM)')||!a.includes('CAM?.sun'))console.log('PATCH MISSED');r.fulfill({contentType:'text/javascript',body:a})});
await p.goto('file://'+G+'index.html');await p.waitForTimeout(800);await p.keyboard.press('KeyA');await p.waitForTimeout(400);
await p.addStyleTag({content:'body>*:not(canvas){visibility:hidden!important}'});
await p.evaluate(()=>{window.HOLD=1;for(const l of LETTERS)l.got=1;PR=1;size?.();cv.width=cv.height=innerWidth});
for(const k in V){if(only&&!only.split(',').includes(k))continue;await p.evaluate(v=>{const r=ramps[v.ramp],q=P;q.lap=v.lap;SC.left=v.left;q.s=r.s+v.ds;q.x=r.x+(v.dx||0);q.y=bil(H,q.x,q.s)-SL*q.s+v.up;q.air=1;q.ttg=1;q.grind=null;q.fall=0;q.a=v.a||0;q.spin=v.spin||0;q.flip=v.flip||0;q.grab=v.grab;q.v=[0,2,20];q.n=[0,1,0];q.lean=0;if(v.wear!=null)RD.wear?.(v.wear);
 const [d,az,h]=v.cam,e=[q.x+Math.sin(az)*d,q.y+h,-(q.s+Math.cos(az)*d)];window.CAM={e,a:[q.x+v.at[0],q.y+v.at[1],-q.s+v.at[2]],fov:v.fov,roll:v.roll||0,sun:v.sun};
 for(let i=0;i<70;i++){t+=1/60;if(i>40)for(let j=0;j<(v.snow??3);j++){const m=Math.random();puff(q.x+(Math.random()-.5)*(.5+m*2),q.y-.1-m*2.2,q.s-.3-m*5,(Math.random()-.5)*2,Math.random()*2,-3)};draw()}},V[k]);
 await p.evaluate(()=>{draw()});await p.screenshot({path:G+'store/'+k+'.png'})}
await b.close()
