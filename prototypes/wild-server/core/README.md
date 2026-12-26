# The whole game in C

The rules of `../../wild-ride/index.html` (between `// ===== GAME RULES` and `END OF RULES =====`) and `../../wild-ride/mods/*.js`, for a server that runs a match for everyone and for a phone that hosts one. The JS stays as it is; it is the reference: same numbers, same behaviour, unless this file says otherwise.

| file | what |
|---|---|
| base.h | types and maths of our own (no libc, no math.h: native and wasm must give the same bits) |
| gen.h, map.bin | tables and map out of the game: `node ../gen.mjs`. VD vehicles, WD weapons, UD units, CD cards, TN_ tuning. Never typed in again elsewhere |
| map.c | ground, rays, balls against still things |
| match.c | the step, orders, cards, damage |
| phys.c | bodies, wheels, helicopter, crashes, wrecks, on foot |
| guns.c guns.h | weapons, their augments, combinations |
| rides.c rides.h | ball, hover, mech, vehicle augments, cards that work by themselves |
| move.c move.h | rope and punch, portals, ice |
| darts.c darts.h | specials, mines, turrets |
| war.c war.h | units, packs, objectives, crates, train, spikes, barrels, keepers |
| bots.c bots.h | bots: the same orders as people (`In`), nothing else |
| net.c net.h | packets, and the player's own machine |
| stub.c | weak stand-ins for everything in game.h, so a file builds alone |

## What is different from the JS
- **One truth.** No pages that each own something: the server runs everyone, a person and a bot are the same to every rule. `S.me`, `S.auth`, `v.remote`, `S.cmd`, `exec`, `queueHit`, pack and unpack fall away. `P.vehicle`, `S.input`, `S.aim`, `S.gun` become `m->p[i]`'s.
- **A person's own machine guesses ahead** with the same code (`m->pred`, only player `m->me`): `p_step` runs again from the last state the server sent. So what moves or arms a player must depend only on the match, that player and its `In`. With `pred` set nothing is hurt, born or told: `hurt`, `area`, `ev`, `spawn` return at once by themselves; guard anything else.
- **Times are moments** (`x->untilT=m->t+3`), never count downs, and nothing is written each step that did not really change. What stays the same costs no bytes on the wire.
- **Things others must see** (shots, ice, portals, ropes, mines, strikes, crates ...) lie in arrays of structs that start with `Obj ob`. `ob.on`, `ob.o` whose, `touch(x)` when something happens that the last state and the clock don't tell. In between everybody moves them with the same code. Keep them small, no pointers anywhere in Match (it is copied as bytes), indexes and `Tgt` instead.
- **Aim**: `m->p[i].aim` {o,d}, made from `In` by `setAim`. A bot's shots spread as the JS bot's do.
- No allocation, no recursion without a limit, no static that changes (thousands of matches in threads), no float function from libc, no `double`. Everything `rnd(m)`.
- Squads think every 4th step, far ones every 8th.

## Speed
A match has 1/60 s and should take a tenth of a millisecond at most, all in. Look things up by `NEARU` and `foes(...R...)`, never all units. No rays that nobody needs, long checks a few times a second, spread over players or things by `(m->n+i)%k`.

## Measured (one 2.1 GHz server core)
| | JS game | C core |
|---|---|---|
| a step of a match with 8 bots | 1.6-1.9 ms | 0.05-0.07 ms, 0.054 ms as WebAssembly in node |
| packets for 8 people, per step | | 0.010-0.012 ms |
| matches a core, rules and packets, side by side | about 9 | about 265 with 4 matches in memory on a busy machine |
| 100 matches, 800 people over real UDP, 2% lost | | 56% of a core, sending and receiving included |
| memory a match | about 48 MB | 0.28 MB, and 0.05 MB for each person |
| data to a person | about 60 KB/s | 28 kbit/s averaged over 16 moments of 4 matches, 4.5 of it headers of UDP and IP |

## Tools
**Rails.** A unit marching undisturbed goes from point to point of its road, `off` beside it, at an even speed, and is there at step `tend`. The page runs the same `railNext`, so such a unit costs no thinking and no bytes until something disturbs it (`inWay`, a target, a hit). `offRail` before anything moves it by hand. What pages draw is kept once per match (`Trk`), checked once when the unit thinks (`tell`); each link only compares versions.

`build.sh` makes everything. `build/bench match|hash|full|net`, `build/server run|load MATCHES THREADS SEC PORT LOSS%`, `node wasmtest.mjs` (must give the same hash as `bench hash`), `node page.mjs` the test page. `bn.sh`, `bd.sh`: one bench quickly, or with sanitizers.

## Style
Dense, short names, like the rest. A comment says why, in plain words. No tests, no error handling, no layers.
