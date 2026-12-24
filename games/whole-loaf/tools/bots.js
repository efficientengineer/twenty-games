// node tools/bots.js [runs] [plannerRuns] [kind] : pulls the sim out of index.html and plays it
const fs=require('fs'),path=require('path');const src=fs.readFileSync(path.join(__dirname,'../index.html'),'utf8').split('//SIM')[1].split('//END')[0];
const sim=new Function(src+';return{newGame,step,toss,loafR,T,LOAF,GULLS,RING,notice}')();const{newGame,step,toss,loafR,T,RING}=sim;
for(const a of process.argv)if(a.includes('='))T[a.split('=')[0]]=+a.split('=')[1];
const args=process.argv.slice(2).filter(a=>!a.includes('='));const N=+args[0]||300,PN=+(args[1]??10),KIND=+args[2]||0;
const inRing=s=>{let n=0;for(const g of s.g)if(g.s===0&&g.on&&Math.hypot(g.x-s.b.x,g.y-s.b.y)<RING)n++;return n};
const to=(s,p)=>{const dx=p.x-s.b.x,dy=p.y-s.b.y,d=Math.hypot(dx,dy)||1;return[dx/d,dy/d]};
const goal=(s,buns)=>{if(s.m<=0)return s.loaf;if(!buns)return s.nest;const prog=p=>s.tall?-p.y:p.x;let b=null;for(const q of s.buns)if(!b||prog(q)<prog(b))b=q;return b||s.nest};
let R=Math.random;
const policies={never:s=>[...to(s,goal(s,0)),0],always:s=>[...to(s,goal(s,0)),1],
 random:s=>{const a=R()*6.28;const g=to(s,goal(s,0));return[g[0]+Math.cos(a),g[1]+Math.sin(a),R()<.12]}};
for(let k=1;k<=10;k++){policies['ring'+k]=s=>[...to(s,goal(s,0)),inRing(s)>=k];policies['bun+ring'+k]=s=>[...to(s,goal(s,1)),inRing(s)>=k]}
for(const p of[.5,1,2,3])policies['every'+p+'s']=s=>[...to(s,goal(s,0)),Math.floor(s.t/p)!==Math.floor((s.t-.2)/p)];
policies.greedy=s=>{ // all buns, toss when ring holds enough for the stage
 return[...to(s,goal(s,1)),inRing(s)>=Math.max(2,s.g.length*.35)]};
const thoughtful=s=>{const g=goal(s,s.m>0&&0);let tgt=g;
 if(s.m>0){let hunters=0;for(const q of s.g)if(q.s===0&&q.on)hunters++;let bd=1e9;for(const q of s.buns){const det=Math.hypot(q.x-s.b.x,q.y-s.b.y)+Math.hypot(q.x-s.nest.x,q.y-s.nest.y)-Math.hypot(s.b.x-s.nest.x,s.b.y-s.nest.y);let cr=0;for(const h of s.g)if(h.s===0&&Math.hypot(h.x-q.x,h.y-q.y)<70)cr++;if(det<130&&cr<3&&det<bd){bd=det;tgt=q}}}
 let[dx,dy]=to(s,tgt);if(s.m>0)for(const q of s.g)if(q.s===0){const ex=s.b.x-q.x,ey=s.b.y-q.y,e=Math.hypot(ex,ey);if(e<90){const f=.35*(90-e)/90;dx+=ex/e*f;dy+=ey/e*f}}
 let soon=0,lure=0;const r=loafR(s.m);if(s.m>0)for(const q of s.g)if(q.s===0&&q.on){const d=Math.hypot(q.x-s.b.x,q.y-s.b.y);if(d<RING){lure++;if(d<r+34)soon++}}
 const left=Math.hypot(s.b.x-s.nest.x,s.b.y-s.nest.y);
 return[dx,dy,lure*T.bite>s.M*T.chunk*.95&&soon>=1&&left>r+50]};
policies.thoughtful=thoughtful;
const clone=s=>({...s,b:{...s.b},g:s.g.map(g=>({...g})),c:s.c.map(c=>({...c})),buns:s.buns.slice(),loaf:{...s.loaf},left:[],ev:[]});
function planner(s){if(s.m<=0)return[...to(s,s.loaf),0];let best=null,bv=-1e9;const st=s.stage;const base=[to(s,s.nest),...s.buns.map(b=>to(s,b))];for(let i=0;i<8;i++)base.push([Math.cos(i*.785),Math.sin(i*.785)]);
 for(const d of base)for(let t=0;t<2;t++){const c=clone(s);if(t)toss(c);for(let i=0;i<9;i++)step(c,d[0],d[1],1/30);let k=0,a;while(c.mode==='go'&&c.stage===st&&k<420){if(k%6===0){a=thoughtful(c);if(a[2])toss(c)}step(c,a[0],a[1],1/30);k++}
  const v=c.mode==='dead'?-200:c.stage>st||c.mode==='won'?c.score-s.score:-50;if(v>bv){bv=v;best=[d[0],d[1],t]}}return best}
policies.planner=planner;
function run(p,seed,dt=1/60){let x=seed*7919|0;R=()=>{x=(x*1103515245+12345)&0x7fffffff;return x/0x7fffffff};const s=newGame(seed,seed%2?.46:1.6,KIND);let a,i=0;while(s.mode==='go'&&s.t<400){if(i%12===0){a=p(s);if(a[2])toss(s)}step(s,a[0],a[1],dt);s.ev.length=0;i++}return s}
module.exports={sim,policies,run};
if(require.main===module){const out=[];for(const[n,p]of Object.entries(policies)){const c=n==='planner'?PN:N;if(!c)continue;let sc=0,won=0,st=0,t=0,to=0,bu=0,lv=[];for(let i=1;i<=c;i++){const s=run(p,i);sc+=s.score;won+=s.mode==='won';st+=s.stage;t+=s.t;to+=s.tosses;bu+=s.bunsGot}
 out.push({bot:n,score:+(sc/c).toFixed(1),won:(won/c*100).toFixed(0)+'%',loaves:+(st/c).toFixed(2),secs:+(t/c).toFixed(0),tosses:+(to/c).toFixed(1),buns:+(bu/c).toFixed(1)})}
 out.sort((a,b)=>b.score-a.score);console.table(out)}
