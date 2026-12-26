// How fast the rules run, and whether a change kept them the same. node tools/bench.mjs [seconds=50] [SEED ...]
// Early, middle and late in a match side by side, one process each: ms a step, the slowest step, units, vehicles, and a hash of the whole state. Same seed and same hash = same match, bit for bit.
// PROF=dir writes a CPU profile of each stretch there; node tools/prof.mjs FILE reads one.
import {spawn} from 'child_process';import os from 'os';import fs from 'fs';import path from 'path';import {fileURLToPath} from 'url';
const [,,sec=50,...seeds]=process.argv,AT={early:[0,0],middle:[420,8],late:[900,16]};if(!seeds.length)seeds.push('90001');
if(!process.env.ONE){await import('./build.mjs');const q=seeds.flatMap(s=>Object.keys(AT).map(w=>s+' '+w)),R=[];const run=()=>new Promise(r=>{const k=q.shift();if(!k)return r();let o='';const c=spawn(process.execPath,[fileURLToPath(import.meta.url),sec],{env:{...process.env,ONE:k,NOBUILD:1},stdio:['ignore','pipe','inherit']});c.stdout.on('data',d=>o+=d);c.on('exit',()=>{R.push(o.trim());run().then(r)})});
  await Promise.all(Array.from({length:Math.min(os.cpus().length-1,q.length)},run));console.log('seed  when    ms/step  worst  units  vehicles  hash');console.log(R.sort().join('\n'))}
else{const [seed,when]=process.env.ONE.split(' '),{RAPIER,g}=await import('./load.mjs'),{Session}=await import('inspector'),[T0,L]=AT[when],S=g.createSim(RAPIER,{map:g.buildMap(),seed:seed*31});S.player.puppet=true;S.player.pos.y=-30;S.t=T0;for(const p of S.players)for(let n=1;n<L;n++)p.xp+=S.LV.need(n);
  let h=0;const F=new Float64Array(1),U=new Uint32Array(F.buffer),mix=x=>{F[0]=x;h=Math.imul(h^U[0],16777619)^U[1]|0;h=Math.imul(h^h>>>13,1540483477)};const step=()=>{S.step();S.events.length=0};
  for(let i=0;i<900;i++){if(i<500)for(const p of S.players)if(p.pkT)p.pkT=0;step()}
  const ses=process.env.PROF&&new Session(),post=(m,p)=>new Promise(r=>ses.post(m,p,(e,x)=>r(x)));if(ses){ses.connect();await post('Profiler.enable');await post('Profiler.setSamplingInterval',{interval:300});await post('Profiler.start')}
  let n=0,u=0,big=0;const t0=performance.now();while(n<sec*60&&S.phase==='play'){const a=performance.now();step();big=Math.max(big,performance.now()-a);n++;u+=S.enemies.length;if(n%30===0){for(const v of S.vehicles){mix(v.pos.x);mix(v.pos.y);mix(v.pos.z);mix(v.hp)}for(const e of S.enemies){mix(e.x);mix(e.z);mix(e.hp)}for(const p of S.players)mix(p.xp)}}
  const ms=(performance.now()-t0)/n;if(ses)fs.writeFileSync(path.join(process.env.PROF,when+'.cpuprofile'),JSON.stringify((await post('Profiler.stop')).profile));
  console.log([seed,when.padEnd(6),ms.toFixed(2).padStart(6),big.toFixed(0).padStart(6),String(u/n|0).padStart(6),String(S.vehicles.length).padStart(5),'    '+(h>>>0).toString(16)].join('  '))}
