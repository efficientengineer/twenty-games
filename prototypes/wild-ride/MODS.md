# Vehicles, weapons and augments as mods

One file per vehicle or weapon in `mods/`. `node tools/build.mjs` puts them into `index.html` (every tool does it first by itself). Never edit between `MODS BEGIN` and `MODS END`. A change to the core is fine when a mod can't do without it: keep it small and general, and list it in your report.

```js
MOD('disc',{                                   // the name of the file
  veh:{},                                      // new entries for VEH (see bike, car, truck, heli in index.html)
  wp:{disc:{dmg:30,rate:2,range:90,bot:40,n:'Disc'}}, // new entries for WP. bot: the range bots use it at. est: real damage a second against dmg*pel*rate, for a weapon with its own `bot` (`tools/botlab.mjs` prints it as %): bots choose weapon, distance and fights by it. vs:[units, rivals]: the same split by target; it changes only what bots expect, never what the weapon does (that is dmg and rate) (`tools/calib.mjs` measures it). rad: blast radius
  cards:{disc:{t:'gun',n:'Disc launcher',d:'Bounces off walls',i:'arsenal'},
         split:{t:'wa',q:'disc',mt:1,n:'Splitter',d:'Splits in three on a hit',i:'emp'},   // wa: weapon augment, q: its weapon, mt: good against crowds
         drift1:{t:'va',q:'car',n:'Drifter',d:'...',i:'car'},                              // va: vehicle augment. no:['heli']: not with these cards
         sawrain:{t:'co',need:['heli','split'],n:'Saw rain',d:'...',i:'nova'}},            // co: comes by itself while all parts are held (vehicle, weapon, augment or any other card)
  sim(X){ const {S,GUN,DRV,AUG,V,...}=X; ...  // rules, no drawing. One call per match. Helpers V add sub mul dot len norm cross wr clamp lerp qrot are global; the rest is in XX in index.html
    GUN.disc={ fire({i,s,o,d,v}){},            // your own shot, on your page. s: gunStats, o: where from, d: where to. Leave out for a plain bullet weapon
               trig(s,g,held){return held},    // optional: when it fires (charge, release, burst). g is S.gun
               aid(s,o,d){return null},        // optional: aim shape while held: {k:'line',o,e,t,far,foe,r}, {k:'fan',o,L,T,foe} or null
               bot({i,p,v,W,T,s,o,D,far,d}){}  // bots shoot target T at s: do the same as fire, with a bot's aim. d: damage of this shot
             };
    DRV.hover=(v,inp)=>{ if(X.pre(v,inp))return; ... }  // 120 times a second. inp: f b l r jump(Space) shift(boost) e, 0 or 1. Set v.ground v.air v.fwd v.speed v.boost v.boosting v.thr v.rpm v.groundN v.drift v.wet as drive() does, keep trickLand, use v.d.mass
    AUG.split={ stat(i,s,n){},                 // changes the numbers of the weapon (wa: only its own; va and co: every weapon, check s.k)
                hit(i,s,k,o,p,D,d){}, burst(i,s,p,r){}, shot(i,s,o,d,v){},  // after a hit, an explosion, a shot
                tick(i,v,mine,at){},           // 60 times a second on every page. Deal damage only if mine
                land(i,v,air,speed){}, ram(i,v,k,o,speed){}, wreck(i,v,why){}, hurt(i,v,dmg,why){return dmg},
                kill(i,k,o,p){} };             // runs on the host only: use X.area or X.deal, or exec
    return { step(){}, drive(p,v){}, out(){return null}, in(seat,data){} } }, // step: every tick on every page. drive: after a bot chose its keys, change v.ai to dodge and the like. out: a short array other pages get in in() (under 200 characters), only while there is something to show
  view(Y){ return { model:{hover(g,d,tc){}}, // builds the vehicle into group g, tc: team colour. Y: B box, C cylinder, M material, THREE, scene, S, puff, tone, noise ...
      pose:{hover(v,m,dt,paused){}}, vfx:{hover(v,dt){}}, remote:{disc(i,o,d,W){}}, // remote: another player firing it, seen by you
      draw(dt){}, ev(e,p,vol){} } }           // draw: every frame. ev: your own events, sent in the rules with X.ev('name',{p,...})
})
```

Damage: `X.land1(i,s,k,o,p,D,dir)` for a hit from your weapon (it does crits, burning, repair, augments), `X.area(i,p,r,d)` for a blast, `X.foes(i,(k,o,x,z,r,air)=>{})` for everyone hostile to `i`, `X.foesNear(i,x,z,R,f)` for only those within R (much faster: use it whenever there's a reach, and still check the distance), `X.spotOf([k,o])` for where they are, `X.open(x,y,z,spot,1)` for a clear line. Bases (`k==='c'`) take no damage from weapons.
The world is a wrapped square: every difference in x or z goes through `wr()`.
Your page runs your own shots and vehicle and sends damage to the host; bots run on the host. Everything must work for both `i===S.me` and bots, and on a page that is not the host (`S.auth` false).

Speed: a phone runs all of this. Looking for targets within a reach: `X.foesNear(i,x,z,R,f)` instead of `X.foes(i,f)`, `X.unitsNear(x,z,R,e=>{})` instead of a loop over `S.enemies` (both can bring some from further away: check the distance). New units only through `S.spawn` or `S.mon`. `bake:1` beside `model` turns the plain boxes and tubes right in the group `g` into one drawing; parts that move must then be held by name (`g.saw=...`) or sit in a group of their own. Many equal things: one `InstancedMesh`. Measure with `tools/bench.mjs` and `tools/frame.mjs`, see PERF.md. A lit material with its own `onBeforeCompile` must end with `cheap(q)`, or it gets no shadow map.

## Rules for cards
- A weapon has a gap (crowds, range, armor, aircraft). Six augments per weapon; two of them, not more, close the gap. The others make it more of what it is or turn it into something else.
- An augment changes how you play, not only a number. A good one makes you do something new.
- One per weapon and one per vehicle, picked from two random ones. A gold objective offers a swap.
- Text on a card: one short line, as in League. No jargon, no numbers beyond one or two.
- Bots play by the same rules. If a bot can't use a card, teach it, or say so in the report.

## Signs
Every augment and combination needs a row in `SG` in `mods/signs.js`: `[color, part, state, big]`. Color says what it does: R harder, Y faster, B protects, G repairs, O fire and blasts, C lightning, P grips and cuts. The part sits on the vehicle, fills while `state` goes 0 to 1, shines above 1. `big`: shards circle the vehicle. The HUD pip, the sound, the bullet color and what other players see follow from it. A card that only does its work now and then calls `S.sig(i,'card',p)` at that moment and has a number for `state`: how long it stays lit. `node tools/signs.mjs` lists cards without a row and how often each is lit; `node tools/signshot.mjs` takes pictures (`CLOSE=1`: each vehicle). A combination also needs a row in `SGD`: what to do for it, in at most four words. `node tools/unlocks.mjs NAME WxH [touch]` shows the moment it comes together.

## Balance
`tools/arena.mjs`: see its first lines. Even is 12.5% wins and place 4.5. Read the +-: a difference under twice that is noise. Plain first (`aug=0`), then `aug=1`.

## Checks before a commit
`node tools/smoke.mjs` prints `[]`; a short node test of what you made; screenshots in the browser that you looked at (`tools/page.mjs`, `import {open,shot,sleep}`; `p.click('#solo')`, then `p.evaluate` with the global `S`, cards in `S.players[S.me].ca`); `node tools/online.mjs` ends with `[]`.
Code style: dense, short names, like the file. No unit tests, no error handling, few comments. Keep in-game text short. Esc and Ctrl are never game keys.

A weapon augment may also replace how the weapon works: `AUG.x={fire,trig,aid,bot}` with the same shapes as in `GUN`. `nb:1` on a card: bots never pick it. Hook `trick(i,v)`: a landed trick. `tools/dps.mjs weapon` shows what every augment of a weapon does in the player's hands. Examples of every kind: `mods/old.js`.

## Sound
`tone(from Hz, to Hz, seconds, volume, type, delay)` and `noise(seconds, from, to, volume, filter, q)`. Hear nothing? `node tools/sounds.mjs weapons` (or `vehicles`, `events`, `fight`, `loops`) plays the game into a file and measures it. Sound is off until someone turns it on, and quiet: aim at -30 to -34 lufs for your own weapon, 6 to 10 less for a rival's 40 m away, engines under -36, signals -40 to -50.
- A phone plays nothing under 300 Hz: the `phone` column must stay within 3 of `lufs`. A low `tone` brings an overtone along by itself.
- A weapon's shot is one entry in `GS`, called with `Y.gunS('name', volume)` for you and for rivals, so it is known by its sound. An engine is one line in `ENG`.
- Voices are capped (26, phones 18): the quietest goes. Repeats of one event within its `GAP` are not heard. No loops of your own unless they stop when the thing is gone (`loops` checks).

## Bonuses, blasts, fire (after the strict review)
- **Bonuses add up.** A weapon augment's `stat` is the weapon's shape and multiplies. What it does only now and then goes into `s.up` (1: +100% damage) or `s.fast` (rate). What vehicle augments and combinations do in `stat` is added up by `gunStats` by itself. Over +100% counts half. `s.pw` is the sum as a factor: extra damage on top of a hit counts from `D/s.pw`.
- **Every blast goes through `area(i,p,r,d,s)`**, which calls hook `burst(i,s,p,r,d)`. Pass the weapon's `s`, nothing for a vehicle's blast, `0` for a blast a card made out of another blast.
- **Fire: `X.lit(i,k,o,d,t,w)`**, never `S.burn.set`. The strongest damage and the longest time stay, `w` is the weapon that lit it.
- **`X.load(i)`**: the weapon in hand is ready at once. A weapon with its own store has `GUN.x.load(i)`.
- **Bots shoot with `shoot()`**, the same function as yours. No second copy of a weapon for bots.
- Within a second of having had over 70% health nothing takes a vehicle below 12% (`hurtVehicle`).
- Tools: `power.mjs` (every build against the plain weapon, none over x8), `botdps.mjs` (bot against player, one gun a run), `deaths.mjs` (healthy to gone within 1 s: must be 0), `net.mjs` (a guest's damage).
