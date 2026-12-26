# The shape of a match

`node tools/shape.mjs run 24 out.jsonl` (whole bot matches), `new 16 out.jsonl` (first five minutes of a scripted newcomer), `show out.jsonl`.

## How others raise the pressure (search summaries only)
- [Risk of Rain 2](https://riskofrain2.wiki.gg/wiki/Difficulty): one number grows with the minutes played and sets the level of every monster. Closest to what is here. Different: ours starts at half and only changes how hard raiders hit.
- [Brotato](https://brotato.wiki.fextralife.com/Enemies): health and damage of each enemy grow by a fixed step a wave.
- [Fortnite](https://gamertagmythras.com/blog/fortnite/fortnite-storm-phases-guide): the storm takes 1% of your health a second at first, 10% in late phases. Here sudden death does that to the bases from minute 18.
- [League of Legends](https://www.leagueoflegends.com/en-us/news/game-updates/patch-25-09-notes/): bounties pay those behind and cannot hurt them. Here being behind already gives faster XP, a fourth card and more damage to keepers.
- [Tetris 99](https://en.wikipedia.org/wiki/Tetris_99): each knockout raises how much you send to others, up to double, and lines you clear cancel what is coming at you (the cancelling is from memory, not checked). The model for the missile and the shield. Different: our missile goes to whoever you took out, and nothing piles up over the match.
- [League of Legends turrets](https://blogoflegends.com/2018/11/19/patch-8-23-breakdown-turret-changes): they start out tougher and lost that at 14:00 (2018 rule; reported as changed in 2026). Here bases soften from 2:30 to 9:00.
- [Fortnite](https://dexerto.com/fortnite/how-to-spectate-in-fortnite-2911488): once out you watch whoever took you out, then whoever takes them out, and can switch. [Fall Guys](https://www.gamepressure.com/fall-guys-ultimate-knockout/elimination-can-i-leave-earlier/z3d7a7): you may leave at once or watch. Both copied here. [Apex Solos](https://ggrecon.com/guides/apex-legends-respawn-tokens-solos-season-21): one second life in the first four rounds; not copied.
- Nothing useful was found on Vampire Survivors' spawn curve or on minion growth.

## Rules
- Raiders hit at 50% until 1:30, 85% at 6:00, then 3 points more every minute up to 115% at 16:00 (`heat()`). The Brute's charge follows it. A pack leaves a still car with 370 health at least 2.6 s at minutes 9, 14 and 18; with the first version of the curve it was 1.2 s at minute 18.
- A rival who hit you in the 6 s before raiders finish you gets the kill (`tookBy()`).
- Taking out a driver yourself sends a missile to their base (`RAID`), half as strong for each time they went down in the last 90 s, and gives your base a shield, three at most. Each shield stops one such missile.
- Bases soften from 2:30 to 9:00 (`siege()`), before from 6:00 to 17:00.
- After your base falls you follow a rival: first whoever did it. Next player, Play again, Leave.

Tried and dropped: three hunters marching on the victim's base instead of the missile. About 3% of them arrived. A missile without the shield: seven rivals share what you send, so good players hardly gained from it.

## Before and after
24 full bot matches each. After: the frozen build 0b3173a. Before: 26203e2 with the raider rule off for normal bots, b8afcf1 for mixed skill. Between them the shared branch also changed augments and bots, so not every difference comes from these rules.

| | normal before | normal after | mixed before | mixed after |
|---|---|---|---|---|
| bases fall (min) | 18.3 19.2 19.5 19.8 20.0 20.2 20.4 | 11.9 13.6 15.3 16.6 18.0 18.8 19.6 | 19.5 20.0 20.3 20.5 20.6 20.7 20.9 | 12.3 13.8 15.2 16.6 17.9 18.9 19.7 |
| length (min) | 20.4 | 19.6 | 20.9 | 19.7 |
| rides a match taken by rivals, raiders | 132, 145 | 123, 98 | 143, 183 | 126, 98 |
| the same by the last hit alone | 132, 145 | 108, 113 | 143, 183 | 110, 114 |
| bases lose to sudden death (% of one base; all: 800) | 316 | 107 | 555 | 128 |
| last two bases apart (s) | 10 | 36 | 8 | 44 |
| highest level at half time wins (chance 3) | 3 | 8 | 2 | 8 |
| healthiest base at half time wins (chance 3) | 5 | 15 | 5 | 13 |
| lowest level at half time wins | 3 | 1 | 3 | 1 |

Mixed skill, four expert and four sloppy bots:

| | before | after |
|---|---|---|
| experts win | 18 of 24 (75%) | 22 of 24 (92%) |
| mean place, experts and sloppy | 4.29, 4.71 | 3.67, 5.33 |
| gap in place, with its error | 0.42 +- 0.34 | 1.67 +- 0.30 |
| level at 5, 10, 15 min, experts | 13.4, 21.4, 27.5 | 12.9, 20.7, 27.0 |
| level at 5, 10, 15 min, sloppy | 12.0, 19.7, 26.3 | 11.8, 19.3, 25.1 |
| kills at 5, 10, 15 min, experts | 3.9, 8.5, 13.2 | 4.0, 8.9, 13.1 |
| kills at 5, 10, 15 min, sloppy | 1.9, 4.2, 6.8 | 2.0, 4.4, 6.9 |
| damage to bases a match (% of one base), experts, sloppy | 34, 26 | 108, 55 |

Rides lost a player and minute, normal bots:

| minute | before | after | by raiders before, after | by rivals before, after |
|---|---|---|---|---|
| 0-2 | 1.92 | 1.67 | 1.07, 0.71 | 0.54, 0.66 |
| 2-4 | 1.85 | 1.82 | 0.76, 0.49 | 0.86, 1.08 |
| 4-6 | 2.02 | 2.01 | 0.87, 0.60 | 0.91, 1.13 |
| 6-8 | 1.95 | 1.94 | 0.99, 0.73 | 0.73, 0.97 |
| 8-10 | 2.13 | 1.99 | 1.11, 0.80 | 0.80, 0.97 |
| 10-12 | 2.03 | 2.01 | 0.95, 0.76 | 0.90, 1.07 |
| 12-14 | 1.97 | 2.03 | 0.85, 0.83 | 0.90, 0.97 |
| 14-16 | 1.85 | 1.78 | 0.77, 0.82 | 0.94, 0.80 |
| 16-18 | 1.82 | 1.73 | 0.79, 0.82 | 0.89, 0.71 |
| 18-20 | 2.08 | 1.95 | 0.89, 1.32 | 0.96, 0.31 |

Newcomer, first five minutes, 16 runs: 4.6 deaths (2 to 8), first death at 60 s. With the raider rule off 6.0 and 36 s, with its first version 3.8 and 71 s, both on the older build.

## Open
- Experts win 92% where 75-85% was wanted. 22 of 24 leaves room for anything from about 75% up. `RAID` is the number to lower.
- Danger does not rise over the match for bots: about 2 rides a minute from start to end. A steeper raider curve did raise it, but then raiders took more rides than rivals.
- From minute 14 raiders take as many rides as rivals or more, as fewer rivals are left.
