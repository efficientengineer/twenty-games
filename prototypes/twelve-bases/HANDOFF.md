# Twelve bases: handoff

A separate experiment grown from `take-it-all` (which stays playable). One file, `index.html`; the rules script has no drawing in it, so node can run bot matches.

## What the owner asked for
- A map at least twice as wide and deep, up to 12 players.
- A web of links: everyone has 2 to 3 links, and when a player dies the links extend to the dead player's links.
- More interesting objective zones. Small mountains with a spiral road and the armored truck on top.
- Super jumps that follow the routes, never into an edge or corner.
- Chosen as a quick prototype: no reviewer agents yet. They play it and decide what to harden.

## How it works
- `buildMap`: 1440 m, round. Outer ring of six bases (0 to 5, radius 600), inner ring (6 to 11, radius 300), spokes between: every base has exactly 3 links. The two rings are not the same distance apart, so inner bases are attacked sooner and have more health (`BASEIN`).
- `relink()`: links pass through fallen bases to the living ones behind them, the nearest 3, always both ways.
- `route()`, `S.lane`, `S.pathTo`: shortest way over the road graph (`map.nav`), for squads and bots.
- Zones (`map.sites`): 3 mountains (`m`), 3 craters (`c`), 12 camps you hold alone for 8 s (`k`), the island (`x`). `PLAN` says what lands where each minute.
- Jumps: each base has two on its roads. The ramp is on the straight line from the base, the road swings around it, and you land back beside the road. The causeway ones fly over the water onto the island. Two more leave each mountain top.
- Screen: the corner map follows you; Tab or M shows the whole web, your links in white.
- Online: one presence message is 4 KB, so `packUnits` sends the units that waited longest, those near people first; vehicles are 21 bytes each. Seats hold a short hash of the peer label.

## Checks (in `tools/`, `npm i` first)
- `node match.mjs 8` bot matches, `node online.mjs` two pages on a fake network, `node smoke.mjs`.
