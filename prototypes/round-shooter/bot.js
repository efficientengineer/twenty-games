// Headless player: node bot.js [runs] [lamps]. Runs the rules block from index.html without drawing.
const fs=require('fs');const src=fs.readFileSync(process.env.SIM||__dirname+'/index.html','utf8');
const m=src.match(/<script id="sim">([\s\S]*?)<\/script>/);(0,eval)(m?m[1]:src);
const{Sim,T,GUNS,BUYS,GW,wrap,roomAt}=RS,H=Math.hypot;
const LOOP={hall:[[2,22],[9,23],[9,28],[2,28]],conc:[[3,2.5],[18,2.5],[18.5,16.5],[3,16.5]],yard:[[4,-18],[19,-17],[19,-5],[4,-5]]};
function run(seed,lamps,skill){const s=new Sim(seed);if(lamps)s.reset(true);const D=new Int32Array(s.dist.length),o={x:0,z:0};let wp=0,ft=0,goal=null,log=[],lastR=0,tx=0,tz=0,react=0,err=0,flee=false;
 const near=(x,z)=>H(s.p.x-x,s.p.z-z);
 while(!s.over&&s.time<3600&&s.round<30){s.ev.length=0;const p=s.p,G=p.guns[p.cur],g=GUNS[G.id],I={mx:0,mz:0};
  if(s.round!==lastR){lastR=s.round;log.push([s.round,Math.round(s.time),p.points])}
  // shopping list
  const wants=[];const d=i=>s.doors[i];const has=id=>p.guns.some(q=>q.id===id);
  if(!d(0).open)wants.push([750,5.25,21,()=>({door:0})]);
  else{if(!has('smg')&&!has('rifle')&&p.guns.length<2)wants.push([1200,20,12]);else if(!p.perks.lining)wants.push([2500,14.5,1]);else if(!d(2).open)wants.push([1250,5.25,1]);else if(!has('rifle')&&p.guns.length<3&&!has('heavy')&&!has('lance'))wants.push([900,...(s.hatch.spot?[44,22.5]:[11,18])]);else if(!p.perks.through)wants.push([3000,1,-5]);else if(p.guns.length>1&&p.guns.some(q=>q.tier<3))wants.push([4500*2**Math.min(...p.guns.map(q=>q.tier)),11.5,-21])}
  if(s.bench)wants.unshift([0,11.5,-21]);if(s.hatch.state!=='idle')wants.unshift([0,11,18]);
  if(d(0).open&&G.res<20&&p.points>=(G.id==='pistol'?300:1000))wants.unshift([1000,7.8,9.5]);
  const w=wants[0];goal=w&&p.points>=w[0]?w:null;
  let e=null,b=1e9;for(const q of s.enemies){const dd=near(q.x,q.z);if(dd<b&&s.rayWall(p.x,1.62,p.z,(q.x-p.x)/dd,-.2/dd,(q.z-p.z)/dd,dd).t>=dd){b=dd;e=q}}
  const room=d(2).open&&LOOP.yard?'yard':d(0).open?'conc':'hall';const L=LOOP[room];
  if(goal){tx=goal[1];tz=goal[2]}else{if(near(...L[wp%4])<1.6)wp++;[tx,tz]=L[wp%4]}
  if((ft-=1/60)<=0){ft=.3;s.field(tx,tz,D)}
  s.dirTo(D,p.x,p.z,o);let mvx=o.x,mvz=o.z;const run=b<5||s.enemies.length>6||!!goal;
  if(s.enemies.length&&b<9){let bs=-1e9,bx=0,bz=0;const sp=flee?6.2:4.4;for(let k=0;k<20;k++){const a=k/20*6.283,cx=Math.cos(a),cz=Math.sin(a);let sc=(cx*o.x+cz*o.z)*(goal?.7:.35)+(cx*p.vx+cz*p.vz)*.05;
    for(const t of[.35,.8,1.4]){const x=p.x+cx*sp*t,z=p.z+cz*sp*t;if(!s.los(p.x,p.z,x,z,.35)){sc-=1.6/t;break}for(const q of s.enemies){const v=q.st==='in'?s.speed(q):0,dx=p.x-q.x,dz=p.z-q.z,l=H(dx,dz)||1,m=Math.min(l,v*t)*.8,dd=H(q.x+dx/l*m-x,q.z+dz/l*m-z);if(dd<4)sc-=.35/(dd*dd*.25+.06)*.8}}if(sc>bs){bs=sc;bx=cx;bz=cz}}mvx=bx;mvz=bz}
  // aim
  if((react-=1/60)<=0){react=.35;err=(Math.random()-.5)*skill}
  if(e&&!(goal&&near(tx,tz)<2)){const ay=Math.atan2(-(e.x-p.x),-(e.z-p.z))+err,ap=Math.atan2((e.type==='moth'?e.y:1.35)-1.62-p.y,b);const q=wrap(ay-p.yaw-p.recY);p.yaw+=Math.max(-.12,Math.min(.12,q));p.pitch+=(ap-p.pitch-p.recP)*.3;if(Math.abs(q)<.06&&b<22){I.fire=true;I.fireP=!g.auto&&Math.random()<.2}I.ads=b>7}
  else if(goal&&near(tx,tz)<2){const c=BUYS.find(q=>H(q.x-tx,q.z-tz)<1.5);const cx=c?c.x:5.25,cz=c?c.z:(tz>10?19.5:-.5);p.yaw=Math.atan2(-(cx-p.x),-(cz-p.z));I.useP=Math.random()<.1}
  const l=H(mvx,mvz)||1;mvx/=l;mvz/=l;const sn=Math.sin(p.yaw),cs=Math.cos(p.yaw);I.mx=mvx*cs-mvz*sn;I.mz=-mvx*sn-mvz*cs;if(goal&&near(tx,tz)<.8)I.mx=I.mz=0;
  flee=s.enemies.length>5&&!s.special&&(flee?b<6.5:b<3.2);if(flee){I.sprint=true;if(I.mz<.3&&!(I.fire&&b>3)){p.yaw=Math.atan2(-mvx,-mvz);I.mx=0;I.mz=1;I.fire=false}}
  if(G.ammo<g.mag*.3&&b>4)I.reload=true;if(G.ammo+G.res===0&&b<9){const a=Math.atan2(-(e.x-p.x),-(e.z-p.z));p.yaw=a;I.mx=0;I.mz=b>1.4?1:-.2;I.melee=b<1.8}if(G.ammo===0&&G.res===0)I.swapTo='next';
  s.step(1/60,I);if(!isFinite(p.x+p.z))throw Error('NaN')}
 return{round:s.round,min:+(s.time/60).toFixed(1),unspent:s.p.points,acc:+(s.rec.hits/s.rec.shots).toFixed(2),kills:s.rec.kills,touches:s.rec.touches,why:s.lastHit,buys:s.rec.buys,log}}
if(require.main===module){const n=+process.argv[2]||5,R=[];for(let i=0;i<n;i++){const r=run(i*77+5,process.argv[3]==='lamps',.09);R.push(r.round);console.log(`round ${r.round}  ${r.min} min  unspent ${r.unspent}  acc ${r.acc}  kills ${r.kills}  ${JSON.stringify(r.touches)}  ${JSON.stringify(r.why)}\n   ${r.buys.slice(0,14).join(', ')}`)}R.sort((a,b)=>a-b);console.log('median round',R[n>>1])}
