
export const {RAPIER,g}=await import('./load.mjs');
export const C=g.CARDS,WP=g.WP,VEH=g.VEH,wr=g.wr;
// a match with only the player and still dummies
export function sim(seed=7,o={}){const S=g.createSim(RAPIER,{map:o.map||g.buildMap(),seed,...o});for(let i=0;i<20;i++)S.step();S.packs.length=0;for(const v of[...S.vehicles])if(v.bot)S.removeVehicle(v);for(const q of S.players)if(q.i){q.think=1e9;}const p=S.players[0];p.bot=false;S.enemies.length=0;return S}
export function give(S,i,ca,ln=20){const p=S.players[i];p.ca={...ca};p.ln=ln;p.gs=0;return p}
export function ride(S,type,x,z,yaw=0){const P=S.player;if(P.vehicle){const v=P.vehicle;S.removeVehicle(v);P.vehicle=null}const v=S.makeVehicle(type,x??P.pos.x,z??P.pos.z,yaw);S.enter(v);return v}
export const ev=(S)=>{const L=S.events.slice();S.events.length=0;return L};
export const sleep=ms=>new Promise(r=>setTimeout(r,ms));
// give cards and wait till the game itself has put the player into the right vehicle
export function kit(S,ca,ln=20){const p=S.players[S.me];p.ca={grapple:1,...ca};p.ln=ln;p.gs=0;p.h={};const type=S.vehOf(S.me);if(!S.player.vehicle)S.enter(S.freeBike());for(let i=0;i<90;i++){S.player.safe=S.t+5;S.step();S.events.length=0;if(S.player.vehicle?.type===type&&i>5)break}const v=S.player.vehicle;if(v?.type!==type)console.log('!! no',type,'got',v?.type);return v}
export const keep=(S)=>{const v=S.player.vehicle;S.player.safe=S.t+5;if(v){v.hp=v.maxHp;S.vd[v.id]=0;v.vds=0}};
export function hold(S,v,o,yaw=0){v.body.setTranslation(o,true);v.body.setLinvel({x:0,y:0,z:0},true);v.body.setAngvel({x:0,y:0,z:0},true)}
export const aim=(S,o,t)=>{const d=[wr(t.x-o.x),t.y-o.y,wr(t.z-o.z)],l=Math.hypot(...d);const D={x:d[0]/l,y:d[1]/l,z:d[2]/l};S.aim={o,d:D,yaw:Math.atan2(-D.x,-D.z),pitch:Math.asin(D.y)};return D};
// a rival's vehicle that stands still
export function foeCar(S,type,x,z,i=1){const v=S.makeVehicle(type,x,z,0,{o:i,bot:true});v.driver=true;v.ai={f:0,b:0,l:0,r:0,jump:0,shift:0};const p=S.players[i];if(i!==2){p.ca={grapple:1,[type]:1,rifle:1};p.ln=99;p.au=[];p.think=1e9;p.tkT=1e9}return v}
// free sky place far from everything
export const sky=(S)=>{const m=S._map,t=m.tunnels[0];return{x:t.x-t.ux*20,y:60,z:t.z-t.uz*20}};
// the flattest free places: r m around, nothing in the way
export function flats(S,map,r=40,n=5){const L=[];for(let x=-500;x<500;x+=20)for(let z=-500;z<500;z+=20){let lo=1e9,hi=-1e9;for(let a=0;a<16;a++)for(const q of[.33,.66,1]){const h=map.hfast(wr(x+Math.cos(a*.3927)*r*q),wr(z+Math.sin(a*.3927)*r*q));lo=Math.min(lo,h);hi=Math.max(hi,h)}if(lo<1)continue;if(S.props?.some(p=>p.alive&&Math.hypot(wr(p.x-x),wr(p.z-z))<r))continue;if(S.cores.some(c=>g.dxz(c,{x,z})<90))continue;L.push([hi-lo,x,z,lo])}L.sort((a,b)=>a[0]-b[0]);return L.slice(0,n)}
