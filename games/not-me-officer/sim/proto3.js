// change 1 + chatty witnesses: beats[L] = clues per beat, one swap per beat
const R=n=>Math.random()*n|0
const face=o=>Array.from({length:5},()=>R(o.v))
const m=(s,i)=>{let t=0;for(let c=0;c<5;c++)if(s.f[i][c]===s.sk[c])t++;return t}
const sw=(s,c,i)=>{const t=s.f[0][c];s.f[0][c]=s.f[i][c];s.f[i][c]=t;s.pool--}
const topv=s=>{let b=0,bi=0;for(let i=1;i<s.f.length;i++){const x=m(s,i);if(x>b){b=x;bi=i}}return[bi,b]}
const beats=s=>s.o.beats[Math.min(s.L,s.o.beats.length-1)]
function mk(o){const s={o,f:[],pool:o.pool,score:0,round:0,L:0};while(s.f.length<o.sched[0])s.f.push(face(o));wit(s);return s}
function wit(s){s.sk=[-1,-1,-1,-1,-1];s.k=0;s.b=0}
function talk(s){const n=beats(s)[s.b++];for(let j=0;j<n;j++){s.sk[s.k]=s.f[R(s.f.length)][s.k];s.k++}return n}
const done=s=>s.b>=beats(s).length
function acts(s){const a=[null];if(s.pool>0)for(let c=0;c<5;c++)for(let i=1;i<s.f.length;i++)if(s.f[0][c]!==s.f[i][c])a.push([c,i]);return a}
const clone=s=>({...s,f:s.f.map(x=>x.slice()),sk:s.sk.slice()})
function danger(s){const me=m(s,0),t=topv(s)[1];if(s.pool<=0||me<t)return null;let best=null,bs=me-t;for(let c=0;c<5;c++)if(s.f[0][c]===s.sk[c])for(let i=1;i<s.f.length;i++)if(s.f[i][c]!==s.sk[c]){const d=me-1-Math.max(t,m(s,i)+1);if(d<bs){bs=d;best=[c,i]}}return best}
function newest(top){return(s,n)=>{if(s.pool<=0)return null;for(let c=s.k-1;c>=s.k-n;c--)if(s.f[0][c]===s.sk[c]){let a=[],b=-1;for(let i=1;i<s.f.length;i++)if(s.f[i][c]!==s.sk[c]){const x=top?m(s,i):0;if(x>b){a=[i];b=x}else if(x===b)a.push(i)}if(a.length)return[c,a[R(a.length)]]}return null}}
const pay=(s,me)=>Math.max(0,me-(s.o.tax?s.o.tax[Math.min(s.L,s.o.tax.length-1)]:0))
const endv=s=>{const me=m(s,0);if(me>=topv(s)[1])return 0;const left=(s.o.max||60)-s.round-1;if(s.o.max)return s.o.sc(me)+(left?left*s.o.W+s.o.w*Math.min(s.o.cap,s.pool+pay(s,me)):0);return 1+.25*Math.min(s.o.cap,s.pool+pay(s,me))+.08*me}
const rnd=no=>s=>{const a=acts(s);if(no&&a.length>1)a.shift();return a[R(a.length)]}
const lead=k=>s=>{const me=m(s,0),t=topv(s)[1];return me>=t-k?danger({...s,}):null}
const greedy=s=>{let b=null,bv=-1e9;for(const a of acts(s)){const t=clone(s);if(a)sw(t,...a);const me=m(t,0),tp=topv(t)[1];const v=(me<tp?me:-5+tp-me)-(a?.1:0);if(v>bv){bv=v;b=a}}return b}
const B={greedy,greedyLast:s=>done(s)?greedy(s):danger(s),never:()=>null,random:rnd(0),always:rnd(1),newest:newest(0),newestTop:newest(1),danger,lastOnly:s=>done(s)?danger(s):null,
planner:s=>{let best=null,bv=-1;const N=done(s)?1:24;for(const a of acts(s)){let v=0;for(let r=0;r<N;r++){const t=clone(s);if(a)sw(t,...a);while(!done(t)){talk(t);const h=danger(t);if(h)sw(t,...h)}v+=endv(t)}v=v/N-(a?1e-3:0);if(v>bv){bv=v;best=a}}return best}}
function run(o,bot,st){const s=mk(o);for(;;){while(!done(s)){const n=talk(s);const a=bot(s,n);st.d++;if(a){sw(s,...a);st.a++}}
 const me=m(s,0),[ti,t]=topv(s);if(me>=t)return s;s.round++;s.score+=o.sc(me);s.pool=Math.min(o.cap,s.pool+pay(s,me));st.m+=me;
 s.f.splice(ti,1);if(s.f.length<o.min){s.L++;const n=o.sched[Math.min(s.L,o.sched.length-1)];while(s.f.length<n)s.f.push(face(o))}if(s.round>=(s.o.max||60))return s;wit(s)}}
function table(name,o,N){console.log('\n## '+name);const r={};for(const b in B){let sc=0,ro=0,st={a:0,d:0,m:0,w:0};for(let i=0;i<N;i++){const s=run(o,B[b],st);sc+=s.score;ro+=s.round;if(s.round>=o.max)st.w++}r[b]=sc/N;console.log(b.padEnd(10),'score',(sc/N).toFixed(1).padStart(6),'rounds',(ro/N).toFixed(1).padStart(5),'beats',(st.d/N).toFixed(0).padStart(4),'swap%',(100*st.a/st.d).toFixed(0),'worn',(st.m/ro).toFixed(2),'full%',(100*st.w/N).toFixed(0))}
 const best=Math.max(...Object.values(r));delete r.planner;const s2=Object.entries(r).sort((a,b)=>b[1]-a[1])[0];console.log('best simple',s2[0],(100*s2[1]/best).toFixed(0)+'%')}
module.exports={table}
if(require.main===module){const N=+process.argv[2]||300
const base={v:3,min:3,pool:3,cap:5,sc:m=>m*m,sched:[5],max:9,W:4,w:1}
const o1=[[1,1,1,1,1]],b1=[[1,1,1,1,1],[2,1,1,1],[2,2,1]],b2=[[1,1,1,1,1],[2,2,1],[3,2]]
const V={'9 flat':{beats:o1},'9 ramp':{beats:b1},'9 ramp2':{beats:b2},'9 ramp tax1':{beats:b1,tax:[1]},'9 ramp tax 0 1 2':{beats:b1,tax:[0,1,2]},'9 ramp pool2 no refund':{beats:b1,tax:[9],pool:9,cap:9},'9 v4 ramp tax1':{beats:b1,tax:[1],v:4}}
for(const k in V)table(k,{...base,...V[k]},N)}
