const fs=require('fs');const src=fs.readFileSync(process.env.SIM||__dirname+'/index.html','utf8');
let S=src.match(/<script id="sim">([\s\S]*?)<\/script>/);S=S?S[1]:src;
const f=new Function(S+`;return{T,newGame,preview,fire,stepBall,endTurn,W,LINE}`)();const{T,newGame,preview,fire,stepBall,endTurn,LINE}=f;
if(process.env.TUNE)Object.assign(T,JSON.parse(process.env.TUNE));
const MW=+(process.env.MW||2);const DW=+process.env.DW||3;const KN=JSON.parse(process.env.KINDS||'[3]'),KT=+(process.env.KIT||0);const A=[];for(let i=-26;i<=26;i++)A.push(i/26*1.35);
const size=(g,n)=>{let c=1;for(const k of g.nodes){let q=k.p;while(q){if(q===n){c++;break}q=q.p}}return c};
const topY=(g,n)=>{let y=n.y;for(const k of g.nodes){let q=k;while(q){if(q===n){y=Math.min(y,k.y);break}q=q.p}}return y};
const rnd=()=>Math.random();
const scan=(g,fn)=>{let b=-1e9,o=0;for(const a of A){const p=preview(g,a);const v=fn(p,a)+rnd()*.01;if(v>b){b=v;o=a}}return o};
const toward=(g,t)=>scan(g,p=>p.n===t?1e4:-Math.sqrt((p.x-t.x)**2+(p.y-t.y)**2));
const pick=(l,fn)=>l.reduce((a,b)=>fn(b)>fn(a)?b:a);
const mums=g=>g.nodes.filter(n=>n.mum);
const clone=g=>{const m=new Map(),c={...g,ev:[],buds:[],balls:[],nextMum:[],shot:{}};c.nodes=g.nodes.map(n=>{const k={...n};m.set(n,k);return k});for(const k of c.nodes){k.p=m.get(k.p)||null;k.m=m.get(k.m)}return c};
const run=(c,a)=>{fire(c,a);while(!stepBall(c));};
const bots={
 random:g=>(rnd()-.5)*2.7, always:g=>0,
 mother_any:g=>mums(g).length?toward(g,pick(mums(g),()=>rnd())):0,
 mother_tall:g=>mums(g).length?toward(g,pick(mums(g),m=>-topY(g,m))):0,
 mother_big:g=>mums(g).length?toward(g,pick(mums(g),m=>size(g,m))):0,
 topmost:g=>g.nodes.length?toward(g,pick(g.nodes,n=>-n.y)):0,
 deepest:g=>scan(g,p=>p.y),
 greedy:g=>scan(g,p=>p.n?size(g,p.n):0),
 thought:g=>{const c1=[];for(const a of A){const p=preview(g,a);if(!p.n){c1.push([a,-5]);continue}const s=size(g,p.n),d=Math.max(0,(330-topY(g,p.n))/60);c1.push([a,(p.n.mum?(s)+15:0)+d*d*DW*Math.min(1,s/3)+s*.3])}
  c1.sort((x,y)=>y[1]-x[1]);let b=-1e9,o=0;
  for(const[a]of c1.slice(0,14)){let v=0;for(const j of[-.015,0,.015]){const c=clone(g);c.score=0;fire(c,a+j);let n=0;while(!stepBall(c)&&c.shot.hits<2)n++;v+=c.score/3;let t=600;for(const n of c.nodes){t=Math.min(t,n.y);v-=(n.mum?MW:.3)/3}const d=Math.max(0,(300-t)/60);v-=d*d*DW/3}if(v>b){b=v;o=a}}return o},
 plan2:g=>{const A1=+(process.env.VA||10),B1=+(process.env.VB||6),M=+(process.env.VH||5),L1=+(process.env.VL||30),N1=+(process.env.VN||3);let b=-1e9,o=0;
  for(let i=0;i<A.length;i+=(M>9?2:1)){const a=A[i];let v=0;for(const j of[-.012,.012]){const c=clone(g);c.score=0;fire(c,a+j);while(!stepBall(c)&&c.shot.hits<M);v+=c.score;const h=new Map();for(const n of c.nodes){v-=N1;h.set(n.m.id,Math.min(h.get(n.m.id)??600,n.y))}for(const y of h.values())v-=A1+B1*((560-y)/100)**2+L1/Math.max(.2,(y-97)/28)**2}if(v>b){b=v;o=a}}return o},
 uproot:g=>scan(g,p=>p.n&&p.n.mum?1e3+size(g,p.n):p.n?size(g,p.n):0),
 oracleScore:g=>{let b=-1e9,o=0;for(const a of A){const c=clone(g);c.score=0;run(c,a);let t=600;for(const n of c.nodes)t=Math.min(t,n.y);const d=Math.max(0,(300-t)/40);const v=c.score-d*d*d*2;if(v>b){b=v;o=a}}return o},
 oracleSafe:g=>{let b=-1e9,o=0;for(const a of A){const c=clone(g);run(c,a);let v=0;for(const n of c.nodes)v-=n.mum?25:1+Math.max(0,(400-n.y)/50)**2;if(v>b){b=v;o=a}}return o}};
module.exports={bots,f,clone,run,size};
if(require.main===module){const N=+process.argv[2]||200,only=process.argv[3]?.split(',');
for(const k in bots){if(only&&!only.includes(k))continue;const n=k.startsWith('or')?Math.min(N,+process.env.ON||40):N;let dens=[0,0,0,0,0],dc=[0,0,0,0,0],fm=0,x2=0,t=[],s=[],bt=0,bn=0,mb=0,cap=0;
 for(let i=0;i<n;i++){const g=newGame(i*7919+13,KN,KT);while(!g.over&&g.turn<300){if(g.turn%10===0&&g.turn<50){dens[g.turn/10]+=g.nodes.length;dc[g.turn/10]++}const aa=bots[k](g)+(rnd()+rnd()-1)*.02,pp=preview(g,aa).n;fm+=!!(pp&&pp.mum);fire(g,aa);let c=0;while(!stepBall(g))c++;g.ev.length=0;bt+=c*(1/120);bn++;mb=Math.max(mb,c*(1/120));x2+=g.shot.mums>1;endTurn(g)}cap+=g.turn>=300;t.push(g.turn);s.push(g.score)}
 const m=a=>a.reduce((x,y)=>x+y)/a.length;s.sort((a,b)=>a-b);t.sort((a,b)=>a-b);console.log(k.padEnd(12),'turns',m(t).toFixed(1),'med',t[n>>1],'| score',m(s).toFixed(0),'med',s[n>>1],'| shot s',(bt/bn).toFixed(2),'max',mb.toFixed(1),'cap',cap,'| 1st=mother',(fm/bn*100).toFixed(0)+'% chain',(x2/bn*100).toFixed(0)+'% plants@0,10..',dens.map((d,i)=>dc[i]?Math.round(d/dc[i])+'':'-').join(' '))}}
