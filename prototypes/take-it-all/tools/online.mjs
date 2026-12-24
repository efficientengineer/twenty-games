// Two pages over a fake network with delay and loss (LAT, LOSS). For take-it-all; four-bases has other buttons.
import {open,shot,sleep,LIB,PAGE} from './page.mjs';const LAT=+process.env.LAT||90,LOSS=+process.env.LOSS||.1;
const mock=`(()=>{const LAT=${LAT},LOSS=${LOSS};const bc=new BroadcastChannel('room'),id='p'+Math.random().toString(36).slice(2,10);let mine={},peers=new Map(),big=0,dirty=0,snap=[];const mk=(peer,presence,sameTab)=>Object.freeze({peer,presence,by:null,isMe:sameTab,sameTab,kind:'viewer',guest:false,updatedAt:Date.now()});
const rebuild=()=>{snap=[mk(id,mine,true),...[...peers.values()].filter(p=>Date.now()-p.at<4000).map(p=>p.o)]};
bc.onmessage=e=>setTimeout(()=>{const m=e.data;if(Math.random()<LOSS)return;peers.set(m.id,{at:Date.now(),o:mk(m.id,Object.freeze(m.p),false)});rebuild()},LAT*(.7+Math.random()*.6));
setInterval(()=>{if(window.OFFLINE)return;if(dirty||Math.random()<.05){dirty=0;bc.postMessage({id,p:JSON.parse(JSON.stringify(mine))})}rebuild()},33);
const room={presence:async p=>{const n={...mine};for(const k in p)p[k]===null?delete n[k]:n[k]=p[k];const l=JSON.stringify(n).length;if(l>4096){window.TOOBIG=(window.TOOBIG||0)+1;throw{code:'invalid_argument'}}window.BIG=Math.max(window.BIG||0,l);mine=n;dirty=1},peers:()=>snap,connected:()=>true,emit:async()=>{},on(){},onPeers(){}};window.claude={use:async n=>n==='room'?room:null}})()`;
const {b,p:A}=await open('?low&hook');const ctx=await b.newContext();
const prep=async p=>{await p.addInitScript(mock);await p.goto('http://game.test/?low');await p.waitForFunction('window.READY',null,{timeout:90000})};
await ctx.route('**/cdn.jsdelivr.net/npm/**',rt=>{const u=rt.request().url().replace(/.*\/npm\//,'').replace(/(@?[^@]+)@[\d.]+/,'$1');rt.fulfill({path:LIB+u,contentType:'text/javascript',headers:{'access-control-allow-origin':'*'}})});await ctx.route('**/fonts.g**',r=>r.abort());await ctx.route('http://game.test/**',rt=>rt.fulfill({path:PAGE,contentType:'text/html'}));
const errs=[];const P2=async()=>{const p=await ctx.newPage();p.on('pageerror',e=>errs.push('PE '+e.stack));p.on('console',m=>m.type()==='error'&&!/ERR_FAILED/.test(m.text())&&errs.push(m.text()));await p.setViewportSize({width:900,height:600});await prep(p);return p};
await A.close();const X=await P2(),Y=await P2();
await X.click('#online');await X.fill('#nick','Ann');await sleep(600);await Y.click('#online');await Y.fill('#nick','Ben');await sleep(1500);await shot(X,'o1');console.log(await X.evaluate(()=>[lst.innerText,lgo.textContent,lgo.disabled]),await Y.evaluate(()=>[lst.innerText,lgo.textContent]));
await X.click('#lgo');await sleep(4000);
const inf=p=>p.evaluate(()=>S?`seat${S.me} auth${S.auth} t${S.t.toFixed(1)} got${S.players.map(p=>p.got)} k${S.ob.k} live${S.ob.live.map(l=>l.s+l.pz+l.hp.toFixed(2))} w${S.ob.w.on}${S.ob.w.who}:${S.ob.w.p.toFixed(1)} crate${S.ob.crate.on} r${S.players.map(p=>p.r.join(''))} tr${S.players.map(p=>p.tr.join(''))} bot${S.players.map(p=>+p.bot)} n${S.players.map(p=>p.name)} u${S.players.map(p=>S.count(p.i))} hp${S.cores.map(c=>c.hp|0)} tw${S.towers.length} v${S.vehicles.map(v=>v.type+v.o+(v.remote?'r':'')+':'+v.pos.x.toFixed(0)+','+v.pos.z.toFixed(0))} pend${S.pend.length} size${window.BIG} toobig${window.TOOBIG||0}`:'none');
const both=async l=>{console.log(l,'\n  A',await inf(X),'\n  B',await inf(Y))};await both('start');
await Y.click('[data-a="bike"]');await sleep(1500);await both('B bike');
await Y.click('#resume').catch(()=>{});await sleep(500);
await Y.evaluate(()=>{S.enter(S.mine()[0])});await Y.keyboard.down('w');await sleep(6000);await Y.keyboard.up('w');await both('B drove');
// prizes: the host page awards, the other page gets the ride, the gun part and the turrets on it
await X.evaluate(()=>{for(const z of ['truck','rapid','attack','strike'])S.award(1,z)});await sleep(2500);await both('B truck');console.log('B gun',await Y.evaluate(()=>S.gun.rapid),'A sees mounts',await X.evaluate(()=>S.vehicles.filter(v=>v.type==='truck'&&v.remote).map(v=>v.mounts.map(m=>m.tower?.type))));
// B shoots a keeper dead and must get the prize
await X.evaluate(()=>{S.t=Math.max(S.t,21)});await sleep(1500);console.log('B sees',await Y.evaluate(()=>document.getElementById('live').innerText));await Y.evaluate(()=>{const l=S.ob.live[0];window.G=S.players[1].got;const e=S.enemies.find(e=>e.id===l.id);window.IV=setInterval(()=>S.enemies.includes(e)?S.hitEnemy(e,400,'boom','launcher'):clearInterval(IV),200)});await sleep(5000);console.log('B prizes before, after',await Y.evaluate(()=>[G,S.players[1].got]),'turrets',await Y.evaluate(()=>S.towers.filter(t=>t.o===1&&!t.vid).length));
// B hurts A's vehicle and A's player
await Y.evaluate(()=>{const v=S.vehicles.find(v=>v.remote&&v.o===0);S.strikeAt('v',v,40);S.strikeAt('p',0,30)});await sleep(1500);console.log('A bike hp',await X.evaluate(()=>S.vehicles.filter(v=>v.o===0).map(v=>v.hp)),'A hp',await X.evaluate(()=>S.player.hp));
await sleep(12000);await X.evaluate(()=>{const f=(o,t,n)=>{for(let i=0;i<n;i++)S.spawn(t,o)};for(let o=0;o<4;o++){f(o,'runner',18);f(o,'brute',8);for(let k=0;k<8;k++)S.award(o,'repeater')}});await sleep(3000);await both('full load');
const err=await Promise.all([X,Y].map(p=>p.evaluate(()=>S.enemies.slice(0,200).map(e=>[e.id,e.x,e.z]))));const m=new Map(err[0].map(e=>[e[0],e]));let s=0,n=0,mx=0;for(const e of err[1]){const q=m.get(e[0]);if(q){const d=Math.hypot(e[1]-q[1],e[2]-q[2]);s+=d;n++;mx=Math.max(mx,d)}}console.log('unit position gap avg',(s/n).toFixed(2),'max',mx.toFixed(2),'matched',n,'of',err[0].length);
await Y.keyboard.press('Tab');await sleep(400);await shot(Y,'o2');await shot(X,'o3');
// host leaves: B takes over
await X.close();await sleep(11000);console.log('after host left',await inf(Y));console.log(errs.slice(0,5));await b.close();
