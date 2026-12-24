# Take it all: handoff

Continued on branch `claude/funny-darwin-s34iqf`, which contains `proto/take-it-all`.

## The three prototypes
| Folder | State |
|---|---|
| `outpost-defense` | Finished. One player, waves, shop. The owner tuned the driving here. https://claude.ai/artifact/HArsKYSxHL1AscRNXUpQjH |
| `four-bases` | Finished. 1v1v1v1 online or with bots, shop, units go to every rival at once. https://claude.ai/artifact/VpWibFjdF3Vqeto8Z7Rpbg |
| `take-it-all` | Playable, alone or online. https://claude.ai/artifact/WyndvCHh3cX4DeFvrNFKzQ |

## What the owner asked for (24 December 2026)
"we need objectives like league of legends. we should aim for a ~20 minute match length, and we need things to do during it." Then: "perhaps we have an objective that awards you a turret, players fight over it and then it spawns on your base, whoever kills it. Same thing with units. Maybe we can do a version where we dont buy, rather everyone starts with 1 turret, 3 runners, and a big unit. Everything else is acquired with objectives -- vehicles, upgrades, everything".

Standing wishes from earlier: driving like GTA San Andreas (grippy, easy to turn, drift only on the handbrake, mild off-road penalty). Helicopter: W and S tilt, A and D roll, Q up, E down. Sound off by default and quiet. No menu: buttons on the main screen with a key each (changed after the first playtest). Esc must not be a game key. Fair for all four. Quick and rough first.

## Rules that work now
- Each player starts with a bike, and squads of 3 runners and 1 brute. Every 38 s the same squad leaves for each rival still standing.
- One round a minute from 0:20 (`PLAN`): north and south, then east and west, then the middle. Paired places carry the same prize, so every player has one within reach.
- A prize sits on a keeper. The killing blow takes it (`award`). Units join every squad, upgrades count for all units, vehicles land beside you with guns on (`PRIZE[..].v` and `.m`). There are no base turrets: the owner found them unrewarding, since bases are rarely attacked. Those prizes are now gun cars, an armed bike, a flak car and a siege truck.
- Levels 1 to 18 (`LV`), League's shape: 180 + 100 x level for the next one, its growth formula, 20% more XP per level a victim is above you beyond the first. Units, keepers, vehicles, players and bases give XP to whoever lands the kill; squad kills count only within 45 m of you. At 18: +136% attack, +170% health, for you and your vehicles, not your squads.
- Middle rounds: truck, brute, helicopter, a walker you take by standing there alone for 12 s, and the Titan at 14:20 and 20:20.
- Eight super jumps (`map.supers`), two near each base. Each speeds you up and launches every vehicle on the same arc through a hanging crate, with a soft landing. One crate per base side, back 75 s after it is taken, over that side's other jump. The rider's own page spots the grab and sends `cr`; helicopters can't take crates. Every prize beyond the first that you are behind the leader makes you hurt keepers 15% more, up to double. The player with the fewest gets crates double.
- Taking a base gives a brute and a truck. Bases have 8000 health and take 25% damage until 4:00, rising to full at 16:00, and crumble from 18:00.
- A free bike (`S.freeBike`) so nobody is stuck on foot. My addition.
- Bots ride for prizes and fight over them.

- Shop code deleted. After levels, four bot matches took 16:13 to 20:21; at 10 minutes most bots were level 7 to 10. A watchdog moves bots that circle a waypoint.
- The bike has a crosshair and shoots along `S.aim`.
## Done since the first handoff
- Screens, world and wording match the rules. `targets()` and `nextUp()` feed the panel, compass, map and light beams.
- Snowballing was mostly a bot bug: bots rolled into the quarry keeper and died, or stuck beside their own base. They now keep their distance and free themselves. At 10 minutes eight bot matches ranged from 0 to 9 prizes, most between 2 and 7. The winner still pulls away once bases fall, with 7 to 18 at the end.
- Length: eight bot matches took 16:57 to 20:57, first base out between 11:10 and 20:30.
- Online ran between two pages with a fake network: prizes, rides, gun parts and a host leaving all work. Largest snapshot seen about 3 KB of 4.
- The menu is gone at the owner's wish. On screen: Q brings a bike, T aims an air strike, P pauses (sound and help). The grenade launcher moved to G.

## To do
1. Play it. All balance numbers come from bots, not people. Not yet tried with real people online.

## Tools
In `tools/`: run `npm install` and `npx playwright install chromium` once.
- `node match.mjs 6`: bot matches without graphics, one per processor core. Add `v` for a log of events.
- `GAME=outpost-defense node drives.mjs`: scripted drives. `fuzz.mjs`: random keys.
- `node smoke.mjs`: opens the page and saves a picture in `shots/`.
- `node online.mjs`: two pages over a fake network with delay and loss.

## Why it is shaped like this
Riot calls objective pacing the biggest lever on feel ([Swiftplay](https://leagueoflegends.com/en-us/news/dev/dev-a-swifter-swiftplay)) and added small objectives to fill lulls ([2024 season](https://www.leagueoflegends.com/en-us/news/dev/dev-cat-cults-rift-mechs-and-baron-s-revamp/)). Comebacks should be "achievable but difficult" and earned ([comeback post](https://www.leagueoflegends.com/en-us/news/dev/quick-gameplay-thoughts-2-25-comeback-mechanics/)). Free-for-alls suffer from ganging up, turtling and kingmaking ([three-player problem](https://www.skeletoncodemachine.com/p/three-player-problem)). The numbers are guesses.
