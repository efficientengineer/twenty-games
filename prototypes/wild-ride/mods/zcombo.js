// combinations: they come by themselves once you hold one part of each group. need: 'a|b' takes either
MOD('zcombo',{
  cards:{
    acrobat:{t:'co',need:['showoff|rocketb|hang|piled|superb|sprung|kanga','trick|airst|recoil|rjump|skyh'],n:'Acrobat',d:'In the air you take half damage. Landing sets off a blast',i:'bike'},
    ignite:{t:'co',need:['drift|topg|train|shockb|buzz|spind|sidew|magma','napalm|fball|dragon|after|pyre|blue|whiteh'],n:'Hell on wheels',d:'Going fast sets everything near you on fire',i:'flame'},
    broad:{t:'co',need:['gunner|gship','semi|auto|spin|hard|tracer|fork|wolf|juggle|hair|barrage|blastr|laser'],n:'Broadside',d:'Your gunner does 70% more damage. No gunner? You get one',i:'turret'},
    airraid:{t:'co',need:['bay|diveb|gship','direct|barrage|bouncer|prox|flak|fball|wolf|tnt|hair|domino'],n:'Air raid',d:'Twice a second, a blast is followed by a second one',i:'strike'},
    siegem:{t:'co',need:['fort|gship|depot|press|brace|highgr','far|rail|slug|direct|tracer|battery|whiteh|javelin|field|fence'],n:'Siege mode',d:'Still for 1.5 s: +50% damage. Shots also hit what is behind',i:'siege'},
    driveb:{t:'co',need:['jink|escape|buzz|topg|ghosts|sidew|spind','saw|breach|backb|auto|driveby|bite|orbit|juggle|weight|batter'],n:'Hit and run',d:'Race past a rival: your next shot does up to 150% more damage',i:'bolt'},
    thunder:{t:'co',need:['react|gust|wedge|plow|shockb|press|layer|superb|piled|magma|kanga|sprung','domino|fence|flak|blastr|barrage|bouncer|tnt|melt|sleeper'],n:'Thunderclap',d:'Your blasts throw vehicles around',i:'nova'},
    keg:{t:'co',need:['napalm|pyre|dragon|fball|whiteh','flak|blastr|barrage|bouncer|prox|tnt|sleeper|wolf|javelin|domino|field'],n:'Powder keg',d:'Hit what burns with the other weapon: it explodes',i:'mines'},
    draw:{t:'co',need:['far|rail|slug|direct|semi|javelin|guided','saw|auto|backb|after|blue|recoil|breach|bite|orbit|siphon|batter|hair'],n:'Quick draw',d:'Swap weapons: your next shot does 50% more damage',i:'crit'},
    pinball:{t:'co',need:['rico|hard|superb','bouncer|semi|flak|blastr|spin|juggle|tnt|fork'],n:'Pinball',d:'Bounces go further and hit more rivals',i:'emp'},
    storm:{t:'co',need:['fork|hard|rico|lockdn|siphon','wolf|laser|guided|juggle|tracer|spin|semi|halt'],n:'Thunderstorm',d:'Every 10 hits call lightning. Fast weapons need 20',i:'emp'},
    above:{t:'co',need:['hang|trick|skyh|sprung|kanga|showoff|rocketb','airst|rjump|flak|prox|direct|javelin'],n:'Death from above',d:'In the air you fire 60% faster',i:'heli'},
    wrecker:{t:'co',need:['scrap|superb|wedge|plow|piled|thick|react|train|brace','batter|weight|bite|orbit|saw|breach|auto|halt|melt|recoil'],n:'Wrecking crew',d:'Ramming repairs you and reloads your weapon',i:'siege'},
    ghostr:{t:'co',need:['ghosts|escape|jink|flares|hang|diveb|highgr|sprung','field|weight|sleeper|guided|laser|aircool|far|trick|driveby|adren'],n:'Ghost rider',d:'Not hit for 4 s: +60% damage',i:'skull'},
    army:{t:'co',need:['gunner|bay|buzz|plow|gust|shockb|layer|scrap|superb|press|magma|kanga|brace','field|domino|fence|hard|blastr|napalm|pyre|barrage|bouncer|flak|rail|rico|dragon|laser|wolf|fork|melt|halt|tnt','spin|tracer|semi|saw|auto|direct|fball|blue|slug|airst|backb|javelin|battery|skyh|siphon|aircool|bite|juggle|orbit|hair|batter|weight'],n:'One-man army',d:'Reloads 25% faster. Your damage repairs you a little',i:'crown'}},
  sim({S,P,PL,R,AUG,open,foes,foesNear,spotOf,deal,area,heal,lit,load,rideOf,atkOf,ev,exec,airOf,map,DT}){
    const H=(i,k)=>((PL[i].h??={})[k]??={t:0,n:0}),jolt=(i,o,x,z)=>{const c=['kn','v',o.id,+x.toFixed(1),+z.toFixed(1)];i===S.me?S.cmd(c):exec(i,c)};let deep=0;
    Object.assign(AUG,{
      acrobat:{hurt(i,v,d,why){if(!v.ground&&v.air>.2&&why!=='crash')return d*.5},land(i,v,air){if(air<.7)return;const r=8+Math.min(air,3)*2;ev('slam',{p:{...v.pos},r});area(i,v.pos,r,60*Math.min(air,2.5)*atkOf(i))}},
      ignite:{tick(i,v,mine,at){const h=H(i,'ign');if(!v||v.speed<17||S.t<h.t)return;h.t=S.t+.4;if(!mine)return;foesNear(i,at.x,at.z,13,(k,o,x,z,r,air)=>{if(k==='c')return;const s=spotOf([k,o]);if(s&&Math.hypot(wr(x-at.x),s.y-at.y,wr(z-at.z))<11+r)lit(i,k,o,22*atkOf(i),4)})}},
      broad:{tick(i,v,mine,at){if(!R(i,'gunner'))AUG.gunner.tick(i,v,mine,at)}},
      airraid:{burst(i,s,p,r,d){const h=H(i,'rai');if(S.t<h.t)return;h.t=S.t+.5;(h.q??=[]).push([S.t+.35,{x:p.x,y:p.y,z:p.z},r,d*.6])},tick(i,v,mine){const h=H(i,'rai');if(mine&&h.q?.length&&S.t>h.q[0][0]){const [,p,r,d]=h.q.shift();ev('boom',{p,r});area(i,p,r+1.5,d,0)}}},
      siegem:{tick(i,v){const h=H(i,'sie');h.n=v&&v.speed<4?h.n+DT:0},stat(i,s){if(H(i,'sie').n>1.5)s.dmg*=1.5},hit(i,s,k,o,p,D){const h=H(i,'sie'),v=rideOf(i);if(h.n<1.5||!v||s.pierce||S.t<h.t)return;h.t=S.t+.05;const a=v.pos,d=norm(V(wr(p.x-a.x),p.y-a.y,wr(p.z-a.z)));foesNear(i,p.x+d.x*20,p.z+d.z*20,22,(q,e,x,z,r)=>{if(q==='c'||e===o)return;const c=spotOf([q,e]);if(!c||!open(p.x,p.y+.4,p.z,c,1))return;const w=V(wr(c.x-p.x),c.y-p.y,wr(c.z-p.z)),l=dot(w,d);if(l>.5&&l<40&&len(sub(w,mul(d,l)))<r+1.2)deal(i,q,e,D*.7,'gun')})}},
      driveb:{tick(i,v,mine,at){const h=H(i,'dvb');if(!v||v.speed<15||S.t<h.t)return;for(const o of S.vehicles)if(o.o!==i&&o.driver&&dxz(o.pos,at)<13){h.t=S.t+5;h.on=S.t+4;return}},stat(i,s){if(H(i,'dvb').on>S.t)s.dmg*=s.rate>3?2:3},shot(i,s){const h=H(i,'dvb');if(h.on>S.t)h.on=Math.min(h.on,S.t+(s.rate>3?1:0))}},
      thunder:{burst(i,s,p,r){const h=H(i,'thu');if(S.t<h.t)return;h.t=S.t+.6;for(const o of S.vehicles){if(o.o===i||!o.driver)continue;const X=wr(o.pos.x-p.x),Z=wr(o.pos.z-p.z),l=Math.hypot(X,Z);if(l<r+5)jolt(i,o,X/(l||1)*15,Z/(l||1)*15)}}},
      keg:{hit(i,s,k,o,p,D){const id=k+(k==='p'?o:o.id)+'_'+i,b=S.burn.get(id),h=H(i,'keg');if(!b||S.t>b.t||!b.w||s.k===b.w||S.t<h.t)return;h.t=S.t+1;S.burn.delete(id);ev('boom',{p,r:5});area(i,p,7,70*atkOf(i))},stat(){}},
      draw:{stat(i,s){const p=PL[i];if(p.swT&&S.t-p.swT<3&&p.swU!==p.swT)s.dmg*=s.rate>3?1.35:1.5},shot(i,s){const p=PL[i];if(!p.swT||p.swU===p.swT)return;if(s.rate<=3||S.t-p.swT>1.5)p.swU=p.swT}},
      pinball:{},
      storm:{hit(i,s,k,o,p,D){const h=H(i,'sto');h.n+=s.rate>5?.5:1;if(h.n<10||S.t<h.t)return;h.n=0;h.t=S.t+.4;ev('zap',{o:{x:p.x+2,y:p.y+40,z:p.z},e:p,t:i,big:1});ev('boom',{p,r:4});area(i,p,7,120*atkOf(i))}},
      above:{stat(i,s){if(airOf(i))s.rate*=1.6}},
      wrecker:{ram(i,v){const h=H(i,'wre');if(S.t<h.t)return;h.t=S.t+1.5;heal(i,v.maxHp*.05);load(i)}},
      ghostr:{hurt(i){H(i,'gho').t=S.t},stat(i,s){if(S.t-H(i,'gho').t>4)s.dmg*=1.6}},
      army:{stat(i,s){s.rate*=1.25},hit(i,s,k,o,p,D){heal(i,D*.06)}}});}
})
