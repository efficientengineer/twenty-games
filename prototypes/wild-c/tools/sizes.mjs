// The world seen from each size: node tools/sizes.mjs out-prefix [players]
import {createRequire} from 'module';const {chromium}=createRequire(import.meta.url)('playwright');const [,,out='build/z',np='1024']=process.argv;
const b=await chromium.launch({args:['--use-gl=angle','--use-angle=swiftshader','--enable-unsafe-swiftshader']}),p=await b.newPage({viewport:{width:1280,height:720}}),err=[];p.on('pageerror',e=>err.push(e.message));p.on('console',m=>{if(m.type()!=='log')err.push(m.text())});
await p.goto('file://'+process.cwd()+'/build/index.html?low');await p.waitForFunction('window.READY',{timeout:9000});await p.waitForTimeout(600);await p.screenshot({path:out+'-menu.png'});await p.evaluate(n=>X.start(n,0,1),+np);
await p.waitForTimeout(900);await p.screenshot({path:out+'-start.png'});const V=[[0,0,5,[[1,230,-90],[8,34,16],[300,5,2]]],[1,1,150,[[1,260,-90],[8,40,-22]]],[2,2,700,[[1,330,-110]]],[3,3,4000,[[2,480,-190]]]];
for(const [k,st,m,L] of V){await p.evaluate(([st,m,L])=>{X.auto_(1,5);X.size(0,st,m);X.auto_(1,1);const y=X.stat(10)/1000;for(const [i,d,s] of L)X.at(i,-Math.sin(y)*d+Math.cos(y)*s,-Math.cos(y)*d-Math.sin(y)*s);X.auto_(1,0)},[st,m,L]);await p.waitForTimeout(1300);await p.screenshot({path:out+'-'+k+'.png'});console.log(k,await p.evaluate(()=>[X.stat(0),X.stat(1),X.stat(2)]))}
console.log(err);await b.close();
