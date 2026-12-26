# No longer used

Lines are those of index.html in the commit that adds this file. Nothing was deleted. How it was found: which functions never ran in ten solo matches and two online ones in the page (desktop, phone, online: `COV=FILE node tools/evening.mjs`), then for each a search for any way left to reach it.

## index.html
- **Free vehicle spots (lots): `lotStep`, `takeLot`, `S.nearLot`, `drawLots`, command `lo`, `lo` in the snapshot, badges on the map** (lines 2114, 2115, 2116, 2118, 2277, 2553, 3632): `S.lots=[]` and nothing ever adds to it; `lotStep` has no caller. Every match still sends `lo:[]`.
- **Jetpack: `jet`, `jetHits`, `qlean`, `FUSE`, `botJet`, `VEH.jet`, its model, its hint `HOW.jet`, all `v.d.jet` checks** (lines 123, 1702, 1703, 1714, 2591, 2849): `p.jet` is read but never set, and only `botJet` makes one. `jetBlast` and the event `jboom` stay: check vehicle bombs first.
- **Bounty and carried prizes: `S.hold`, `S.star`, `S.HOLD`, HUD line in `near`, map marks** (lines 2146, 3250, 3235): `S.hold` never gets an entry, `S.star` is only ever -1.
- **Dropped item bags: `S.loot`, `takeBag`, `atBag`, command `lt`, its part of the snapshot, bots looking for bags** (lines 2156, 2157, 2275): nothing adds to `S.loot`.
- **Turncoat: `turnable`, `turn`, item 3 in `ITEMS`, its branch in `S.callStrike`, `placing.i===3` in the page, prize model** (lines 2504, 2506, 2303): no card gives item `turn`, and `award` hands out no items.
- **Prizes other than `xp` and `aug`: units, gun parts, vehicles, arsenal, banner, walker, siege, spoils** (lines 2059): `award` only knows `xp`; `SETUPS` only `aug`, `titan`, `xp`. The names of specials, `turret`, `flak` and the grapple, ice and portal entries ARE used (icons, roof gun).
- **Owned squads: `p.r`, `p.ti`, `p.wave`, `p.gl`, `p.aw`, `p.an`, `S.strength`, their HUD row and place in the snapshot** (lines 2081, 2086): they never change after the start (all 0, `wave` 12): only the snapshot writes them, and copies the same values.
- **Counters `S.ST` (bounties, items, prizes stolen)** (lines 2148): only `kills` and `revenge` still count; read only by tools/stakes.mjs and the report.
- **Cards Extra barrel, Chain shot, Volatile (`multi`, `chain`, `boom`)** (lines 1149): `m:0`: never offered. Their code (`s.shots`, the jump in `proc`, `S.bq` after a kill) can not start. `S.bq` itself is used by `iboom`.
- **`case'fit'`, `case'bite'`, `case'ping'` in `handle`** (lines 2970, 2988, 2989): no `ev('fit')`, `ev('bite')`, `ev('ping')` anywhere.
- **Events `exit`, `died`, `step` are sent** (lines 1749, 1863, 1888): no case for them: getting out, dying and landing on foot make no sound. Either drop them or give them one.
- **Icon `spoils`** (lines 3330): only for the unused prize.
- **Copies on `S` that nobody reads: BOMB, EACH, FIRST, FUSE, KB, REARM, ROPE, SETUPS, cdOf, discTurn, iceBase, iceBreak, iceFind, inField, land1, loc, mon, mvOf, pGo, pRay, rayGround, rideEnd, strength, trainRay, unitsNear, unpark** (lines one per name): the only `.name` in the page and the tools is the line that sets it. The functions themselves are used under their short names.
- **Element `lvb`** (lines 91): no script or style names it (only a wrapper: harmless).

## mods
Nothing found. 9 augment hooks never ran in the test, only because nobody drew that card; all have a card and an offer.

## tools
- `stakes.mjs`: tests bounties, bags and carried prizes of Eight bases, which are gone here. Runs, but measures nothing.
- `ttk.mjs`: starts from "a starting squad", which this game has not.
- `rides.mjs`: the four old vehicles only, replaced by `arena.mjs` and `fit.mjs`.
- `match.mjs`: replaced by `arena.mjs`; its report also counts the gone things. Still the only caller of `S.report` outside the page.
- `fuzz.mjs` and `drives.mjs`: bike, car, truck and helicopter only. Both still run; `fuzz` needs `drives`.
- `online.mjs`: the steps "B truck" and "B gun" award prizes that `award` ignores, so they check nothing.

## Not unused, though it looks so
The runaway crate (first at 3:30), the Titan and its walkers, `takeCrate`, `tunePanel` (key left of 1), `window.STEP`, styles `.p1` to `.p6` (built from a number).
