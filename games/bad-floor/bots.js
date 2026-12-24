// node bots.js [runs] [mod]   runs the sim block of index.html headless
const fs=require('fs'),src=fs.readFileSync(__dirname+'/index.html','utf8').match(/<script id="sim">([\s\S]*?)<\/script>/)[1];
const G=new Function(src+';return{newSim,step,tap,count,kindAt,colAt,onTile,under,sees,rng,T,COLS,FLOORS}')();
const N=+process.argv[2]||1000,MOD=+process.argv[3]||0,DT=1/30,CAP=400;
const each=fn=>{for(let f=0;f<4;f++)for(let c=0;c<6;c++)if(fn(f,c))return 1};
const wit=(s,f,c)=>s.heroes.filter(h=>G.sees(s,h,f)&&!G.onTile(s,h,f,c));
const ahead=(s,h,k)=>{let n=0;for(let f=h.f;f<4;f++)for(let i=f===h.f?Math.floor(h.p)+1:0;i<6;i++)if(G.kindAt(s,f,i)===k)n++;return n};
const thr=n=>s=>each((f,c)=>s.rows[f][c]&&G.count(s,f,c)>=n&&G.tap(s,f,c));
// best bunch each tile will hold in the next second, by linear walk
function soon(s,f,c,t){let n=0;const i=f&1?5-c:c;for(const h of s.heroes)if(h.f===f&&h.st==='walk'){const p=h.p+h.v*t;if(p>=i&&p<i+1&&!(h.know>>s.rows[f][c]&1))n++}return n}
function think(W){return s=>{let bv=0,bf,bc;each((f,c)=>{const k=s.rows[f][c];if(!k)return;const on=s.heroes.filter(h=>G.onTile(s,h,f,c)||G.under(s,h,f,c)),n=on.length;if(!n)return;
  let v=n*n*(1+G.T.deep*f)+W.kill*n;
  for(const h of wit(s,f,c))if(!(h.know>>k&1))v-=W.teach*Math.min(ahead(s,h,k),W.cap);
  // patience: chances left for these heroes
  let left=1e9;for(const h of on){let q=0;for(let kk=1;kk<4;kk++)if(!(h.know>>kk&1))q+=ahead(s,h,kk);left=Math.min(left,q)}
  v-=W.wait*Math.min(left,W.lcap);
  for(const t of[.25,.5,.8])if(soon(s,f,c,t)>n)v-=W.soon;
  if(v>bv){bv=v;bf=f;bc=c}});if(bv>0)G.tap(s,bf,bc)}}
const W0={kill:8.25,teach:2.81,cap:18,wait:2.1,lcap:36,soon:62};
const bots={
 never:()=>{},
 random:s=>{if(s.r2()<DT*2)G.tap(s,s.r2()*4|0,s.r2()*6|0)},
 spam:s=>{for(let j=0;j<24;j++){const i=s.sp=((s.sp||0)+1)%24;if(s.rows[i/6|0][i%6]){G.tap(s,i/6|0,i%6);return}}},
 camp:s=>{const c=s.rows[0].findIndex(k=>k);if(G.count(s,0,c))G.tap(s,0,c)},
 greedy1:thr(1),wait2:thr(2),wait3:thr(3),
 unseen:s=>each((f,c)=>s.rows[f][c]&&G.count(s,f,c)&&!wit(s,f,c).length&&G.tap(s,f,c)),
 lastfloor:s=>{for(let c=0;c<6;c++)if(s.rows[3][c]&&G.count(s,3,c))return G.tap(s,3,c)},
 wait2_last1:s=>each((f,c)=>s.rows[f][c]&&G.count(s,f,c)>=(f===3?1:2)&&G.tap(s,f,c)),
 oneColour:s=>each((f,c)=>s.rows[f][c]===1&&G.count(s,f,c)&&G.tap(s,f,c)),
 majority:s=>each((f,c)=>{const n=s.rows[f][c]?G.count(s,f,c):0;return n&&n>wit(s,f,c).length&&G.tap(s,f,c)}),
 half2:s=>each((f,c)=>{const n=s.rows[f][c]?G.count(s,f,c):0;return n&&(n>1||f===3)&&n>=wit(s,f,c).length&&G.tap(s,f,c)}),
 peak:s=>each((f,c)=>{const n=s.rows[f][c]?G.count(s,f,c):0;return n&&![.2,.4,.6].some(t=>soon(s,f,c,t)>n)&&G.tap(s,f,c)}),
 peak2:s=>each((f,c)=>{const n=s.rows[f][c]?G.count(s,f,c):0;return n&&(n>1||f>1)&&![.2,.4,.6].some(t=>soon(s,f,c,t)>n)&&G.tap(s,f,c)}),
 think:think(W0)};
function run(bot,i,delay=+process.argv[4]||.25){const s=G.newSim(i*7919+13,MOD);s.r2=G.rng(i+1);let cd=0;while(!s.over&&s.t<CAP){G.step(s,DT);cd-=DT;if(cd<=0){const b=s.taps;bot(s);if(s.taps>b)cd=delay}}return s}
function stats(bot,n=N){const a=[],tm=[];let e=0,tp=0;for(let i=0;i<n;i++){const s=run(bot,i);a.push(s.score);tm.push(s.t);e+=s.eaten;tp+=s.taps}a.sort((x,y)=>x-y);tm.sort((x,y)=>x-y);return{mean:a.reduce((x,y)=>x+y)/n,med:a[n>>1],t:tm[n>>1],perTap:e/tp}}
module.exports={G,think,W0,stats,bots,run};
// is tapping or holding right? play both to 25 s later with the best bot and compare
function choice(n){let tap=0,hold=0,tie=0;const by={};for(let i=0;i<n;i++){const s=G.newSim(i*7919+13,MOD);let cd=0,q=0;while(!s.over&&s.t<CAP){G.step(s,DT);cd-=DT;q-=DT;if(cd>0)continue;
  if(q<=0)each((f,c)=>{const m=s.rows[f][c]&&G.count(s,f,c);if(!m)return;q=1;
    const val=now=>{let v=0;for(let z=0;z<4;z++){const x=structuredClone({...s,r:0});x.r=G.rng(z*77+i);if(now)G.tap(x,f,c);let d=now?.3:.5;const end=x.t+25;while(!x.over&&x.t<end){G.step(x,DT);d-=DT;if(d<=0){const b=x.taps;bots.think(x);if(x.taps>b)d=.3}}v+=x.score-(x.out-s.out)*40}return v/4};
    const a=val(1),b=val(0),k=a>b+1?'tap':b>a+1?'hold':'tie';if(k==='tap')tap++;else if(k==='hold')hold++;else tie++;by[m]=by[m]||{tap:0,hold:0,tie:0};by[m][k]++;return 1});
  const b=s.taps;bots.think(s);if(s.taps>b)cd=.3}}return{tap,hold,tie,by}}
if(process.argv[2]==='choice')console.log(JSON.stringify(choice(12)));
else if(require.main===module){let top=0;const o={};for(const k in bots){o[k]=stats(bots[k]);top=Math.max(top,o[k].mean)}
for(const k in o)console.log(k.padEnd(12),o[k].mean.toFixed(1).padStart(8),(100*o[k].mean/top).toFixed(0).padStart(4)+'%','median',o[k].med,'time',o[k].t.toFixed(0)+'s','eaten/tap',(o[k].perTap||0).toFixed(2))}
