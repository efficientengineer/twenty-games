# Eight bases: handoff

A separate experiment grown from `take-it-all` (which stays playable). It was "Twelve bases" on a round map; the owner asked for a world with no edges, like the FF7 overworld, and about 8 players. One file, `index.html`; the rules script has no drawing in it, so node can run bot matches.

## What the owner asked for
- No edges: the map wraps left to right and top to bottom. 8 players.
- At least twice as wide and deep as `take-it-all`. A web of links: 2 to 3 or more each, and a dead player's links pass on.
- Interesting objective zones; small mountains with a spiral road and the armored truck on top.
- Super jumps that follow the routes.
- Quick prototype: no reviewer agents yet. They play it and decide what to harden.

## How it works
- `wr(d)` turns any difference of two positions into the short way round. EVERY distance or direction between two things must go through it (`dxz` does). `SIZE` is 1440 m.
- Terrain, noise and road rasters use wrapped indexes, so the height meets itself at the seams.
- Physics ground and solid things reach 200 m past every side. `seam()` moves you, your vehicle and vehicles within 150 m of you across together, once you are 20 m past a side. Everything else is kept inside the square.
- Drawing: `present()` puts every object at its copy nearest the camera; instanced meshes, particles and skid marks do the same in the shader. Fog closes at 640 m, before the far side of the world would show twice.
- One map, drawn at two sizes (`drawMap`, `dome`): a muted globe with you in the middle that turns with the camera. The world has a fixed light and dark side, each a band whose borders follow paved main roads, so they slide past as you travel. Peaks, craters and islands are drawn as symbols. The owner turned down a pair of discs, a flat square, bright colours and a map that stands still.
- Squads pick targets like League of Legends minions (`SQUAD` in `unitStep`): whoever just hurt their player nearby, then enemy units, then enemy players and vehicles, then the base. Chases end after 3 s. The faster you move, the more their shots miss.
- `BEND` in the shaders lowers everything past 190 m by distance squared, a small planet look. Only the picture bends: rifle range is 170 m, so aim stays true.
- Layout: a 4 by 4 grid, bases and zones like the colours of a chess board. Every base sees the same thing: 4 links of 509 m (2 paved, 2 dirt), and 2 mountains, 1 crater and 1 island, each 360 m away. Camps sit halfway along paved roads.
- Two armored trains (`trainStep`, `railAt`, `S.cars`) run for ever, one on each paved loop through four bases. Their place follows from `S.t` alone, so nothing is sent for it. Shoot out both guns (`gunner` units, tied to a wagon by `to`), then be the only one on the roof for 8 s. F within 7 m climbs on. Bots count when they ride beside the vault. New cargo 110 s after a robbery. Trains crush units and people on the track.
- Hazards (`map.booms`, `map.spikes`, `hazardStep`), laid out the same for every base. Spikes follow the clock (4.2 s, up for the last 1.6), so nothing is sent; each page hurts its own rider, squads ignore them, bots wait. Red barrels: the war page decides, one bit each travels in `bm`; they hurt everyone near, light each other, and return after 45 s.
- The narrator is plain, like League of Legends: a few words, no advice ("Trains loading in 30 seconds", "Base under attack"). The owner found instructions too much.
- A vehicle you win seats you at once (`takeSeat`), except the truck for taking out a rival (`spoils`), which parks beside you, clear of any train (`byTrain`); the old one is left standing on the ground.
- Pings (`ping`, `spots`, `drawPing`): a message with `w` (a kind of place, `t` trains, `cr` crates, `w` walker, `b0`-`b7` a base) flashes its three nearest spots for 6 s on both maps, the compass and a marker on screen.
- Time to kill: `node tools/ttk.mjs` plays every duel and prints seconds. Targets: a starting squad kills a level 1 player in 2 to 3 s and a gun car in 4 to 5 s; the player starts to beat it around level 6 to 8 with rifle upgrades, however they move. In `ENEMY`, `war` keeps squad against squad as long as before, `foe` is the extra damage to players and vehicles. Ramming grows with level and costs the vehicle. Rerun the table after changing any health or damage.
- Nothing in a squad can be kited for free: the brute charges people and vehicles (`charge`: .55 s red warning, a straight dash that leads the target, a pause; sidestep by turning once it dashes), and a squad with no units to fight rushes whoever shot it (`rushT`). Each page shoves its own rider.
- Crates over the jumps go to any vehicle that touches them, helicopters included. Flak hits the ground too (`low`, 60%), best against groups and anything flying.
- Air control: in the air W and S flip, A and D spin, Space with A and D rolls, Shift boosts along the nose (`drive`); hands off settles it level. `trickLand` counts whole turns, `trickStep` pays XP half a second later if it is still on its wheels: flip or roll 16, spin 10, more for combos, x1.5 and full boost for a perfect landing (level and nose along the flight), half for repeating the last trick. The host caps it (`tk`). Bots pick a random trick off every super jump (`v.plan`), one in ten turns too far, and earn the same XP. Your own landed trick gets a big toast (`#toast`) and confetti. In the air the camera follows the flight, not the nose.
- Orange jumps (`wilds`, `k.wild`) lead from every base up its two mountains and into its crater. They point off centre at sloping ground, with a row of trees and one gap in the way. The mountain ones fall short of the top without about half a second of boost in the air. `k.vh`/`k.vy` set the arc, `k.soft` the landing speed limit. Bots don't use them yet.
- Bike wheelie: hold E to lift the front (46 degrees), let go to hop (up 9.5 m/s, costs 30% boost, needs a wheelie of .25 s). Hop tricks pay half and don't refill boost, so flat ground can't be farmed. Red barrels stand at the default landing spot of every crater jump.
- Most ramps are double (`k.two`): a twin (`k.rev`) faces the other way across an 11 m gap, with a shorter arc (26 along, 14 up). Island and mountain-top ramps are single. Crates hang only on the first side.
- Touch (`TOUCH`, `stick`, `#touch`; `?touch` forces it on a desktop): left thumb is an analog stick, right thumb looks, buttons send the same key events as the keyboard. The stick gives gas unless pulled back; in the air it flips and spins. Phones start at a lower resolution. Test with `open(q,dev)` in `tools/page.mjs`.
- Line of sight (`open`): bot rifles and vehicle guns need a clear line past hills, walls, trees and wagons; ranged units only past hills, and walk closer when it is blocked.
- Air strike (`S.callStrike`, `strikes`, `drawStrikes`): T readies it, the next shot sticks a marker to a unit, vehicle, player, base, wagon or the ground. After 2 s, 10 s of bombs in 17 m follow the marker about .35 s behind. Centre damage in total: 1400 base, 400 on foot, 1800 the rest. Order `k`: x, z, kind, id. Works on foot and on a bike.
- Squads start empty (`p.r` all 0). Units come from camps, the Titan (2 runners and a brute) and a fallen rival. Camp zones `k0` and `k1` split the eight camps so every base has one of each in reach, usually units against a vehicle or an item.
- Items (`S.ITEMS`, `p.inv`, keys 1 to 4, T is also 1): air strike, shock marker (14 m field for 7 s: rival units and engines stop, 50% more damage), mine strip (five mines behind you, 1100 to a walker, 450 to units, 280 to vehicles, 110 on foot, 2 strips each, 2 minutes), turncoat (up to 8 rival units in 16 m change sides, a walker only below half health). Mostly from crates. Orders `k` (last value is the item) and `mn`. Bots: `botItem`.
- Setups (`SETUPS`, `S.setup`, `S.su`): a match uses one of four fixed timetables, picked on the start screen (online: by whoever starts the match). Rounds land every minute from 0:20 and all crates every 75 s from 0:25, each kind the same for everyone. The panel beside the big map (`sched`) lists what comes next. Trains still reload 110 s after a robbery. `SETUP=0..3 node tools/match.mjs 1` tries one.
- A walker prize sends one walker to every rival base. Each wrecks a base at a third of the old speed (`siege:.5`), or matches end in 10 minutes.
- Dart rifle (`S.tagAim`, `S.callStrike`, `#scope`): strike, shock and turncoat are aimed through a scope, 430 m, wheel zooms. It locks on within about a degree. The picture bends down past 190 m, so `sight` bends the line too.
- What is said: rules send `msg` events; `big` ones go to the narrator (`say`, spoken only when the sound is on), the rest to the log at the top left that fades (`logLine`). `near()` is one thin line with a progress bar, only close to a prize.
- `relink()`: links pass through fallen bases to the living ones behind them.
- `PLAN` says what lands where each minute.
- Online: one message is 4 KB, so `packUnits` sends the units that waited longest, those near people first.

## Checks (in `tools/`, `npm i` first)
- `node match.mjs 8` bot matches, `node online.mjs` two pages on a fake network, `node smoke.mjs`.
