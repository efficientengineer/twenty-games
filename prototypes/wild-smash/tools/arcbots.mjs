// Two bots fight with the arc gun: beam time, stages, heat, what the host sends, and how another page reads it. node arcbots.mjs
import {RAPIER,g} from './load.mjs';const fix=[...Array(8)].map(()=>({veh:'car',gun:['arc','rifle'],mv:'grapple',sp:'strike',wa:[],va:[]})),mk=o=>g.createSim(RAPIER,{map:g.buildMap(),seed:9,plain:1,fast:.5,fix,...o});
const S=mk({});S.player.puppet=true;S.player.pos.y=-30;let on=0,oh=0,rest=0,n=0,big=0,most=0,ex='';const st=[0,0,0],hk=S.HK.findIndex(h=>h.out);
while(S.t<150){S.step();S.events.length=0;S.arc.forEach((a,i)=>{if(!i)return;n++;if(S.t-a.on<.2){on++;st[S.arcSt(a)]++}oh+=a.oh;rest+=a.rest});const o=S.HK[hk].out();if(o){const l=JSON.stringify(o).length;if(l>big){big=l;ex=JSON.stringify(o)}most=Math.max(most,o.length)}}
console.log('share of time: beam',(on/n).toFixed(3),'too hot',(oh/n).toFixed(3),'resting',(rest/n).toFixed(3),'stages',st.map(x=>(x/on).toFixed(2)).join(' '),'| sent: most beams',most,'longest',big,ex);
