# Wild ride: handoff

A copy of `../eight-bases` turned into a card game on wheels: Vampire Survivors picks in a physics and driving MOBA. Everything not named here (world, physics, portals, grapple, ice, networking, keepers, trains) works as in `../eight-bases/HANDOFF.md`. One page, `index.html`.

## What is different
- Eight players, eight bases, everyone for themselves. No owned squads, no vehicles or upgrades lying on the map.
- **Levels** (`LV`, `CARDS`): each level is one pick of three cards. 1 how you move, 2 what you drive, 3 what you shoot, 5 a special on G, the rest mixed. `ca` = card and rank, `ln` = level picks made, `pn` = all picks made, `au` = augments owed (rarity). `tok` what is owed, `S.offer` the cards shown, `take` the host's check. Order `pk`.
- **Weapons** (`WP`, `gunStats`): fired with the mouse from every vehicle. Rank 3 plus the matching kit card (`e`) evolves it.
- **Objectives** (`tally`): the one who did most picks from gold, the second from silver, everyone else from bronze. Control spots count seconds alone in the ring, keepers count damage. Camp and island only count for the bases next to them.
- **Raiders** (`PACKS`): neutral packs over the whole map, the steady XP. They grow with the clock.
- **Catch-up**: behind the average level gives faster XP, a fourth card and one reroll.
- **Vehicles**: health in `VEH`, recharge of Q after losing one in `QT`. Q carries damage over, so it is no free repair.
- **Portals are orbs**: only the centre counts. In from any side, out of the other one the same way; two on one spot turn you about (`pPair` makes a disc facing the viewer or the mover, so the old plane code still does the rest). They stand 9 m off a wall. A dive that comes out near the ground turns into speed along it (`pFling`).
- **Grapple punch** (`PUNCH`, `punchStep`): boost on the rope, or just after it, throws you where you look; held it keeps pushing. It has a wind-up, a strike that builds the speed up and a way home (`v.pw`, drawn by `fist()`, which also eases the camera); other players do not see the fist yet. The first thing you hit takes the speed as damage.
- Effects that work by themselves (trail, pulse, tesla, quake, rams) run in `autoStep`: every page plays them, only the page that controls the player deals the damage.

## Checks
`tools/smoke.mjs`, `tools/online.mjs`, `tools/rides.mjs N MIN` (vehicle balance: bot matches with the vehicles rotated over the seats).

## Known gaps
- Bots pick at random, never take portals or ice, and never use specials.
- Vehicle balance is measured with bots only.
- `tools/ttk.mjs`, `stakes.mjs` and `drives.mjs` still test Eight bases rules.
- Left over and unused: free spots (`S.lots`), bounties, holds, turncoat, squads.
