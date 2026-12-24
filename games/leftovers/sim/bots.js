const E=require('./engine.js');const {pop,cells,shape,regions,fits,Game}=E;
const moves=g=>{const a=[];g.rack.forEach((p,i)=>{for(const m of p.s.all)if((m&~g.free)==0)a.push([i,m])});return a};
const best=(a,f)=>{let b=-1e9,o=[];for(const x of a){const v=f(x);if(v>b){b=v;o=[x]}else if(v==b)o.push(x)}return o[Math.random()*o.length|0]};
const holes=(g,m)=>g.holes(g.free&~m).length;
const touch=(g,m)=>pop(E.grow(m)&~m&g.free);
const step={
 random:g=>best(moves(g),()=>0),
 firstfit:g=>moves(g)[0],
 bigfirst:g=>best(moves(g),([i])=>g.rack[i].s.n),
 smallfirst:g=>best(moves(g),([i])=>-g.rack[i].s.n),
 greedypts:g=>best(moves(g),([i])=>g.pts(g.rack[i])),
 tidy:g=>best(moves(g),([i,m])=>-100*holes(g,m)-touch(g,m)+g.rack[i].s.n*.5),
};
// whole-tray searches: beam over placement orders; ev scores the finished tray
function ends(g,width){let layer=[{free:g.free,rack:g.rack,path:[],pts:0}],out=[];const seen=new Set();
  while(layer.length){const nx=[];for(const s of layer){let any=0;s.rack.forEach((p,i)=>{if(s.rack.findIndex(q=>q.s==p.s&&q.mine==p.mine)<i)return;for(const m of p.s.all)if((m&~s.free)==0){any=1;
        const free=s.free&~m,rack=s.rack.filter((_,j)=>j!=i),k=free+'|'+rack.map(q=>q.s.k+(q.mine||'')).sort().join('/');if(seen.has(k))continue;seen.add(k);
        nx.push({free,rack,path:[...s.path,[i,m]],pts:s.pts+g.pts(p),h:-g.holes(free).length*6-pop(E.grow(m)&~m&free)+Math.random()*4})}});
      if(!any)out.push(s)}
    nx.sort((a,b)=>b.h-a.h);layer=nx.slice(0,width)}
  return out}
const slotsAfter=(g,s)=>s.rack.length+g.holes(s.free).length+g.inc.length;
function future(g,s){ // how well do the pieces I'd hold fit the next tray?
  const mine=g.holes(s.free).map(m=>({s:g.leftover(m),mine:1}));const r=[...s.rack,...mine,...g.inc];
  if(r.length>g.cfg.slots)return -500+s.pts;
  return {r}}
function quick(g,r,free,n){ // cheap playouts of the next tray
  let b=-1e9;for(let q=0;q<n;q++){let f=free,rk=r.slice(),pts=0;
    for(;;){let o=null,bv=-1e9;rk.forEach((p,i)=>{for(const m of p.s.all)if((m&~f)==0){const v=-g.holes(f&~m).length*6-pop(E.grow(m)&~m&f)+p.s.n*(q%2?3:1)+Math.random()*8;if(v>bv){bv=v;o=[i,m]}}});
      if(!o)break;pts+=g.pts(rk[o[0]]);f&=~o[1];rk.splice(o[0],1)}
    const load=rk.length+g.holes(f).length+g.cfg.k(g.t+1);
    const v=pts-(load>g.cfg.slots?120+20*(load-g.cfg.slots):load==g.cfg.slots?10:0);if(v>b)b=v}
  return b}
const plan={
 tidytray:g=>best(ends(g,60),s=>-slotsAfter(g,s)*100-pop(s.free)),
 greedytray:g=>best(ends(g,60),s=>(slotsAfter(g,s)>g.cfg.slots?-1000:0)+s.pts),
 bighole:g=>best(ends(g,60),s=>(slotsAfter(g,s)>g.cfg.slots?-1000:0)+Math.max(0,...g.holes(s.free).map(pop))),
 fitnext:g=>best(ends(g,60),s=>-slotsAfter(g,s)*100-200*g.holes(s.free).filter(m=>!fits(g.leftover(m),g.next)).length+s.pts),
 bigfit:g=>best(ends(g,60),s=>(slotsAfter(g,s)>g.cfg.slots?-1000:0)+s.pts-200*g.holes(s.free).filter(m=>!fits(g.leftover(m),g.next)).length+Math.max(0,...g.holes(s.free).map(pop))),
 planner:g=>{const c=ends(g,60).map(s=>[s,-slotsAfter(g,s)*30+s.pts]).sort((a,b)=>b[1]-a[1]).slice(0,40).map(x=>x[0]);
   return best(c,s=>{const f=future(g,s);return typeof f=='number'?f:s.pts+quick(g,f.r,g.next,4)})}};
function run(name,seed,cfg,max=60){const g=new Game(seed,cfg);let n=0;
  while(!g.over&&g.t<max){if(step[name]){while(moves(g).length){const[i,m]=step[name](g);g.place(i,m);n++}}
    else{const e=plan[name](g);for(const[i,m]of e.path){g.place(i,m);n++}}
    g.drop()}
  return{score:g.score,t:g.t,n}}
module.exports={run,step,plan,ends};
if(require.main==module){const cfgs={base:{},...E.MODS};const N=+process.argv[3]||200;const c=cfgs[process.argv[2]||'base'];
 const names=process.argv[4]?process.argv[4].split(','):[...Object.keys(step),...Object.keys(plan)];
 for(const b of names){const a=[];for(let i=0;i<N;i++)a.push(run(b,i*7919+1,c));a.sort((x,y)=>x.score-y.score);const mean=k=>a.reduce((s,x)=>s+x[k],0)/N;
  console.log(b.padEnd(11),'score',mean('score').toFixed(0).padStart(6),'med',String(a[N>>1].score).padStart(5),'trays',mean('t').toFixed(1),'moves',mean('n').toFixed(1),'capped',a.filter(x=>x.t>=60).length)}}
