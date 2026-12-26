// The map and the roads of the real game as one file for the C core: node mapdump.mjs
import fs from 'fs';process.env.NOBUILD=1;const {RAPIER,g}=await import('../wild-ride/tools/load.mjs');
const m=g.buildMap(),S=g.createSim(RAPIER,{skill:Array(8).fill(1),map:m,seed:1,me:0}),W=m.N,out=[];
const I=(...a)=>out.push(Buffer.from(new Int32Array(a).buffer)),F=a=>out.push(Buffer.from(new Float32Array(a).buffer));
const H=new Float32Array(W*W);for(let j=0;j<W;j++)for(let i=0;i<W;i++)H[j*W+i]=m.H[j*m.W+i];
const sf=new Uint8Array(W*W*4);for(let j=0;j<W*2;j++)for(let i=0;i<W*2;i++)sf[j*W*2+i]=['asphalt','dirt','trail','grass'].indexOf(m.surface((i+.5)*1.25-m.HALF,(j+.5)*1.25-m.HALF));
// still things: x, foot, z, yaw, half width, height, half depth. Half depth 0: round
const C=[];for(const p of m.props){if(p.t==='tree')C.push(p.x,p.y,p.z,0,.35,p.h,0);if(p.t==='rock')C.push(p.x,p.y-p.r,p.z,0,p.r,p.r*2.25,0)}
for(const w of m.walls)C.push(w.x,w.y-.9,w.z,w.yaw,w.l/2+.05,2,.45);for(const k of m.masts)C.push(k.x,k.y,k.z,0,1.1,k.h,0);
const L=[];for(let a=0;a<8;a++)for(let b=0;b<8;b++)L.push(a===b?[]:S.lane(a,b));
const pk=[];for(const c of m.packs)pk.push(c.x,c.z);
I(0x50414d57,W,C.length/7,L.reduce((s,l)=>s+l.length,0),pk.length/2);F(S.cores.flatMap(c=>[c.x,c.y,c.z]));let o=0;for(const l of L){I(o,l.length);o+=l.length}for(const l of L)F(l.flatMap(p=>[p.x,p.z]));F(pk);F(C);out.push(Buffer.from(H.buffer),Buffer.from(sf.buffer));
fs.writeFileSync('map.bin',Buffer.concat(out));console.log('statics',C.length/7,'road points',o,'packs',pk.length/2,'bytes',fs.statSync('map.bin').size);process.exit(0)
