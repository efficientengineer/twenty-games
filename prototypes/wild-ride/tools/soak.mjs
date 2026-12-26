// Drives every vehicle at full speed over everything on the map, special moves included, and lists where it goes wrong: stuck, fell, under, nan, spin, roof, thrown, jump.
//   node soak.mjs [veh=car,mech] [on=wall,train] [n=0] [seed=1]   all of it takes some three minutes, sec=50 stops after that much of it, in mixed order. on: kinds of place, n: how many more random drives, all=1: every line over every ramp
//   node soak.mjs one car wall 17 [log=1]     the same drive again, one line every half second
// A new kind of place: a list of {x,z,y,a:heading,...} in PLACES
import {spawn} from 'child_process';import os from 'os';import {fileURLToPath} from 'url';import {RAPIER,g} from './load.mjs';const {buildMap,createSim,V,dxz,qrot,angDiff,clamp,wr,len}=g,A=process.argv.slice(2),opts=Object.fromEntries(A.filter(a=>/^\w+=/.test(a)).map(a=>a.split('='))),m=buildMap(),PI=Math.PI,ALL=['car','bike','truck','heli','hover','ball','mech'];
const rng=a=>()=>{a|=0;a=a+0x6D2B79F5|0;let t=Math.imul(a^a>>>15,1|a);t=t+Math.imul(t^t>>>7,61|t)^t;return((t^t>>>14)>>>0)/4294967296},dir=a=>({x:-Math.sin(a),z:-Math.cos(a)}),hd=(x,z)=>Math.atan2(-x,-z),at=(o,a,r)=>({x:wr(o.x+dir(a).x*r),z:wr(o.z+dir(a).z*r)}),seed0=+(opts.seed||1);
const PLACES={
  road:()=>m.paths.flatMap(p=>[0,1].map(r=>{const P=r?[...p.pts].reverse():p.pts;return{...P[2],a:hd(wr(P[4].x-P[2].x),wr(P[4].z-P[2].z)),P,t:28}})),
  ramp:()=>m.supers.flatMap((k,n)=>{const a=hd(k.ux,k.uz),L=[[k.l+45,0,0],[k.l+45,k.w*.8,0],[k.l+45,-k.w-.8,0],[-30,0,PI],[-30,k.w*.7,PI]];return[...L.map(([b,s,r])=>({x:wr(k.x-k.ux*b-k.uz*s),z:wr(k.z-k.uz*b+k.ux*s),a:a+r,t:13})),...[-1,1].map(s=>({x:wr(k.x-k.ux*8-k.uz*28*s),z:wr(k.z-k.uz*8+k.ux*28*s),a:hd(k.uz*s,-k.ux*s),t:7}))].filter((_,j)=>(j+n)%7<(opts.all?7:2))}),
  tunnel:()=>m.tunnels.flatMap(k=>[-1,1].flatMap(e=>[0,5,7.6,9].map(w=>({x:wr(k.x+k.ux*e*(k.l/2+35)-k.uz*w),z:wr(k.z+k.uz*e*(k.l/2+35)+k.ux*w),a:hd(-k.ux*e,-k.uz*e)+(w===5?.12:0),t:8})))),
  wall:()=>m.outposts.flatMap((o,i)=>[...Array(10)].map((_,j)=>{const b=j*PI/5+i*.13,out=j%2,p=at(o,b,out?62:14);return{...p,a:b+(out?PI:0)+[0,.35,-.35,.7,1][j>>1],t:9}})),
  mount:()=>m.sites.filter(s=>'mc'.includes(s.k)).flatMap(s=>[...Array(12)].map((_,j)=>({...at(s,j*PI/6,95),a:j*PI/6+PI,t:22}))),
  water:()=>{const L=[],R=rng(5);while(L.length<30){const x=R()*1080-540,z=R()*1080-540;if(m.hfast(x,z)<-.6)L.push({x,z,y:.5,a:R()*6.3,t:12})}return L},
  sky:()=>[...Array(12)].map((_,j)=>({...at(m.sky,j*PI/6,j%2?10:40),y:m.SKY,a:j*PI/6+(j%3?0:1.4),t:13})),
  isle:()=>m.sites.filter(s=>'xk'.includes(s.k)).flatMap(s=>[...Array(8)].map((_,j)=>({...at(s,j*PI/4,30),a:j*PI/4+(j%2?PI:0),t:14}))),
  train:()=>[...Array(24)].map((_,j)=>({tr:j%8<3?'hit':j%8<6?'roof':'side',w:j%4,j,t:14})),
  seam:()=>[...Array(20)].map((_,j)=>{const s=(j*51)%500-250,e=j%2?1:-1;return j%4<2?{x:e*520,z:s,a:hd(e,.15),t:8}:{x:s,z:e*520,a:hd(.15,e),t:8}}),
  rock:()=>m.props.filter(p=>p.t==='rock').flatMap((p,i)=>[0,1.1].map(o=>({...at(p,i*.9+o,24),a:i*.9+o+PI,t:8}))).concat(m.masts.flatMap((p,i)=>[0,.8].map(o=>({...at(p,i+o,30),a:i+o+PI,t:8})))),
  spike:()=>m.spikes.map(k=>({x:wr(k.x-k.uz*0-k.ux*20),z:wr(k.z-k.uz*20),a:hd(k.ux,k.uz),t:8})),
  // anywhere, a new heading every few seconds, with every move it has
  wild:()=>[...Array(40+ +(opts.n||0))].map((_,j)=>{const R=rng(seed0*977+j);let x,z;do{x=R()*1080-540;z=R()*1080-540}while(m.hfast(x,z)<1||[...m.props,...m.booms].some(p=>dxz(p,{x,z})<9));return{x,z,a:R()*6.3,wild:['grapple','portal','ice'][j%3],s:seed0*977+j,t:32}})};
const LI={};const places=k=>LI[k]??=PLACES[k]();
function drive(ty,kind,i,log){const c=places(kind)[i],S=createSim(RAPIER,{map:m,seed:7}),R=rng((c.s||i)*31+ty.length*7+ty.charCodeAt(0)),me=S.players[S.me],bad=[];S.phase='soak';me.bot=false;me.ca={[c.wild||'grapple']:1,[ty]:1,rifle:1};S.step();S.step();for(const v of [...S.vehicles])S.removeVehicle(v);
  let y=c.y??null,x=c.x,z=c.z,a=c.a,TR=null;if(c.tr){for(let k=0;k<c.j*97;k++)S.t+=1/60;S.step();const T=S.tc[0],w=T[c.tr==='hit'?0:c.w];a=w.yaw;const f=dir(w.yaw);if(c.tr==='hit'){x=wr(w.x+f.x*30);z=wr(w.z+f.z*30);a+=[0,PI/2,PI,1][c.w]}else if(c.tr==='roof'){x=w.x;z=w.z;y=w.y+S.ROOF;TR=1}else{x=wr(w.x+f.x*22+f.z*26);z=wr(w.z+f.z*22-f.x*26);a=w.yaw+PI/2*(1);const q=dir(a);if(q.x*wr(w.x-x)+q.z*wr(w.z-z)<0)a+=PI}}
  const v=S.makeVehicle(ty,x,z,a,y!=null?{y}:{});S.enter(v);if(TR){const f=dir(a);v.body.setLinvel(V(f.x*S.TS,0,f.z*S.TS),true)}S.aim=S.cam={o:v.pos,d:V(0,0,-1),yaw:a,pitch:0};
  const I=S.input,note=(k,q='')=>{if(!bad.some(b=>b.k===k))bad.push({k,t:+(S.t-t0).toFixed(1),p:[v.pos.x,v.pos.y,v.pos.z].map(n=>+(+n).toFixed(1)),q})};let t0=S.t,want=a,wp=0,un=0,sp=0,ro=0,an={...v.pos},anT=0,back=0,bt=0,blk=0,last={...v.pos},mv=null,mt=3,rp=0,bp={...v.pos},dt=0;let warp=0;
  for(let n=0;n<c.t*60;n++){const p=v.pos,look=v.d.look||v.d.heli,f=qrot(v.q,V(0,0,-1)),yaw=hd(f.x,f.z);for(const k of ['f','b','l','r','up','down','q','e','jump','shift'])I[k]=0;v.hp=v.maxHp;S.player.hp=S.player.max;
    if(c.P){while(wp<c.P.length-1&&dxz(c.P[wp],p)<7+v.speed*.35)wp++;if(wp>=c.P.length-1)break;want=hd(wr(c.P[wp].x-p.x),wr(c.P[wp].z-p.z))}
    if(c.wild&&n%200===199)want=R()*6.3;
    // no headway for a second and a half: back and turn, as anyone would
    if(Math.hypot(wr(p.x-bp.x),p.y-bp.y,wr(p.z-bp.z))>2.5||back){bp={...p};blk=0}else blk++;if(dt>0)dt--;if(blk>90){dt=330;back=look?100:160;bt=R()<.5?1:-1;blk=0}
    const go=want+(back?bt*(look?2.2:0):dt?bt*1.3:0),e=angDiff(go,yaw);S.aim={o:{x:p.x,y:p.y+1.6,z:p.z},yaw:go,pitch:ty==='heli'?(c.wild?Math.sin(n*.01)*.5:-.05):-.02};const cp=Math.cos(S.aim.pitch);S.aim.d=V(-Math.sin(S.aim.yaw)*cp,Math.sin(S.aim.pitch),-Math.cos(S.aim.yaw)*cp);S.cam=S.aim;S.player.yaw=S.aim.yaw;
    if(back){back--;if(look)I.f=1;else{I.b=1;if(back<115)I[bt>0?'l':'r']=1}}else{const tight=!look&&c.P&&Math.abs(e)>.5&&v.speed>14;I.f=tight?0:1;I.b=tight?1:0;if(!look&&v.ground){if(e>.05)I.l=1;if(e<-.05)I.r=1}I.shift=c.P?0:n%240<150&&n>60?1:0}
    if(ty==='mech'&&!c.P)I.jump=n%130<60?1:0;
    if(c.wild&&!back){if(!mv&&n>mt*60){mv=['use','use','hand','jump','spin','punch'][R()*6|0];rp=0}
      if(mv){rp++;if(mv==='use'){if(c.wild==='grapple'){if(rp===1)S.aim.pitch=.05+R()*.4,S.aim.d=V(-Math.sin(want)*Math.cos(S.aim.pitch),Math.sin(S.aim.pitch)*(R()<.4?-1:1),-Math.cos(want)*Math.cos(S.aim.pitch)),S.cam=S.aim,S.grapple();if(rp===90)S.letGo()}else if(c.wild==='portal'){if(rp===1||rp===12){S.aim.pitch=-.05-R()*.12;S.aim.d=V(-Math.sin(want+(rp>1?1.4:0)),Math.sin(S.aim.pitch),-Math.cos(want+(rp>1?1.4:0)));S.cam=S.aim;S.poD=S.t-(rp>1?1:0);S.portal();S.poD=null}}else{S.lay=rp<110?1:0;S.cam=S.aim={...S.aim,d:V(S.aim.d.x,.2-.35*(rp>70),S.aim.d.z)}}}
        else if(mv==='hand'){I.f=0;I.jump=1;I[rp&64?'l':'r']=1}else if(mv==='jump'){I.jump=rp%50<25?1:0;I.shift=1}else if(mv==='spin'&&!v.ground){I.f=0;I.b=1;I.l=1}else if(mv==='punch'&&c.wild==='grapple'){if(rp===1)S.pwQ=1;if(rp===60)S.strike()}
        if(rp>130){mv=null;S.lay=0;S.letGo?.();mt=n/60+1.5+R()*2}}}
    const v0=v.falls;S.step();const q=v.pos;if(warp)warp--;for(const e of S.events){if(e.k==='warp')warp=3;if(e.k==='msg'&&/Back on/.test(e.t))note('put back',e.t),warp=3;if(e.k==='flip')note('righted'),warp=3}S.events.length=0;
    if(!v.alive||!S.vehicles.includes(v)){note('lost');break}if(!Number.isFinite(q.x+q.y+q.z+v.speed)){note('nan');break}
    if(v.falls>v0)note('fell');const gy=m.height(q.x,q.z);un=q.y<gy-.4&&!v.gap&&!(v.ptT>S.t)?un+1:0;if(un>15)note('under','by '+(gy-q.y).toFixed(1));
    const w=v.body.angvel(),av=len(w);sp=av>11?sp+1:0;if(sp>60||av>45)note('spin',av.toFixed(0)+' rad/s');ro=v.upY<.2&&v.speed<6&&!mv?ro+1:0;if(ro>150)note('roof');if(q.y>gy+125&&q.y>m.SKY+40||v.speed>125)if(!v.fl)note('thrown',v.speed.toFixed(0)+' m/s');
    if(!warp&&Math.hypot(wr(q.x-last.x),q.y-last.y,wr(q.z-last.z))>6)note('jump',Math.hypot(wr(q.x-last.x),q.y-last.y,wr(q.z-last.z)).toFixed(0)+' m in a step');last={...q};
    if(Math.hypot(wr(q.x-an.x),q.y-an.y,wr(q.z-an.z))>3.2||mv&&(mv==='hand')||c.tr&&n<20){an={...q};anT=n}else if(n-anT>330)note('stuck');
    if(log&&n%30===0)console.log((n/60).toFixed(1).padStart(5),q.x.toFixed(1),q.y.toFixed(1),q.z.toFixed(1),'over',(q.y-gy).toFixed(1),'v',v.speed.toFixed(0),'up',v.upY.toFixed(2),v.ground?'gr':'air',v.ic?'ice':'',back?'back':'',mv||'',bad.map(b=>b.k).join())}
  return bad}
if(A[0]==='one'){const b=drive(A[1],A[2],+A[3],opts.log);console.log(b)}
else if(process.env.SOAK){for(const [ty,k,i] of JSON.parse(process.env.SOAK)){let b;try{b=drive(ty,k,i)}catch(e){b=[{k:'crash',t:0,p:[],q:String(e.stack).split('\n').slice(0,3).join(' ').slice(0,260)}]}console.log(JSON.stringify([ty,k,i,b]))}}
else{const Q=[];for(const ty of (opts.veh?.split(',')||ALL))for(const k of (opts.on?.split(',')||Object.keys(PLACES)))places(k).forEach((_,i)=>Q.push([ty,k,i]));const t0=Date.now(),J=os.cpus().length,out=[],B=[];for(let i=0;i<Q.length;i+=60)B.push(null);const rs=rng(3);const sh=Q.map(q=>[rs(),q]).sort((a,b)=>a[0]-b[0]).map(q=>q[1]);B.forEach((_,i)=>B[i]=sh.slice(i*60,i*60+60));
  const run=()=>new Promise(r=>{const b=Date.now()-t0<+(opts.sec||1e9)*1000&&B.shift();if(!b)return r();const c=spawn(process.execPath,[fileURLToPath(import.meta.url),...A],{env:{...process.env,NOBUILD:1,SOAK:JSON.stringify(b)},stdio:['ignore','pipe','inherit']});let o='';c.stdout.on('data',d=>o+=d);c.on('exit',()=>{for(const l of o.split('\n'))if(l[0]==='[')out.push(JSON.parse(l));run().then(r)})});await Promise.all(Array.from({length:J},run));
  const T={};for(const [ty,k,i,b] of out)for(const q of b)(T[q.k]??=[]).push([ty,k,i,q]);for(const k in T)if(k!=='righted'&&k!=='put back'){console.log('\n'+k,T[k].length);for(const [ty,on,i,q] of T[k].sort((a,b)=>(a[1]+a[0]).localeCompare(b[1]+b[0])).slice(0,+(opts.max||60)))console.log('  one',ty,on,i,' at',q.t+'s',q.p.join(' '),q.q)}
  const cnt=(k,f)=>(T[k]||[]).filter(f).length;console.log('\ndrives',out.length,'of',Q.length,((Date.now()-t0)/1000).toFixed(0)+' s');console.table(Object.fromEntries(ALL.map(ty=>[ty,Object.fromEntries(['stuck','fell','under','spin','roof','thrown','jump','nan','crash','lost','righted','put back'].map(k=>[k,cnt(k,q=>q[0]===ty)]))])));console.table(Object.fromEntries(Object.keys(PLACES).map(p=>[p,Object.fromEntries(['stuck','fell','under','spin','roof','thrown','jump','nan','crash','lost'].map(k=>[k,cnt(k,q=>q[1]===p)]))])))}
