// node bots.js [runs] : plays the engine that ships inside index.html
const fs=require('fs'),src=fs.readFileSync(__dirname+'/../index.html','utf8').match(/<script id="engine">([\s\S]*?)<\/script>/)[1]
const E=new Function(src+';return{newRun,witness,talk,count,pick,canSwap,trade,verdict,leave,lastBeat,beats,NW}')()
const N=+process.argv[2]||1000,R=n=>Math.random()*n|0
const clone=g=>({...g,f:g.f.map(f=>({...f,v:f.v.slice()})),sk:g.sk.slice(),log:[]})
const top=g=>{let b=0;for(let i=1;i<g.f.length;i++)b=Math.max(b,E.count(g,i));return b}
const acts=g=>{const a=[null];for(let c=0;c<5;c++)for(let i=1;i<g.f.length;i++)if(E.canSwap(g,c,i))a.push([c,i]);return a}
const isM=(g,i,c)=>g.f[i].v[c]===g.sk[c]
function danger(g){if(g.pool<=0||E.pick(g)!==0)return null;const me=E.count(g,0),t=top(g);let b=null,bs=me-t;for(let c=0;c<g.k;c++)if(isM(g,0,c))for(let i=1;i<g.f.length;i++)if(!isM(g,i,c)){const d=me-1-Math.max(t,E.count(g,i)+1);if(d<bs){bs=d;b=[c,i]}}return b}
const newest=tp=>(g,n)=>{if(g.pool<=0)return null;for(let c=g.k-1;c>=g.k-n;c--)if(isM(g,0,c)){let a=[],b=-1;for(let i=1;i<g.f.length;i++)if(!isM(g,i,c)){const x=tp?E.count(g,i):0;if(x>b){a=[i];b=x}else if(x===b)a.push(i)}if(a.length)return[c,a[R(a.length)]]}return null}
const greedy=g=>{let b=null,bv=-1e9;for(const a of acts(g)){const t=clone(g);if(a)E.trade(t,...a);const me=E.count(t,0),v=(E.pick(t)?me:-5+top(t)-me)-(a?.1:0);if(v>bv){bv=v;b=a}}return b}
function planner(g){let best=null,bv=-1;const last=E.lastBeat(g),S=last?1:24;for(const a of acts(g)){let v=0;for(let r=0;r<S;r++){const t=clone(g);if(!last)for(let c=g.k+(g.trick==='mirror'?1:0);c<5;c++)t.tr=(t.tr===g.tr?g.tr.slice():t.tr),t.tr[c]=g.f[R(g.f.length)].v[c]
  if(a)E.trade(t,...a);while(!E.lastBeat(t)){E.talk(t);const h=E.lastBeat(t)?greedy(t):danger(t);if(h)E.trade(t,...h)}
  const x=E.verdict(t),left=E.NW-g.w-1;v+=x.p?x.pay+(left?left*4+Math.min(g.cap,t.pool+x.back):0):0}
  v=v/S-(a?1e-3:0);if(v>bv){bv=v;best=a}}return best}
const B={random:g=>{const a=acts(g);return a[R(a.length)]},always:g=>{const a=acts(g);if(a.length>1)a.shift();return a[R(a.length)]},never:()=>null,newest:newest(0),newestTop:newest(1),danger,lastOnly:g=>E.lastBeat(g)?danger(g):null,greedy,dangerThenGreedy:g=>E.lastBeat(g)?greedy(g):danger(g),planner}
for(const trick of process.argv[3]?process.argv[3].split(',').map(x=>x==='-'?'':x):['']){console.log('\n# '+(trick||'plain')+' '+N+' runs');const r={}
for(const b in B){let sc=0,w=0,full=0,d=0,k={pass:0,give:0,take:0,hedge:0},hist=Array(NWc()).fill(0);for(let i=0;i<N;i++){const g=E.newRun(R(2**31),trick);for(;;){while(!E.lastBeat(g)){const n=E.talk(g),a=B[b](g,n);d++;if(!a)k.pass++;else{const gv=isM(g,0,a[0]),tk=isM(g,a[1],a[0]);k[gv?'give':tk?'take':'hedge']++;E.trade(g,...a)}}
 const v=E.verdict(g);if(!v.p){hist[g.w]++;break}if(E.leave(g,v)){full++;break}E.witness(g)}sc+=g.loot;w+=g.w}
 r[b]=sc/N;console.log(b.padEnd(17),'loot',(sc/N).toFixed(1).padStart(5),'fooled',(w/N).toFixed(1),'all9',(100*full/N).toFixed(0).padStart(3)+'%',Object.entries(k).map(([x,y])=>x+' '+(100*y/d).toFixed(0)+'%').join(' '))}
for(const b in r)r[b]=Math.round(100*r[b]/r.planner);console.log('% of planner',JSON.stringify(r))}
function NWc(){return E.NW}
