// A build with every card at its last rank still gets something, and Pit stop works. node fullhand.mjs
const {RAPIER,g}=await import('./load.mjs'),{CARDS,VEH}=g,bad=[],M=g.buildMap();
for(const veh of Object.keys(CARDS).filter(k=>CARDS[k].t==='veh'))for(const T of ['mix',0,1,2]){const S=g.createSim(RAPIER,{map:M,seed:3}),p=S.players[S.me];p.ca={[veh]:1,rifle:5,arc:5,grapple:1,strike:3};for(const k in CARDS)if('kit aug'.includes(CARDS[k].t)&&k!=='pit')p.ca[k]=CARDS[k].m;p.pn=20;p.ln=20;p.xp=T==='mix'?1e6:0;if(T!=='mix'){p.au=[T];p.ln=99}
  const o=S.offer(S.me);if(!o?.l.length)bad.push(veh+T+' empty');else{const k=o.l[0];p.sr=20;S.pick(k);for(let i=0;i<5;i++)S.step();if(p.pn!==21)bad.push(veh+T+' '+k+' not taken');else if(k==='pit'&&(p.sr||!p.inv.some(Boolean)))bad.push(veh+T+' special not ready')}if(veh==='bike')console.log(T,o?.l.join());S.world.free()}
console.log(bad.length?bad:'every full build gets a card');process.exit()
