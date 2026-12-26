// Puts every file of mods/ into index.html, between MODS BEGIN and MODS END. node tools/build.mjs. load.mjs and page.mjs do it by themselves
import fs from 'fs';import path from 'path';import {fileURLToPath} from 'url';const D=path.join(path.dirname(fileURLToPath(import.meta.url)),'..'),I=path.join(D,'index.html');
const s=fs.readFileSync(I,'utf8'),a=s.indexOf('// MODS BEGIN'),b=s.indexOf('// MODS END'),L=fs.existsSync(path.join(D,'mods'))?fs.readdirSync(path.join(D,'mods')).filter(f=>f.endsWith('.js')).sort():[];
const n=s.slice(0,a)+'// MODS BEGIN\n'+L.map(f=>'// ---- mods/'+f+'\n'+fs.readFileSync(path.join(D,'mods',f),'utf8').trimEnd()+'\n').join('')+s.slice(b);if(n!==s){const t=I+'.'+process.pid;fs.writeFileSync(t,n);fs.renameSync(t,I)}
