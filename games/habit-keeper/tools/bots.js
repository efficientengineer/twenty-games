// node tools/bots.js [runs]  -- plays the rules block of ../index.html with noisy hands
const fs=require('fs'),path=require('path');
const src=fs.readFileSync(path.join(__dirname,'../index.html'),'utf8').match(/\/\/RULES([\s\S]*?)\/\/ENDRULES/)[1];
const R=new Function(src+';return{C,newRun,step,arrive,armX,mult,stackAt,hot,KEEPERS}')();
const {C}=R;
const N=+process.argv[2]||1000, KEEP=process.argv[3]||0;
let seed=1;const rnd=()=>{seed=seed+0x6D2B79F5|0;let t=Math.imul(seed^seed>>>15,1|seed);t=t+Math.imul(t^t>>>7,61|t)^t;return((t^t>>>14)>>>0)/4294967296};
const gauss=()=>Math.sqrt(-2*Math.log(1-rnd()))*Math.cos(6.283*rnd());
let SK={aim:6,time:.06,looks:6};
// noisy human aim: glance at a few moments/spots in the chosen hole, take the clearest, then miss it a bit
function throwAt(s,h,instant){
  let best=-1,bt=0,bx=0;
  for(let i=0;i<(instant?1:SK.looks);i++){const t=instant?0:rnd()*1.6;
    for(let j=0;j<5;j++){const x=(j/2-1)*C.RANGE;let c=99;
      for(const a of s.arms)if(a.hole===h)c=Math.min(c,Math.abs(x-R.armX(s,a,t+C.FLIGHT)));
      if(c>best){best=c;bt=t;bx=x}}}
  const t=Math.max(0,bt+.35+gauss()*SK.time);
  R.step(s,t);R.step(s,C.FLIGHT);
  return R.arrive(s,h,Math.max(-C.RANGE,Math.min(C.RANGE,bx+gauss()*SK.aim)));
}
// chance table measured from the same hands: P[phase][stack]
let P=[];
function calibrate(){P=[];for(let lv=0;lv<8;lv++){P[lv]=[];for(let k=0;k<=8;k++){let ok=0;const n=250;
  for(let i=0;i<n;i++){const s=R.newRun(rnd,+KEEP);s.n=lv*12;s.arms=[];for(let q=0;q<k;q++)s.arms.push({hole:0,p:rnd()*6.28,w:.8+.1*(q*3%5),id:q});
    if(throwAt(s,0)===true||s.last.ok)ok++}
  P[lv][k]=ok/n}}}
const pk=(s,k)=>P[Math.min(7,s.n/12|0)][Math.min(8,k)];
const H=[0,1,2,3,4,5];
const argmax=(f)=>{let b=-1e9,r=0;for(const h of H){const v=f(h)+rnd()*1e-6;if(v>b){b=v;r=h}}return r};
function lay(s){return{h:s.arms.map(a=>a.hole),v:s.vals.slice(),M:s.max,n:s.n}}
const cnt=(l,h)=>{let c=0;for(const x of l.h)if(x===h)c++;return c};
const mx=l=>{let m=0;for(const h of H)m=Math.max(m,cnt(l,h));return m};
function look(l,d,LIFE){let best=-1e9,bh=0;for(const h of H){const k=cnt(l,h),p=pk(l,k),m=mx(l);
  const pay=l.v[h]*Math.max(1,k===m&&m>0?(C.HOTPAY||1):m);
  let u=p*pay-(1-p)*LIFE;
  if(d>1&&(d>2?true:true)){const nh=l.h.slice();nh.push(h);if(nh.length>l.M)nh.shift();const v=l.v.slice();v[h]=C.MEAN;
    u+=.95*look({h:nh,v,M:l.M,n:l.n+1},d-1,LIFE)[0]}
  if(u>best){best=u;bh=h}}return[best,bh]}
const evOne=s=>argmax(h=>{const k=R.stackAt(s,h),m=R.mult(s,h);return pk(s,k)*s.vals[h]*m});
const bots={
 random:s=>rnd()*6|0,
 'press-now random':s=>[rnd()*6|0],
 'same hole':s=>0,
 richest:s=>argmax(h=>s.vals[h]),
 coldest:s=>argmax(h=>-R.stackAt(s,h)),
 'coldest+richest':s=>argmax(h=>-R.stackAt(s,h)*100+s.vals[h]),
 'best payout':s=>argmax(h=>s.vals[h]*R.mult(s,h)),
 'best payout, stack<2':s=>argmax(h=>s.vals[h]*R.mult(s,h)-(R.stackAt(s,h)>1?1e3:0)),
 'EV one step':evOne,
};
for(const K of [2,3,4,5])bots['build to '+K+' then cash']=s=>{const m=R.hot(s).k;if(s.building===undefined)s.building=true;if(m>=K)s.building=false;if(m<=1)s.building=true;
  if(s.building){const hh=R.hot(s);return hh.k?hh.h:argmax(h=>-s.vals[h])}return argmax(h=>s.vals[h]*10-(R.stackAt(s,h)?1e3:0))};
for(const [d,L] of [[2,20],[3,20],[3,40],[3,80],[4,40]])bots[`plan d${d} life${L}`]=s=>look(lay(s),d,L)[1];
function play(f){const s=R.newRun(rnd,+KEEP);let g=0,bait=0;while(!s.over&&g++<600){const c=f(s);const inst=Array.isArray(c),h=inst?c[0]:c;
    const pay=s.vals[h]*R.mult(s,h);let mxp=0;for(const q of H)if(R.stackAt(s,q)===0)mxp=Math.max(mxp,s.vals[q]*R.mult(s,q));if(R.stackAt(s,h)>0&&pay<mxp)bait++;
    throwAt(s,h,inst)}return[s.score,s.n,bait]}
if(require.main===module){for(const sk of [{aim:9,time:.1,looks:3,n:'clumsy'},{aim:6,time:.06,looks:6,n:'ordinary'},{aim:3,time:.03,looks:14,n:'expert'}]){SK=sk;seed=7;calibrate();
 console.log('\n'+sk.n,'clear chance by stack 0-6, throw 0:',P[0].slice(0,7).map(x=>x.toFixed(2)).join(' '),'| throw 48:',P[4].slice(0,7).map(x=>x.toFixed(2)).join(' '));
 const res=[];for(const b in bots){const slow=/plan/.test(b);const n=slow?Math.min(N,/d4/.test(b)?60:N):N;let S=[],T=0,B=0;for(let i=0;i<n;i++){const r=play(bots[b]);S.push(r[0]);T+=r[1];B+=r[2]}
  S.sort((a,b)=>a-b);res.push([b,S.reduce((a,b)=>a+b)/n,S[n>>1],T/n,B/T,n])}
 const top=Math.max(...res.map(r=>r[1]));for(const r of res)console.log(r[0].padEnd(26),'mean',r[1].toFixed(0).padStart(6),(100*r[1]/top).toFixed(0).padStart(4)+'%','median',String(r[2]).padStart(5),'throws',r[3].toFixed(1),'cheap-bait share',(100*r[4]).toFixed(0)+'%','n='+r[5])}}
