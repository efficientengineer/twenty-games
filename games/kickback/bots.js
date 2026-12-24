// node bots.js [runs] : headless kill test, runs the sim from index.html
const fs=require('fs'),vm=require('vm');const src=fs.readFileSync(__dirname+'/index.html','utf8').match(/<script id="sim">([\s\S]*?)<\/script>/)[1];
vm.runInThisContext(src+';globalThis.X={P,newState,reset,fire,step,copy,MAXR,DT}');const {P,newState,reset,fire,step,copy}=X;const N=+process.argv[2]||200,only=process.argv[3];
const D=1/60,T=newState();T.quiet=1;
const near=s=>{let b,m=1e9;for(const r of s.rv)if(r.on&&r.rise<=0){const d=Math.hypot(r.x-s.x,r.y-s.y);if(d<m){m=d;b=r}}return b};
const slide=(s,dx,dy,p)=>Math.hypot(s.x+(s.vx-dx*P.kick*p)/P.pk,s.y+(s.vy-dy*P.kick*p)/P.pk);
const at=(s,x,y)=>{const a=x-s.x,b=y-s.y,l=Math.hypot(a,b)||1;return[a/l,b/l]};
let picks={};
const bots={
 never:()=>null,
 random:()=>{const a=Math.random()*6.283;return[Math.cos(a),Math.sin(a),.35+.65*Math.random()]},
 press:()=>[0,-1,1],
 centre:s=>[...at(s,0,0),1],
 outward:s=>{const l=Math.hypot(s.x,s.y);return l<15?null:[s.x/l,s.y/l,Math.min(1,l*P.pk/P.kick)]},
 greedy:s=>{const r=near(s);return r&&[...at(s,r.x,r.y),1]},
 greedySafe:s=>{const r=near(s);if(!r)return null;const v=at(s,r.x,r.y);for(const p of[1,.7,.35])if(slide(s,v[0],v[1],p)<s.R-10)return[v[0],v[1],p];return bots.outward(s)},
 edgeMost:s=>{let b,m=-1;for(const r of s.rv)if(r.on&&r.rise<=0){const d=Math.hypot(r.x,r.y);if(d>m){m=d;b=r}}if(!b)return null;const v=at(s,b.x,b.y);for(const p of[1,.7,.35])if(slide(s,v[0],v[1],p)<s.R-10)return[v[0],v[1],p];return bots.outward(s)},
 planner:s=>{let b=null,m=-1e9,bi=0;for(let i=0;i<=40;i++)for(const p of i==40?[0]:[1,.6]){copy(s,T);const a=i/40*6.283;if(i<40)fire(T,Math.cos(a),Math.sin(a),p);let hot=T.hots;for(let k=0;k<130&&!T.dead;k++){step(T,D);if(T.armed&&i<40&&k>12)break}
  const v=(T.score-s.score)+(T.hots-hot)*(12+4*s.heat)-(T.dead?500:0)-Math.max(0,Math.hypot(T.x+T.vx/P.pk,T.y+T.vy/P.pk)-s.R*.55)*.8+(T.armed?3:0)-(i==40?6:0);if(v>m){m=v;b=i<40?[Math.cos(a),Math.sin(a),p]:null}}return b}
};
const med=a=>a.sort((x,y)=>x-y)[a.length>>1],avg=a=>a.reduce((x,y)=>x+y,0)/a.length;
for(const n in bots){if(only&&!only.split(',').includes(n))continue;const sc=[],ti=[],hr=[],ra=[],h=[],ko=[];const runs=n=='planner'?Math.min(N,+process.argv[4]||N):N;
 for(let q=0;q<runs;q++){const s=reset(newState(),q*7919+1);let wait=0;while(!s.dead&&s.t<600){if(s.armed){wait-=D;if(wait<=0){const f=bots[n](s);if(f){fire(s,f[0],f[1],f[2]);wait=.25}else wait=.1}}step(s,D);s.ev.length=0}sc.push(s.score);ti.push(s.t);h.push(s.best);ko.push(s.kos);if(s.shots){hr.push(s.hots/s.shots);ra.push(s.catches/s.shots)}}
 console.log(n.padEnd(11),'score avg',avg(sc).toFixed(0),'med',med(sc),'time',avg(ti).toFixed(1),'kos',avg(ko).toFixed(1),'hot/shot',avg(hr.length?hr:[0]).toFixed(2),'bestheat',avg(h).toFixed(1))}
