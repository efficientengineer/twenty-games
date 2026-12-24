// node bots.js [runs] : kill test. Reads the sim straight out of index.html
const fs=require('fs'),path=require('path');const src=fs.readFileSync(path.join(__dirname,'../index.html'),'utf8').match(/<script id="sim">([\s\S]*?)<\/script>/)[1];
const M=new Function(src+';return{newRun,step,has,needs,rng,WAVES,KIND,HALF,legs,lineOf}')();
const N=+process.argv[2]||1000,mean=a=>a.reduce((x,y)=>x+y,0)/a.length;
function near(S,fn){let b=null,bs=-1e9;const F=S.phase=='pull'?S.W:S.F;for(const i of S.items){if(i.got||i.y>F)continue;const s=fn(i);if(s>bs){bs=s;b=i}}return b}
const nearest=S=>near(S,i=>i.y>S.y-1?-Math.hypot(i.x-S.x,i.y-S.y):-1e9);
const VP={a:.5,b:1,c:1,w:0};
const valued=S=>near(S,i=>{if(i.k==4)return -1e9;const dy=i.y-S.y,dx=Math.abs(i.x-S.x);return dy>-1&&dx<dy*1.05+2?M.KIND[i.k].v**VP.a/M.KIND[i.k].w**VP.w/(VP.b+dx+VP.c*dy):-1e9});
// looks 18 m ahead along 13 headings and scores loot against weight and lost time
const PP={lam:.5,mu:3,look:18};
function plan(S,st){if(st.n-->0&&!(S.ev&4))return st.x;st.n=8;let bs=-1e9,bx=S.x;const F=S.W-1;
 for(let a=-6;a<=6;a++){const tx=S.x+a*(a*a>9?3:1.6);if(tx<-16||tx>16)continue;let sc=0;const dx=Math.abs(tx-S.x),dyl=dx*.88,sg=tx>S.x?1:-1;
  for(const i of S.items){if(i.got||i.y<S.y-1||i.y>S.y+PP.look||i.y>F)continue;const dy=i.y-S.y,px=dy<dyl?S.x+sg*dy*1.13:tx,rad=dy<dyl?2.6:1.9;if(Math.abs(i.x-px)<rad)sc+=(M.KIND[i.k].v-PP.lam*M.KIND[i.k].w)*(1-dy/PP.look*.4)}
  sc-=dx/17*.55*PP.mu;if(Math.abs(tx-st.x)<1.5)sc+=.3;if(sc>bs){bs=sc;bx=tx}}
 return st.x=bx}
// head for t, sidestepping boots within the next 7 m
function dodge(S,t){const T=t?t.x:S.x;let b=T,bs=1e9;for(let a=-4;a<=4;a++){const x=S.x+a*2;if(Math.abs(x)>16)continue;let c=Math.abs(x-T);for(const i of S.items)if(!i.got&&i.k==4&&i.y>S.y-1&&i.y<S.y+7&&(Math.abs(i.x-x)<2.3||(i.x-S.x)*(i.x-x)<0))c+=9;if(c<bs){bs=c;b=x}}return b}
// steer between boots on the way back, taking loot only when it is nearly in line
const home=S=>{let b=S.x,bs=1e9;for(let a=-3;a<=3;a++){const x=S.x+a*1.5;if(Math.abs(x)>16)continue;let c=Math.abs(a)*.5;for(const i of S.items)if(!i.got&&i.y<S.y+1&&i.y>S.y-9&&Math.abs(i.x-x)<2.3)c+=i.k==4?9:-M.KIND[i.k].v*.25;if(c<bs){bs=c;b=x}}return b};
let LR=nearest;const setLR=f=>LR=f==='v'?valued:nearest;
let KIT;const setKit=k=>KIT=k;
let NOISE=.08;const wob=r=>1+(r()+r()+r()-1.5)*2*NOISE;
// every lazy rule gets the same steering and the same wobble as the thoughtful bot: only the turn rule differs
const lazyRule=f=>d=>r=>{let w=-1,e=1;return S=>{if(S.wave!=w){w=S.wave;e=wob(r)}const o=S.phase=='pull'&&S.relT==0&&f(S,d*e);if(o){const n=LR(S);return[1,LR==nearest?n?n.x:S.x:dodge(S,n)]}return[0,home(S)]}};
const make={
 never:()=>S=>[0,0], always:()=>S=>[1,0],
 random:r=>{let h=1,x=0;return S=>{if(r()<.02)h=r()<.6;if(r()<.03)x=(r()*2-1)*15;return[h,x]}},
 greedy:()=>S=>{const n=nearest(S);return[S.phase=='pull',n?n.x:S.x]},
 depth:lazyRule((S,d)=>S.y<d),time:lazyRule((S,d)=>S.t<d),loadn:lazyRule((S,d)=>S.load<d),haul:lazyRule((S,d)=>S.haul<d),
 lead:lazyRule((S,d)=>S.t<1||S.W-S.y<d),gap:lazyRule((S,d)=>S.y<8||S.y<S.W*d),
 margin:(m,route)=>r=>{let w=-1,e=1,st={n:0,x:0};return S=>{if(S.wave!=w){w=S.wave;e=wob(r)}const n=route==2?null:route?valued(S):nearest(S);const out=S.phase=='pull'&&S.relT==0&&M.has(S)*(e-.13)-M.needs(S)>(S.wave==M.WAVES-1?m*.6:m);return[out,out?(route==2?plan(S,st):route?dodge(S,n):n?n.x:S.x):home(S)]}}
};
function run(mk,n=N){const sc=[],deep=[],caught=[];for(let i=0;i<n;i++){const r=M.rng(i*77+5),b=mk(r);const S=M.newRun(i+1,KIT);let k=0;while(!S.over&&k++<60*400){const[h,x]=b(S);M.step(S,h?1:0,x)}sc.push(S.score);for(const l of S.log)if(l[1])deep.push(l[0]);caught.push(S.won?0:1)}
 return{score:mean(sc),deep,caught:mean(caught)}}
const show=(n,o)=>console.log(n.padEnd(22),o.score.toFixed(1).padStart(7),'caught',(o.caught*100).toFixed(0)+'%');
function best(name,args){let b=null,ba;for(const a of args){const o=run(make[name](a),Math.min(300,N));if(!b||o.score>b.score){b=o;ba=a}}b=run(make[name](ba));show(name+' '+ba,b);return b}
module.exports={setKit,PP,VP,setLR,M,make,run,mean};
if(require.main===module){
for(const n of['never','always','random','greedy'])show(n,run(make[n]));
const lazy=[];for(const R of(process.argv[3]||'nearest,v').split(',')){setLR(R);console.log('-- lazy rules, route:',R);lazy.push(best('lead',[4,8,12,16,20,25,30]),best('depth',[15,20,25,30,35,40,45,50,60,70]),best('haul',[4,7,10,14,20,28]),best('time',[1,1.5,2,2.5,3,3.5,4,5]),best('loadn',[2,4,6,8,10,12,15,20]),best('gap',[.3,.4,.5,.6,.7,.8,.9]))}
let T=null,tm;for(const m of[.1,.2,.3,.4,.55,.7,.85]){const o=run(make.margin(m,1),Math.min(300,N));if(!T||o.score>T.score){T=o;tm=m}}T=run(make.margin(tm,1));show('thoughtful m='+tm,T);
const P=run(make.margin(tm,0));show('  same, no route',P);
console.log('best one-line rule / thoughtful =',(Math.max(...lazy.map(l=>l.score))/T.score).toFixed(2));
const d=T.deep.sort((a,b)=>a-b),q=f=>d[d.length*f|0].toFixed(0);console.log('turn depth p10/50/90',q(.1),q(.5),q(.9));let mx=0;for(let c=5;c<130;c++)mx=Math.max(mx,d.filter(v=>Math.abs(v-c)<=c*.15).length/d.length);console.log('most turns within ±15% of one depth',(mx*100).toFixed(0)+'%');
}
