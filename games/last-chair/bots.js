// node bots.js [runs] : reads the SIM block out of index.html
const src=require('fs').readFileSync(__dirname+'/index.html','utf8').split('/*SIM*/')[1].split('/*END*/')[0]
const S=new Function(src+';return{TAU,RULE,KIND,rng,songLen,game,step,resolve,settle}')(),{TAU,RULE,KIND,rng,songLen,game,step,resolve,settle}=S
if(process.env.R)Object.assign(RULE,JSON.parse(process.env.R))
const runs=+process.argv[2]||1000,DT=1/20,SD=.055,CAP=300
const clone=g=>({...g,ds:g.ds.map(d=>({...d})),chairs:g.chairs.slice()})
const gauss=r=>Math.sqrt(-2*Math.log(r()+1e-9))*Math.cos(TAU*r())
function track(g){const c=clone(g),o=[];while(c.t<songLen(c)){o.push({t:c.t,z:resolve(c),n:c.ds.length,kinds:c.ds});step(c,DT)}return o}
const W=[-2,-1,0,1,2],G=W.map(w=>Math.exp(-w*w*DT*DT/2/SD/SD)),GS=G.reduce((a,b)=>a+b)
// chance Nan survives and expected points when aiming at frame i with a human wobble
function aim(tr,i,f){let s=0,p=0,e=0;W.forEach((w,j)=>{const q=tr[Math.max(0,Math.min(tr.length-1,i+w))].z,g=G[j]/GS;if(q.out!=0){s+=g;p+=g*q.pts;e+=g*(f?f(q):0)}});return{s,p,e}}
const threat={plain:1,slow:.2,fast:2.4,back:1,lurk:1.5}
const bots={
  random:(g,tr,r)=>r()*tr.length|0,
  always:()=>5,
  never:()=>1e9,
  firstSafe:(g,tr)=>{const i=tr.findIndex((q,i)=>i>3&&q.z.out!=0);return i+3},
  firstSure:(g,tr)=>{const i=tr.findIndex((q,i)=>i>3&&aim(tr,i).s>.97);return i<0?1e9:i},
  safest:(g,tr)=>{let b=0,m=-1;tr.forEach((q,i)=>{const s=i>3?aim(tr,i).s:0;if(s>m+1e-6){m=s;b=i}});return b},
  crowd2:(g,tr)=>{let i=tr.findIndex((q,i)=>i>3&&q.z.k>=2&&aim(tr,i).s>.9);if(i<0)i=tr.findIndex((q,i)=>i>3&&q.z.k>=1&&aim(tr,i).s>.9);return i<0?bots.safest(g,tr):i},
  // tuned one-line rules: first moment with a crowd of K that feels S sure
  ...Object.fromEntries([[1,.85],[1,.95],[2,.95],[3,.9]].map(([K,S])=>['k'+K+'s'+S*100,(g,tr)=>{const i=tr.findIndex((q,i)=>i>3&&q.z.k>=K&&aim(tr,i).s>S);return i<0?bots.safest(g,tr):i}])),
  bestSure:(g,tr)=>{let b=0,m=-1;tr.forEach((q,i)=>{const a=i>3?aim(tr,i):{s:0,p:0},v=a.s>.95?a.p+9:a.s;if(v>m){m=v;b=i}});return b},
  greedy:(g,tr)=>{let b=0,m=-1;tr.forEach((q,i)=>{const s=i>3?aim(tr,i).p:0;if(s>m){m=s;b=i}});return b},
  thinker:(g,tr,r,o=O)=>{const th=d=>threat[d.k]*(1+o.M*d.m);let b=0,m=-1e9;tr.forEach((q,i)=>{if(i<4)return;const s=aim(tr,i,z=>{let v=th(q.kinds[z.out])*o.K;for(const f of z.foes)if(f!=z.out)v-=o.A*threat[q.kinds[f].k];return v});const v=s.p+s.s*o.F+s.e;if(v>m){m=v;b=i}});return b}}
// plays each good candidate forward with fresh random guests, so it can't peek at the real seed
bots.planner=(g,tr,r)=>{
  const c=[];tr.forEach((q,i)=>{if(i<4)return;const s=aim(tr,i);if(s.s>.8)c.push({i,v:s.p+s.s*25})})
  c.sort((a,b)=>b.v-a.v);const pick=[];for(const q of c)if(pick.length<8&&pick.every(p=>Math.abs(p.i-q.i)>3||tr[p.i].z.out!=tr[q.i].z.out))pick.push(q)
  if(!pick.length)return bots.safest(g,tr)
  let best=pick[0].i,m=-1
  for(const q of pick){let v=0;for(let n=0;n<5;n++){const h=clone(g);h.r=rng(r()*1e9|0);const to=Math.max(.1,q.i*DT+gauss(r)*SD);h.t=g.t;
      for(let k=0;k<9&&!h.over;k++){const t=k?Math.max(.1,Math.min(songLen(h),bots.bestSure(h,track(h))*DT+gauss(r)*SD)):to;while(h.t<t-1e-9)step(h,Math.min(DT,t-h.t));settle(h,resolve(h))}
      v+=h.score+(h.over?0:25)}
    if(v>m){m=v;best=q.i}}
  return best}
const O=Object.assign({F:25,K:2,M:1,A:.8},process.env.O&&JSON.parse(process.env.O))
function play(fn,seed,o){const g=game(seed),r=rng(seed*7+3);let time=0
  while(!g.over&&g.stops<CAP){const tr=track(g),i=fn(g,tr,r,o),t=Math.min(songLen(g),Math.max(.1,i*DT+gauss(r)*SD));while(g.t<t-1e-9)step(g,Math.min(DT,t-g.t));time+=t+1.7;settle(g,resolve(g))}
  return[g.score,g.stops,g.ds.length,time]}
module.exports={play,bots,track,aim}
const cp=require('child_process'),os=require('os')
const stat=(n,a)=>{const m=i=>a.reduce((x,y)=>x+y[i],0)/a.length;return[n,m(0),a.map(q=>q[0]).sort((x,y)=>x-y)[a.length>>1],m(1),m(2),m(3)]}
if(process.env.W){const[a,b]=process.env.W.split('-').map(Number),o={};for(const n of process.env.B?process.env.B.split(','):Object.keys(bots).filter(n=>n!='planner')){o[n]=[];for(let s=a;s<=b;s++)o[n].push(play(bots[n],s))}console.log(JSON.stringify(o))}
else if(require.main==module){const c=os.cpus().length,all={};let left=c
  for(let i=0;i<c;i++){const a=Math.floor(i*runs/c)+1,b=Math.floor((i+1)*runs/c);cp.execFile('node',[__filename],{env:{...process.env,W:a+'-'+b},maxBuffer:1e9},(e,o)=>{if(e)throw e;for(const[k,v]of Object.entries(JSON.parse(o)))(all[k]=all[k]||[]).push(...v)
    if(!--left){const rows=Object.entries(all).map(([n,a])=>stat(n,a)),best=Math.max(...rows.map(r=>r[1]));console.log('bot        mean  median  stops  ring   secs  %best');for(const r of rows)console.log(r[0].padEnd(10),...r.slice(1).map(v=>v.toFixed(1).padStart(6)),(100*r[1]/best).toFixed(0).padStart(5)+'%')}})}}
