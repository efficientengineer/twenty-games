// Which part of S.step costs what: node tools/split.mjs WHEN(early middle late) [seconds] . Wraps every call in S.step with a clock
import {RAPIER,HERE,PAGE} from './load.mjs';import fs from 'fs';const [,,when='late',sec=20,seed=90001]=process.argv;
let src=fs.readFileSync(PAGE,'utf8').match(/\/\/ ===== GAME RULES[\s\S]*?END OF RULES =====/)[0];const a=src.indexOf('  S.step=()=>{'),b=src.indexOf('  S.nearVehicle=');let st=src.slice(a,b);
st=st.replace(/(?<=[;{}]| )([a-zA-Z]+)\(\)(?=[;}])/g,(m,f)=>'{const _t=performance.now();'+f+'();T.'+f+'=(T.'+f+'||0)+performance.now()-_t}');
src=src.slice(0,a)+st+src.slice(b).replace('world.step();','{const _t=performance.now();world.step();T.RAPIER=(T.RAPIER||0)+performance.now()-_t}');src=src.replace('world.step();','{const _t=performance.now();world.step();T.RAPIER=(T.RAPIER||0)+performance.now()-_t}');
globalThis.T={};const g=new Function(src+'\n;return {buildMap,createSim}')();const [T0,L]={early:[0,0],middle:[420,8],late:[900,16]}[when],S=g.createSim(RAPIER,{map:g.buildMap(),seed:seed*31});S.player.puppet=true;S.player.pos.y=-30;S.t=T0;for(const p of S.players)for(let n=1;n<L;n++)p.xp+=S.LV.need(n);
for(let i=0;i<900;i++){if(i<500)for(const p of S.players)if(p.pkT)p.pkT=0;S.step();S.events.length=0}
for(const k in T)T[k]=0;const t0=performance.now();for(let i=0;i<sec*60;i++){S.step();S.events.length=0}const tot=(performance.now()-t0)/sec/60;console.log(when,'total',tot.toFixed(2),'ms a step');for(const [k,v] of Object.entries(T).sort((a,b)=>b[1]-a[1]))console.log((v/sec/60).toFixed(3).padStart(8),k)
