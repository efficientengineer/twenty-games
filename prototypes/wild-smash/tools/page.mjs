// Opens a prototype in headless Chromium and serves the CDN libraries from node_modules. ?low = no shadows.
import fs from 'fs';import path from 'path';import {createRequire} from 'module';import {HERE,PAGE} from './load.mjs';
let pw;try{pw=(await import('playwright')).default}catch{pw=createRequire(import.meta.url)('playwright')}
const LIB=path.join(HERE,'node_modules/'),SHOTS=path.join(HERE,'shots/');fs.mkdirSync(SHOTS,{recursive:true});export {LIB,PAGE};
export async function open(q="?low",dev={viewport:{width:1440,height:900}}){const b=await pw.chromium.launch({executablePath:fs.existsSync('/opt/pw-browsers/chromium')?'/opt/pw-browsers/chromium':undefined,args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader','--ignore-gpu-blocklist']});const p=await (await b.newContext(dev)).newPage();p.errs=[];p.on('console',m=>{if(['error','warning'].includes(m.type())&&!/GPU stall|GL Driver/.test(m.text()))p.errs.push(m.type()+': '+m.text())});p.on('pageerror',e=>p.errs.push('PE '+e.stack));
 await p.route('**/cdn.jsdelivr.net/npm/**',rt=>{const u=rt.request().url().replace(/.*\/npm\//,'').replace(/(@?[^@]+)@[\d.]+/,'$1');rt.fulfill({path:LIB+u,contentType:'text/javascript',headers:{'access-control-allow-origin':'*'}})});
 await p.route('**/fonts.g**',rt=>rt.abort());
 await p.route('http://game.test/**',rt=>rt.fulfill({path:process.env.PAGE||PAGE,contentType:'text/html'}));
 await p.goto('http://game.test/'+q);await p.waitForFunction('window.READY',null,{timeout:90000});return{b,p}}
export const shot=(p,n)=>p.screenshot({path:SHOTS+n+'.png'});export const sleep=t=>new Promise(r=>setTimeout(r,t));
