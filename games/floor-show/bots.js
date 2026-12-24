const src=require('fs').readFileSync(__dirname+'/index.html','utf8').match(/<script id="core">([^]*?)<\/script>/)[1];
const C=new Function(src+';return{make,hop,beat,covers,at,next,rng,enemyAt,DX,DY,clone}')(),{make,hop,beat,covers,at,next,DX,DY}=C;
const clone=C.clone;
const can=(S,d)=>{const x=S.x+DX[d],y=S.y+DY[d];return x>1&&x<5&&y>1&&y<5&&!C.enemyAt(S,x,y)&&(S.p[(y-2)*3+x-2]>0||S.brk)};
const opts=S=>[-1,0,1,2,3].filter(d=>d<0||can(S,d));
const kills=(S,d)=>{const s=clone(S),k=s.kills;d<0?beat(s):hop(s,d);return s.kills-k};
const loop=[1,2,5,8,7,6,3,0],toward=(S,i)=>{const x=i%3+2,y=(i/3|0)+2;return x>S.x?1:x<S.x?3:y>S.y?2:y<S.y?0:-1};
function val(S){let v=S.hearts*400+(S.score)*1.2+S.kills*4-(S.over?2000:0),l=0;for(let i=0;i<9;i++){l+=S.p[i];if(!S.p[i])v-=5}v+=l*2;
  for(const e of S.e){const d=Math.abs(e.x-S.x)+Math.abs(e.y-S.y);v-=e.hp*3+(d<2?6:0)}
  for(let d=0;d<4;d++)if(can(S,d))v+=2;return v}
function search(S,k){if(!k||S.over)return val(S);let b=-1e9;for(const d of opts(S)){const s=clone(S);if(d>=0)hop(s,d);beat(s);const v=search(s,k-1);if(v>b)b=v}return b}
const bi=(S)=>{ // where should the offer land: dark first, else make matching neighbours
  let b=0,bv=-1;for(let i=0;i<9;i++){let v=S.p[i]?4-S.p[i]:6;for(let d=0;d<4;d++){const x=i%3+DX[d],y=(i/3|0)+DY[d];if(x>=0&&x<3&&y>=0&&y<3&&S.p[y*3+x]<4)v+=S.p[y*3+x]?1:2}const a=S.t.slice();const pr=a=>{let n=0;for(let i=0;i<9;i++){if(i%3<2&&a[i]===a[i+1])n++;if(i<6&&a[i]===a[i+3])n++}return n};const o=pr(a);a[i]=S.offer;v+=(pr(a)-o)*3;if(v>bv){bv=v;b=i}}return b};
const bots={
 never:()=>-1,
 random:(S,r)=>{const o=opts(S);return o[r()*o.length|0]},
 always:(S,r)=>{const o=opts(S).slice(1);return o.length?o[r()*o.length|0]:-1},
 loop:(S,r,m)=>{const i=at(S);let k=loop.indexOf(i);if(k<0)return toward(S,1);const d=toward(S,loop[(k+1)%8]);return can(S,d)?d:-1},
 loopskip:(S,r,m)=>{m.d=m.d||1;const k=loop.indexOf(at(S));if(k<0)return opts(S)[1]??-1;let d=toward(S,loop[(k+m.d+8)%8]);if(!can(S,d)){m.d=-m.d;d=toward(S,loop[(k+m.d+8)%8])}return can(S,d)?d:-1},
 fullest:S=>{let b=-1,v=S.p[at(S)];for(const d of opts(S))if(d>=0){const q=S.p[(S.y+DY[d]-2)*3+S.x+DX[d]-2];if(q>v)v=q,b=d}return b},
 flee:S=>{for(const e of S.e){const[a,b]=next(S,e);if(a===S.x&&b===S.y&&!covers(S.t[at(S)],S.x,S.y,e.x,e.y)){const o=opts(S);return o[1]??-1}}return -1},
 greedy:S=>{let b=-1,v=-1;for(const d of opts(S)){const k=kills(S,d);if(k>v)v=k,b=d}return b},
 // one-line human rule: never stand where you get hit, otherwise most kills, otherwise fullest tile
 sensible:S=>{let b=-1,bv=-1e9;for(const d of opts(S)){const s=clone(S);if(d>=0)hop(s,d);beat(s);const v=(s.hearts-S.hearts)*100+(s.kills-S.kills)*10+S.p[at(s)]*.5;if(v>bv)bv=v,b=d}return b},
 human:(S,r)=>{if(r()<Math.min(.5,.1+S.wave*.02)){const o=opts(S);return o[r()*o.length|0]}return S.brk?toward(S,bi(S)):bots.sensible(S)},
 campring:S=>{const i=at(S);if(S.t[i]===2&&S.p[i])return -1;for(const d of opts(S))if(d>=0&&S.t[(S.y+DY[d]-2)*3+S.x+DX[d]-2]===2)return d;const o=opts(S);return o[1]??-1},
 think1:S=>pick(S,1),think:S=>pick(S,3)};
function pick(S,n){if(S.brk){return toward(S,bi(S))}let b=-1,bv=-1e9;for(const d of opts(S)){const s=clone(S);if(d>=0)hop(s,d);beat(s);const v=search(s,n-1);if(v>bv){bv=v;b=d}}return b}
function run(name,seed,cfg,st,pool){const S=make(seed,pool,cfg),r=C.rng(seed+99),m={};let g=0;while(!S.over&&S.beat<900){const d=bots[name](S,r,m);if(st&&!S.brk){st.n++;if(d<0)st.stay++;st.type[S.t[at(S)]]=(st.type[S.t[at(S)]]||0)+1}
  if(d>=0)hop(S,d);beat(S);if(st)for(const e of S.ev)if(e.k==='land'){st.land++;if(e.dark)st.dark++}S.ev.length=0}return S}
module.exports={bots,run,clone,pick};
if(require.main===module){const n=+process.argv[2]||200,cfg=JSON.parse(process.argv[3]||'{}'),only=process.argv[4];
 for(const k in bots){if(only&&!only.split(',').includes(k))continue;const N=n,a=[],st={n:0,stay:0,land:0,dark:0,type:{}};let b=0,w=0;for(let i=0;i<N;i++){const S=run(k,i*7+1,cfg,st);a.push(S.score);b+=S.beat;w+=S.wave}
  a.sort((x,y)=>x-y);console.log(k.padEnd(9),'score mean',(a.reduce((x,y)=>x+y)/N).toFixed(1).padStart(7),'med',a[N>>1],'beats',(b/N).toFixed(0),'wave',(w/N).toFixed(1),'stay',(st.stay/st.n*100).toFixed(0)+'%','darkcrush',(st.dark/(st.land||1)*100).toFixed(0)+'%',JSON.stringify(Object.values(st.type).map(v=>+(v/st.n).toFixed(2))))}}
