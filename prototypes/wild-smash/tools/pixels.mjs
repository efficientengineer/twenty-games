// What the graphics card has to paint, counted per drawing: node tools/pixels.mjs [phone|desktop] [query]. BATTLE=1 a fight around you, T0=start in seconds, STRIKE=number a special weapon beside you, BURN=number of vehicles on fire in front of you, BHP=their health (1: whole), BLOW=metres: a vehicle blows up that far away before every count, SRC=folder writes the shaders
// Dots are read back after every drawing: each adds one to the picture where it paints, with the real depth test. "x screen" = how often the whole screen is painted
import fs from 'fs';import {open,sleep} from './page.mjs';const [,,kind='phone',qs='']=process.argv,phone=kind==='phone';
const {b,p}=await open('?'+(phone?'touch&':'')+qs,phone?{viewport:{width:844,height:390},deviceScaleFactor:3,isMobile:true,hasTouch:true}:{viewport:{width:1440,height:900}});
await p.evaluate(()=>document.getElementById('solo').click());await sleep(1200);
const r=await p.evaluate(async({T0,battle,strike,burn,bhp,blow})=>{window.HOLD=1;let a=12345;const R=Math.random=()=>{a=a*1103515245+12345&0x7fffffff;return a/0x7fffffff},gl=document.getElementById('view').getContext('webgl2'),P=S.player,me=S.me,DR=['drawElements','drawArrays','drawElementsInstanced','drawArraysInstanced'],O={};
  const real=DR.map(k=>gl[k]);for(const k of DR)gl[k]=()=>{};const md=gl.getExtension('WEBGL_multi_draw'),mm=md?.multiDrawElementsWEBGL;if(md)md.multiDrawElementsWEBGL=()=>{};
  S.t=T0;for(const q of S.players)for(let n=1;n<9;n++)q.xp+=S.LV.need(n);for(let i=0;i<600;i++){const k=S.offer(me);if(k&&k.l.length&&i%3===0)S.pick(k.l[0]);for(const q of S.players)if(q.pkT)q.pkT=0;S.step();S.events.length=0;if(i%60===59)await new Promise(r=>setTimeout(r))}P.safe=1e9;
  if(battle){const v=P.vehicle||P;S.vehicles.filter(v=>v.bot).slice(0,6).forEach((q,j)=>q.body.setTranslation({x:v.pos.x+Math.cos(j)*22,y:v.pos.y+2,z:v.pos.z+Math.sin(j)*22},true));for(let j=0;j<16;j++)S.spawn(['runner','brute','flyer','hunter'][j%4],1+j%7,undefined,v.pos.x+(R()-.5)*70,v.pos.z+(R()-.5)*70)}
  if(burn){const v=P.vehicle?.pos||P.pos,y=Math.atan2(CAM.matrixWorld.elements[8],CAM.matrixWorld.elements[10]);window.BV=[];for(let j=0;j<burn;j++){const d=11+j*4,x=v.x-Math.sin(y+(j-1.5)*.22)*d,z=v.z-Math.cos(y+(j-1.5)*.22)*d,q=S.makeVehicle(['car','bike','truck','hover'][j%4],x,z,y+j,{o:1+j});q.driver=true;q.hu=1;BV.push([q,x,z])}const st=S.step;S.step=()=>{st();for(const [q,x,z] of BV)if(S.vehicles.includes(q)){q.hp=q.maxHp*bhp;if(Math.abs(q.pos.x-x)+Math.abs(q.pos.z-z)>3)q.body.setTranslation({x,y:q.pos.y,z},true)}}}
  if(strike){const v=P.vehicle?P.vehicle.pos:P;S.strikes.push({n:99999,o:1,i:strike,x:v.x+(strike>4?25:0),z:v.z,t:S.STRIKE+(S.VX?.[strike-5]?.end||0)-.5,b:[]})}let now=performance.now();for(let i=0;i<150;i++){now+=17;TICK(now)}
  // shaders once more, painting one step of grey instead of their colour. Discard stays
  const alt=new Map(),src=new Map(),cur={p:null};const orig={use:gl.useProgram.bind(gl)};const W=gl.drawingBufferWidth,H=gl.drawingBufferHeight,buf=new Uint8Array(W*H*4);
  DR.forEach((k,i)=>gl[k]=real[i]);if(md)md.multiDrawElementsWEBGL=mm;
  const sum=()=>{gl.readPixels(0,0,W,H,gl.RGBA,gl.UNSIGNED_BYTE,buf);let s=0;for(let i=0;i<buf.length;i+=4)s+=buf[i];return s};
  const out={},L=[];let last=0,main=()=>gl.getParameter(gl.FRAMEBUFFER_BINDING)===null,busy=0;
  // blending: what the shader gives times nothing plus a constant would lose discard, so: cover = CONSTANT_COLOR needs the shader's own 1. Shaders are patched below instead
  const pr=RENDERER.info.programs,done=new Set();const bl={on:false};const en=gl.enable.bind(gl),di=gl.disable.bind(gl);
  const wrap=(o,k,f)=>{const g=o[k].bind(o);o[k]=(...a)=>f(g,a)};
  const count=(g,a)=>{if(busy||!main()){shadow.n++;return g(...a)}const pg=gl.getParameter(gl.CURRENT_PROGRAM),was=gl.isEnabled(gl.BLEND),e=gl.getParameter(gl.BLEND_EQUATION_RGB),f=[gl.BLEND_SRC_RGB,gl.BLEND_DST_RGB,gl.BLEND_SRC_ALPHA,gl.BLEND_DST_ALPHA].map(x=>gl.getParameter(x)),mk=gl.getParameter(gl.COLOR_WRITEMASK);
    // paint 1/255: the shader's colour does not matter with MIN/ MAX, so use ZERO source and count with the stencil-free trick of a constant: dst + const*(1) needs src=1 -> patched output
    en(gl.BLEND);gl.blendEquation(gl.FUNC_ADD);gl.blendFunc(gl.ONE,gl.ONE);gl.colorMask(true,true,true,true);names();const v=g(...a);const s=sum();const d=s-last;last=s;
    if(!was)di(gl.BLEND);gl.blendEquation(e);gl.blendFuncSeparate(...f);gl.colorMask(...mk);const n=src.get(pg)||'?',m=CURM;const key=(was?'see-through ':'solid ')+n+(m?' · '+m:'');const q=out[key]??={px:0,n:0,b:was,pn:n};q.px+=d;q.n++;return v};
  const shadow={n:0};let CURM='';
  // names: three's program for each GL program
  const names=()=>{for(const q of RENDERER.info.programs)src.set(q.program,(q.name||'own')+'#'+q.id)};
  {const o=gl.shaderSource.bind(gl);gl.shaderSource=(s,t)=>{if(/pc_fragColor/.test(t)&&!/DEPTH_PACKING 3201/.test(t)){const i=t.lastIndexOf('}');t=t.slice(0,i)+'\npc_fragColor=vec4(1./255.);}'}o(s,t)}}
  for(const k of DR)wrap(gl,k,count);if(md)wrap(md,'multiDrawElementsWEBGL',count);
  const rb=RENDERER.renderBufferDirect;RENDERER.renderBufferDirect=(c,s,g,m,o,gr)=>{let q=o,h=[];while(q&&q.parent&&q.parent.parent)q=q.parent;CURM=[o.name||o.type,g.type.replace('Geometry',''),'c'+(m.color?.getHexString?.()||'')].join(' ')+(o.isInstancedMesh?' x'+o.count:'');names();rb(c,s,g,m,o,gr)};
  // every material anew, so that its shader goes through the patch
  const mats=new Set();S.x=0;const sc=CAM.parent;sc.traverse(o=>{if(o.material)for(const m of [].concat(o.material))mats.add(m)});const srcs={};
  let mp=[...mats][0];while(!Object.hasOwn(mp,'customProgramCacheKey')||Object.getPrototypeOf(mp).customProgramCacheKey)mp=Object.getPrototypeOf(mp);const ck=mp.customProgramCacheKey;mp.customProgramCacheKey=function(){return ck.call(this)+'count'};for(const m of mats){if(Object.hasOwn(m,'customProgramCacheKey'))m.customProgramCacheKey=(k=>()=>k+'count')(m.customProgramCacheKey());m.needsUpdate=true}
  const cc=gl.clearColor.bind(gl);gl.clearColor=()=>cc(0,0,0,0);wrap(gl,'clear',(g,a)=>{if(main()){gl.colorMask(true,true,true,true);cc(0,0,0,0);last=0}g(...a)});
  const N=8;for(let i=0;i<N;i++){if(blow){busy=1;const v=P.vehicle?.pos||P.pos;S.events.push({k:'boom',p:{x:v.x-Math.sin(i)*blow,y:v.y,z:v.z-Math.cos(i)*blow},r:9,big:1,o:3});for(let j=0;j<(i%4+1)*5;j++){now+=17;TICK(now)}}busy=0;now+=17;TICK(now);busy=1;for(let j=0;j<45;j++){now+=17;S.step()}}for(const q of Object.values(out)){q.px/=N;q.n/=N}shadow.n/=N;
  for(const q of RENDERER.info.programs)srcs[(q.name||'own')+'#'+q.id]=[gl.getShaderSource(q.vertexShader),gl.getShaderSource(q.fragmentShader).replace('\npc_fragColor=vec4(1./255.);','')];
  return{W,H,rows:Object.entries(out).map(([k,q])=>({k,...q})),shadow:shadow.n,srcs}},{T0:+(process.env.T0||420),battle:!!process.env.BATTLE,strike:+(process.env.STRIKE||0),burn:+(process.env.BURN||0),bhp:+(process.env.BHP||.08),blow:+(process.env.BLOW||0)});
const A=r.W*r.H,x=n=>(n/A).toFixed(3).padStart(7),t=f=>r.rows.filter(f).reduce((s,q)=>s+q.px,0);
console.log(kind,r.W+'x'+r.H,'= '+(A/1e6).toFixed(2)+' million dots. Painted x screen: solid',x(t(q=>!q.b)),'see-through',x(t(q=>q.b)),' drawings',Math.round(r.rows.reduce((s,q)=>s+q.n,0)),'+ shadow '+Math.round(r.shadow));
for(const q of r.rows.sort((a,b)=>b.px-a.px).slice(0,+(process.env.N||24)))console.log(x(q.px),q.n.toFixed(1).padStart(5),q.k);
if(process.env.SRC){fs.mkdirSync(process.env.SRC,{recursive:true});for(const [k,[v,f]] of Object.entries(r.srcs)){const n=process.env.SRC+'/'+k.replace(/\W+/g,'_');fs.writeFileSync(n+'.vert',v);fs.writeFileSync(n+'.frag',f)}}
if(process.env.SRC)fs.writeFileSync(process.env.SRC+'/rows.json',JSON.stringify({A,rows:r.rows}));const e=p.errs.filter(e=>!/ERR_FAILED/.test(e)).slice(0,3);if(e.length)console.log(e);await b.close();
