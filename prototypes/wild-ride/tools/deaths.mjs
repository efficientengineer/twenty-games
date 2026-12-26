// bots' matches with every card: for each ride that died, the time from 90% health to gone, why, and how many players hit it. node deaths.mjs SEED... (one after another)
import {RAPIER,g,C,wr} from './lib.mjs';const T0=Date.now();const out=[];let steps=0,ms=0;
for(const seed of process.argv.slice(2).map(Number)){
 const S=g.createSim(RAPIER,{map:g.buildMap(),seed:seed*31,fast:.55,plain:0});S.player.puppet=true;S.player.pos.y=-30;const M=new Map();const W=[];let big=0;
 S.probe=(by,k,d,sq)=>{};
 while(S.phase==='play'&&S.t<1200&&Date.now()-T0<(+process.env.SEC||400)*1000){const c=performance.now();S.step();ms+=performance.now()-c;steps++;S.events.length=0;const live=new Set();
  for(const v of S.vehicles){if(!v.driver)continue;live.add(v.id);let q=M.get(v.id);if(!q)M.set(v.id,q={f:S.t,hp:v.hp,o:v.o,type:v.type,L:[],by:new Map(),max:v.maxHp});if(v.hp>=v.maxHp*.9)q.f=S.t;const d=q.hp-v.hp;if(d>0)q.L.push([S.t,d]);q.hp=v.hp;q.max=v.maxHp;q.v=v;const b=S.vh[v.id];if(b!=null&&(S.vd[v.id]||0)>(q.vd||0)){q.by.set(b,S.t);q.sq=S.vq[v.id]}q.vd=S.vd[v.id]||0;q.t=S.t;
   while(q.L.length&&S.t-q.L[0][0]>1)q.L.shift()}
  for(const [id,q] of M)if(!live.has(id)){M.delete(id);if(q.v.alive||q.v.hp>0)continue;const last=q.L.reduce((a,b)=>a+b[1],0)+Math.max(0,q.hp-Math.max(0,q.v.hp));out.push({seed,t:+q.t.toFixed(1),type:q.type,dt:+(q.t-q.f).toFixed(2),why:q.v.why,n:[...q.by.values()].filter(t=>q.t-t<3).length,sq:!!q.sq,w1:+(last/q.max).toFixed(2),lv:S.level(q.o),ca:Object.keys(S.players[[...q.by.keys()].at(-1)??0]?.ca||{}).filter(k=>'va wa co'.includes(C[k].t)).join()})}}
 console.error('seed',seed,'t',S.t|0,'deaths',out.filter(q=>q.seed===seed).length,((Date.now()-T0)/1000|0)+'s');console.log('--- after seed',seed);f(out,'all');for(const w of new Set(out.map(q=>q.why)))f(out.filter(q=>q.why===w),String(w))}
function f(L,n){const a=L.map(q=>q.dt).sort((x,y)=>x-y),p=x=>a[Math.min(a.length-1,Math.floor(a.length*x))];console.log(n.padEnd(22),'n',String(a.length).padStart(4),' full to gone: p5',p(.05),'p10',p(.1),'p25',p(.25),'median',p(.5),'| under .5 s',(a.filter(x=>x<.5).length/a.length*100).toFixed(1)+'%','under 1 s',(a.filter(x=>x<1).length/a.length*100).toFixed(1)+'%','under 1.5 s',(a.filter(x=>x<1.5).length/a.length*100).toFixed(1)+'%')}
f(out,'all');for(const w of new Set(out.map(q=>q.why)))f(out.filter(q=>q.why===w),String(w));for(const w of new Set(out.map(q=>q.type)))f(out.filter(q=>q.type===w),w);
console.log('ms a step',(ms/steps).toFixed(2));for(const q of out.filter(q=>q.dt<1.2).slice(0,40))console.log(JSON.stringify(q));
