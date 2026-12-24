const fs=require('fs'),path=require('path');
const f=['index.html'].map(n=>path.join(__dirname,'..',n)).find(fs.existsSync);
const src=fs.readFileSync(f,'utf8').split('/*SIM*/')[1].split('/*END*/')[0];
const over=process.argv[3]?`Object.assign(K,${process.argv[3]});`:'';
const G=new Function(src+over+';return{newSim,rattle,fire,hot,cold,land,hit,K,STEEL,COLS,ROWS,W,JY,H}')();
const {K,COLS,ROWS,W,JY}=G;
const N=+process.argv[2]||200;
// one trace per angle: the path for heat n is a prefix of the path for more heat
function looks(S,a,m,ns){const T={hp:S.hp.slice(),mt:S.mt.slice(),score:0,chain:0,carry:0,heat:99,shots:0,x:S.x,type:0};const b=G.fire(T,a)[0];const st=[{c:0,pts:0,k:0,mint:0,low:0,y:JY,top:0}];let low=0,ymin=JY;
  while(!b.cold){G.hot(T,b,(e,i)=>{if(e==='break'){st[st.length-1].nx=Math.pow((i/COLS|0)/ROWS,3);low+=Math.pow((i/COLS|0)/ROWS,3);st.push({c:99-b.heat,pts:T.score,k:T.chain,mint:T.carry,low,y:b.y,top:ymin<60})}});ymin=Math.min(ymin,b.y)}
  let j=0;return ns.map(n=>{while(j+1<st.length&&st[j+1].c<=n)j++;const q=st[j];return q.nx?{...q,low:q.low+q.nx*.6*(n-q.c)/(st[j+1].c-q.c)}:q})}
const A=[];for(let d=-72;d<=72;d+=4)A.push(d*Math.PI/180);
const avail=S=>{let L=S.wall[S.side],R=S.wall[S.side^1];return Math.max(1,Math.min(2*L-2,2*R-1)-1)};// rattles before death
function search(S,val,ns){let best=-1e9,o=[0,1];const m=avail(S);const H=n=>S.type===1?(n<6?(n+1)>>1:3+(n-5)*2):n+S.heat;ns=ns.filter(n=>n<=m);const hs=ns.map(H);for(const a of A){const L=looks(S,a,m,hs);for(let q=0;q<ns.length;q++){const v=val(L[q],ns[q],S);if(v>best){best=v;o=[a,ns[q]]}}}return o}
const all=[1,2,3,4,5,6,7,8,9,10,11,12,14,16,18,20];
const R0=Math.random;
const bots={
 random:S=>[A[R0()*A.length|0],1+(R0()*10|0)],
 never:S=>[0,1],
 always:S=>[0,99],
 greedy:S=>search(S,(l,n)=>l.k-n*.001,all),
 thoughtful:(S)=>{const w=P;const need=1-(S.wall[0]+S.wall[1])/(2*S.cap);return search(S,(l,n)=>l.pts*w[0]+l.k*w[5]+(l.mint+l.k/K.div)*w[1]*(.3+need)+l.low*w[2]-n*(w[3]+need*w[4])+(l.top?w[6]:0),all)}};
for(const n of [2,3,4,5,6,8,10])bots['hold'+n+'-bestaim']=S=>search(S,l=>l.k,[Math.min(n,Math.max(1,avail(S)))]);
for(const n of [4,6])bots['hold'+n+'-straight']=S=>[0,Math.min(n,Math.max(1,avail(S)))];
bots['tillhalf-bestaim']=S=>{const m=Math.max(1,avail(S)>>1);return search(S,l=>l.k,[m])};
bots['lowest']=S=>search(S,(l,n)=>l.low-n*.001,[1,2,3,4,5,6]);
bots['break-out-top']=S=>search(S,(l,n)=>(l.top?100:0)-n,all);
let P=[.04,.25,1.77,.56,.41,.39,1.21];
function run(bot,seed,noise,hist){const S=G.newSim(seed*7919+13,+process.env.TYPE||0);
  while(!S.dead&&S.shots<150){run.all++;if(S.wall[0]+S.wall[1]<=5)run.limp++;let[a,n]=bot(S);if(noise){a+=(R0()-.5)*.1;n=Math.max(1,n+(R0()<.25?1:0))}
    hist&&(hist[n]=(hist[n]||0)+1);
    for(let i=0;i<n&&!S.dead;i++)G.rattle(S);if(S.dead)break;
    let t=0,cx=0,ok=0,kp=0;for(const b of G.fire(S,a)){while(!b.cold)G.hot(S,b);let u=0;while(b.y<JY&&u<15){G.cold(S,b,1/60);u+=1/60}t=Math.max(t,u);
      if(!noise||R0()<.94){ok=1;cx=b.x;kp+=b.keep}}
    run.t+=t;run.n++;G.land(S,ok,cx,null,kp)}
  return S}
run.t=0;run.n=0;
if(require.main===module){
 const tune=process.argv[4];
 if(tune){let bs=0,rr=()=>R0();const sc=p=>{P=p;let s=0;for(let i=0;i<60;i++)s+=run(bots.thoughtful,i+5000,1).score;return s/60};
  let cur=P;bs=sc(cur);for(let i=0;i<+tune;i++){const p=cur.map(v=>v*Math.exp((R0()-.5)*1.6));const s=sc(p);if(s>bs){bs=s;cur=p}}P=cur;if(!process.env.BRIEF)console.log('tuned',bs|0,cur.map(v=>+v.toFixed(2)))}
 const rows=[];for(const k in bots){if(process.argv[5]&&!k.match(process.argv[5]))continue;const h={},d={};let s=0,sh=0,ch=0;run.t=run.n=run.limp=run.all=0;const sl=[];for(let i=0;i<N;i++){const S=run(bots[k],i+1,1,h);s+=S.score;sl.push(S.score);sh+=S.shots;ch+=S.best;const q=S.crushed?'fall':S.dead;d[q]=(d[q]||0)+1}
  const tot=Object.values(h).reduce((a,b)=>a+b),top=Object.entries(h).sort((a,b)=>b[1]-a[1])[0];sl.sort((a,b)=>a-b);
  rows.push({bot:k,score:s/N|0,med:sl[N>>1],shots:+(sh/N).toFixed(1),best:+(ch/N).toFixed(1),fall:+(run.t/run.n).toFixed(2),limp:(100*run.limp/run.all|0)+'%',topHold:top[0]+' '+(100*top[1]/tot|0)+'%',dead:JSON.stringify(d)})}
 rows.sort((a,b)=>b.score-a.score);if(process.env.BRIEF){const m=rows[0].score;console.log(process.argv[3],'|',rows.map(r=>r.bot.replace('-bestaim','')+' '+(r.score/m*100|0)+'%/'+r.shots+' limp'+r.limp).join('  '),'|',m)}else console.table(rows)}
