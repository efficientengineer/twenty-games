// node tools/bots.js [runs] [menu e.g. 0,1,2]   runs the bots against the sim inside index.html
const fs=require('fs'),path=require('path'),f=path.join(__dirname,'../index.html');
const src=fs.existsSync(f)&&!process.env.PART?fs.readFileSync(f,'utf8').split('// ---- sim')[1].split('// ---- end sim')[0].replace(/^.*\n/,''):fs.readFileSync(path.join(__dirname,'../sim.part.js'),'utf8');
const S=new Function(src+';return{mk,step,P,FAM,count,wants,has,R,BR,HR}')();
for(const a of(process.env.SET||'').split(',').filter(Boolean)){const[k,v]=a.split('=');S.P[k]=+v}
const{mk,step,P,FAM,count,R,BR,HR}=S,hy=Math.hypot;
const N=+process.argv[2]||200,menu=(process.argv[3]||'0,1,2').split(',').map(Number),CAP=+process.env.CAP||300;
const hunted=(g,f)=>g.hunters.filter(h=>h.f==f&&h.wait<=0);
// shared steering: go to target, keep clear of mouths, don't clip unwanted bugs
function steer(g,T,careful,want){
  let best=-1e9,bx=0,by=0;const sp=P.spd;
  for(let i=0;i<=20;i++){const a=i/20*6.283,X=i<20?Math.cos(a):0,Y=i<20?Math.sin(a):0;let v=0;
    if(T){const d=hy(T.x-g.x,T.y-g.y)||1;v+=((T.x-g.x)*X+(T.y-g.y)*Y)/d*20}
    const wx=Math.max(R,Math.min(g.W-R,g.x+X*sp*.6)),wy=Math.max(R,Math.min(g.H-R,g.y+Y*sp*.6));
    for(const h of g.hunters){if(h.wait>0||h.mood!=1)continue;
      for(const t of[.12,.3,.6]){const px=Math.max(R,Math.min(g.W-R,g.x+X*sp*t)),py=Math.max(R,Math.min(g.H-R,g.y+Y*sp*t));
        const hx=h.x+h.vx*t,hy2=h.y+h.vy*t,c=hy(px-hx,py-hy2)-HR-R;if(c<4)v-=90/(t+.2);else if(c<45)v-=(45-c)*.55}}
    if(careful&&g.feast<0)for(const b of g.bugs){if(b==T||want&&want(b))continue;for(const t of[.08,.18]){const c=hy(g.x+X*sp*t-b.x,g.y+Y*sp*t-b.y);if(c<R+BR+4)v-=careful}}
    const ex=Math.min(wx,g.W-wx),ey=Math.min(wy,g.H-wy);if(g.heat){if(ex<45)v-=(45-ex)*.25;if(ey<45)v-=(45-ey)*.25}
    if(v>best){best=v;bx=X;by=Y}}
  return[bx,by]}
const near=(g,ok)=>{let d=1e9,r=null;for(const b of g.bugs)if(b.s>=1&&(!ok||ok(b))){const e=hy(b.x-g.x,b.y-g.y);if(e<d){d=e;r=b}}return r};
const prey=g=>{let d=1e9,r=null;for(const h of g.hunters)if(h.f==g.feast&&h.wait<=0){const e=hy(h.x-g.x,h.y-g.y);if(e<d){d=e;r=h}}return r};
const last=g=>g.body.length?FAM[g.body[g.body.length-1]]:-1;
const go=(g,t)=>t?[t.x-g.x,t.y-g.y]:[0,0];
const feastOr=(g,f)=>g.feast>=0?steer(g,prey(g),0):f();
const sameRule=(g,b)=>last(g)<0||b.f==last(g);
function think(g,o){ // what does my body become, who does that call, and is there a crowd worth turning on?
  const body=g.body.map(k=>FAM[k]),live=g.hunters.filter(h=>h.wait<=0);let best=-1e9,T=null;
  const n=[0,1,2].map(f=>live.filter(h=>h.f==f).length),heat=Math.max(1,g.heat);
  const cash=f=>{const c=Math.min(3,live.filter(h=>h.f==f&&hy(h.x-g.x,h.y-g.y)<o.reach).length);return c*(c+1)/2*P.bite};
  for(const b of g.bugs){if(b.s<1)continue;const d=hy(b.x-g.x,b.y-g.y),nb=[...body,b.f].slice(-3),L=nb.length;let v=heat*o.pts;
    const run=L>1&&nb[L-2]==b.f?(L>2&&nb[0]==b.f?3:2):1,h2=[0,1,2].reduce((a,f)=>a+(nb.includes(f)?n[f]:0),0);
    if(run==3){const c=cash(b.f)*heat;v+=c?c-o.wait*(n[b.f]>3?0:3-n[b.f])*heat:-o.waste}
    else{v+=Math.min(h2,o.max)*o.hot-Math.max(0,h2-o.max)*o.risk;v+=cash(b.f)*Math.max(1,h2)*(run==2?o.plan:o.plan*o.plan)}
    v-=d*o.dist;
    for(const h of g.hunters)if(h.mood==1){const t=Math.max(0,Math.min(1,((h.x-g.x)*(b.x-g.x)+(h.y-g.y)*(b.y-g.y))/(d*d||1)));if(hy(g.x+(b.x-g.x)*t-h.x,g.y+(b.y-g.y)*t-h.y)<HR+R+8)v-=o.cross}
    if(v>best){best=v;T=b}}
  return T}
const O={risk:8,pts:2,plan:.9,dist:.1,cross:40,reach:250,waste:30,hot:0,max:7,wait:2}; // best of 120 random settings, tools/tune.sh
for(const a of(process.env.O||'').split(',').filter(Boolean)){const[k,v]=a.split('=');O[k]=+v}
const bots={
  random:(g,m)=>{if(!(m.n-->0)){m.n=6;m.a=m.r()*6.28}return[Math.cos(m.a),Math.sin(m.a)]},
  never:g=>steer(g,null,60),
  always_nearest_blind:g=>go(g,g.feast>=0?prey(g):near(g)),
  nearest:g=>feastOr(g,()=>steer(g,near(g),0)),
  same_as_last:g=>feastOr(g,()=>steer(g,near(g,b=>sameRule(g,b)),25,b=>sameRule(g,b))),
  only_blue:g=>feastOr(g,()=>steer(g,near(g,b=>b.f==0),25,b=>b.f==0)),
  different:g=>{const ok=b=>!count(g,b.f)||g.body.length==3&&FAM[g.body[0]]==b.f;return feastOr(g,()=>steer(g,near(g,ok),25,ok))},
  thoughtful:(g,m)=>feastOr(g,()=>{if(!(m.n-->0)||!g.bugs.includes(m.T)){m.T=think(g,O);m.n=3}return steer(g,m.T,25)}),
};
// planner: every half second imagine 5 s of each plan on a reshuffled copy of the world, keep the best
const clone=(g,seed)=>{const c={...g,body:[...g.body],bugs:g.bugs.map(b=>({...b})),hunters:g.hunters.map(h=>({...h})),slime:g.slime.map(b=>({...b})),bag:[],hbag:[],ev:[],log:[]};let s=seed;c.r=()=>(s=(s*16807)%2147483647)/2147483647;return c};
const commit=f=>g=>{const ok=b=>b.f==f;return feastOr(g,()=>steer(g,near(g,ok),25,ok))};
const plans={blue:commit(0),yellow:commit(1),green:commit(2),mix:g=>bots.different(g),near:g=>bots.nearest(g),wait:g=>g.feast>=0?bots.nearest(g):steer(g,null,40)};
const picks={};
bots.planner=(g,m)=>{if(g.feast>=0){m.n=0;return plans.near(g)}
  if(!(m.n-->0)){m.n=5;let best=-1e9;for(const p in plans){let v=0;const R=+process.env.ROLL||1;for(let i=0;i<R;i++){const c=clone(g,1+g.t*1000|0+i*77);let a=[0,0],k=0;
      const T=c.t+(+process.env.HOR||6);while(!c.dead&&(c.t<T||c.feast>=0)){if(k++%2==0)a=plans[p](c,m);step(c,1/15,a[0],a[1])}
      v+=c.score-g.score-(c.dead?(+process.env.DIE||150):0)-(c.body.includes(0)?0:0)}
      v/=R;if(v>best){best=v;m.p=p}}
    picks[m.p]=(picks[m.p]||0)+1}
  return plans[m.p](g,m)};
const only=process.env.ONLY&&process.env.ONLY.split(',');let top=0;const rows=[];
for(const name in bots){if(!only&&name=='planner')continue;if(only&&!only.includes(name))continue;const sc=[],ts=[];let me=0,fe=0,ea=0,st=0,near1=0,same=0,dec=0,kinds={};
  for(let i=0;i<N;i++){const g=mk((+process.env.SEED||1000)+i,menu,i&1?.5:1.6);let s=i*7+1;const m={n:0,r:()=>(s=(s*16807)%2147483647)/2147483647};
    let v=[0,0],q=[[0,0],[0,0]],k=0;while(!g.dead&&g.t<CAP){if(k++%3==0){q.push(bots[name](g,m));v=q.shift()} // decides 10x a second, acts 0.2 s late, like a person
        const before=g.feast<0?near(g):null,l=last(g),mm=g.meals;step(g,1/30,v[0],v[1]);
        if(g.meals>mm&&l>=0){dec++;const e=g.ev.filter(e=>e.e=='eat').pop();if(FAM[e.k]==l)same++;}
        g.ev.length=0}
    sc.push(g.score);ts.push(g.t);me+=g.meals;fe+=g.feasts;ea+=g.eaten;if(g.dead&&g.dead.why=='starve')st++}
  sc.sort((a,b)=>a-b);ts.sort((a,b)=>a-b);const mean=sc.reduce((a,b)=>a+b)/N;top=Math.max(top,mean);
  rows.push([name,mean,sc[N>>1],sc[N*.9|0],ts[N>>1],me/N,fe/N,ea/N,st/N*100,dec?same/dec*100:0])}
console.log('bot                    mean  ofBest median   p90  medSec meals feasts eaten starve% same%');
for(const r of rows)console.log(r[0].padEnd(20),r[1].toFixed(0).padStart(6),(r[1]/top*100).toFixed(0).padStart(6)+'%',...r.slice(2).map(x=>x.toFixed(x<100&&x%1?1:0).padStart(6)));

if(Object.keys(picks).length){const t=Object.values(picks).reduce((a,b)=>a+b);console.log('planner used '+Object.entries(picks).map(([k,v])=>k+' '+(v/t*100).toFixed(0)+'%').join(', '))}
