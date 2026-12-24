// node bots.js [runs] [load] [only]   Kill test: plays the real rules from index.html
const fs=require('fs'),cp=require('child_process'),os=require('os');
const src=fs.readFileSync(__dirname+'/index.html','utf8').split('/*SIM*/')[1].split('/*END*/')[0];
(0,eval)(src.replace(/^const /gm,'var '));
const VIEW=8.3,MAXT=600;
const doorNow=s=>s.ents.some(e=>e.k=='D'&&!e.done&&Math.abs(e.x-s.x)<=e.w);
const holeSoon=s=>s.ents.some(e=>e.k=='P'&&!e.done&&e.x-e.w-s.x>0&&e.x-e.w-s.x<s.v*.07);
const bunSoon=s=>s.ents.some(e=>e.k=='B'&&!e.done&&Math.abs(e.x-s.x-s.v*s.L.air/2)<s.v*.05);
const underR=s=>s.ents.some(e=>e.k=='R'&&!e.done&&e.x-e.w-s.x<s.v*s.L.air);
let rr=rng(5);
function clone(s){const c=Object.assign({},s);c.plan=1;c.fx=null;c.hist=[];const o=[];for(const e of s.ents){if(e.x-e.w>s.x+VIEW)break;if(!e.done)o.push({k:e.k,x:e.x,w:e.w,c:e.c,done:0})}c.ents=o;return c}
function copy(s){const c=Object.assign({},s);c.hist=[];c.ents=s.ents.filter(e=>!e.done).map(e=>({k:e.k,x:e.x,w:e.w,c:e.c,done:0}));return c}
function val(s,W){if(s.dead)return s.score-600;return s.score+W*Math.min(s.n,12)+PM*s.m-(s.n<3?(3-s.n)*25:0)}
function plan(s,W,step,hor){ // returns [tap value, wait value]
  const end=s.t+hor;
  function go(c,nt){ // best value from here
    for(;;){if(c.dead||c.t>=end)return val(c,W);
      if(c.at<0&&c.n>0&&nt>0){const d=copy(c);tap(d);while(d.at>=0&&!d.dead)tick(d);const a=go(d,nt-1);
        for(let i=0;i<step;i++)tick(c);const b=go(c,nt);return a>b?a:b}
      tick(c)}}
  const a=clone(s);tap(a);while(a.at>=0&&!a.dead)tick(a);const A=go(a,2);const b=clone(s);for(let i=0;i<step;i++)tick(b);return[A,go(b,3)]}
const PM=+(process.env.PM||10);
function mk(name){let k=0,j=-1;return({
  never:()=>0, always:()=>1, random:()=>rr()<.02,
  doors:doorNow, holes:holeSoon, bundles:bunSoon,
  'doors+holes':s=>doorNow(s)||holeSoon(s),
  'doors+bundles':s=>doorNow(s)||bunSoon(s),
  greedy:s=>doorNow(s)||holeSoon(s)||bunSoon(s),
  'greedy-bridge':s=>(doorNow(s)||holeSoon(s)||bunSoon(s))&&!underR(s),
  // greedy with up to 130 ms lag and one chance in five of not reacting
  novice:s=>{if(j>=0)return j--==0;const w=doorNow(s)||holeSoon(s)||bunSoon(s);if(!w){k=0;return 0}if(k)return 0;k=1;if(rr()<.2)return 0;j=rr()*8|0;return 0},
  planner:s=>{if(k++%4)return 0;const[a,b]=plan(s,+(process.env.W||12),4,1.5);return a>b},
  // same planner, late or early by up to 50 ms, like a hand
  shaky:s=>{if(j>=0)return j--==0;if(k++%4)return 0;const[a,b]=plan(s,+(process.env.W||12),4,1.5);if(a>=b-1e-6){j=rr()*4|0}return 0},
})[name]}
function run(name,seed,load){const s=newSim(seed,load),b=mk(name);let bt=[0,0,0,0];const hp={};s.fx=(c,k,e)=>{if(c=='deliver'||c=='waste'){hp.d=c=='deliver';hp.p=0;hp.b=0}if(c=='grab')hp.b=1;if(c=='land'){if(hp.p)log.H[hp.d?1:hp.b?2:3]+=hp.p}if(c=='pothole')log.H[0]++;if(c=='clear')hp.p++};
  let pend=null;let hopKind=null;const log={H:[0,0,0,0],D:[0,0],B:[0,0],one:0};
  const seen=new Set();
  while(!s.dead&&s.t<MAXT){if(s.at<0&&b(s))tap(s);const h=s.ents.filter(e=>!seen.has(e)&&e.x+e.w<s.x-.3);
    const bb=s.bumps;tick(s);for(const e of h){seen.add(e)}
    for(const e of s.ents)if(!seen.has(e)&&e.x+e.w<s.x-.2){seen.add(e);if(e.k=='D')log.D[e.done]++;if(e.k=='B')log.B[e.done]++}}
  return{score:s.score,t:s.t,hops:s.hops,del:s.del,dbl:s.dbl,waste:s.waste,bumps:s.bumps,clip:s.clip,cause:s.cause,max:s.max,D:log.D,B:log.B,H:log.H}}
const[,,runs=200,load=0,only]=process.argv;
if(process.env.JOB){const[n,a,b]=process.env.JOB.split(',');const o=[];rr=rng(+a+1);for(let i=+a;i<+b;i++)o.push(run(n,i*7919+13,+load));process.stdout.write(JSON.stringify(o))}
else(async()=>{const N=+runs,C=os.cpus().length,names=(only||'never,always,random,doors,holes,bundles,doors+holes,doors+bundles,greedy,greedy-bridge,shaky,planner').split(',');const res=[];
  for(const n of names){const parts=await Promise.all([...Array(C)].map((_,i)=>new Promise(r=>cp.execFile(process.execPath,[__filename,runs,load],{env:{...process.env,JOB:[n,Math.floor(N*i/C),Math.floor(N*(i+1)/C)].join()},maxBuffer:1e9},(e,o)=>{if(e)console.log(e);r(JSON.parse(o))}))));
    const a=parts.flat(),m=f=>a.reduce((q,r)=>q+f(r),0)/a.length,sc=a.map(r=>r.score).sort((x,y)=>x-y),ts=a.map(r=>r.t).sort((x,y)=>x-y);const ca={};a.forEach(r=>ca[r.cause]=(ca[r.cause]||0)+1);
    res.push({bot:n,mean:+m(r=>r.score).toFixed(0),median:sc[sc.length>>1],p90:sc[sc.length*.9|0],secs:+ts[ts.length>>1].toFixed(0),hops:+m(r=>r.hops).toFixed(0),deliver:+m(r=>r.del).toFixed(0),'2job%':+(100*m(r=>r.dbl)/Math.max(1,m(r=>r.hops))).toFixed(0),waste:+m(r=>r.waste).toFixed(0),bumps:+m(r=>r.bumps).toFixed(1),clip:+m(r=>r.clip).toFixed(0),'door%':+(100*m(r=>r.D[1])/m(r=>r.D[0]+r.D[1])).toFixed(0),'bun%':+(100*m(r=>r.B[1])/m(r=>r.B[0]+r.B[1])).toFixed(0),'holes bump/door/bun/only %':(()=>{const h=[0,1,2,3].map(i=>m(r=>r.H[i])),z=h.reduce((x,y)=>x+y)||1;return h.map(x=>Math.round(100*x/z)).join('/')})(),cause:JSON.stringify(ca)})}
  const best=Math.max(...res.map(r=>r.mean));res.forEach(r=>r['%best']=+(100*r.mean/best).toFixed(0));console.table(res)})()
