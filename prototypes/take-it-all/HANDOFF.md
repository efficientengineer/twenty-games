# Take it all: handoff

Work in progress on branch `proto/take-it-all`. Everything is in the repo; nothing is left in the old workspace.

## The three prototypes
| Folder | State |
|---|---|
| `outpost-defense` | Finished. One player, waves, shop. The owner tuned the driving here. https://claude.ai/artifact/HArsKYSxHL1AscRNXUpQjH |
| `four-bases` | Finished. 1v1v1v1 online or with bots, shop, units go to every rival at once. https://claude.ai/artifact/VpWibFjdF3Vqeto8Z7Rpbg |
| `take-it-all` | **Half built.** The rules run, the screens don't match them yet. Not online anywhere |

## What the owner asked for (24 December 2026)
"we need objectives like league of legends. we should aim for a ~20 minute match length, and we need things to do during it." Then: "perhaps we have an objective that awards you a turret, players fight over it and then it spawns on your base, whoever kills it. Same thing with units. Maybe we can do a version where we dont buy, rather everyone starts with 1 turret, 3 runners, and a big unit. Everything else is acquired with objectives -- vehicles, upgrades, everything".

Standing wishes from earlier: driving like GTA San Andreas (grippy, easy to turn, drift only on the handbrake, mild off-road penalty). Helicopter: W and S tilt, A and D roll, Q up, E down. Sound off by default and quiet. Buttons in a menu, not shortcuts. Esc must not be a game key. Fair for all four. Quick and rough first.

## Rules that work now
- Each player starts with one repeater, and squads of 3 runners and 1 brute. Every 38 s the same squad leaves for each rival still standing.
- One round a minute from 0:20 (`PLAN`): north and south, then east and west, then the middle. Paired places carry the same prize, so every player has one within reach.
- A prize sits on a keeper. The killing blow takes it (`award`). Turrets appear on your base, units join every squad, upgrades count for all units, vehicles land beside you with turrets on.
- Middle rounds: truck, brute, helicopter, a walker you take by standing there alone for 12 s, and the Titan at 14:20 and 20:20.
- Small crates on the trails, first there takes it. The player with the fewest prizes hits keepers 50% harder, and gets crates double.
- Taking a base gives a brute and a cannon. Bases crumble from 18:00.
- A free bike (`S.freeBike`) so nobody is stuck on foot. My addition.
- Bots ride for prizes and fight over them.

## To do, in order
1. **Screens.** The menu and top-left panel still show money, income and the shop, which no longer exist. Replace with: your squad, turrets, upgrades and vehicles, a "bring a free bike" button, an air strike button, and the timetable. Show live prizes and the next round with a countdown, on the panel, compass and map (`S.ob`, `PLAN`, `S.roundAt`).
2. **World.** Draw keepers and the Titan (no shape in `PARTS`, no colour for owner 4 in `OWN` and `CSTR`). Float the prize above each keeper with a tall light beam. Draw crates and walker progress. Handle the new sound events `horn` and `ping`.
3. **Wording.** "You take 400" in the message for a fallen base, the start screen, the page title and the search description.
4. **Snowballing.** One player tends to collect most prizes: 14 to 19 against 0 to 6 in five of six bot matches. Too much for a fair match.
5. **Length.** Six bot matches took 12:24, 13:03, 14:47, 15:45, 18:13 and 20:27. The aim is about 20.
6. **Online.** `S.pack` and `S.unpack` are rewritten for the new state but never run between two pages. The snapshot must stay under 4 KB. The page needs the `room` capability declared when it is made an artifact.
7. Remove the dead shop code once the owner has chosen this version over `four-bases`. Ask first.

## Tools
In `tools/`: run `npm install` and `npx playwright install chromium` once.
- `node match.mjs 6`: bot matches without graphics. Add `v` for a log of events.
- `GAME=outpost-defense node drives.mjs`: scripted drives. `fuzz.mjs`: random keys.
- `node smoke.mjs`: opens the page and saves a picture in `shots/`.
- `GAME=four-bases node online.mjs`: two pages over a fake network with delay and loss.

## Why it is shaped like this
Riot calls objective pacing the biggest lever on feel ([Swiftplay](https://leagueoflegends.com/en-us/news/dev/dev-a-swifter-swiftplay)) and added small objectives to fill lulls ([2024 season](https://www.leagueoflegends.com/en-us/news/dev/dev-cat-cults-rift-mechs-and-baron-s-revamp/)). Comebacks should be "achievable but difficult" and earned ([comeback post](https://www.leagueoflegends.com/en-us/news/dev/quick-gameplay-thoughts-2-25-comeback-mechanics/)). Free-for-alls suffer from ganging up, turtling and kingmaking ([three-player problem](https://www.skeletoncodemachine.com/p/three-player-problem)). The numbers are guesses.
