// node tools/bots.js [runs] [plannerRuns] [kind] : pulls the sim out of index.html and plays it
const fs=require('fs'),path=require('path');const src=fs.readFileSync(path.join(__dirname,'../index.html'),'utf8').split('//SIM')[1].split('//END')[0];
const sim=new Function(src+';return{newGame,step,toss,loafR,T,LOAF,GULLS,RING,notice}')();const{newGame,step,toss,loafR,T,RING}=sim;
for(const a of process.argv)if(a.includes('='))T[a.split('=')[0]]=+a.split('=')[1];
const args=process.argv.slice(2).filter(a=>!a.includes('='));const N=+args[0]||300,PN=+(args[1]??10),KIND=+args[2]||0;
const inRing=s=>{let n=0;for(const g of s.g)if((g.s===4||g.s===0&&g.on)&&Math.hypot(g.x-s.b.x,g.y-s.b.y)<RING)n++;return n};
const to=(s,p)=>{const dx=p.x-s.b.x,dy=p.y-s.b.y,d=Math.hypot(dx,dy)||1;return[dx/d,dy/d]};
const goal=(s,buns)=>{if(s.m<=0)return s.loaf;if(!buns)return s.nest;const prog=p=>s.tall?-p.y:p.x;let b=null;for(const q of s.buns)if(!b||prog(q)<prog(b))b=q;return b||s.nest};
let R=Math.random;
const policies={never:s=>[...to(s,goal(s,0)),0],always:s=>[...to(s,goal(s,0)),1],
 random:s=>{const a=R()*6.28;const g=to(s,goal(s,0));return[g[0]+Math.cos(a),g[1]+Math.sin(a),R()<.12]}};
for(let k=1;k<=10;k++){policies['ring'+k]=s=>[...to(s,goal(s,0)),inRing(s)>=k];policies['bun+ring'+k]=s=>[...to(s,goal(s,1)),inRing(s)>=k]}
for(const p of[.5,1,2,3])policies['every'+p+'s']=s=>[...to(s,goal(s,0)),Math.floor(s.t/p)!==Math.floor((s.t-.2)/p)];
for(let k=1;k<=8;k++)policies['xbun+perched'+k]=s=>[...to(s,goal(s,1)),s.g.filter(g=>g.s===4).length>=k];
const cnt={};const nb=(n,k)=>s=>{if(s.m<=0){s.bg=s.bunsGot;return[...to(s,s.loaf),0]}const got=s.bunsGot-(s.bg|0);let g=s.nest;if(got<n){let d=1e9;for(const q of s.buns){const e=Math.hypot(q.x-s.b.x,q.y-s.b.y);if(e<d){d=e;g=q}}}return[...to(s,g),perched(s)>=k]};
const perched=s=>{let n=0;for(const g of s.g)if(g.s===4)n++;return n};
for(const n of[0,1,2,3,4])for(const k of[2,3,4,5,6])policies[`take${n}/perched${k}`]=nb(n,k);
policies.greedy=s=>{ // all buns, toss when ring holds enough for the stage
 return[...to(s,goal(s,1)),inRing(s)>=Math.max(2,s.g.length*.35)]};
const thoughtful=s=>{const g=goal(s,s.m>0&&0);let tgt=g;
 if(s.m>0){let hunters=0;for(const q of s.g)if(q.s===0&&q.on)hunters++;let bd=1e9;for(const q of s.buns){const det=Math.hypot(q.x-s.b.x,q.y-s.b.y)+Math.hypot(q.x-s.nest.x,q.y-s.nest.y)-Math.hypot(s.b.x-s.nest.x,s.b.y-s.nest.y);let cr=0;for(const h of s.g)if(h.s===0&&Math.hypot(h.x-q.x,h.y-q.y)<70)cr++;if(det<130&&cr<3&&det<bd){bd=det;tgt=q}}}
 let[dx,dy]=to(s,tgt);if(s.m>0)for(const q of s.g)if(q.s===0){const ex=s.b.x-q.x,ey=s.b.y-q.y,e=Math.hypot(ex,ey);if(e<90){const f=.35*(90-e)/90;dx+=ex/e*f;dy+=ey/e*f}}
 let soon=0,lure=0;const r=loafR(s.m);if(s.m>0)for(const q of s.g)if(q.s===4){lure++;soon++}else if(q.s===0&&q.on){const d=Math.hypot(q.x-s.b.x,q.y-s.b.y);if(d<RING){lure++;if(d<r+34)soon++}}
 const left=Math.hypot(s.b.x-s.nest.x,s.b.y-s.nest.y);
 return[dx,dy,soon*T.bite/T.peck*Math.min(2.5,left/90)>s.M*T.chunk&&left>r+50]};
policies.thoughtful=thoughtful;
const clone=s=>({...s,b:{...s.b},g:s.g.map(g=>({...g})),c:s.c.map(c=>({...c})),buns:s.buns.slice(),loaf:{...s.loaf},left:[],ev:[]});
function planner(s){if(s.m<=0){if(s.hn!==undefined){hist.buns[s.hn]=(hist.buns[s.hn]|0)+1;s.hn=undefined}return[...to(s,s.loaf),0]}const st=s.stage,b=s.buns;let best=null,bv=-1e9;
 const routes=[[s.nest],[b[0],s.nest],[b[1],s.nest],[b[0],b[1],s.nest],[b[1],b[0],s.nest]];let pn=null,pd=130;for(const p of s.p){const d=Math.hypot(p.x-s.b.x,p.y-s.b.y);if(d<pd&&d>10){pd=d;pn=p}}if(pn){routes.push([pn,s.nest],[pn,b[0],s.nest])}
 for(const rt of routes)for(let t=0;t<2;t++)for(const k of[2,3,5]){const c=clone(s);if(t)toss(c);let i=0,f=0,d;while(c.mode==='go'&&c.stage===st&&f<700){const q=rt[i];if(i<rt.length-1&&Math.hypot(q.x-c.b.x,q.y-c.b.y)<20)i++;if(f%5===0){d=to(c,rt[i]);if(f&&perched(c)>=k)toss(c)}step(c,d[0],d[1],1/30);f++}
  const v=c.mode==='dead'?-60*(6-st)-20:c.stage>st||c.mode==='won'?c.score-s.score:-99;if(v>bv){bv=v;d=to(s,rt[0]);best=[d[0],d[1],t]}}if(best[2]){const q=perched(s);hist.perch[q]=(hist.perch[q]|0)+1}if(s.hs!==st){s.hs=st;s.hb=s.bunsGot}s.hn=s.bunsGot-s.hb;return best}
policies.planner=planner;
function run(p,seed,dt=1/60){let x=seed*7919|0;R=()=>{x=(x*1103515245+12345)&0x7fffffff;return x/0x7fffffff};const s=newGame(seed,seed%2?.46:1.6,KIND);let a,i=0;while(s.mode==='go'&&s.t<400){if(i%12===0){a=p(s);if(a[2])toss(s)}step(s,a[0],a[1],dt);s.ev.length=0;i++}return s}
module.exports={sim,policies,run};
const hist={buns:{},perch:{}};
if(require.main===module){const out=[];for(const[n,p]of Object.entries(policies)){const c=n==='planner'?PN:N;if(!c||(process.env.B&&!RegExp(process.env.B).test(n)))continue;let sc=0,won=0,st=0,t=0,to=0,bu=0,lv=[];const o=+process.env.START||0;for(let i=o+1;i<=o+c;i++){const s=run(p,i);sc+=s.score;won+=s.mode==='won';st+=s.stage;t+=s.t;to+=s.tosses;bu+=s.bunsGot}
 out.push({bot:n,score:+(sc/c).toFixed(1),won:(won/c*100).toFixed(0)+'%',loaves:+(st/c).toFixed(2),secs:+(t/c).toFixed(0),tosses:+(to/c).toFixed(1),buns:+(bu/c).toFixed(1)})}
 out.sort((a,b)=>b.score-a.score);console.table(out);if(PN)console.log('planner: gulls on the loaf at each toss',hist.perch,'buns per loaf',hist.buns)}
