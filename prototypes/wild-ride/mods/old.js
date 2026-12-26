// augments for the first weapons and vehicles
MOD('old',{
  cards:{
    spin:{t:'wa',q:'rifle',n:'Minigun',d:'Fires faster the longer you hold the trigger',i:'rapid'},
    tracer:{t:'wa',q:'rifle',n:'Zeroed in',d:'Each hit in a row on one rival does 5% more damage',i:'crit'},
    driveby:{t:'wa',q:'rifle',n:'Drive-by',d:'Up to 75% more damage the faster you go',i:'bolt'},
    adren:{t:'wa',q:'rifle',n:'Adrenaline',d:'Hits refill your boost and repair you',i:'heart'},
    hard:{t:'wa',q:'rifle',mt:1,n:'Hard light',d:'Bullets jump to two more rivals',i:'emp'},
    blastr:{t:'wa',q:'rifle',mt:1,n:'Explosive rounds',d:'Every bullet sets off a small blast',i:'nova'},
    fball:{t:'wa',q:'flame',n:'Fireball',d:'Throws fireballs up to 75 m. Double damage to what burns',i:'launcher'},
    blue:{t:'wa',q:'flame',n:'Blue flame',d:'A narrow flame that reaches twice as far',i:'pierce'},
    after:{t:'wa',q:'flame',nb:1,n:'Afterburner',d:'+30% damage. The flame pushes you the other way',i:'jet'},
    backb:{t:'wa',q:'flame',n:'Backburner',d:'Double damage from behind',i:'skull'},
    napalm:{t:'wa',q:'flame',mt:1,n:'Napalm',d:'The ground you spray keeps burning',i:'flame'},
    pyre:{t:'wa',q:'flame',mt:1,n:'Pyromaniac',d:'+12% damage for each burning rival, up to 8',i:'crown'},
    direct:{t:'wa',q:'launcher',n:'Rocket',d:'Flies fast and straight. +35% damage, smaller blast',i:'pierce'},
    airst:{t:'wa',q:'launcher',n:'Sky barrage',d:'In the air: fires three times as fast',i:'strike'},
    rjump:{t:'wa',q:'launcher',n:'Blast jump',d:'+25% damage. Your own blasts throw you up',i:'jet'},
    prox:{t:'wa',q:'launcher',n:'Proximity fuse',d:'Explodes near rivals, aircraft too. +65% damage',i:'flak'},
    bouncer:{t:'wa',q:'launcher',mt:1,n:'Bouncer',d:'Bounces twice and explodes each time',i:'mines'},
    barrage:{t:'wa',q:'launcher',mt:1,n:'Carpet',d:'Throws five grenades side by side',i:'arsenal'},
    showoff:{t:'va',q:'bike',n:'Show-off',d:'Land a trick: +60% damage for 8 s',i:'crown'},
    jink:{t:'va',q:'bike',n:'Hard to hit',d:'Going fast, shots do 40% less to you',i:'shield'},
    rocketb:{t:'va',q:'bike',n:'Rocket bike',d:'Boost in the air to fly where you point',i:'jet'},
    escape:{t:'va',q:'bike',n:'Escape artist',d:'Nearly dead: 3 s untouchable and full boost. Every 40 s',i:'heart'},
    buzz:{t:'va',q:'bike',mt:1,n:'Saw wheels',d:'Going fast cuts everything you pass',i:'siege'},
    drift:{t:'va',q:'car',n:'Drift king',d:'Drift, then straighten: a burst of speed, +60% damage',i:'car'},
    gunner:{t:'va',q:'car',mt:1,n:'Rear gunner',d:'Your other weapon fires by itself at half damage',i:'turret'},
    wedge:{t:'va',q:'car',n:'Wedge',d:'Rams do double damage and throw rivals away',i:'siege'},
    shockb:{t:'va',q:'car',mt:1,n:'Nitro blast',d:'Starting a boost sets off a blast around you',i:'nova'},
    topg:{t:'va',q:'car',n:'Top gear',d:'Stay fast: up to 30% more speed and 50% more damage',i:'bolt'},
    fort:{t:'va',q:'truck',n:'Fortress',d:'Standing still: +40% damage, 40% less damage taken',i:'armor'},
    plow:{t:'va',q:'truck',mt:1,n:'Bulldozer',d:'What you ram explodes',i:'brute'},
    react:{t:'va',q:'truck',mt:1,n:'Reactive armor',d:'After enough damage taken, a blast hits all around you',i:'shield'},
    depot:{t:'va',q:'truck',n:'Workshop',d:'Going slow repairs 3% of your health every second',i:'siege'},
    train:{t:'va',q:'truck',n:'Freight train',d:'Drive straight to go up to 55% faster',i:'truck'},
    bay:{t:'va',q:'heli',mt:1,n:'Bomb bay',d:'Drops bombs on what you fly over',i:'strike'},
    gship:{t:'va',q:'heli',n:'Gunship',d:'Hovering still: +50% damage, 30% more range',i:'turret'},
    gust:{t:'va',q:'heli',mt:1,n:'Downwash',d:'Flying low hurts and throws what is below you',i:'nova'},
    flares:{t:'va',q:'heli',n:'Flares',d:'Every 9 s one hit is blocked, and all others for 1.5 s',i:'flak'},
    diveb:{t:'va',q:'heli',n:'Dive bomber',d:'Double damage while you dive and just after',i:'pierce'}},
  sim({R,S,P,PL,AUG,ENEMY,each,foes,foesNear,spotOf,open,deal,area,heal,gunStats,gunsOf,gunOf,rideOf,atkOf,kick,lob,rand,DT,ev,exec,map,airOf,CARDS}){
    const H=(i,k)=>((PL[i].h??={})[k]??={t:0,n:0}),own=i=>i===S.me||PL[i].bot,near=(i,p,r,air)=>{let q=null,D=r;foesNear(i,p.x,p.z,r,(k,o,x,z,_,a)=>{if(k==='c'||a&&!air)return;const l=Math.hypot(wr(x-p.x),wr(z-p.z));if(l<D){const s=spotOf([k,o]);if(s){D=l;q=[k,o,s]}}});return q},
      jolt=(i,o,x,z)=>{const c=['kn','v',o.id,+x.toFixed(1),+z.toFixed(1)];i===S.me?S.cmd(c):exec(i,c)};
    Object.assign(AUG,{
      // rifle
      spin:{stat(i,s){const h=H(i,'spin'),n=clamp(h.n-Math.max(0,S.t-h.t-.35)*1.2,0,1);s.rate*=.75+1.15*n},shot(i,s){const h=H(i,'spin');h.n=clamp(h.n-Math.max(0,S.t-h.t-.35)*1.2,0,1)+.42/s.rate;h.t=S.t}},
      tracer:{hit(i,s,k,o,p,D){const h=H(i,'tr');if(h.o!==o||S.t-h.t>2.5){h.o=o;h.n=0}h.t=S.t;h.n=Math.min(h.n+1,20);if(h.n>1)deal(i,k,o,D*.05*h.n*(k==='e'?1:1),'gun')}},
      driveby:{stat(i,s){const v=rideOf(i);if(v)s.dmg*=1+.75*clamp((v.speed-6)/28,0,1)}},
      adren:{hit(i,s,k,o,p,D){const v=rideOf(i);heal(i,D*.12);if(v&&!v.remote)v.boost=Math.min(1,v.boost+.035)}},
      hard:{hit(i,s,k,o,p,D){const see=new Set([o]);let at=p;for(let n=R(i,'pinball')?5:2;n--;){let q=null,M=26;foesNear(i,at.x,at.z,26,(k,e,x,z)=>{if(k==='c'||see.has(e))return;const l=Math.hypot(wr(x-at.x),wr(z-at.z));if(l<M){const c=spotOf([k,e]);if(c&&open(at.x,at.y+.6,at.z,c,1)){M=l;q=[k,e,c]}}});if(!q)return;see.add(q[1]);ev('zap',{o:at,e:{x:q[2].x,y:q[2].y,z:q[2].z},t:i});deal(i,q[0],q[1],D*.6,'gun');at=q[2]}}},
      blastr:{stat(i,s){s.dmg*=.72},hit(i,s,k,o,p,D){ev('boom',{p,r:1.6});area(i,p,4.5,D*.65);each(i,'burst',s,p,4.5)}},
      // flamethrower
      fball:{stat(i,s){s.dmg*=4.3;s.rate*=.16;s.range=75;s.bot=48;s.rad=4;s.v0=70;s.lift=1;s.g=5},
        fire({s,o,d}){S.shots.push({...lob(o,d,s),dmg:s.dmg,r:s.rad,s,fb:1});ev('thump')},aid:()=>null,
        bot({i,W,T,s,d,D,p}){if(rand()<.35)return;const q={x:s.x,y:s.y,z:s.z};ev('boom',{p:q,r:W.rad*.7});area(i,q,W.rad,d*.8);AUG.fball.hit(i,W,T[0],T[1],q,d)},
        hit(i,s,k,o,p,D){if(!'evp'.includes(k))return;const id=k+(k==='p'?o:o.id)+'_'+i;if(S.burn.has(id))deal(i,k,o,D*.8);S.burn.set(id,{i,k,o,t:S.t+4,d:9*atkOf(i)})}},
      blue:{stat(i,s){s.range*=2.2;s.bot*=2.1;s.thin=.4;s.dmg*=1.1}},
      after:{stat(i,s){s.dmg*=1.3},shot(i,s,o,d,v){if(i===S.me&&v)kick(v,mul(d,.16))}},
      backb:{hit(i,s,k,o,p,D){const v=rideOf(i),a=v?v.pos:P.pos;let f;if(k==='v')f=qrot(o.q,V(0,0,-1));else if(k==='e'&&o.vx!=null&&Math.hypot(o.vx,o.vz)>.5)f=V(o.vx,0,o.vz);if(f&&f.x*wr(p.x-a.x)+f.z*wr(p.z-a.z)>.35*Math.hypot(f.x,f.z)*dxz(p,a)){deal(i,k,o,D);S.sig(i,'backb',p)}}},
      napalm:{shot(i,s,o,d){const h=H(i,'nap');if(S.t<h.t)return;h.t=S.t+.22;const r=s.range*(.45+rand()*.5),x=wr(o.x+d.x*r+rand()*3-1.5),z=wr(o.z+d.z*r+rand()*3-1.5),y=map.hfast(x,z);if(o.y-y<14)S.fire.push({x,y:y+.3,z,o:i,t:S.t+4,d:15*atkOf(i)})}},
      pyre:{stat(i,s){let n=0;for(const b of S.burn.values())if(b.i===i&&S.t<b.t)n++;s.dmg*=1+.12*Math.min(n,8)}},
      // launcher
      direct:{stat(i,s){s.v0=125;s.lift=0;s.g=0;s.rad=3.2;s.dmg*=1.35;s.bot=70;s.range=200}},
      airst:{stat(i,s){if(airOf(i)||rideOf(i)?.d.heli)s.rate*=rideOf(i)?.d.heli?1.35:3}},
      rjump:{stat(i,s){s.dmg*=1.25},burst(i,s,p,r){const v=rideOf(i);if(i!==S.me||!v)return;const X=wr(v.pos.x-p.x),Y=v.pos.y+1-p.y,Z=wr(v.pos.z-p.z),l=Math.hypot(X,Y,Z)||1;if(l<r+3)kick(v,mul(V(X/l*.7,-0+Math.max(.8,Y/l),Z/l*.7),-1.7*(1.2-l/(r+3)*.6)/v.d.shove))}},
      prox:{stat(i,s){s.prox=5;s.rad*=1.15;s.dmg*=1.3}},
      bouncer:{stat(i,s){s.bn=2;s.dmg*=.72},shot(i,s,o,d,v){},burst(i,s,p,r){if(!PL[i].bot||i===S.me)return;area(i,p,r,s.dmg*.35)}},
      barrage:{stat(i,s){s.shots=5;s.dmg*=.7;s.rate*=.75;s.bw=2.6}},
      // bike
      showoff:{trick(i){H(i,'sho').t=S.t+8},stat(i,s){if(H(i,'sho').t>S.t)s.dmg*=1.6}},
      jink:{hurt(i,v,d,why){if(v.speed>22&&why!=='crash')return d*.6}},
      rocketb:{tick(i,v,mine){if(!mine||!v||v.ground||v.ic||v.air<.12)return;const p=PL[i],go=p.bot?v.boost>.4&&v.vel.y<2:S.input.shift;if(!go||v.boost<=.02)return;v.boost-=DT*.55;const f=qrot(v.q,V(0,0,-1)),u=v.body.linvel();if(len(u)<46)v.body.setLinvel(add(u,V(f.x*20*DT,(f.y*20+15)*DT,f.z*20*DT)),true);v.boosting=true}},
      escape:{hurt(i,v,d){const h=H(i,'esc');if(S.t<h.u)return 0;if(v.hp-d<v.maxHp*.35&&S.t>h.t){h.t=S.t+40;h.u=S.t+3;v.boost=1;v.safe=S.t+3;ev('phoenix',{p:{...v.pos}});return 0}}},
      buzz:{tick(i,v,mine,at){const h=H(i,'buz');if(!v||v.speed<15||S.t<h.t)return;h.t=S.t+.3;if(mine)foesNear(i,at.x,at.z,7,(k,o,x,z,r,air)=>{if(air||k==='c')return;const s=spotOf([k,o]);if(s&&Math.hypot(wr(x-at.x),wr(z-at.z))<5+r&&Math.abs(s.y-at.y)<4){deal(i,k,o,(14+v.speed*.6)*atkOf(i)*(k==='e'?1:.7),'gun');ev('puff',{p:s})}})}},
      // car
      drift:{tick(i,v,mine){if(!mine||!v)return;const h=H(i,'dri');if(v.ground&&Math.abs(v.drift||0)>.22&&v.speed>9)h.n=Math.min(1.6,h.n+DT);else if(h.n>.5&&Math.abs(v.drift||0)<.12){if(v.ground){const f=qrot(v.q,V(0,0,-1)),u=v.body.linvel();if(len(u)<44)v.body.setLinvel(add(u,mul(f,7+7*h.n)),true);v.lastV=v.body.linvel();h.t=S.t+2.5+h.n*1.5;ev('hop',{p:{...v.pos}})}h.n=0}else h.n=Math.max(0,h.n-DT*2)},stat(i,s){if(H(i,'dri').t>S.t)s.dmg*=1.6}},
      gunner:{tick(i,v,mine,at){if(!v)return;const h=H(i,'gun');if(!mine||S.t<h.t)return;h.t=S.t+.5;const k=gunsOf(i).find(k=>k!==gunOf(i))||gunOf(i),s=gunStats(i,k),q=near(i,at,Math.max(24,Math.min(s.bot+6,70)),1);if(!q||!open(at.x,at.y+1.2,at.z,q[2],1))return;const BR=R(i,'broad')?1.7:1;ev('zap',{o:V(at.x,at.y+1.2,at.z),e:{x:q[2].x,y:q[2].y,z:q[2].z},t:i});const d=(s.dps||s.dmg*(s.pel>1?s.pel*.45:1)*s.rate)*.25*BR;if(s.rad)area(i,q[2],s.rad,d*.8);else deal(i,q[0],q[1],d*(q[0]==='e'?1:.75),'gun')}},
      wedge:{ram(i,v,k,o,sp){if(k==='v'){deal(i,k,o,sp*v.d.rmD*atkOf(i));const u=v.vel;jolt(i,o,u.x*.9,u.z*.9);ev('slam',{p:{...o.pos},r:6})}else deal(i,k,o,sp*v.d.ramD*atkOf(i))}},
      shockb:{tick(i,v,mine,at){const h=H(i,'sho2');if(!v)return;const b=v.boosting&&v.driver;if(b&&!h.b&&S.t>h.t){h.t=S.t+4;ev('pulse',{p:{...at},r:13,o:i});if(mine)area(i,at,13,85*atkOf(i))}h.b=b}},
      topg:{tick(i,v,mine){if(!v)return;const h=H(i,'top');h.n=clamp(h.n+(v.speed>20?DT/9:-DT/2),0,1);v.topK=1+.3*h.n},stat(i,s){s.dmg*=1+.5*H(i,'top').n}},
      // truck
      fort:{tick(i,v){if(!v)return;const h=H(i,'fort');h.n=clamp(h.n+(v.speed<3?DT:-DT*2),0,1)},stat(i,s){if(H(i,'fort').n>.6)s.dmg*=1.4},hurt(i,v,d){if(H(i,'fort').n>.6)return d*.6}},
      plow:{ram(i,v,k,o,sp){const h=H(i,'plo');if(S.t<h.t)return;h.t=S.t+.35;const s=spotOf([k,o]);if(s){ev('boom',{p:{x:s.x,y:s.y,z:s.z},r:6});area(i,s,7,(30+sp*2.2)*atkOf(i))}}},
      react:{hurt(i,v,d){const h=H(i,'rea');h.n+=Math.min(d,200)},tick(i,v,mine,at){const h=H(i,'rea');if(!mine||!v||h.n<130||S.t<h.t)return;h.t=S.t+1.2;h.n=0;ev('pulse',{p:{...at},r:14,o:i});area(i,at,14,70*atkOf(i))}},
      depot:{tick(i,v,mine){if(mine&&v&&v.speed<7)heal(i,v.maxHp*.03*DT)}},
      train:{tick(i,v){if(!v)return;const h=H(i,'tra');h.n=clamp(h.n+(v.speed>12&&Math.abs(v.steer||0)<.5?DT/7:-DT/1.5),0,1);v.topK=1+.55*h.n}},
      // helicopter
      bay:{tick(i,v,mine,at){const h=H(i,'bay');if(!mine||!v||S.t<h.t)return;let q=null,D=9;foesNear(i,at.x,at.z,12,(k,o,x,z,r,air)=>{if(air||k==='c')return;const l=Math.hypot(wr(x-at.x),wr(z-at.z))-r;if(l<D){const s=spotOf([k,o]);if(s&&s.y<at.y-3&&open(at.x,at.y-1.5,at.z,s,1)){D=l;q=s}}});if(!q)return;h.t=S.t+1.3;const p={x:q.x,y:q.y,z:q.z};ev('zap',{o:{...at},e:p,t:i,big:1});ev('boom',{p,r:7});area(i,p,8,95*atkOf(i))}},
      gship:{tick(i,v){if(!v)return;const h=H(i,'gsh');h.n=clamp(h.n+(v.speed<5&&!v.ground?DT:-DT*2),0,1)},stat(i,s){if(H(i,'gsh').n>.5){s.dmg*=1.5;s.range*=1.3;s.bot*=1.2}}},
      gust:{tick(i,v,mine,at){const h=H(i,'gus');if(!v||v.alt==null||v.alt>16||v.alt<2||S.t<h.t)return;h.t=S.t+.5;if(mine)foesNear(i,at.x,at.z,14,(k,o,x,z,r,air)=>{if(air||k==='c')return;const X=wr(x-at.x),Z=wr(z-at.z),l=Math.hypot(X,Z);if(l>12+r)return;deal(i,k,o,22*atkOf(i)*(k==='e'?1:.6));if(k==='v')jolt(i,o,X/(l||1)*7,Z/(l||1)*7)})}},
      flares:{hurt(i,v,d,why){if(why==='crash')return;const h=H(i,'fla');if(S.t<h.u)return 0;if(S.t>h.t&&d>8){h.t=S.t+9;h.u=S.t+1.5;ev('flares',{p:{...v.pos}});return 0}}},
      diveb:{tick(i,v){if(v&&v.vel.y<-5&&!v.ground)H(i,'div').t=S.t+1.2},stat(i,s){if(H(i,'div').t>S.t)s.dmg*=2}}});
    // bots start a boost next to rivals when the shock wave is ready
    const HOLD=['fort','gship','siegem','battery','whiteh'];
    return{drive(p,v){const i=p.i,a=v.ai;
      // a bot with a card that wants it still stops for a few seconds when it has a target and isn't under fire
      if(p.T&&!v.ic&&HOLD.some(k=>R(i,k)&&(CARDS[k].t!=='va'||CARDS[k].q===v.type)&&(CARDS[k].t!=='wa'||CARDS[k].q===gunOf(i)))){const h=H(i,'still'),q=spotOf(p.T),near=q&&Math.hypot(wr(q.x-v.pos.x),wr(q.z-v.pos.z))<gunStats(i).bot,hot=S.t-(v.dmgT??-9)<.6&&!R(i,'fort')&&!R(i,'gship');if(S.t>h.t&&near&&!hot&&(v.ground||v.d.heli)){h.t=S.t+7+rand()*3;h.u=S.t+4}if(S.t<h.u&&near&&!hot){a.f=a.l=a.r=a.shift=a.jump=0;a.b=!v.d.heli&&v.fwd>1?1:0;a.stuck=0;a.tl=a.tr=0}}
      // and one that likes to show off flips when there is time for it
      if(R(i,'showoff')&&v.type==='bike'&&!v.ground&&!v.ic&&v.air>.15&&!v.plan&&S.t>H(i,'flip').t){H(i,'flip').t=S.t+2;const y=v.pos.y-Math.max(0,map.hfast(v.pos.x+v.vel.x,v.pos.z+v.vel.z))-1,u=v.vel.y,g=13,T=(u+Math.sqrt(Math.max(0,u*u+2*g*Math.max(0,y))))/g;if(T>1.5){v.tw=null;v.plan={i:0,d:rand()<.5?1:-1,to:2*Math.PI-1.2}}}
      if(v.type!=='car'||!R(p.i,'shockb')||v.boost<.15||S.t<H(p.i,'sho2').t)return;let n=0;foesNear(p.i,v.pos.x,v.pos.z,12,(k,o,x,z,r,air)=>{if(!air&&k!=='c'&&Math.hypot(wr(x-v.pos.x),wr(z-v.pos.z))<11+r)n=1});if(n){v.ai.f=1;v.ai.b=0;v.ai.shift=1}}}
  },
  view({puff,V,S,tone,distVol}){return{ev(e,p,vol){if(e.k!=='flares')return;for(let i=0;i<26;i++){const a=i*.9;puff(p,V(Math.cos(a)*11,3+i%5,Math.sin(a)*11),i%2?'#ffe08a':'#ff7a2a',.7,1.4,{grav:7})}tone(1400,500,.2,.2*vol)}}}
})
