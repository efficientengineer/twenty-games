# Wild ride: handoff

A copy of `../eight-bases` turned into a card game on wheels: Vampire Survivors picks in a physics and driving MOBA. Everything not named here (world, physics, portals, grapple, ice, networking, keepers, trains) works as in `../eight-bases/HANDOFF.md`. One page, `index.html`.

## What is different
- Eight players, eight bases, everyone for themselves. No owned squads, no vehicles or upgrades lying on the map.
- **Levels** (`LV`, `CARDS`): each level is one pick of three cards. 1 how you move, 2 what you drive, 3 what you shoot, 5 a special on G, the rest mixed. `ca` = card and rank, `ln` = level picks made, `pn` = all picks made, `au` = augments owed (rarity). `tok` what is owed, `S.offer` the cards shown, `take` the host's check. Order `pk`.
- **Weapons** (`WP`, `gunStats`): fired with the mouse from every vehicle. Rank 3 plus the matching kit card (`e`) evolves it.
- **Raiders** (`PACKS`): neutral packs over the whole map, the steady XP. They grow with the clock.
- **Catch-up**: behind the average level gives faster XP, a fourth card and one reroll.
- **Vehicles**: health in `VEH`, recharge of Q after losing one in `QT`. Q carries damage over, so it is no free repair.
- **Portals are orbs**: only the centre counts. In from any side, out of the other one the same way; two on one spot turn you about (`pPair` makes a disc facing the viewer or the mover, so the old plane code still does the rest). They stand 9 m off a wall. A dive that comes out near the ground turns into speed along it (`pFling`).
- **Grapple punch** (`PUNCH`, `punchStep`, `S.strike`): right click hooks and charges (1 s is full, limited by the boost bar), letting go lets go of the rope and throws you where you look. Speed, cost and damage follow the charge. State in `v.pw`, drawn by `fist()`, which also eases the camera; other players do not see the fist yet.
- **Pick order** (`S.tok`): weapon at level 1 for free, then movement, vehicle, mixed, special, mixed. Weapon, movement and vehicle always show every option.
- **What a hook takes** (`S.gAim`): only what is at the crosshair and in reach, the ground included; out of reach the click does nothing. Never add a fallback to a spot nobody looked at. `S.ease` widens it on touch screens. With the grapple the aim stays where the mouse put it in the air, on the rope and while charging; on the ground the camera comes back behind you after 4 s.
- **Hook lock-on**: `S.tagAim` with `all===2` forgives about 3 degrees off a helicopter, 1.6 off other vehicles; the Long cable card (`cable`) adds 0.6 and 40 m a rank.
- **Objectives** (`tally`) pay the moment they are done, and only those who had a part: most gold, second silver, others bronze. Keepers count damage, rings count seconds inside. A ring fills while anyone is in it, at half speed when shared; one that the next round replaces pays out first.
- **Troop cards** (`TROOP`, `troopStep`): runners, brutes, flyers and hunters walk every road from your base to the next living bases, each kind on its own clock. Ranks 2 and 4 send more, 3 and 5 sooner. Nobody gets XP for killing a player's troops or walkers. At most 290 units in all.
- **Base guns** look from above their own roof: from inside it they were blind within 20 m. Eight bases still has that.
- Effects that work by themselves (trail, pulse, tesla, quake, rams) run in `autoStep`: every page plays them, only the page that controls the player deals the damage.

## Checks
`tools/smoke.mjs`, `tools/online.mjs`, `tools/rides.mjs N MIN` (vehicle balance: bot matches with the vehicles rotated over the seats).

## Known gaps
- Bots pick at random, never take portals or ice, and never use specials.
- Vehicle balance is measured with bots only.
- `tools/ttk.mjs`, `stakes.mjs` and `drives.mjs` still test Eight bases rules.
- Left over and unused: free spots (`S.lots`), bounties, holds, turncoat, squads.
