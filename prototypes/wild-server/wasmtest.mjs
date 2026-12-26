// The same match in WebAssembly: how fast, and does it come out bit for bit like the native one? node wasmtest.mjs
import fs from 'fs';const O=process.env.OUT||'build',{instance}=await WebAssembly.instantiate(fs.readFileSync(O+'/core.wasm')),W=instance.exports,U=()=>new Uint8Array(W.memory.buffer);
const f=fs.readFileSync('map.bin'),p=W.alloc(f.length);U().set(f,p);if(!W.w_map(p,f.length))throw 'not a map';const m=W.alloc(W.s_match());W.w_init(m,9);W.w_steps(m,3600*3);console.log('hash',(W.w_hash(m)>>>0).toString(16).padStart(8,'0'));
let t=performance.now();W.w_steps(m,3600*3);console.log('wasm',((performance.now()-t)/10800).toFixed(4),'ms a step, units',W.w_units(m),'wasm bytes',fs.statSync(O+'/core.wasm').size)
