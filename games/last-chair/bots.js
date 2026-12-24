// node bots.js [runs] : reads the SIM block out of index.html
const src=require('fs').readFileSync(__dirname+'/index.html','utf8').split('/*SIM*/')[1].split('/*END*/')[0]
eval(src.replace(/\bconst (\w+)=/g,'globalThis.$1=')+';Object.assign(globalThis,{rng,party,game,step,resolve,settle})')
if(process.env.R)Object.assign(RULE,JSON.parse(process.env.R))
const runs=+process.argv[2]||1000,DT=1/30,SD=.055,CAP=80
const clone=g=>({...g,ds:g.ds.map(d=>({...d})),chairs:g.chairs.slice()})
const gauss=r=>Math.sqrt(-2*Math.log(r()+1e-9))*Math.cos(TAU*r())
function track(g){const c=clone(g),o=[];while(c.t<RULE.song){o.push({t:c.t,z:resolve(c),n:c.ds.length,kinds:c.ds});step(c,DT)}return o}
const W=[-3,-2,-1,0,1,2,3],G=W.map(w=>Math.exp(-w*w*DT*DT/2/SD/SD)),GS=G.reduce((a,b)=>a+b)
// chance Nan survives and expected points when aiming at frame i with a human wobble
function aim(tr,i,f){let s=0,p=0,e=0;W.forEach((w,j)=>{const q=tr[Math.max(0,Math.min(tr.length-1,i+w))].z,g=G[j]/GS;if(q.out!=0){s+=g;p+=g*q.pts;e+=g*(f?f(q):0)}});return{s,p,e}}
const threat={plain:1,slow:.2,fast:2.4,back:1,lurk:1.5}
const bots={
  random:(g,tr,r)=>r()*tr.length|0,
  always:()=>8,
  never:()=>1e9,
  firstSafe:(g,tr)=>{const i=tr.findIndex((q,i)=>i>5&&q.z.out!=0);return i+4},
  firstSure:(g,tr)=>{const i=tr.findIndex((q,i)=>i>5&&aim(tr,i).s>.97);return i<0?1e9:i},
  safest:(g,tr)=>{let b=0,m=-1;tr.forEach((q,i)=>{const s=i>5?aim(tr,i).s:0;if(s>m+1e-6){m=s;b=i}});return b},
  crowd2:(g,tr)=>{let i=tr.findIndex((q,i)=>i>5&&q.z.k>=2&&aim(tr,i).s>.9);if(i<0)i=tr.findIndex((q,i)=>i>5&&q.z.k>=1&&aim(tr,i).s>.9);return i<0?bots.safest(g,tr):i},
  greedy:(g,tr)=>{let b=0,m=-1;tr.forEach((q,i)=>{const s=i>5?aim(tr,i).p:0;if(s>m){m=s;b=i}});return b},
  thinker:(g,tr,r,o={F:25,K:3})=>{let b=0,m=-1e9;tr.forEach((q,i)=>{if(i<6)return;const s=aim(tr,i,z=>o.K*threat[q.kinds[z.out].k]);const v=s.p+s.s*o.F+s.e;if(v>m){m=v;b=i}});return b}}
function play(fn,seed,o){const g=game(seed),r=rng(seed*7+3);let time=0
  while(!g.over&&g.stops<CAP){const tr=track(g),i=fn(g,tr,r,o),t=Math.min(RULE.song,Math.max(.1,i*DT+gauss(r)*SD));while(g.t<t-1e-9)step(g,Math.min(DT,t-g.t));time+=t+1.7;settle(g,resolve(g))}
  return[g.score,g.stops,g.party,time]}
module.exports={play,bots,track,aim}
if(require.main==module){let best=0;const rows=Object.entries(bots).map(([n,f])=>{const a=[];for(let s=1;s<=runs;s++)a.push(play(f,s));const m=i=>a.reduce((x,y)=>x+y[i],0)/runs;const sc=a.map(q=>q[0]).sort((x,y)=>x-y);best=Math.max(best,m(0));return[n,m(0),sc[runs>>1],m(1),m(2),m(3)]})
console.log('bot        mean  median  stops  party  secs  %best');for(const r of rows)console.log(r[0].padEnd(10),...r.slice(1).map(v=>v.toFixed(1).padStart(6)),(100*r[1]/best).toFixed(0).padStart(5)+'%')}
