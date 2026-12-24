// rule explorer: node proto.js
const R=n=>Math.random()*n|0
function mk(o){const s={o,f:[],sk:null,ord:null,k:0,pool:o.pool,score:0,round:0};for(let i=0;i<o.n;i++)s.f.push(face(o));newWit(s);return s}
const face=o=>Array.from({length:5},()=>R(o.v))
function newWit(s){s.sk=[-1,-1,-1,-1,-1];s.ord=[0,1,2,3,4];for(let i=4;i;i--){const j=R(i+1);[s.ord[i],s.ord[j]]=[s.ord[j],s.ord[i]]}s.k=0}
function clue(s){const c=s.ord[s.k++];s.sk[c]=s.f[R(s.f.length)][c];return c}
const m=(s,i)=>{let t=0;for(let c=0;c<5;c++)if(s.f[i][c]===s.sk[c])t++;return t}
const sw=(s,c,i)=>{const t=s.f[0][c];s.f[0][c]=s.f[i][c];s.f[i][c]=t}
function top(s){let b=0,bi=0;for(let i=1;i<s.f.length;i++){const x=m(s,i);if(x>b){b=x;bi=i}}return[bi,b]}
function acts(s){const a=[null];if(s.pool>0)for(let c=0;c<5;c++)for(let i=1;i<s.f.length;i++)if(s.f[0][c]!==s.f[i][c])a.push([c,i]);return a}
const clone=s=>({...s,f:s.f.map(x=>x.slice()),sk:s.sk.slice(),ord:s.ord.slice()})
function endv(s,o){const me=m(s,0),[,t]=top(s);if(me>=t)return 0;return 1+(o.econ?.22*Math.min(o.cap,s.pool+o.pay(me))+.1*me:0)}
// quick heuristic step used in rollouts
function heur(s,c){const me=m(s,0),[ti,t]=top(s);if(s.pool<=0)return null;const left=5-s.k;
 if(me>=t-(left?0:0)){let best=null,bs=me-t;for(let c=0;c<5;c++)if(s.f[0][c]===s.sk[c])for(let i=1;i<s.f.length;i++)if(s.f[i][c]!==s.sk[c]){const d=(me-1)-Math.max(t,m(s,i)+1);if(d<bs){bs=d;best=[c,i]}}return best}return null}
const B={never:()=>null,random:s=>{const a=acts(s);return a[R(a.length)]},
always:(s,c)=>{const a=acts(s).slice(1);return a.length?a[R(a.length)]:null},
newest:(s,c)=>{if(s.pool<=0||s.f[0][c]!==s.sk[c])return null;const a=[];for(let i=1;i<s.f.length;i++)if(s.f[i][c]!==s.sk[c])a.push(i);return a.length?[c,a[R(a.length)]]:null},
newestTop:(s,c)=>{if(s.pool<=0||s.f[0][c]!==s.sk[c])return null;let b=-1,bi=0;for(let i=1;i<s.f.length;i++)if(s.f[i][c]!==s.sk[c]&&m(s,i)>b){b=m(s,i);bi=i}return bi?[c,bi]:null},
onlyDanger:heur,
lastOnly:(s,c)=>s.k<5?null:heur(s,c),
planner:(s,c)=>{let best=null,bv=-1;const N=s.k===5?1:30;for(const a of acts(s)){let v=0;for(let r=0;r<N;r++){const t=clone(s);if(a){sw(t,...a);if(s.o.econ)t.pool--}while(t.k<5){const c=clue(t);const h=heur(t,c);if(h){sw(t,...h);if(s.o.econ)t.pool--}}v+=endv(t,s.o)}v=v/N-(a?1e-3:0);if(v>bv){bv=v;best=a}}return best}}
function run(o,bot,st){const s=mk(o);for(;;){let c;while(s.k<5){c=clue(s);const a=bot(s,c);st.d++;if(a){sw(s,...a);st.a++;if(o.econ)s.pool--}}
 const me=m(s,0),[ti,t]=top(s);if(me>=t)return s;s.round++;s.score+=o.sc?o.sc(me):1;if(o.econ)s.pool=Math.min(o.cap,s.pool+o.pay(me));
 s.f.splice(ti,1);if(s.f.length<o.min){if(!o.refill)return s;while(s.f.length<o.n)s.f.push(face(o))}if(s.round>=o.max)return s;newWit(s)}}
module.exports={run,B}
function table(name,o,N=1000){N=N;console.log('\n## '+name);const r={};for(const b in B){let sc=0,ro=0,st={a:0,d:0};const n=b=='planner'?Math.min(N,200):N;for(let i=0;i<n;i++){const s=run(o,B[b],st);sc+=s.score;ro+=s.round}r[b]=sc/n;console.log(b.padEnd(11),'score',(sc/n).toFixed(2).padStart(7),'rounds',(ro/n).toFixed(2).padStart(6),'swap%',(100*st.a/st.d).toFixed(0))}return r}
if(require.main===module){
 for(const v of[3,4])table('as written, values '+v,{n:5,v,min:2,max:4,pool:99,cap:99,econ:0})
 for(const [v,pool,cap,p0] of [[3,3,5,0],[3,3,5,1],[4,3,5,0],[4,3,5,1]])table(`change 1: swaps cost, matches worn refund, v${v} pool${pool} base${p0}`,{n:5,v,min:3,refill:1,max:40,pool,cap,econ:1,pay:m=>m+p0,sc:m=>1+m})
}
