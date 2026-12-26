# Wild ride: handoff

A copy of `../eight-bases` turned into a card game on wheels: Vampire Survivors picks in a physics and driving MOBA. Everything not named here (world, physics, portals, grapple, ice, networking, keepers, trains) works as in `../eight-bases/HANDOFF.md`. One page, `index.html`.

## What is different
- Eight players, eight bases, everyone for themselves. No owned squads, no vehicles or upgrades lying on the map.
- **Levels** (`LV`, `CARDS`): each level is one pick of three cards. 1 how you move, 2 what you drive, 3 what you shoot, 5 a special on the middle mouse button, the rest mixed. `ca` = card and rank, `ln` = level picks made, `pn` = all picks made, `au` = augments owed (rarity). `tok` what is owed, `S.offer` the cards shown, `take` the host's check. Order `pk`.
- **Weapons** (`WP`, `gunStats`): fired with the mouse from every vehicle. Everyone holds two (`gunsOf`, `p.gs` says which, X swaps, each keeps its reload). Rifle, flame and launcher: rank 3 plus the matching kit card (`e`) evolves them. Sniper and scattergun: ranks to 5 and one weapon augment each.
- **Weapon augments** (cards `t:'wa'`, `q` = weapon, `mt` = good against crowds): numbers in `WA`, hits in `waHit`, bounces in `bounce`, shoves in `shove` and exec `kn` (relayed as `S.kn`), the kick in `kick`. One per weapon, two of six on offer. A gold augment also offers to swap one. Extra barrel, Chain shot and Volatile have `m:0`: out of the offers, kept for the other three weapons. Bots take the shortest-ranged weapon that reaches, and never pick Recoil.
- **Raiders** (`PACKS`): neutral packs over the whole map, the steady XP. They grow with the clock. `map.packs`: about 136 spots, one every 60 m or so beside every road and track, back 25 s after they fall.
- **Tunnels** (`map.tunnels`, `tubeOf`): one on every base's road to the crater, an XP crate inside every 45 s. The loops are gone; `rideEnd` is what is left of them, for the ice slide.
- **Catch-up**: behind the average level gives faster XP, a fourth card and one reroll.
- **Vehicles**: health in `VEH`, recharge of Q after losing one in `QT`. Q always brings a fresh one.
- **Portals are domes on a shaft** down to the ground (`pDep`), or whole orbs more than 7 m up: only the middle line counts. In from any side, out of the other one the same way; two on one spot turn you about (`pPair` makes a disc facing the viewer or the mover, so the old plane code still does the rest). They stand 9 m off a wall. A dive that comes out near the ground turns into speed along it (`pFling`).
- **Grapple punch** (`PUNCH`, `punchStep`, `S.strike`): left click while not zoomed, hold to charge (1 s is full), let go to be thrown where you look, with or without a rope. It has its own cooldown of 1.5 to 4 s by charge; while that runs the left button fires the gun, and a button held down keeps firing. The bar under the crosshair shows it. State in `v.pw`, drawn by `fist()`; other players do not see the fist yet.
- **Pick order** (`S.tok`): weapon at level 1 for free, then movement, vehicle, second weapon, augment for the first, special, augment for the second, mixed. A weapon without augments gives a mixed one (`owed`). Weapon, movement and vehicle always show every option.
- **What a hook takes** (`S.gAim`): only what is at the crosshair and in reach, the ground included; out of reach the click does nothing. Never add a fallback to a spot nobody looked at. `S.ease` widens it on touch screens. With the grapple the aim stays where the mouse put it in the air, on the rope and while charging; on the ground the camera comes back behind you after 4 s.
- **Hook lock-on**: `S.tagAim` with `all===2` forgives about 3 degrees off a helicopter, 1.6 off other vehicles; the Long cable card (`cable`) adds 0.6 and 40 m a rank.
- **Objectives** (`tally`) pay the moment they are done, and only those who had a part: most gold, second silver, others bronze. Keepers count damage, rings count seconds inside. A ring fills while anyone is in it, at half speed when shared; one that the next round replaces pays out first.
- **Troop cards** (`TROOP`, `troopStep`): runners, brutes, flyers and hunters walk every road from your base to the next living bases, each kind on its own clock. Ranks 2 and 4 send more, 3 and 5 sooner. Nobody gets XP for killing a player's troops or walkers. At most 290 units in all.
- **Bases** have no gun and repair nobody. Guns, rams and card effects do nothing to them: only specials (air strike, meteor, jet, a vehicle bomb) and units do. A unit walks in, blows up and takes `ENEMY[type].siege` off, once.
- **Helicopter** (`fly`): W A S D are speeds as you look, pitch included (7 degrees either way counts as level, a dive levels out at 4 m), the nose follows `S.aim.yaw`, hands off stops it (`heliSpeed`, `heliGrip` in `TUNE`). A rope or a punch loosens it. The lean is only shown. Space is the air brake, there are no up and down keys: looking more than about 45 degrees down lands.
- **Bots move** with the hook or the ice (`botPick`). `botPunch`: at a rival or squad in front of them, or down a straight road; same damage as a player's. `botIce`: straight at a far goal, about 11 m up, down onto dry land; what a vehicle is laying is `IC(v)` (yours `S.myIce`, theirs `v.bi`). Blink is gone. Their fists are drawn for the host only.
- **Next ride** is always a fresh vehicle; swapping a damaged one costs the full wait.
- **Train hits** go through `trainRay` (bullets, grenades, darts, hook, bots' sight): the physics boxes only stop vehicles.
- **Grenades**: held trigger shows the way (`S.nadePath`, `drawNade`), let go throws. `nadeStep` is both the flight and the preview.
- **Aim aids** while the trigger is held (`S.aimAid`, `drawAid`): the space flame and pellets fill (`L`: where it meets the world, `T`: who is in it), a ball for the grenade, a beam with the distance for rifle and sniper. `boxes` are the hit boxes for both the shot and the aid.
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
`tools/smoke.mjs`, `tools/online.mjs`, `tools/rides.mjs N MIN` (vehicle balance: bot matches with the vehicles rotated over the seats).

## Known gaps
- Bots pick at random, never take portals or ice, and never use specials.
- Vehicle balance is measured with bots only.
- `tools/ttk.mjs`, `stakes.mjs` and `drives.mjs` still test Eight bases rules.
- Left over and unused: free spots (`S.lots`), bounties, holds, turncoat, squads.
