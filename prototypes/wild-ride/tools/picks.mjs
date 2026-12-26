// The first minutes pick by pick: when each came, what was on offer and whether it changes what you do or only a number. node picks.mjs SEED [min=8] [list=1]
// Seat 0 takes what changes most, the bots choose as they always do. N: something new to do or see, B: a big number (30% or more), s: a small one
import {RAPIER,g} from './load.mjs';const A=process.argv.slice(2),o=k=>+(A.find(a=>a.startsWith(k+'='))||'').split('=')[1],M=o('min')||8,C=g.CARDS;
const S=g.createSim(RAPIER,{map:g.buildMap(),seed:+A[0]*31,fast:1});S.player.puppet=true;S.player.pos.y=-30;const P=S.players,me=S.me;
const BIG='jugger berserk siege over'.split(' '),NEW='multi chain burn boom turret trail pulse runner brute flyer hunter gyank iboom tesla quake phoenix moon kami steal walkers'.split(' '),AGAIN='multi chain walkers'.split(' '),
  kind=(k,n)=>'mv veh sp wa va'.includes(C[k].t)?C[k].t==='sp'&&n?'s':'N':C[k].t==='gun'?n&&!(n===3&&C[k].e)?'s':'N':NEW.includes(k)&&(!n||AGAIN.includes(k))?'N':BIG.includes(k)?'B':'s';
const L=P.map(()=>[]),was=P.map(p=>({...p.ca})),H=P.map(()=>null),val={N:2,B:1,s:0};
while(S.t<M*60&&S.phase==='play'){P[me].pkT=1e9;for(const p of P){const T=S.tok(p.i);const id=T&&p.pn+T.k+(T.r??'');if(T&&H[p.i]?.id!==id){const l=S.offer(p.i).l;H[p.i]={id,pn:p.pn,T,at:S.t,lv:S.level(p.i),l:l.map(k=>[k,kind(k,p.ca[k]||0)])}}}
  const h=H[me];if(h&&h.pn===P[me].pn&&S.t>h.at+1.5&&h.l.length){const b=[...h.l].sort((x,y)=>val[y[1]]-val[x[1]])[0];S.pick(b[0])}
  S.step();S.events.length=0;for(const p of P)if(p.ca!==was[p.i]){const h=H[p.i];for(const k in p.ca)if(C[k].t!=='co'&&(p.ca[k]||0)>(was[p.i][k]||0)&&h?.l.some(q=>q[0]===k)&&!h.d){h.d=1;L[p.i].push({t:S.t,lv:h.lv,T:h.T,k,n:p.ca[k],c:kind(k,p.ca[k]-1),l:h.l})}was[p.i]=p.ca}}
const mm=t=>(t/60|0)+':'+String(t%60|0).padStart(2,'0');if(o('list'))for(const q of L[me])console.log(mm(q.t),'lv'+String(q.lv).padStart(2),(q.T.k+(q.T.k==='aug'?q.T.r:'')).padEnd(5),q.c,(C[q.k].n+(q.n>1?' '+q.n:'')).padEnd(18),(C[q.k].d||'units march at your rivals'),'| of '+q.l.map(x=>x[0]+':'+x[1]).join(' '));
console.log(JSON.stringify({s:+A[0],L:L.map(l=>l.map(q=>[+q.t.toFixed(1),q.lv,q.T.k,q.k,q.c,q.l.map(x=>x[1]).join('')]))}));process.exit();
