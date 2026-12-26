// The arc gun against a still target: stages, damage, heat, lock range. node arc.mjs
import {RAPIER,g} from './load.mjs';const {V}=g;
const run=(dist,offA,n=8,mv=0)=>{const S=g.createSim(RAPIER,{map:g.buildMap(),seed:5,plain:1,fast:1});const P=S.player,me=S.me;S.players[me].ca={arc:1,bike:1,rifle:1};S.players[me].gs=0;S.t=20;P.safe=0;P.vehicle=null;S.enemies.length=0;
  const L=[],x=P.pos.x,z=P.pos.z,E=()=>S.enemies.find(e=>e.o===(me+1)%8&&e.type==='boss');S.spawn('boss',(me+1)%8);const e=E();if(!e)return'no unit';let hp0;
  for(let t=0;t<n*60;t++){const d=dist+mv*t/60;e.x=P.pos.x;e.z=P.pos.z-d;e.y=P.pos.y;e.hp=Math.max(e.hp,1500);e.spd=0;const h=e.hp;P.yaw=offA;P.pitch=.15;P.hp=100;S.input.fire=true;S.step();S.events.length=0;const a=S.arc[me];L.push([a.r,a.h,a.oh,a.k,h-e.hp])}
  const s=[];for(let i=0;i<L.length;i+=30){const q=L.slice(i,i+30);s.push(`${(i/60).toFixed(1)}s r${q.at(-1)[0].toFixed(1)} h${q.at(-1)[1].toFixed(2)}${q.at(-1)[2]?'!':''} ${q.at(-1)[3]||'-'} ${q.reduce((a,b)=>a+Math.max(0,b[4]),0).toFixed(0)}`)}return s.join(' | ')};
console.log('20 m, on it   ',run(20,0));console.log('20 m, 8° off  ',run(20,.14+.16));console.log('60 m          ',run(60,0,3));console.log('backs off 5m/s',run(30,0,8,5));
