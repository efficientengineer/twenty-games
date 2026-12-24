// node bots.js [runs] : kill test. Reads the sim straight out of index.html
const fs=require('fs'),path=require('path');const src=fs.readFileSync(path.join(__dirname,'../index.html'),'utf8').match(/<script id="sim">([\s\S]*?)<\/script>/)[1];
const M=new Function(src+';return{newRun,step,has,needs,rng,WAVES,KIND,HALF,legs,lineOf}')();
const N=+process.argv[2]||1000,mean=a=>a.reduce((x,y)=>x+y,0)/a.length;
function near(S,fn){let b=null,bs=-1e9;const F=S.phase=='pull'?S.W:S.F;for(const i of S.items){if(i.got||i.y>F)continue;const s=fn(i);if(s>bs){bs=s;b=i}}return b}
const nearest=S=>near(S,i=>i.y>S.y-1?-Math.hypot(i.x-S.x,i.y-S.y):-1e9);
const valued=S=>near(S,i=>i.y>S.y-1&&Math.abs(i.x-S.x)<(i.y-S.y)*.95+2?M.KIND[i.k].v**1.0/M.KIND[i.k].w/(6+Math.hypot(i.x-S.x,i.y-S.y)):-1e9);
function dodge(S,t){let x=t?t.x:S.x;for(const i of S.items)if(!i.got&&i!==t&&M.KIND[i.k].v/M.KIND[i.k].w<1.2&&Math.abs(i.y-S.y)<4&&Math.abs(i.x-S.x)<2.2)x+=(S.x>i.x?3:-3);return x}
const home=S=>{const t=near(S,i=>i.y<S.y&&Math.abs(i.x-S.x)<(S.y-i.y)*.3?M.KIND[i.k].v:-1e9);return t&&M.KIND[t.k].v>=3&&M.has(S)-M.needs(S)>.5?t.x:S.x};
const make={
 never:()=>S=>[0,0], always:()=>S=>[1,0],
 random:r=>{let h=1,x=0;return S=>{if(r()<.02)h=r()<.6;if(r()<.03)x=(r()*2-1)*15;return[h,x]}},
 greedy:()=>S=>{const n=nearest(S);return[S.phase=='pull',n?n.x:S.x]},
 depth:d=>()=>S=>{const n=nearest(S);return[S.phase=='pull'&&S.y<d,S.phase=='pull'&&n?n.x:S.x]},
 time:d=>()=>S=>{const n=nearest(S);return[S.phase=='pull'&&S.t<d,S.phase=='pull'&&n?n.x:S.x]},
 loadn:d=>()=>S=>{const n=nearest(S);return[S.phase=='pull'&&S.load<d,S.phase=='pull'&&n?n.x:S.x]},
 lead:d=>()=>S=>{const n=nearest(S);return[S.phase=='pull'&&(S.t<1.2||S.W-S.y<d),S.phase=='pull'&&n?n.x:S.x]},
 gap:d=>()=>S=>{const n=nearest(S);return[S.phase=='pull'&&(S.y<8||S.y<S.W*d),S.phase=='pull'&&n?n.x:S.x]},
 margin:(m,route)=>r=>{let w=-1,e=1;return S=>{if(S.wave!=w){w=S.wave;e=1+(r()+r()+r()-1.5)*.16}const n=route?valued(S):nearest(S);const out=S.phase=='pull'&&S.relT==0&&M.has(S)*e-M.needs(S)>(S.wave==M.WAVES-1?m*.6:m);return[out,out?(route?dodge(S,n):n?n.x:S.x):route?home(S):S.x]}}
};
function run(mk,n=N){const sc=[],deep=[],caught=[];for(let i=0;i<n;i++){const r=M.rng(i*77+5),b=mk(r);const S=M.newRun(i+1);let k=0;while(!S.over&&k++<60*400){const[h,x]=b(S);M.step(S,h?1:0,x)}sc.push(S.score);for(const l of S.log)if(l[1])deep.push(l[0]);caught.push(S.won?0:1)}
 return{score:mean(sc),deep,caught:mean(caught)}}
const show=(n,o)=>console.log(n.padEnd(22),o.score.toFixed(1).padStart(7),'caught',(o.caught*100).toFixed(0)+'%');
function best(name,args){let b=null,ba;for(const a of args){const o=run(make[name](a),Math.min(300,N));if(!b||o.score>b.score){b=o;ba=a}}b=run(make[name](ba));show(name+' '+ba,b);return b}
module.exports={M,make,run,mean};
if(require.main===module){
for(const n of['never','always','random','greedy'])show(n,run(make[n]));
const lazy=[best('lead',[4,8,12,16,20,25,30]),best('depth',[15,20,25,30,35,40,45,50,60,70]),best('time',[1,1.5,2,2.5,3,3.5,4,5]),best('loadn',[2,4,6,8,10,12,15,20]),best('gap',[.3,.4,.5,.6,.7,.8,.9])];
let T=null,tm;for(const m of[.2,.35,.5,.65,.8,1]){const o=run(make.margin(m,1),Math.min(300,N));if(!T||o.score>T.score){T=o;tm=m}}T=run(make.margin(tm,1));show('thoughtful m='+tm,T);
const P=run(make.margin(tm,0));show('  same, no route',P);
console.log('best one-line rule / thoughtful =',(Math.max(...lazy.map(l=>l.score))/T.score).toFixed(2));
const d=T.deep.sort((a,b)=>a-b),q=f=>d[d.length*f|0].toFixed(0);console.log('turn depth p10/50/90',q(.1),q(.5),q(.9));let mx=0;for(let c=5;c<130;c++)mx=Math.max(mx,d.filter(v=>Math.abs(v-c)<=c*.15).length/d.length);console.log('most turns within ±15% of one depth',(mx*100).toFixed(0)+'%');
}
