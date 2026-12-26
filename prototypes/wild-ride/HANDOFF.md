# Wild ride: handoff

A copy of `../eight-bases` turned into a card game on wheels: Vampire Survivors picks in a physics and driving MOBA. Everything not named here (world, physics, portals, grapple, ice, networking, keepers, trains) works as in `../eight-bases/HANDOFF.md`. One page, `index.html`; the newer weapons, vehicles, augments and combinations are in `mods/*.js` and put into it by `node tools/build.mjs` (never edit between `MODS BEGIN` and `MODS END`).

**Read next:** `MODS.md` (how to add a weapon, vehicle, card, combination; the rules for bonuses, blasts, fire, bots, signs, sound), `BALANCE.md` (every measured round and what isn't valid), `SHAPE.md` (danger and length of a match), `PERF.md` (what was made faster, what it costs now), `UNUSED.md` (what could be deleted).

7 vehicles (bike, car, truck, helicopter, hovercraft, ball, mech), 9 weapons (rifle, sniper, scattergun, flamethrower, launcher, saw disc, sticky bombs, missile pod, arc gun), 35 vehicle augments, 54 weapon augments, 15 combinations.

## What is different
- Eight players, eight bases, everyone for themselves. No owned squads, no vehicles or upgrades lying on the map.
- **Levels** (`LV`, `CARDS`): each level is one pick of three cards. 1 how you move, 2 what you drive, 3 what you shoot, 5 a special on the middle mouse button, the rest mixed. `ca` = card and rank, `ln` = level picks made, `pn` = all picks made, `au` = augments owed (rarity). `tok` what is owed, `S.offer` the cards shown, `take` the host's check. Order `pk`.
- **Weapons** (`WP`, `gunStats`): fired with the mouse from every vehicle. Everyone holds two (`gunsOf`, `p.gs` says which, X swaps, each keeps its reload). Rifle, flame and launcher: rank 3 plus the matching kit card (`e`) evolves them. Sniper and scattergun: ranks to 5 and one weapon augment each.
- **Augments** (cards `t:'wa'` weapon, `'va'` vehicle, `'co'` combination): one per weapon and vehicle, two on offer; a gold augment also offers to swap one. Bonuses add up in `gunStats`, over +100% counts half. Combinations come by themselves when you hold their parts.
- **Raiders** (`PACKS`): neutral packs over the whole map, the steady XP. They grow with the clock. `map.packs`: about 136 spots, one every 60 m or so beside every road and track, back 25 s after they fall.
- **Tunnels** (`map.tunnels`, `tubeOf`): one on every base's road to the crater, an XP crate inside every 45 s. The loops are gone; `rideEnd` is what is left of them, for the ice slide.
- **Catch-up**: behind the average level gives faster XP, a fourth card and one reroll.
- **Vehicles**: health in `VEH`, recharge of Q after losing one in `QT`. Q always brings a fresh one.
- **Portals are domes on a shaft** down to the ground (`pDep`), or whole orbs more than 7 m up: only the middle line counts. In from any side, out of the other one the same way; two on one spot turn you about (`pPair` makes a disc facing the viewer or the mover, so the old plane code still does the rest). They stand 9 m off a wall. A dive that comes out near the ground turns into speed along it (`pFling`).
- **Grapple punch** (`PUNCH`, `punchStep`, `S.strike`): left click while not zoomed, hold to charge (1 s is full), let go to be thrown where you look, with or without a rope. It has its own cooldown of 1.5 to 4 s by charge; while that runs the left button fires the gun, and a button held down keeps firing. The bar under the crosshair shows it. State in `v.pw`, drawn by `fist()`; other players do not see the fist yet.
- **Pick order** (`owed`): weapon at level 1 for free, then movement, vehicle, second weapon at level 4, augment for the first weapon at level 5, a special at 8, for the vehicle at 10, for the second weapon at 15, mixed in between. Weapon, movement and vehicle always show every option. `S.near` finds the combination one card short, bots follow the same hint.
- **What a hook takes** (`S.gAim`): only what is at the crosshair and in reach, the ground included; out of reach the click does nothing. Never add a fallback to a spot nobody looked at. `S.ease` widens it on touch screens. With the grapple the aim stays where the mouse put it in the air, on the rope and while charging; on the ground the camera comes back behind you after 4 s.
- **Hook lock-on**: `S.tagAim` with `all===2` forgives about 3 degrees off a helicopter, 1.6 off other vehicles; the Long cable card (`cable`) adds 0.6 and 40 m a rank.
- **Objectives** (`tally`) pay the moment they are done, and only those who had a part: most gold, second silver, others bronze. Keepers count damage, rings count seconds inside. A ring fills while anyone is in it, at half speed when shared; one that the next round replaces pays out first.
- **Troop cards** (`TROOP`, `troopStep`): runners, brutes, flyers and hunters walk every road from your base to the next living bases, each kind on its own clock. Ranks 2 and 4 send more, 3 and 5 sooner. Nobody gets XP for killing a player's troops or walkers. At most 290 units in all.
- **Bases** have no gun and repair nobody. Guns, rams and card effects do nothing to them: only specials (air strike, meteor, jet, a vehicle bomb), units and the missile of a kill do. **Missile of a kill** (`RAID`, `S.rq`, `cores[].sh`): taking out a driver yourself hits their base, half as strong for each time they went down in the last 90 s, and gives your base a shield (three at most) that stops one. A unit walks in, blows up and takes `ENEMY[type].siege` off, once.
- **Helicopter** (`fly`): W A S D are speeds as you look, pitch included (7 degrees either way counts as level, a dive levels out at 4 m), the nose follows `S.aim.yaw`, hands off stops it (`heliSpeed`, `heliGrip` in `TUNE`). A rope or a punch loosens it. The lean is only shown. Space is the air brake, there are no up and down keys: looking more than about 45 degrees down lands.
- **Bots move** with the hook or the ice (`botPick`). `botPunch`: at a rival or squad in front of them, or down a straight road; same damage as a player's. `botIce`: straight at a far goal, about 11 m up, down onto dry land; what a vehicle is laying is `IC(v)` (yours `S.myIce`, theirs `v.bi`). Blink is gone. Their fists are drawn for the host only.
- **Next ride** is always a fresh vehicle; swapping a damaged one costs the full wait.
- **Train hits** go through `trainRay` (bullets, grenades, darts, hook, bots' sight): the physics boxes only stop vehicles.
- **Grenades**: held trigger shows the way (`S.nadePath`, `drawNade`), let go throws. `nadeStep` is both the flight and the preview.
- **Aim aids** while the trigger is held (`S.aimAid`, `drawAid`): the space flame and pellets fill (`L`: where it meets the world, `T`: who is in it), a ball for the grenade, a beam with the distance for rifle and sniper. `boxes` are the hit boxes for both the shot and the aid.
- **No sudden death**: for a second after it last had over 70% health nothing takes a vehicle below 12% (`gdT` in `hurtVehicle`).
- **After your base falls** you follow a rival (`fallen`, `watchNext`).
- Nobody is thrown off a bike: it takes crash damage like a car.
- **Handbrake turn** (`v.spin` in `drive`): Space and a side without gas slides straight on and brings the nose round by 180 degrees as the speed goes. With gas, Space still drifts. The bike has grip 1.4; when it isn't drifting (`tight`) its turn follows the key and its lean follows the turn, so it can't wobble; hops under 0.2 s don't spin a vehicle.
- **Rifle** is a card like the other guns; without a pick you hold it at rank 1. Quick hands evolves it (60% faster).
- **Zoom**: R toggles it for every weapon (`mouse.z`), right click keeps the movement power. The sniper looks through a scope from the roof (`scoped`, `SFOV`), narrower with each rank of the Long scope card (`scope`). T turns a vehicle upright.
- **Top speeds** in m/s, plain and boosted: car 40/41, bike 34/36, helicopter 23/30 (10 back, 15 sideways), truck 24/27. The helicopter must stay below the bike.
- **Portal button**: a quick right click puts the orange portal where the mouse points, one held .2 s or more the blue one on release, with a preview while held (`mouseAim`: ground, roof, off a wall, or open air at full reach). Each moves alone. Left click while holding places the one that turns you back (`aim0`, `airAim`).
- **Aim shapes** are 3D: `glass` (bright at the edges), `hoop`, `solid`. The scattergun is a flat fan (`sp` wide, `sv` high). The left button while holding places the one that turns you back.
- **Bots** never go home to wait. They shoot what attacks their base, bring darts to a rival one after minute 7, else look for objectives and raiders. `gate()` steers them through the gaps in base walls (`map.gates`).
- Effects that work by themselves (trail, pulse, tesla, quake, rams) run in `autoStep`: every page plays them, only the page that controls the player deals the damage.

## Checks
Quick, after every change: `node tools/build.mjs`, `smoke.mjs` (prints `[]`), `online.mjs` (ends with `[]`, up to 2 minutes). Before a bigger step: `online3.mjs` (bad connection, handover, picks), `proof.mjs` (every card does what it says), `power.mjs` (no build over x8), `deaths.mjs`, `leak.mjs`, `soak.mjs on=aug`, `crash.mjs`, `hits.mjs`, `thumbs.mjs`, `rays.mjs`.
Balance: `arena.mjs run N OUT.jsonl seed= aug=1 fast=1 skill=2 half=1`, then `arena.mjs show FILES min=9999 fit=1`; `augbench.mjs WEAPON` and `vaugbench.mjs` see in minutes what win rates need hundreds of matches for. Never mix builds in one table. Fewer than about 100 full matches say nothing about 3%.
Looks: `look.mjs`, `unlocks.mjs`, `touchcards.mjs`, or a few lines of your own through `page.mjs`. Speed: `frame.mjs`, `mem.mjs`, `pace.mjs`, `pixels.mjs`.

## Known gaps
- Never measured on a real phone: frame rate, heat, battery (the Speed test in the pause menu shows them), loudness of the sounds.
- Online only tried with several pages in one browser, not on the real platform with several people.
- Balance is measured with bots only, at two levels of skill.
- The sniper wins about 25 to 29% for expert bots, whatever its fire rate (`BALANCE.md`, end). The last two numbers (car health 400, arc dmg 5.8) are not measured.
- For bots most vehicle augments are hardly felt (`balance/vaugbench.txt`); the next thing to work on.
- From about level 17 the new cards run out, hands are small percents and ranks again.
- Three drives of the physics test still go wrong: `node tools/soak.mjs one car aug 157` (stuck), `one hover aug 87` (spins), `one ball aug 166` (put back 80 m away in the middle of a landing).
- 16 ms script a picture on a slow phone isn't reached (about 21 to 26 at 4x), it falls to a steady 30 there. Less needs the rules in a worker.
- Left over and unused: see `UNUSED.md`.
