# The shape of a match

`node tools/shape.mjs run 24 out.jsonl` (whole bot matches), `new 16 out.jsonl` (first five minutes of a scripted newcomer), `show out.jsonl`.

## How others raise the pressure (search summaries only)
- [Risk of Rain 2](https://riskofrain2.wiki.gg/wiki/Difficulty): one number grows with the minutes played and sets the level of every monster. Closest to what is here. Different: ours starts at half and only changes how hard raiders hit.
- [Brotato](https://brotato.wiki.fextralife.com/Enemies): health and damage of each enemy grow by a fixed step a wave.
- [Fortnite](https://gamertagmythras.com/blog/fortnite/fortnite-storm-phases-guide): the storm takes 1% of your health a second at first, 10% in late phases. Here sudden death does that to the bases from minute 18.
- [League of Legends](https://www.leagueoflegends.com/en-us/news/game-updates/patch-25-09-notes/): bounties pay those behind and cannot hurt them. Here being behind already gives faster XP, a fourth card and more damage to keepers.
- Nothing useful was found on Vampire Survivors' spawn curve or on minion growth.

## Rule
Raiders hit at 50% until 1:30, 100% at 6:00, then 14 points more every minute (212% at 14:00). `heat()` in index.html, the same for bots and people. Keepers, troops and players are not touched.

## Before and after: 24 bot matches each, same seeds, real length
**Not valid, being measured again:** these bot matches ran on a build where bots stopped shooting for a long time after a trick.

| minute | deaths a minute before | after | by raiders after | by rivals after |
|---|---|---|---|---|
| 0-2 | 1.92 | 1.64 | 0.84 | 0.52 |
| 2-4 | 1.90 | 1.59 | 0.54 | 0.74 |
| 4-6 | 2.05 | 1.95 | 0.86 | 0.85 |
| 6-8 | 1.95 | 2.11 | 0.99 | 0.82 |
| 8-10 | 2.11 | 2.22 | 1.25 | 0.76 |
| 10-12 | 1.98 | 2.33 | 1.29 | 0.82 |
| 12-14 | 1.95 | 2.38 | 1.27 | 0.89 |
| 14-16 | 1.89 | 2.40 | 1.28 | 0.91 |
| 16-18 | 1.85 | 2.35 | 1.27 | 0.89 |
| 18-20 | 1.98 | 2.56 | 1.55 | 0.78 |
| sudden death, 20+ | 3.32 | 3.69 | 2.49 | 0.46 |

The rest is crashes, trees and spikes. A death is a lost vehicle. Before, the tool did not record who did it.

| | before | after |
|---|---|---|
| length | 20.5 min | 20.5 min |
| level 3, 5, 10 (median) | 29, 66, 200 s | 29, 63, 197 s |
| time inside gaps over 20 s with no hit, XP or card | 0.3% | 0.5% |
| bases fall, first and last | 17.9, 20.5 min | 19.0, 20.5 min |
| last two bases apart | 10 s | 10 s |
| winner's base at the end | 14% | 18% |
| highest level at half time wins | 4 of 24 | 3 of 24 (chance: 3) |
| lowest level at half time wins | 3 of 24 | 5 of 24 |

Newcomer, first five minutes: 5.0 deaths before (8 runs), 4.2 after (16 runs), first death 46 s before, 61 s after. The runs vary from 2 to 8, so the mean alone is no proof; minute 0-1 went from 0.75 to 0.38.

## Left alone
- No more help for the last: the lowest level at half time already wins as often as anyone.
- Too little hangs on playing well, for bots at least: the level at half time says nothing about who wins, because sudden death takes almost every base within 90 seconds. A design question, not a number.
