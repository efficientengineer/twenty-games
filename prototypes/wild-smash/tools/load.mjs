// Pulls the rules script out of a game page so node can run it without graphics. GAME=four-bases picks another prototype.
import fs from 'fs';import path from 'path';import {fileURLToPath} from 'url';import {createRequire} from 'module';
export const HERE=path.dirname(fileURLToPath(import.meta.url));export const PAGE=path.join(HERE,'../../',process.env.GAME||'wild-smash','index.html');
if(!process.env.GAME&&!process.env.NOBUILD)await import('./build.mjs');
const F=globalThis.FinalizationRegistry;globalThis.FinalizationRegistry=undefined;export const RAPIER=createRequire(import.meta.url)('@dimforge/rapier3d-compat');globalThis.FinalizationRegistry=F;const w=console.warn;console.warn=()=>{};await RAPIER.init();console.warn=w;
const src=fs.readFileSync(process.env.SNAP||PAGE,'utf8').match(/\/\/ ===== GAME RULES[\s\S]*?END OF RULES =====/)[0];
export const g=new Function(src+'\n;return {wr,TUNE,VEH,WP,CARDS,SG:typeof SG==="undefined"?null:SG,TOWER,ENEMY,buildMap,createSim,V,len,sub,add,mul,qrot,qyaw,dxz,clamp,angDiff,DEG}')();
