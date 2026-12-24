// node tools/bots.js [runs]  -- plays the rules block of ../index.html with noisy hands
const fs=require('fs'),path=require('path');
const src=fs.readFileSync(path.join(__dirname,'../index.html'),'utf8').match(/\/\/RULES([\s\S]*?)\/\/ENDRULES/)[1];
const R=new Function(src+';return{C,back,newRun,step,arrive,armX,mult,stackAt,hotK,isGold,KEEPERS}')();
const {C}=R;R.hot=s=>{const k=R.hotK(s);return{k,h:[0,1,2,3,4,5].find(h=>k&&R.stackAt(s,h)===k)}};if(process.env.SET)Object.assign(C,JSON.parse(process.env.SET));
const N=+process.argv[2]||1000, KEEP=process.argv[3]||0;
let seed=1;const rnd=()=>{seed=seed+0x6D2B79F5|0;let t=Math.imul(seed^seed>>>15,1|seed);t=t+Math.imul(t^t>>>7,61|t)^t;return((t^t>>>14)>>>0)/4294967296};
const gauss=()=>Math.sqrt(-2*Math.log(1-rnd()))*Math.cos(6.283*rnd());
let SK={aim:6,time:.06,looks:6};
// noisy human aim: glance at a few moments/spots in the chosen hole, take the clearest, then miss it a bit
function throwAt(s,h,instant){
  if(h===s.shut){const v=s.vals.map((v,i)=>i===s.shut?-1:v-R.stackAt(s,i)*3);h=v.indexOf(Math.max(...v))}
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
  for(let i=0;i<n;i++){const s=R.newRun(rnd,+KEEP);s.fat=lv*2.5;s.shut=-1;s.n=lv*8;s.arms=[];for(let q=0;q<k;q++)s.arms.push({hole:0,p:rnd()*6.28,w:.8+.1*(q*3%5),id:q});
    if(throwAt(s,0)===true||s.last.ok)ok++}
  P[lv][k]=ok/n}}}
const pk=(s,k)=>P[Math.min(7,s.fat/2.5|0)][Math.min(8,k)];
const H=[0,1,2,3,4,5];
const argmax=(f)=>{let b=-1e9,r=0;for(const h of H){const v=f(h)+rnd()*1e-6;if(v>b){b=v;r=h}}return r};
function lay(s){return{h:s.arms.map(a=>a.hole),v:s.vals.slice(),M:s.max,B:s.back,K:s.K,shut:s.shut,n:s.n,fat:s.fat}}
const cnt=(l,h)=>{let c=0;for(const x of l.h)if(x===h)c++;return c};
const mx=l=>{let m=0;for(const h of H)m=Math.max(m,cnt(l,h));return m};
function cands(l){if(l.K.twin||l.K.shut)return H;const r=[],by={};for(const h of H){const k=cnt(l,h);const b=by[k]||(by[k]=[h,h]);if(l.v[h]>l.v[b[0]])b[0]=h;if(l.v[h]<l.v[b[1]])b[1]=h}
  for(const k in by){r.push(by[k][0]);if(by[k][1]!==by[k][0])r.push(by[k][1])}return r}
function look(l,d,LIFE){let best=-1e9,bh=0;const m=mx(l),K=l.K,gd=R.isGold(K,l.n)?2:1;for(const h of cands(l)){if(h===l.shut)continue;const k=cnt(l,h),p=pk(l,k),on=k<m;
  let u=p*(l.v[h]*(on?m:1)*gd+LIFE*((on?l.B[m]:0)-1))-(1-p)*LIFE*C.GRAB;
  if(d>1){const nh=l.h.slice();nh.push(h);if(K.twin)nh.push((h+1)%6);while(nh.length>l.M)nh.shift();let v=l.v.slice();if(K.ripe)v=v.map((x,i)=>cnt(l,i)?Math.min(12,x+1):x);v[h]=C.MEAN;
    u+=.97*look({h:nh,v,M:l.M,B:l.B,K,shut:K.shut?h:-1,n:l.n+1,fat:l.fat},d-1,LIFE)[0]}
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
const quiet=(s,m)=>argmax(h=>s.vals[h]-(R.stackAt(s,h)>m?1e3:0)),hotc=s=>{const m=R.hot(s).k;return argmax(h=>R.stackAt(s,h)===m?-s.vals[h]:-1e3)};
for(const K of [2,3,4,5])for(const z of [1,2,3])if(z<K)for(const q of [0,1])bots[`build ${K}, cash to ${z}, on <=${q}`]=s=>{const m=R.hot(s).k;if(s.b===undefined)s.b=true;if(m>=K)s.b=false;if(m<=z)s.b=true;return s.b?hotc(s):quiet(s,q)};
for(const [d,L] of [[1,8],[2,8],[3,8],[4,8]])bots[`plan d${d} ball${L}`]=s=>look(lay(s),d,L)[1];
function play(f){const s=R.newRun(rnd,+KEEP,rnd()*6|0);let g=0,bait=0;while(!s.over&&g++<250){const c=f(s);const inst=Array.isArray(c),h=inst?c[0]:c;
    const pay=s.vals[h]*R.mult(s,h);let mxp=0;for(const q of H)if(R.stackAt(s,q)===0)mxp=Math.max(mxp,s.vals[q]*R.mult(s,q));if(R.stackAt(s,h)>0&&pay<mxp)bait++;
    throwAt(s,h,inst)}return[s.score,s.n,bait]}
if(process.env.TRACE){calibrate();const s=R.newRun(rnd,+KEEP);let g=0;while(!s.over&&g++<45){const st=H.map(h=>R.stackAt(s,h)+'/'+s.vals[h]).join(' '),h=look(lay(s),4,8)[1],k=R.stackAt(s,h);throwAt(s,h);console.log(st,'-> hole',h,'stack',k,s.last.ok?'+'+s.last.gain+' x'+s.last.m:'GRAB','balls',s.lives)}process.exit()}
if(require.main===module){for(const sk of [{aim:9,time:.1,looks:3,n:'clumsy'},{aim:6,time:.06,looks:6,n:'ordinary'},{aim:3,time:.03,looks:14,n:'expert'}].filter(x=>!process.env.SK||x.n===process.env.SK)){SK=sk;seed=7;calibrate();
 console.log('\n'+sk.n,'clear chance by stack 0-6, 0 eaten:',P[0].slice(0,7).map(x=>x.toFixed(2)).join(' '),'| 10 eaten:',P[4].slice(0,7).map(x=>x.toFixed(2)).join(' '));
 const res=[];for(const b in bots){const slow=/plan/.test(b);const n=slow?Math.min(N,+process.env.SLOW||40):N;let S=[],T=0,B=0;for(let i=0;i<n;i++){const r=play(bots[b]);S.push(r[0]);T+=r[1];B+=r[2]}
  S.sort((a,b)=>a-b);res.push([b,S.reduce((a,b)=>a+b)/n,S[n>>1],T/n,B/T,n])}
 const top=Math.max(...res.map(r=>r[1]));for(const r of res)console.log(r[0].padEnd(26),'mean',r[1].toFixed(0).padStart(6),(100*r[1]/top).toFixed(0).padStart(4)+'%','median',String(r[2]).padStart(5),'throws',r[3].toFixed(1),'cheap-bait share',(100*r[4]).toFixed(0)+'%','n='+r[5])}}
