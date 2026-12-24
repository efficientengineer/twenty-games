// node bots.js [runs] : headless kill test, runs the sim from index.html
const fs=require('fs'),vm=require('vm');const src=fs.readFileSync(__dirname+'/index.html','utf8').match(/<script id="sim">([\s\S]*?)<\/script>/)[1];
vm.runInThisContext(src+';globalThis.X={P,newState,reset,fire,step,copy,MAXR,DT}');const {P,newState,reset,fire,step,copy}=X;const N=+process.argv[2]||200,only=process.argv[3];
const NZ=+process.env.NZ||2.5;const LAG=+process.env.LAG||0,K=[82,82,82,-70,112][+process.env.BALL||0],D=1/60,T=newState();T.quiet=1;
const near=s=>{let b,m=1e9;for(const r of s.rv)if(r.on&&r.rise<=0){const d=Math.hypot(r.x-s.x,r.y-s.y);if(d<m){m=d;b=r}}return b};
const slide=(s,dx,dy,p)=>Math.hypot(s.x+(s.vx-dx*K*p)/P.pk,s.y+(s.vy-dy*K*p)/P.pk);
const at=(s,x,y)=>{const a=x-s.x,b=y-s.y,l=Math.hypot(a,b)||1;return[a/l,b/l]};
let picks={};
const bots={
 never:()=>null,
 random:()=>{const a=Math.random()*6.283;return[Math.cos(a),Math.sin(a),.35+.65*Math.random()]},
 press:()=>[0,-1,1],
 centre:s=>[...at(s,0,0),1],
 outward:s=>{const l=Math.hypot(s.x,s.y);return l<15?null:[s.x/l,s.y/l,Math.min(1,l*P.pk/82)]},
 greedy:s=>{const r=near(s);return r&&[...at(s,r.x,r.y),1]},
 greedySafe:s=>{const r=near(s);if(!r)return null;const v=at(s,r.x,r.y);for(const p of[1,.7,.35])if(slide(s,v[0],v[1],p)<s.R-10)return[v[0],v[1],p];return bots.outward(s)},
 edgeMost:s=>{let b,m=-1;for(const r of s.rv)if(r.on&&r.rise<=0){const d=Math.hypot(r.x,r.y);if(d>m){m=d;b=r}}if(!b)return null;const v=at(s,b.x,b.y);for(const p of[1,.7,.35])if(slide(s,v[0],v[1],p)<s.R-10)return[v[0],v[1],p];return bots.outward(s)},
 planner:s=>{const C=[null];for(let i=0;i<36;i++){const a=i/36*6.283;C.push([Math.cos(a),Math.sin(a),1],[Math.cos(a),Math.sin(a),.5])}
  for(const r of s.rv)if(r.on&&r.rise<=0){const d=Math.hypot(r.x-s.x,r.y-s.y),a0=Math.atan2(r.y+r.vy*d/300-s.y,r.x+r.vx*d/300-s.x);for(const o of[-9,-5,0,5,9])for(const p of[1,.65,.35])C.push([Math.cos(a0+o/d),Math.sin(a0+o/d),p])}
  let b=null,m=-1e9;for(const f of C){copy(s,T);if(f)fire(T,f[0],f[1],f[2]);let k=0;for(;k<(f?170:12)&&!T.dead;k++){step(T,D);if(T.armed&&f&&k>12)break}
  const e=Math.hypot(T.x+T.vx/P.pk,T.y+T.vy/P.pk);let nr=0;for(const r of T.rv)if(r.on)nr++;
  const v=(T.score-s.score)+(T.R-s.R)*3+(T.heat-s.heat)*(8+2*s.heat)-nr*4-(T.dead?1000:0)-Math.max(0,e-T.R*.4)*.9-Math.max(0,e-T.R+12)*8-(f?k*.05:0);if(v>m){m=v;b=f}}return b}
};
// stronger one-line rules: lead the nearest target, safest power
bots.greedyLead=s=>{const r=near(s);if(!r)return null;const d=Math.hypot(r.x-s.x,r.y-s.y),v=at(s,r.x+r.vx*d/300,r.y+r.vy*d/300);for(const p of[1,.8,.6,.35])if(slide(s,v[0],v[1],p)<s.R-14)return[v[0],v[1],p];return bots.outward(s)};
const off=(s,o)=>{const r=near(s);if(!r)return null;const d=Math.hypot(r.x-s.x,r.y-s.y),a=Math.atan2(r.y+r.vy*d/300-s.y,r.x+r.vx*d/300-s.x)+Math.asin(Math.min(1,o/d)),v=[Math.cos(a),Math.sin(a)];for(const p of[1,.8,.6,.35])if(slide(s,v[0],v[1],p)<s.R-14)return[v[0],v[1],p];return bots.outward(s)};
bots.graze=s=>off(s,9);bots.graze7=s=>off(s,7);bots.graze11=s=>off(s,11);bots.grazeCash=s=>off(s,s.heat<3?9:0);
bots.greedySoft=s=>{const r=near(s);if(!r)return null;const v=at(s,r.x,r.y);return slide(s,v[0],v[1],.35)<s.R-10?[v[0],v[1],.35]:bots.outward(s)};
const jig=(f,deg)=>{if(!f)return f;const a=Math.atan2(f[1],f[0])+(Math.random()+Math.random()+Math.random()-1.5)*2*deg/57.3;return[Math.cos(a),Math.sin(a),f[2]]};
bots.plannerHuman=s=>jig(bots.planner(s),NZ);bots.greedyHuman=s=>jig(bots.greedySoft(s),NZ);
const mix={n:0,near:0,full:0,mid:0,soft:0,wait:0};const pl=bots.planner;bots.planner=s=>{const f=pl(s),r=near(s);if(f){mix.n++;mix[f[2]==1?'full':f[2]<=.35?'soft':'mid']++;if(r){const v=at(s,r.x,r.y);if(v[0]*f[0]+v[1]*f[1]>.94)mix.near++}}else mix.wait++;return f};
// empty rink: catch the rebound before the ball goes cold and is pulled home
if(only==='catch'){const run=(aim)=>{let ok=0,n=0;for(let q=0;q<1500;q++){const s=reset(newState(),q);s.quiet=1;for(const r of s.rv)r.on=0;const a=Math.random()*6.28,l=Math.random()*70;s.x=Math.cos(a)*l;s.y=Math.sin(a)*l;const f=aim(s);if(!f)continue;fire(s,f[0],f[1],f[2]);for(let k=0;k<180&&!s.dead&&!s.armed;k++){step(s,D);if(Math.hypot(s.B[0].vx,s.B[0].vy)<100)break}n++;if(s.armed)ok++}return(ok/n*100).toFixed(0)+'%'};
 const plan=s=>{let b,m=-1e9;for(let i=0;i<48;i++)for(const p of[1,.6]){const a=i/48*6.283;copy(s,T);fire(T,Math.cos(a),Math.sin(a),p);let k=0;for(;k<180&&!T.dead&&!T.armed;k++)step(T,D);const v=T.dead?-999:T.armed?-k:-500;if(v>m){m=v;b=[Math.cos(a),Math.sin(a),p]}}return b};
 console.log('random',run(bots.random),'through centre',run(bots.centre),'planned+5deg',run(s=>jig(plan(s),5)),'planned+10deg',run(s=>jig(plan(s),10)));process.exit()}
const med=a=>a.sort((x,y)=>x-y)[a.length>>1],avg=a=>a.reduce((x,y)=>x+y,0)/a.length;
for(const n in bots){if(only&&!only.split(',').includes(n))continue;const sc=[],ti=[],hr=[],ra=[],h=[],ko=[];const runs=n=='planner'?Math.min(N,+process.argv[4]||N):N;
 for(let q=0;q<runs;q++){const s=reset(newState(),q*7919+1,+process.env.BALL,+process.env.RINK);let wait=0,was=1;while(!s.dead&&s.t<300){if(s.armed){if(LAG&&!was)wait=LAG;was=1;wait-=D;if(wait<=0){const f=bots[n](s);if(f){fire(s,f[0],f[1],f[2]);wait=.25}else wait=.1}}else was=0;step(s,D);s.ev.length=0}sc.push(s.score);ti.push(s.t);h.push(s.best);ko.push(s.kos);if(s.shots){hr.push(s.hots/s.shots);ra.push(s.catches/s.shots)}}
 console.log(n.padEnd(11),'score avg',avg(sc).toFixed(0),'med',med(sc),'time',avg(ti).toFixed(1),'kos',avg(ko).toFixed(1),'hot/shot',avg(hr.length?hr:[0]).toFixed(2),'bestheat',avg(h).toFixed(1))}

if(mix.n)console.log(mix);
