if(typeof window=='undefined'){var fs=require('fs'),src=fs.readFileSync(__dirname+'/../index.html','utf8').split('//CORE')[1].split('//END')[0]}
const C=typeof window=='undefined'?new Function(src+';return{newGame,step,P,W,H,DT,RSTEPS,ROUNDS,TAU,rng,stepPos,lenSteps,tailSteps,inPoly,area,bodyHit,startRound}')():window.CORE;
const {P,RSTEPS,TAU,ROUNDS,DT}=C;
const angd=(a,b)=>{let d=(b-a)%TAU;if(d>Math.PI)d-=TAU;if(d<-Math.PI)d+=TAU;return d};
// roll forward with turn plan u1 for n1 then u2 for n2; returns {dead, eat, bumps, near}
function roll(g,plan,opt){let x=g.x,y=g.y,a=g.a,k=0,n=0,eat=0,bump=0,dead=0,d2=0;const me=g.me,L=C.lenSteps(me.food,g.trait),X=roll.X,Y=roll.Y;const seen=new Set(),hit=new Set();let cl=0,cutK=0;const live=g.selves.filter(s=>s.live);
  for(const [u,cnt] of plan){for(let q=0;q<cnt;q++){const t=g.i+k;if(t>=RSTEPS)break;const r=C.stepPos(x,y,a+u*P.TURN*DT);x=r[0];y=r[1];a=r[2];X[k]=x;Y[k]=y;
    if(k%3==0){for(let f=0;f<g.food.length;f++){const o=g.food[f];if(o.on&&!seen.has(f)&&(o.x-x)**2+(o.y-y)**2<P.EATR**2){seen.add(f);eat+=1-k/400}}
     if(opt&&k%6==0){for(let j=Math.max(0,g.cut,t-L);j<t-40;j+=4){const bx=j<g.i?me.x[j]:X[j-g.i],by=j<g.i?me.y[j]:Y[j-g.i];if((bx-x)**2+(by-y)**2<100){
        const px=[],py=[];for(let q2=j;q2<=t;q2+=4){px.push(q2<g.i?me.x[q2]:X[q2-g.i]);py.push(q2<g.i?me.y[q2]:Y[q2-g.i])}
        const m={x:px,y:py},ins=[];for(const s of live)if(!hit.has(s)&&C.inPoly(m,0,px.length-1,s.hx[t],s.hy[t])){ins.push(s)}if(ins.length>=P.MIN)for(const s of ins){hit.add(s);bump++}break}}}
     for(const s of live)if(!hit.has(s)){
      if(C.bodyHit(s,t,x,y,P.HIT+3)){return{dead:1,k,eat,bump,hit}}}}
    k++}}
  roll.k=k;return{dead:0,k,eat,bump,hit,x,y,a}}
roll.X=new Float32Array(2000);roll.Y=new Float32Array(2000);
function ringsAt(g,r,k0){// polygon is rollout k0..k-1; who is inside at end
  const t=g.i+r.k-1;const out=[];const m={x:roll.X,y:roll.Y};for(const s of g.selves)if(s.live&&!r.hit.has(s)&&C.inPoly(m,k0,r.k-1,s.hx[t],s.hy[t]))out.push(s);return out}
const TURNS=[-1,-.5,-.2,0,.2,.5,1];
function planner(o){return{init(){return{plan:[],next:0,abs:-1}},act(g,b){
  const abs=g.round*RSTEPS+g.i;
  if(b.ring&&b.ring.length&&g.round==b.rr){const u=b.ring[0];if(--u[1]<=0)b.ring.shift();return u[0]}b.ring=null;
  if(abs<b.next)return b.u||0;b.next=abs+10;
  const liveN=g.selves.filter(s=>s.live).length,left=ROUNDS-g.round;
  const need=o.need?o.need(g,liveN,left):o.hoard?Math.min(o.hoard,Math.max(1,liveN)):1;const last=left==1;
  // ring candidates
  if(liveN&&o.ring!==false){let best=null,bv=0;const L=C.lenSteps(g.me.food,g.trait);
    for(const w of [1,.8,.65,.5,.4,.32])for(const d of [-1,1]){const n=Math.ceil(TAU/(w*P.TURN*DT))+2;if(n>L-2)continue;
      for(const [pu,pre] of [[0,0],[0,20],[0,45],[d*.5,25],[-d*.6,25],[-d,40],[d,30]]){if(g.i+pre+n>=RSTEPS)continue;const r=roll(g,[[pu,pre],[d*w,n]]);if(r.dead)continue;const c=ringsAt(g,r,pre);if(c.length<P.MIN)continue;
        let sum=0;for(const s of c)sum+=1+s.food;const v=sum*2**(c.length-2)-(o.hoard?r.bump*8:0)-pre*.01;const target=last&&!o.need?P.MIN:Math.max(need,P.MIN);
        if((c.length>=target)&&v>bv){bv=v;best=[[pu,pre],[d*w,n+3]].filter(z=>z[1]>0)}}}
    if(best){b.ring=best;b.rr=g.round;const u=best[0];if(--u[1]<=0)best.shift();return u[0]}}
  // steer
  let bu=0,bs=-1e9,tgt=o.target&&o.target(g);
  for(const u1 of TURNS)for(const u2 of TURNS){const r=roll(g,[[u1,24],[u2,46]],o.hoard>1&&!(o.cash&&o.cash(g,liveN,left)));let v=r.dead?-1000+r.k*5:0;v+=r.eat*(o.eat??1)*10;v-=r.bump*(o.hoard?40:-3);
    if(!r.dead){if(tgt)v-=Math.hypot(r.x-tgt[0],r.y-tgt[1])*tgt[2];else{let nd=1e9;for(const f of g.food)if(f.on){const d=Math.hypot(f.x-r.x,f.y-r.y);if(d<nd)nd=d}if(nd<1e9)v-=nd*.03*(o.eat??1)}
      if(o.chase&&!tgt){let nd=1e9;const t=Math.min(RSTEPS-1,g.i+r.k);for(const s of g.selves)if(s.live)nd=Math.min(nd,Math.hypot(s.hx[t]-r.x,s.hy[t]-r.y));if(nd<1e9)v-=nd*.05}}
    if(v>bs){bs=v;bu=u1}}
  return b.u=bu}}}
// foresight: every self passes near a hub at step M; ring it once K have gathered
const plan=(K,M=500,HX=200,HY=280)=>{const cash=(g,n,l)=>n>=K||l==1;return planner({hoard:K,cash,need:(g,n,l)=>cash(g,n,l)&&g.i>M-240?Math.max(P.MIN,Math.ceil(n*(g.i<M-60?.7:.4))):99,
  target(g){const n=g.selves.filter(s=>s.live).length,l=ROUNDS-g.round;
   if(cash(g,n,l)){if(g.i>M-330&&g.i<M-120){return[HX+70*Math.cos(g.round),HY+70*Math.sin(g.round),.4]}return null}
   const a=g.round*2.4,q=(M-g.i-70)*P.V*DT;if(g.i<M+10){const tx=HX+28*Math.cos(a),ty=HY+28*Math.sin(a),d=Math.hypot(g.x-tx,g.y-ty);if(d>q-60)return[tx,ty,.6]}return null}})};
// lasso: with every route known, pick the best circle of the whole round, get to its start on time, then draw it.
// K = ring when K are alive, shape = pass through the hub at step M in every round
const S={plan:0,miss:0,fail:0,n:{},die:{}};
const lasso=(K,shape,mm=0,M=500,HX=200,HY=280)=>{const low=g=>ROUNDS-g.round<=(mm?2:1)?P.MIN:mm||P.MIN;const base=planner({hoard:9,need:()=>99,target:g=>base.t(g)});
 const cash=g=>g.selves.filter(s=>s.live).length>=K||ROUNDS-g.round<=(mm?2:1);
 base.t=g=>{const b=base.b;if(b.c)return[b.c.sx,b.c.sy,Math.hypot(g.x-b.c.sx,g.y-b.c.sy)>(b.c.t0-g.i-40)*P.V*DT?1.2:0.02];
  if(shape&&!cash(g)){const a=g.round*2.4,tx=HX+shape*Math.cos(a),ty=HY+shape*Math.sin(a),q=(M-g.i-40)*P.V*DT,d=Math.hypot(g.x-tx,g.y-ty);if(g.i<M&&d>q-50)return[tx,ty,.8]}return null};
 function find(g){const mm0=low(g);let best=null,bv=0;const live=g.selves.filter(s=>s.live),v=P.V*DT;if(live.length<P.MIN)return null;
  for(let tc=g.i+150;tc<RSTEPS-6;tc+=15)for(const r of [46,60,75,90]){const n=Math.ceil(TAU*r/v);const t0=tc-n;if(t0<g.i+20||TAU*r>(g.trait==2?400:P.L0+P.LG*2))continue;
   const cs=[];for(const s of live)cs.push([s.hx[tc],s.hy[tc]]);
   for(let p=0;p<cs.length;p++)for(let q=p+1;q<cs.length;q++){for(const w of [.5,.35,.65]){const cx=cs[p][0]*w+cs[q][0]*(1-w),cy=cs[p][1]*w+cs[q][1]*(1-w);if(cx<r+12||cy<r+12||cx>C.W-r-12||cy>C.H-r-12)continue;
    let m=0,sum=0;for(let k=0;k<live.length;k++)if((cs[k][0]-cx)**2+(cs[k][1]-cy)**2<(r-10)**2){m++;sum+=1+live[k].food}
    const val=sum*2**(m-2);if(m<mm0||val<=bv)continue;
    for(const d of [-1,1])for(let f=0;f<8;f++){const f0=f*TAU/8,sx=cx+r*Math.cos(f0),sy=cy+r*Math.sin(f0);if(Math.hypot(sx-g.x,sy-g.y)>(t0-g.i)*v)continue;
     let ok=1;for(let k=0;k<=n&&ok;k+=4){const an=f0+d*k*TAU/n,x=cx+r*Math.cos(an),y=cy+r*Math.sin(an),t=t0+k;for(const s of live){if(C.bodyHit(s,t,x,y,P.HIT+5)){ok=0;break}}}
     if(ok&&val>bv){bv=val;best={cx,cy,r,d,f0,sx,sy,t0,tc,n,m}}}}}}
  return best}
 return{init(){return{b:{plan:[],next:0},c:null}},act(g,o){base.b=o;
  if(g.i==0){o.c=null;o.tries=0}
  if(!o.c&&cash(g)&&g.i%60==0){o.c=find(g);if(o.c){S.plan++;S.n[o.c.m]=(S.n[o.c.m]||0)+1}}
  if(o.c){const c=o.c;const near=Math.hypot(g.x-c.cx,g.y-c.cy),k=g.i-c.t0;
   if(g.i>c.tc+25){o.c=null;S.miss++}
   else if(k>-12||o.on){o.on=1;const an=Math.atan2(g.y-c.cy,g.x-c.cx),aim=an+c.d*.35,rr=c.r;const u=angd(g.a,Math.atan2(c.cy+rr*Math.sin(aim)-g.y,c.cx+rr*Math.cos(aim)-g.x))*6;
     let bu=null,bv=1e9;const u0=Math.max(-1,Math.min(1,u));for(const e of [0,.3,-.3,.7,-.7,1.4,-1.4]){const uu=Math.max(-1,Math.min(1,u0+e));for(const n2 of [0,.6,-.6]){const r=roll(g,[[uu,8],[n2+c.d*Math.min(1,P.V/c.r/P.TURN),30]]);const v=Math.abs(e)+Math.abs(n2)*.3+(r.dead?100-r.k:0);if(v<bv){bv=v;bu=uu}}}
     if(bv<62)return bu;o.on=0;o.c=null;S.fail++}
  }else o.on=0;
  return base.act(g,o.b)}}};
// coils
const hub=(M0,M1)=>g=>g.i>M0-100&&g.i<M1?[200,280,g.i>M0-40?.5:.25]:null;
const bots={
 random:{init:()=>({u:0}),act(g,b){if(g.i%20==0)b.u=Math.random()*2-1;return b.u}},
 always:{init:()=>({}),act:()=>.75}, never:{init:()=>({}),act:()=>0},
 greedyfood:{init:()=>({}),act(g){let nd=1e9,n;for(const f of g.food)if(f.on){const d=Math.hypot(f.x-g.x,f.y-g.y);if(d<nd){nd=d;n=f}}return n?angd(g.a,Math.atan2(n.y-g.y,n.x-g.x))*4:0}},
 safefood:planner({ring:false}),
 myopic:planner({chase:1}),
 hoard2:planner({hoard:2}),hoard3:planner({hoard:3}),hoard4:planner({hoard:4}),hoard5:planner({hoard:5}),
 meet1:planner({hoard:1,target:hub(420,640)}),meet2:planner({hoard:2,target:hub(420,640)}),meet3:planner({hoard:3,target:hub(420,640)}),meet4:planner({hoard:4,target:hub(420,640)}),meet5:planner({hoard:5,target:hub(420,640)}),meet7:planner({hoard:7,target:hub(420,640)}),
 plan2:plan(2),plan3:plan(3),plan4:plan(4),plan5:plan(5),plan7:plan(8),
 z2:lasso(2,0),z3:lasso(3,0),z4:lasso(4,0),z5:lasso(5,0),z6:lasso(6,0),z8:lasso(9,0),s2:lasso(2,30),s3:lasso(3,30),s4:lasso(4,30),s5:lasso(5,30),s6:lasso(6,30),s8:lasso(9,30),
 t4:lasso(4,30,3),t5:lasso(5,30,3),t6:lasso(6,30,3),t5n:lasso(5,0,3),t6n:lasso(6,0,3),t6b:lasso(6,30,4),t5w:lasso(5,45,3),
 coilonly:planner({hoard:7,eat:0,target:()=>[200,280,.5]}),
};
function brun(bot,seed){const g=C.newGame(seed,+process.env.TRAIT||0),b=bot.init(),rec={rings:[],bumps:0};while(!g.over){bstep(g,bot.act(g,b),rec)}rec.score=g.score;if(g.dead){const k=b.c?(b.on?'on':'approach'):'free';S.die[k]=(S.die[k]||0)+1}rec.rounds=g.round;rec.dead=g.dead;return rec}
function bstep(g,u,rec){C.step(g,u);for(const e of g.ev){if(e.t=='ring')rec.rings.push(e.n);if(e.t=='bump')rec.bumps++}}
const API={C,bots,run:brun,planner,hub,roll,ringsAt};
if(typeof window!='undefined')window.BOT=API;else{module.exports=API;if(require.main===module){const N=+process.argv[2]||100,only=process.argv[3]&&process.argv[3].split(',');for(const a of process.argv.slice(4)){const[k,v]=a.split('=');P[k]=+v}
 for(const k of only||Object.keys(bots)){Object.assign(S,{plan:0,miss:0,fail:0,n:{},die:{}});const s=[],rg=[];let d=0,b=0,r=0;const t=Date.now();for(let i=0;i<N;i++){const q=brun(bots[k],i*7919+1);s.push(q.score);d+=q.dead;b+=q.bumps;r+=q.rounds;rg.push(...q.rings)}if(process.env.DUMP)require('fs').writeFileSync(process.env.DUMP+k+'.json',JSON.stringify(s));s.sort((a,b)=>a-b);const h={};rg.forEach(n=>h[n]=(h[n]||0)+1);
 console.log(k.padEnd(11),'mean',(s.reduce((a,b)=>a+b)/N).toFixed(1).padStart(6),'med',s[N>>1],'p90',s[N*.9|0],'dead%',(d/N*100).toFixed(0),'rounds',(r/N).toFixed(1),'bumps',(b/N).toFixed(1),'rings/run',JSON.stringify(h),((Date.now()-t)/N).toFixed(0)+'ms',S.plan?JSON.stringify(S):'')}}
}