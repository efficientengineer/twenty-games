// Takes the world and its look out of ../wild-ride/index.html, so there is one source for both, and changes what this game needs changed. -> build/world.js, build/map.bin
import fs from 'fs';const src=fs.readFileSync('../wild-ride/index.html','utf8'),L=src.split('\n');
const cut=(a,b,from=0)=>{const i=src.indexOf(a,from),j=src.indexOf(b,i);if(i<0||j<0)throw Error('not found: '+a.slice(0,50)+' .. '+b.slice(0,50));return src.slice(i,j)};
const ch=(s,...R)=>{for(const [a,b] of R){if(!s.includes(a))throw Error('not found: '+a.slice(0,80));s=s.replace(a,()=>b)}return s};
// ---- rules part: tables, sums, the map
let rules=cut('const TUNE = {','const TUNE_RANGE')+cut('const VEH = {','const MODS=[]')+cut('const V=(x=0,y=0,z=0)','// ===== MAP =====');
rules+=`
// how wide a pit is towards angle a. The page's ground shader has the same sum
const pitR=(p,a)=>p.r*(1+p.k*Math.sin(2*a+p.s)+.6*p.k*Math.sin(3*a+2*p.s)),inPit=(p,x,z,o=0)=>{const X=wr(x-p.x),Z=wr(z-p.z),d=Math.hypot(X,Z);return d<p.r*1.6+o&&d<pitR(p,Math.atan2(Z,X))+o};
`;
let map=ch(cut('// ===== MAP =====','// a point on a railway'),
 ['isles=[IS]','isles=[]'],["if(o.k!=='x')o.y=clamp",'o.y=clamp'],
 ['h=Math.max(h,1.2);','{const r=D2(x,z,IS);if(r<124)h=lerp(IS.y,h,sstep(84,124,r))}h=Math.max(h,1.2);'],
 ['p.isle=c;',''],['ramp(o,c,l-128,b,1)}\n','ramp(o,c,l-84,b,1)}\n'],
 // the jumps at the lake carry over all of it
 ['k.to=r.to;if(r.ab)',"k.to=r.to;if(r.to==='x'){k.vh=52;k.vy=25}if(r.ab)"],
 ["[[-1,0,'f',sky,'Sky island',6],[0,-1,'x',IS,'Island',8.2],[-Math.SQRT1_2,-Math.SQRT1_2,'c',CR,'Crater',7.6]]","[[-1,0,'k',CP,'Camp',6]]"],
 // one pit like a lake, one down in the crater, four small ones beside the roads: on level ground and never where a super jump runs up or lands
 ['const fields=[]',`const pits=[{x:IS.x,z:IS.z,r:54,k:.2,s:.6},{x:CR.x,z:CR.z,r:23,k:.05,s:1}];{const Q=rng(77);for(let i=0;i<30000&&pits.length<6;i++){const x=(Q()-.5)*SIZE,z=(Q()-.5)*SIZE,r=19+Q()*8;if(!far(x,z,r+7,r+6,r+5)||far(x,z,r+30,r+30,r+30)||[...outposts,...sites].some(o=>D2(x,z,o)<70)||pits.some(p=>D2(x,z,p)<150)||supers.some(k=>{const X=wr(x-k.x),Z=wr(z-k.z),s=X*k.ux+Z*k.uz;return s>-50-r&&s<110+r&&Math.abs(Z*k.ux-X*k.uz)<r+9})||tunnels.some(k=>D2(x,z,k)<60))continue;
    const h=[0,1,2,3,4,5,6,7].map(a=>height(x+Math.cos(a*.785)*r*1.2,z+Math.sin(a*.785)*r*1.2));if(Math.max(...h)-Math.min(...h)<4)pits.push({x,z,r,k:.13,s:pits.length*1.7})}}
  const fields=[]`],
 ['return {ring,skyTrees,SKY,SKR,sky,','return {ring,pits,skyTrees:[],SKY:1e5,SKR:1,sky,'],['walls,gates','walls:[],gates'],['paths,rails,','paths,rails:[],rail0:rails[0],'],['lots,masts,','lots,masts:[],'],
 ['props:props.filter(p=>(','props:props.filter(p=>!pits.some(q=>inPit(q,p.x,p.z,3))&&(']);
const pack=`
// the map as the C core reads it: a table of [count, where] and then plain arrays
function packMap(m){const secs=[],sec=(t,L)=>secs.push(t==='b'?L:t==='i'?new Int32Array(L):new Float32Array(L)),N=m.N,H=new Float32Array(N*N),sf=new Uint8Array(N*N*4),SF=['asphalt','dirt','trail','grass'];
  for(let j=0;j<N;j++)for(let i=0;i<N;i++)H[j*N+i]=m.H[j*m.W+i];for(let j=0;j<N*2;j++)for(let i=0;i<N*2;i++){const x=(i+.5)*1.25-m.HALF,z=(j+.5)*1.25-m.HALF;sf[j*N*2+i]=m.pits.some(p=>inPit(p,x,z))?9:SF.indexOf(m.surface(x,z))}
  sec('f',H);sec('b',sf);sec('f',m.outposts.flatMap(c=>[c.x,c.y,c.z]));const PT=['tree','rock','post','fence','barrel','crate'],ST=[];m.props.forEach((p,i)=>{if(p.t==='tree')ST.push([p.x,p.y,p.z,0,.35,p.h,0,0,i]);if(p.t==='rock')ST.push([p.x,p.y+p.r*.25,p.z,0,p.r,0,0,2,i])});
  sec('f',m.props.flatMap(p=>[PT.indexOf(p.t),p.x,p.y,p.z,p.r,p.h||0,p.yaw||0]));sec('f',ST.flat());const to=['','r','x','k','f'];
  sec('f',m.supers.flatMap(k=>[k.x,k.z,k.ux,k.uz,k.l,k.h,k.w,k.vh||0,k.vy||0,k.T||0,k.cx,k.cy,k.cz,k.soft||0,k.far|0,k.sky|0,k.isle|0,k.wild|0,k.rev|0,k.top|0,k.two|0,k.ab?k.ab[0]:-1,k.ab?k.ab[1]:-1,to.indexOf(k.to||''),k.o??-1,k.du||0]));
  sec('f',m.tunnels.flatMap(k=>[k.x,k.y,k.z,k.ux,k.uz,k.l,k.r]));sec('f',m.sites.flatMap(s=>[s.x,m.hfast(s.x,s.z),s.z,'mcxkf'.indexOf(s.k),0]));sec('i',m.links.map(l=>l.slice(0,3)).flat());
  const pts=[];sec('f',m.nav.n.flatMap(n=>[n.x,n.z]));sec('f',m.nav.e.flatMap(e=>{const a=pts.length/2;pts.push(...e.p.flatMap(p=>[p.x,p.z]));return[e.a,e.b,e.lane|0,e.len,a,e.p.length]}));sec('f',pts);
  const r=m.rail0;sec('f',[r.len,r.off,m.sky.x,m.sky.z,m.SKY,m.SKR,m.ringR,m.s0]);sec('f',r.pts.flatMap(p=>[p.x,p.y,p.z,p.s]));sec('f',[]);sec('f',m.pits.flatMap(p=>[p.x,m.hfast(p.x,p.z),p.z]));sec('f',[]);sec('f',m.gates.flat());sec('f',m.lots.flatMap(l=>[l.x,l.y,l.z,l.yaw,0]));
  const wid=[1,1,3,7,9,26,7,5,3,2,6,2,1,4,3,3,7,6,5];let at=8+secs.length*8;const head=new Int32Array(2+secs.length*2);head[0]=0x324d4157;head[1]=secs.length;secs.forEach((s,i)=>{head[2+i*2]=(s.length/wid[i])|0;head[3+i*2]=at;at+=s.byteLength});
  const out=new Uint8Array(at);out.set(new Uint8Array(head.buffer));secs.forEach((s,i)=>out.set(new Uint8Array(s.buffer),head[3+i*2]));return out}
`;
// ---- the picture: light, ground, trees, vehicles, smoke
let draw=cut('const LOW=new URLSearchParams','// ---- sound, all made here');
{const i=draw.indexOf('// the sky island: always drawn'),j=draw.indexOf('for(const q of FARS)q.o?.traverse',i);draw=draw.slice(0,i)+draw.slice(j);const a=draw.indexOf('  // an upgrade on its own'),b=draw.indexOf('function vehicleModel(',a);draw=draw.slice(0,a).replace(/,\s*$/,';\n')+draw.slice(b);const c=draw.indexOf('const TC={repeater'),d=draw.indexOf('// ---- effects',c);draw=draw.slice(0,c)+draw.slice(d)}
draw=ch(draw,['const map=window.map=buildMap();','const map=buildMap(),MAPBIN=packMap(map);map.outposts=[];'],
 // the ground is open where a pit is, and its picture darkens towards the edge
 ["'#include <common>\\nuniform sampler2D nt;'","'#include <common>\\nuniform sampler2D nt;\\nconst vec4 PIT['+map.pits.length+']=vec4[]('+map.pits.map(p=>'vec4('+[p.x,p.z,p.r,p.k].map(v=>v.toFixed(3))+')')+');const float PS['+map.pits.length+']=float[]('+map.pits.map(p=>p.s.toFixed(3))+');'"],
 ["'#include <map_fragment>\\nvec2 wp=vMapUv;","'vec2 pw=vec2(vMapUv.x-.5,.5-vMapUv.y)*'+SIZE+'.;for(int i=0;i<'+map.pits.length+';i++){vec2 q=pw-PIT[i].xy;q-='+SIZE+'.*floor(q/'+SIZE+'.+.5);float l=length(q);if(l<PIT[i].z*1.6){float a=atan(q.y,q.x);if(l<PIT[i].z*(1.+PIT[i].w*sin(2.*a+PS[i])+.6*PIT[i].w*sin(3.*a+2.*PS[i])))discard;}}\\n#include <map_fragment>\\nvec2 wp=vMapUv;"],
 ['  for(const j of map.kickers){',`  for(const p of map.pits)for(const [w,col] of [[7,'#8f7a4e55'],[4.2,'#8a6a45cc'],[1.7,'#5d4630']]){const [x,y]=P(p.x,p.z);c.fillStyle=col;c.beginPath();for(let i=0;i<96;i++){const a=i/96*2*Math.PI,r=pitR(p,a)+w*(1+.25*Math.sin(a*11+w));c.lineTo(x+Math.cos(a)*r*k,y+Math.sin(a)*r*k)}c.fill()}
  for(const j of map.kickers){`],
 ['paintGround();{','const THUMB=document.createElement("canvas");THUMB.width=THUMB.height=720;paintGround();THUMB.getContext("2d").drawImage(tc,0,0,720,720);{']);
fs.mkdirSync('build',{recursive:true});fs.writeFileSync('build/world.js',rules+map+pack+draw);
const {bin,m}=new Function(rules+map+pack+';const m=buildMap();return{bin:packMap(m),m}')();fs.writeFileSync('build/map.bin',bin);fs.writeFileSync('build/pits.txt',m.pits.map(p=>[p.x,p.z,p.r].join(' ')).join('\n'));console.log('map',bin.length,'pits',m.pits.map(p=>[p.x,p.z,p.r].map(Math.round).join()).join(' | '),'super jumps',m.supers.length);
