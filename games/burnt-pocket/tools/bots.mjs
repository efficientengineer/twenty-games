// node tools/bots.mjs [runs] [mode] [noiseDeg]
import fs from 'fs';import {Worker,isMainThread,parentPort,workerData} from 'worker_threads';import os from 'os';
const src=fs.readFileSync(new URL('../index.html',import.meta.url),'utf8').match(/<script id="sim">([\s\S]*?)<\/script>/)[1];
const S=new Function(src+';return{W,H,R,MODES,rng,mk,cp,count,start,shoot,step,settle,land,mark,pts,VMAX,DEC}')();
const {W,H,R}=S,TAU=Math.PI*2;
const tmp=S.mk(),tmp2=S.mk();
function play(a,s,ang,p){S.cp(s,a);S.shoot(a,ang,p);let n=0;while(S.step(a)&&++n<2400);const rp=a.pots,t=a.t;const sw=S.settle(a);const f=S.land(a);return{k:rp+sw,all:rp+sw+f,rp,sw,f,scr:a.scr,t,cnt:S.count(a)}}
const aimAt=(s,x,y)=>Math.atan2(y-s.y[0],x-s.x[0]);
// how good is this layout for the next shot: balls near the hole with a clear cut angle from the cue
function layout(s){let v=0;for(let i=1;i<s.n;i++)if(s.on[i]){const bx=s.hx-s.x[i],by=s.hy-s.y[i],d=Math.hypot(bx,by);const gx=s.x[i]-bx/d*2*R,gy=s.y[i]-by/d*2*R,cx=gx-s.x[0],cy=gy-s.y[0],cd=Math.hypot(cx,cy)||1;const cut=(cx*bx+cy*by)/(cd*d);if(cut<.3)continue;
  let clear=1;for(let j=1;j<s.n;j++)if(j!=i&&s.on[j]){for(const [px,py,qx,qy] of [[s.x[0],s.y[0],gx,gy],[s.x[i],s.y[i],s.hx,s.hy]]){const L=Math.hypot(qx-px,qy-py)||1,t=Math.max(0,Math.min(L,((s.x[j]-px)*(qx-px)+(s.y[j]-py)*(qy-py))/L));if(Math.hypot(px+(qx-px)*t/L-s.x[j],py+(qy-py)*t/L-s.y[j])<1.9*R)clear=.15}}
  v=Math.max(v,0)+clear*cut/(1+.12*d+.06*cd)}return Math.min(v,1.6)}
function cands(s,r,n){const c=[];for(let i=1;i<s.n;i++)if(s.on[i]){const bx=s.hx-s.x[i],by=s.hy-s.y[i],d=Math.hypot(bx,by);const g=aimAt(s,s.x[i]-bx/d*2*R,s.y[i]-by/d*2*R);for(const p of[.45,.62,.8,1])c.push([g,p])}
  while(c.length<n)c.push([r()*TAU,.25+.75*r()]);return c}
function best(s,r,nz,val,n=90){let b=-1e9,m=null;for(const [a,p] of cands(s,r,n)){let v=0;for(let q=0;q<3;q++){const o=play(tmp,s,a+(q-1)*nz,p*(1+(q-1)*.02));v+=val(o,tmp)}if(v>b){b=v;m=[a,p]}}return m}
const near=(s,x,y)=>{let b=1e9,k=-1;for(let i=1;i<s.n;i++)if(s.on[i]){const d=Math.hypot(s.x[i]-x,s.y[i]-y);if(d<b){b=d;k=i}}return k};
const BOTS={
 never:()=>[0,.02],
 random:(s,r)=>[r()*TAU,.2+.8*r()],
 always:(s,r)=>[-Math.PI/2,1],
 nearestHard:(s)=>{const i=near(s,s.x[0],s.y[0]);return i<0?[0,.5]:[aimAt(s,s.x[i],s.y[i]),1]},
 straightPot:(s)=>{ // ghost-ball aim at the ball closest to the hole
  const i=near(s,s.hx,s.hy);if(i<0)return[0,.5];const bx=s.hx-s.x[i],by=s.hy-s.y[i],d=Math.hypot(bx,by);return[aimAt(s,s.x[i]-bx/d*2*R,s.y[i]-by/d*2*R),.75]},
 parkOnMark:(s)=>{const d=Math.hypot(s.mx[0]-s.x[0],s.my[0]-s.y[0]);return[aimAt(s,s.mx[0],s.my[0]),Math.sqrt(2*S.DEC*d)/S.VMAX]},
 greedy:(s,r,nz)=>best(s,r,nz,o=>o.rp-.7*o.scr),
 saver:(s,r,nz)=>best(s,r,nz,o=>-o.cnt),
 greedyAll:(s,r,nz)=>best(s,r,nz,o=>S.pts(o.k)-.7*o.scr),
 thoughtful:(s,r,nz)=>best(s,r,nz,(o,e)=>S.pts(o.k)*.7+o.k+o.f-1*o.scr+1.1*layout(e)-(o.cnt>=e.mode.cap?20:0)-.03*o.cnt*o.cnt/4)};
const t3=S.mk(),t4=S.mk();
// two-shot planner: keep the 8 best first shots, then really search the shot that follows each
function planner(s,r,nz){const L=[];for(const [a,p] of cands(s,r,110)){let v=0;for(let q=0;q<3;q++){const o=play(tmp,s,a+(q-1)*nz,p*(1+(q-1)*.02));v+=(BV(o,tmp))/3}L.push([v,a,p])}
 L.sort((x,y)=>y[0]-x[0]);let b=-1e9,m=null;
 for(const [v,a,p] of L.slice(0,8)){let tot=0;for(let q=0;q<2;q++){const o=play(t3,s,a+(q-.5)*nz,p);if(o.cnt>=s.mode.cap){tot-=20;continue}S.mark(t3);let bb=-9;for(const [a2,p2] of cands(t3,r,45)){let w=0;for(let z=0;z<2;z++){const o2=play(t4,t3,a2+(z-.5)*nz,p2);w+=(S.pts(o2.k)*.7+o2.k+o2.f-o2.scr+.8*layout(t4)-(o2.cnt>=s.mode.cap?20:0)-.03*o2.cnt*o2.cnt/4)/2}if(w>bb)bb=w}tot+=S.pts(o.k)*.7+o.k+o.f-o.scr+bb}
  if(tot>b){b=tot;m=[a,p]}}return m}
const BV=(o,e)=>S.pts(o.k)*.7+o.k+o.f-1*o.scr+1.1*layout(e)-(o.cnt>=e.mode.cap?20:0)-.03*o.cnt*o.cnt/4;
BOTS.planner=planner;
function game(name,seed,mode,nz){const r=S.rng(seed*77+5);const s=S.start(seed,mode);let sc=0,shots=0,pots=0,rp=0,sw=0,fr=0,scr=0,tm=0,long=0,multi=0,pw=0,ag=0,as=0;
 const gs=()=>Math.sqrt(-2*Math.log(r()+1e-9))*Math.cos(TAU*r());
 while(shots<200){let[a,p]=BOTS[name](s,r,nz);if(name=='planner'){const q=k=>{const g=BOTS[k](s,r,nz)[0]-a;return Math.abs(Math.atan2(Math.sin(g),Math.cos(g)))<.07?1:0};ag+=q('greedyAll');as+=q('straightPot')}a+=gs()*nz;p=Math.min(1,p*(1+gs()*.03));const o=play(tmp2,s,a,p);S.cp(tmp2,s);S.mark(s);shots++;sc+=S.pts(o.k);pots+=o.k;rp+=o.rp;sw+=o.sw;fr+=o.f;scr+=o.scr;tm+=o.t;pw+=p;if(o.t>3)long++;if(o.k>1)multi++;if(o.cnt>=mode.cap)break}
 return{sc,shots,rp:rp/shots,sw:sw/shots,fr:fr/shots,scr:scr/shots,t:tm/shots,long:long/shots,multi:multi/shots,pw:pw/shots,ag:ag/shots,as:as/shots}}
if(!isMainThread){const{name,seeds,mi,nz}=workerData;parentPort.postMessage(seeds.map(q=>game(name,q,S.MODES[mi],nz)))}
else{const runs=+process.argv[2]||200,mi=+process.argv[3]||0,nz=(+process.argv[4]||.8)*Math.PI/180,only=process.argv[5]?.split(',');const T=os.cpus().length;
 console.log('mode',S.MODES[mi].id,'runs',runs,'noise deg',+(nz*180/Math.PI).toFixed(2));
 for(const name of only||Object.keys(BOTS)){const parts=await Promise.all([...Array(T)].map((_,k)=>new Promise((ok,no)=>{const w=new Worker(new URL(import.meta.url),{workerData:{name,mi,nz,seeds:[...Array(runs).keys()].filter(q=>q%T==k).map(q=>q+1)}});w.on('message',ok);w.on('error',no)})));
  const a=parts.flat(),m=k=>a.reduce((q,o)=>q+o[k],0)/a.length,srt=a.map(o=>o.sc).sort((x,y)=>x-y);
  console.log(name.padEnd(12),'score',m('sc').toFixed(1).padStart(6),'med',srt[a.length>>1],'p90',srt[a.length*.9|0],'shots',m('shots').toFixed(1),'| per shot pot',m('rp').toFixed(2),'swallow',m('sw').toFixed(2),'free',m('fr').toFixed(2),'scratch',m('scr').toFixed(2),'multi',m('multi').toFixed(2),'pow',m('pw').toFixed(2),'t',m('t').toFixed(2)+'s','>3s',(m('long')*100).toFixed(1)+'%',name=='planner'?'same shot as greedyAll '+m('ag').toFixed(2)+', as straightPot '+m('as').toFixed(2):'')}
 process.exit()}
