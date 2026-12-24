// how often is one simple answer the planner's answer?
const {Game,regions,pop,shape,cells,fits}=require('./engine.js');const {plan,ends}=require('./bots.js');
const c={...require('./engine.js').MODS,base:{}}[process.argv[2]];let ties=0,ec=0,T=0,min=0,mx=0,one=0,big=[0,0,0,0,0],reuse=0,tot=0,first=0,pl=0;
for(let i=0;i<+process.argv[3];i++){const g=new Game(i*7919+1,c);while(!g.over&&g.t<60){const e=ends(g,60);const s=plan.planner(g);if(e.length>1){T++;
  const sl=s=>s.rack.length+g.holes(s.free).length;if(sl(s)==Math.min(...e.map(sl)))min++;if(s.pts==Math.max(...e.map(x=>x.pts)))mx++;ties+=e.filter(x=>x.pts==Math.max(...e.map(y=>y.pts))).length/e.length;
  const r=g.holes(s.free).map(pop);big[Math.min(4,r.length)]++;if(s.path.length){pl++;const n=g.rack.map(p=>p.s.n);if(n[s.path[0][0]]==Math.max(...n))first++}}
  for(const m of g.holes(s.free)){tot++;if(fits(g.leftover(m),g.next))reuse++}
  for(const[a,b]of s.path)g.place(a,b);g.drop()}}
console.log({T,tiedAtMaxPts:ties/T,minSlots:min/T,maxPts:mx/T,biggestFirst:first/pl,holesLeft:big,holeFitsNext:reuse/tot})
