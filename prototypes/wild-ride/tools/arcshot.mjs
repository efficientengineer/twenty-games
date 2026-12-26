// Pictures of the arc gun: held on a car, too hot, loose, bots, touch. node arcshot.mjs [touch]
import {open,shot,sleep} from './page.mjs';const T=process.argv[2]==='touch',{b,p}=await open(T?'?low&touch':'?low',T?{viewport:{width:844,height:390},hasTouch:true,isMobile:true}:undefined),n=T?'arct':'arc';
await p.click('#solo');await sleep(1200);
await p.evaluate(()=>{const P=S.player,me=S.me,q=S.players[me];q.ca={arc:1,rifle:1,car:1,ice:1};q.gs=0;q.ln=99;q.pn=99;S.t=30;P.safe=0;document.getElementById('bbike').click();window.LO=setInterval(()=>{P.hp=100;const v=P.vehicle;if(v){v.hp=v.maxHp;const T=window.TG=window.TG&&S.vehicles.includes(window.TG)?window.TG:S.vehicles.find(q=>q.bot&&!q.remote);if(T&&S.vehicles.includes(T)){const s=S.aim;if(!s)return;const f=s.d,l=Math.hypot(f.x,f.z)||1;T.body.setTranslation({x:v.pos.x+f.x/l*DI+f.z/l*(window.SI||0),y:v.pos.y+1.2,z:v.pos.z+f.z/l*DI-f.x/l*(window.SI||0)},true);T.body.setLinvel({x:0,y:0,z:0},true);T.hp=T.maxHp}}},16);window.DI=18});
await p.waitForFunction('window.TG||S.vehicles.some(q=>q.bot)',null,{timeout:60000});
await sleep(500);console.log(await p.evaluate(()=>{const v=S.player.vehicle||(S.enter(S.mine()[0]),S.player.vehicle);window.TG=S.vehicles.find(q=>q.bot);TG.safe=0;for(const q of S.vehicles)q.safe=0;return[!!v,TG?.type,S.gunOf(S.me)]}));
await sleep(700);await shot(p,n+'0');
await p.evaluate(()=>{const o=S.input;let I=o;Object.defineProperty(S,'input',{get:()=>I,set:v=>{I={...v,fire:true}}});I={...I,fire:true};let F=true;Object.defineProperty(I,'fire',{get:()=>F,set(){}})});await sleep(700);await shot(p,n+'1');await sleep(1500);await shot(p,n+'2');console.log(await p.evaluate(()=>{const a=S.arc[S.me];return[a.r,a.h,a.k,a.off,S.t]}));
await p.evaluate(()=>{S.arc[S.me].h=.2;SI=4});await sleep(1300);await shot(p,n+'3');
await p.evaluate(()=>{S.arc[S.me].h=.97;SI=0});await sleep(900);await shot(p,n+'4');
await p.evaluate(()=>{S.arc[S.me].h=0;S.arc[S.me].oh=0;DI=48});await sleep(900);await shot(p,n+'5');
console.log(await p.evaluate(()=>[S.arcQ&&[S.arcQ.k,S.arcQ.no,S.arcQ.D],S.arc[S.me].e]),p.errs.filter(e=>!/ERR_FAILED/.test(e)).slice(0,4));await b.close();
