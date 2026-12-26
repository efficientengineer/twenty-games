// combinations: they come by themselves once you hold one part of each group. need: 'a|b' takes either
MOD('zcombo',{
  cards:{
    acrobat:{t:'co',need:['showoff|rocketb','trick|airst|recoil|rjump'],n:'Acrobat',d:'Half damage taken in the air. Landing sets off a blast',i:'bike'},
    ignite:{t:'co',need:['drift|topg|train|shockb|buzz','napalm|fball|dragon|after|pyre|blue'],n:'Hell on wheels',d:'At top speed everything near you burns',i:'flame'},
    broad:{t:'co',need:['gunner','semi|auto|spin|hard|tracer'],n:'Broadside',d:'Your rear gunner hits 70% harder and never stops',i:'turret'},
    airraid:{t:'co',need:['bay|diveb|gship','direct|barrage|bouncer|prox|flak|fball'],n:'Air raid',d:'Every blast of yours calls a second one',i:'strike'},
    siegem:{t:'co',need:['fort|gship|depot','far|rail|slug|direct|tracer'],n:'Siege mode',d:'Still for 1.5 s: shots go through everything, +50% damage',i:'siege'},
    driveb:{t:'co',need:['jink|escape|buzz|topg','saw|breach|backb|auto|driveby'],n:'Hit and run',d:'Racing past a rival makes your next shot hit three times as hard',i:'bolt'},
    thunder:{t:'co',need:['react|gust|wedge|plow|shockb','breach|flak|blastr|barrage|bouncer'],n:'Thunderclap',d:'Your blasts throw vehicles around',i:'nova'},
    keg:{t:'co',need:['napalm|pyre|dragon|fball','flak|blastr|barrage|bouncer|prox'],n:'Powder keg',d:'What burns explodes when you hit it with the other weapon',i:'mines'},
    draw:{t:'co',need:['far|rail|slug|direct|semi','saw|auto|backb|after|blue|recoil|breach'],n:'Quick draw',d:'After a swap your next shot does double damage',i:'crit'},
    pinball:{t:'co',need:['rico|hard','bouncer|semi|flak|blastr|spin'],n:'Pinball',d:'Bounces go twice as far and get stronger',i:'emp'},
    army:{t:'co',need:['gunner|bay|buzz|plow|gust|shockb','hard|blastr|napalm|pyre|barrage|bouncer|flak|rail|rico|dragon','spin|tracer|semi|saw|auto|direct|fball|blue|slug|airst|backb'],n:'One-man army',d:'25% faster reload. All your damage repairs you a little',i:'crown'}},
  sim({S,P,PL,R,AUG,foes,foesNear,spotOf,deal,area,heal,rideOf,atkOf,ev,exec,airOf,map,DT}){
    const H=(i,k)=>((PL[i].h??={})[k]??={t:0,n:0}),jolt=(i,o,x,z)=>{const c=['kn','v',o.id,+x.toFixed(1),+z.toFixed(1)];i===S.me?S.cmd(c):exec(i,c)};let deep=0;
    Object.assign(AUG,{
      acrobat:{hurt(i,v,d,why){if(!v.ground&&v.air>.2&&why!=='crash')return d*.5},land(i,v,air){if(air<.7)return;const r=8+Math.min(air,3)*2;ev('slam',{p:{...v.pos},r});area(i,v.pos,r,60*Math.min(air,2.5)*atkOf(i))}},
      ignite:{tick(i,v,mine,at){const h=H(i,'ign');if(!v||v.speed<17||S.t<h.t)return;h.t=S.t+.4;if(!mine)return;foesNear(i,at.x,at.z,13,(k,o,x,z,r,air)=>{if(k==='c')return;const s=spotOf([k,o]);if(s&&Math.hypot(wr(x-at.x),s.y-at.y,wr(z-at.z))<11+r){const id=k+(k==='p'?o:o.id)+'_'+i;S.burn.set(id,{i,k,o,t:S.t+4,d:22*atkOf(i)})}})}},
      broad:{},
      airraid:{burst(i,s,p,r){const h=H(i,'rai');if(S.t<h.t)return;h.t=S.t+.5;(h.q??=[]).push([S.t+.35,{x:p.x,y:p.y,z:p.z},r,s.dmg*.6])},tick(i,v,mine){const h=H(i,'rai');if(mine&&h.q?.length&&S.t>h.q[0][0]){const [,p,r,d]=h.q.shift();ev('boom',{p,r});area(i,p,r+1.5,d)}}},
      siegem:{tick(i,v){const h=H(i,'sie');h.n=v&&v.speed<4?h.n+DT:0},stat(i,s){if(H(i,'sie').n>1.5){s.dmg*=1.5;s.pierce=Math.max(s.pierce,5)}}},
      driveb:{tick(i,v,mine,at){const h=H(i,'dvb');if(!v||v.speed<15||S.t<h.t)return;for(const o of S.vehicles)if(o.o!==i&&o.driver&&dxz(o.pos,at)<13){h.t=S.t+5;h.on=S.t+4;return}},stat(i,s){if(H(i,'dvb').on>S.t)s.dmg*=s.rate>3?2:3},shot(i,s){const h=H(i,'dvb');if(h.on>S.t)h.on=Math.min(h.on,S.t+(s.rate>3?1:0))}},
      thunder:{burst(i,s,p,r){const h=H(i,'thu');if(S.t<h.t)return;h.t=S.t+.6;for(const o of S.vehicles){if(o.o===i||!o.driver)continue;const X=wr(o.pos.x-p.x),Z=wr(o.pos.z-p.z),l=Math.hypot(X,Z);if(l<r+5)jolt(i,o,X/(l||1)*15,Z/(l||1)*15)}}},
      keg:{hit(i,s,k,o,p,D){const id=k+(k==='p'?o:o.id)+'_'+i,b=S.burn.get(id),h=H(i,'keg');if(!b||S.t>b.t||s.k===h.w||S.t<h.t)return;h.t=S.t+.25;S.burn.delete(id);ev('boom',{p,r:5});area(i,p,7,70*atkOf(i))},stat(){}},
      draw:{stat(i,s){const p=PL[i];if(p.swT&&S.t-p.swT<3&&p.swU!==p.swT)s.dmg*=s.rate>3?1.7:2},shot(i,s){const p=PL[i];if(!p.swT||p.swU===p.swT)return;if(s.rate<=3||S.t-p.swT>1.5)p.swU=p.swT}},
      pinball:{},
      army:{stat(i,s){s.rate*=1.25},hit(i,s,k,o,p,D){heal(i,D*.06)}}});
    // the fire weapon itself doesn't set off its own flames
    const F=['flame'];AUG.keg.hit=(f=>(i,s,k,o,p,D)=>{if(F.includes(s.k)||s.a==='dragon')return;f(i,s,k,o,p,D)})(AUG.keg.hit)}
})
