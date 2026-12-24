# Four bases: rough multiplayer prototype, 1v1v1v1

**Play:** https://claude.ai/artifact/VpWibFjdF3Vqeto8Z7Rpbg (private until shared)

Grown from `prototypes/outpost-defense`, which stays as it was. The owner asked for something like Nexus Wars, competitive, one player against three.

## How it plays
- Four corner bases. Every building sends the same squad to all rivals still standing, at the same time (the owner found picking one rival unfair). When a rival falls, squads come faster for the ones left. Each base starts with two free repeaters. Each building raises your income by 5% of its price per 15 s. Upgrades, towers, vehicles and your gun do not.
- Runners shoot and can hit flyers, brutes crush runners and towers, flyers beat brutes, hunters go for vehicles and players. Giants cost 700 and send one to every rival. One free air strike per match.
- You drive, shoot and mount turrets as before, now against units, towers, vehicles, players and bases.
- The ring in the middle pays 60 extra. Taking a base pays 400. After 13 minutes every base crumbles, so a match ends by about 17.

## How online works
- The page's `room` feature, presence only: each page sends its whole state about 15 to 20 times a second, so a lost message costs nothing. Orders repeat until they are confirmed.
- Every page drives its own player and vehicles. One page (the first in the lobby) runs units, towers and money. If it leaves, the next player's page takes over. A bot replaces anyone who leaves, and late players take a bot's seat.
- Players must be signed in and have the page shared with them. A public game needs its own server: here a player could cheat by editing the page.

## Checked
- Two pages joined over a stand-in network with 90 ms of delay and 1 in 10 messages lost: lobby, buying, driving, mounting, damage to a rival's vehicle and player, and the first player leaving. A full map (139 units, 39 towers) used 2.4 of the 4 KB allowed. Units sat about 2 m apart between the two screens.
- Units sent, counted until the first base fell: exactly equal to each rival, for every owner.
- Six bot-only matches: 12 to 16 minutes, and every corner won at least once.
- The real room feature with real people is untested. So are three and four humans.

## Known problems
- A player who does nothing is overrun at about 4 minutes, when the early protection (bases take 30% damage) ends.
- Nobody has judged balance between unit types by playing. Most early fights end in a stalemate until giants arrive.
- Broken fences and trees are not shared between players.
- A base that has fallen leaves its player watching, with nothing to do.

## The question
Is driving among your own army fun, and is choosing which of your three fights to help a real choice?

## Research
[Nexus Wars 2021 guide](https://tl.net/forum/sc2-maps/569764-nexus-wars-2021-guide), [4v4 guide](https://tl.net/forum/sc2-maps/306535-nexus-wars-comprehensive-strategy-guide), [1v1 thread](https://tl.net/forum/sc2-maps/439501-1v1-nexus-wars-how-it-works-and-basic-strategy): buildings on timers, income grows with spending on units, upgrades and cannons pay nothing back, early leads snowball. [Direct Strike guide](https://us.forums.blizzard.com/en/sc2/t/direct-strike-standard-guide/1233): the middle pays. [AirMech](https://en.wikipedia.org/wiki/AirMech): the closest game. [Networked physics for web games](https://learn.microsoft.com/en-us/archive/msdn-magazine/2017/october/game-development-multiplayer-networked-physics-for-web-game-development): send state about 10 times a second and smooth it. All prices and strengths are my own guesses.
