# Plain balance: 4 vehicles x 5 weapons, no augments

How to repeat it: `node tools/arena.mjs run 40 out.jsonl seed=80000`, then `node tools/arena.mjs show out.jsonl` (`cells=1` vehicle x weapon, `pairs=1` weapon pairs, `fit=aug` augments and combinations; the model is in `tools/fit.mjs`). `node tools/botlab.mjs SEED MIN` shows what each bot does in one match: speed, distance, hits, crashes.

## How others do it
Seen as search summaries only unless marked read; most of these sites are blocked from here.
- [Riot, champion balance framework](https://www.leagueoflegends.com/en-us/news/dev/dev-champion-balance-framework/) and its [update](https://www.leagueoflegends.com/en-us/news/dev/dev-balance-framework-update/): fixed win rate bands decide what is changed (too strong from about 54.5% down to 52.5% as the ban rate rises, too weak at 49% or less), and where the sample is too small for win rates they use another measure (pick and ban). Here: a fixed band too, and the level at the end as the second, steadier measure.
- [Supercell, Clash Royale](https://supercell.com/en/games/clashroyale/blog/release-notes/balance-changes-coming-1): playtests plus use rate and win rate; a [third party](https://royaleapi.com/blog/champion-card-trends) gives 45 to 55% as their band. A win rate is read with what the card is played with. Here: the fit takes the partners out.
- [Blizzard, Overwatch](https://overwatch.blizzard.com/en-us/news/24003143/directors-take-retrospective-on-season-6-hero-balance/): "unmirrored" win rate, read by skill tier.
- [Bungie, Halo 3 sniper rifle](https://gamedeveloper.com/design/video-0-2-seconds-to-balancing-i-halo-3-i-s-sniper-rifle): it did too much in other roles, so they changed the time between shots, not the damage: the role stays, the rest gets worse. Here: change the number that hurts what a weapon should not be good at, and leave the one that makes it what it is.
- [Hunter 2004](https://projecteuclid.org/journals/annals-of-statistics/volume-32/issue-1/MM-algorithms-for-generalized-Bradley-Terry-models/10.1214/aos/1079120141.pdf), [PlackettLuce for R](https://arxiv.org/pdf/1810.12068): a model for whole finishing orders with standard errors. Uses all eight places, not only the winner.
- [TrueSkill](https://www.microsoft.com/en-us/research/project/trueskill-ranking-system/) (read): eight-player free-for-all needs at least 3 games a player for a rating, two-player 12, and up to three times more in practice. A ranking of eight tells far more than a win.

## How many matches (own arithmetic)
Every match gives 8 seats: 2 of each of 4 vehicles, about 3 of each of 5 weapons. A win rate of 12.5% over 40 matches (80 seats) has an error of 3.7 points for a vehicle, and only differences over 7 points count. A mean place has an error of 0.26.
The level at the end has an error of 0.22 after 24 matches, on a mean near 20, so it finds a strong weapon long before the wins do. It only explains part of the place (correlation 0.39), so both are kept: a change is made when the level is off by |z| > 2, or the place is.

## The bots
- They shoot through the same code as a player: rays, pellets, the flame's cone, grenades that fly. No hit is given away and none is rolled.
- Their hand (`botAim`) is off by an error that wanders, is large on a new target and grows with how fast the target crosses the view. The sizes are my own choice, set so that a rifle hits about 50%, a sniper 60% and a scattergun lands 25% of its pellets. No study was found that gives them.
- `dps(weapon, distance, size)` works out what a weapon does from its numbers. From it come the choice of weapon, the distance they fight at (what I do for what comes back), and when to flee. New weapons need nothing but `WP` numbers; one with its own `bot` uses `bot:` as its range.
- They circle and turn about, drive faster on straights, boost, ram when the numbers of the vehicle (`ramD`, `unitD`, `rmD`, mass) make it pay, run when losing, and swap a damaged ride for a fresh one on the player's clock. Helicopters fly straight, strafe with the nose on the target, and take crates.
- Not taught: cover, bait, feints, aiming ahead of a turn.

## Log

> **Not valid: rounds 1 to 8 and farm 1 were measured with bots that stopped shooting after tricks. Found at 08:45.** Their timer for looking for a target (`p.tkT`) shared its name with the pay time of tricks, so after a landed trick a bot saw no target for as many seconds as the match was old. It hit what jumps most (hovercraft, car), and grew worse late in a match, so the full-length rounds are off most. Read those tables as history. The arena now warns of such bots (BLIND).
Fit columns: win% in an average field, and level against the match's mean, both with +-.

### Round 1: numbers as found, 24 matches, seeds 80200-80223
| | win% | level | units dmg/min |
|---|---|---|---|
| bike | 14.7 +-1.8 | -0.23 +-0.23 | |
| car | 13.5 +-1.7 | +0.59 | |
| heli | 11.9 +-1.5 | -0.84 | |
| truck | 10.3 +-1.4 | +0.48 | |
| flame | 16.8 +-2.0 | +0.01 +-0.22 | 951 |
| rifle | 13.3 +-1.7 | -0.24 | 758 |
| launcher | 12.8 +-1.5 | +1.63 | 4593 |
| scatter | 10.4 +-1.4 | -0.73 | 546 |
| sniper | 10.2 +-1.3 | -0.67 | 1037 |

The launcher does five times the damage of the rest: a blast hits a whole pack.

Changes: launcher damage 85 to 66, rate 1.05 to 0.8, blast 6 to 5 m. Scattergun pellet 9.5 to 11.5, spread 0.2 to 0.17. Sniper 88 to 100. Rifle 13 to 14. Helicopter health 215 to 250.

### Round 2: 24 matches, same seeds as round 1
| | win% | level | units dmg/min |
|---|---|---|---|
| car | 14.6 +-1.9 | +0.40 +-0.20 | |
| truck | 12.7 +-1.6 | +0.65 | |
| bike | 12.5 +-1.6 | -0.05 | |
| heli | 10.5 +-1.4 | -1.00 | |
| rifle | 14.4 +-1.8 | +0.68 +-0.19 | 950 |
| flame | 14.4 +-1.7 | +0.13 | 894 |
| sniper | 12.1 +-1.5 | -0.48 | 1375 |
| scatter | 11.4 +-1.4 | -0.19 | 900 |
| launcher | 10.5 +-1.3 | -0.14 | 2167 |

The launcher is still the best against crowds (twice the damage to units) and the worst against rivals (25 a minute, others 40 to 118): its character stays.

Changes: rifle damage back to 13. Sniper rate 0.85 to 0.95. Helicopter health 250 to 290, speed 21 to 23 (27 to 30 with boost; the bike does 34 to 36).

From here on all 7 vehicles and 9 weapons play, so round 2 and the rounds after it can't be compared line by line.

Before round 3 the bots learned the new weapons: `est` in a `WP` entry says how much of `dmg*pel*rate` really arrives (missile pod 3.2, arc gun 2, saw disc 0.65, sticky bombs 0.35, checked with botlab). The arc gun no longer deals a third too much with bots. The hovercraft follows the same fight movement as the others. Missile damage 42 to 34 beforehand: it did about 2500 damage a minute against 700 for the rifle.

### Round 3: everything, 25 matches, seeds 80400-80431
Seven of 32 matches ended in an error in the hovercraft's bot, so matches with long hovercraft fights are missing. Fixed after.
| | win% | level | | | win% | level | units dmg/min |
|---|---|---|---|---|---|---|---|
| heli | 17.5 +-3.0 | -0.40 +-0.28 | | sniper | 16.1 +-2.5 | -0.16 +-0.25 | 1379 |
| bike | 14.6 +-2.6 | -0.68 | | sticky | 13.1 +-2.1 | +0.42 | 3687 |
| ball | 14.0 +-2.6 | +1.25 | | swarm | 12.8 +-2.0 | +0.20 | 2058 |
| hover | 11.9 +-2.4 | -0.54 | | arc | 12.5 +-2.1 | -0.31 | 996 |
| car | 11.4 +-2.1 | -0.22 | | launcher | 12.2 +-2.1 | -0.04 | 1825 |
| truck | 10.1 +-1.8 | +0.11 | | rifle | 12.2 +-1.9 | +0.20 | 699 |
| mech | 9.5 +-1.9 | +0.49 | | scatter | 11.7 +-1.9 | -0.09 | 823 |
| | | | | flame | 11.3 +-1.8 | -0.23 | 882 |
| | | | | disc | 11.2 +-1.8 | +0.01 | 2088 |

No weapon is outside the noise. The ball levels too fast.

Changes: ball's chain hits 3.4 to 2.6 a m/s, health 400 to 385. Truck health 500 to 540, mech 375 to 395, bike 270 to 285. Missiles stay at 34 (another branch had 45, set against the old bots).

### Round 4: everything, 39 matches (one lost to a physics error fixed on the main branch), seeds 80500-80539
| | win% | level | | | win% | level | units dmg/min |
|---|---|---|---|---|---|---|---|
| ball | 16.1 +-2.3 | +1.29 +-0.23 | | sniper | 16.1 +-1.9 | +0.02 +-0.20 | 1303 |
| hover | 13.0 +-1.9 | -0.85 | | disc | 14.7 +-1.8 | +0.07 | 2069 |
| heli | 13.0 +-1.9 | -0.63 | | rifle | 14.0 +-1.7 | +0.41 | 716 |
| bike | 12.8 +-1.8 | -0.28 | | scatter | 12.9 +-1.6 | -0.38 | 713 |
| mech | 11.9 +-1.7 | +0.75 | | launcher | 12.9 +-1.7 | +0.05 | 1240 |
| car | 10.9 +-1.7 | -0.32 | | sticky | 12.2 +-1.5 | +0.11 | 3697 |
| truck | 10.5 +-1.6 | +0.05 | | swarm | 10.8 +-1.4 | +0.14 | 2146 |
| | | | | flame | 10.2 +-1.4 | -0.11 | 1004 |
| | | | | arc | 10.0 +-1.4 | -0.31 | 942 |

The coordinator's own 32 matches (seeds 2000-2031, numbers of before round 3) said the same about ball, missile pod and helicopter.

Changes: ball ram 4.2 to 3.4, chain hits 2.6 to 1.9. Mech stomp 40-125 to 34-105. Health: hovercraft 280 to 310, helicopter 290 to 305, car 350 to 370. Sniper 100 to 94. Arc gun 4.8 to 5.2. Flame range 21 to 22 m.

### Round 5: everything, 36 matches, seeds 80600-80635
```
fit, 36 matches: vehicle      n   win%  +-     z     lv    +-     z   dmg/min units rivals
ball                         40   17.4  2.5   2.2   1.09  0.23   4.8            4965    289
car                          40   13.7  2.1   0.6  -0.12  0.23  -0.5            4257    189
hover                        44   12.0  1.8  -0.2  -0.21  0.22  -1.0            4392    208
truck                        42   12.0  1.8  -0.3   0.21  0.22   1.0            4716    219
bike                         39   11.8  1.8  -0.4  -0.11  0.23  -0.5            4316    205
heli                         41   11.0  1.7  -0.8  -0.88  0.22  -3.9            3864    130
mech                         42   10.5  1.6  -1.2   0.03  0.22   0.2            4772    245

fit, 36 matches: weapon       n   win%  +-     z     lv    +-     z   dmg/min units rivals
launcher                     65   15.5  2.0   1.7   0.12  0.19   0.6            1849     27
rifle                        65   13.8  1.8   0.7  -0.07  0.19  -0.4             609     57
disc                         62   13.6  1.8   0.6   0.29  0.20   1.5            2101     55
swarm                        63   13.5  1.8   0.6   0.10  0.20   0.5            2051    107
flame                        63   12.9  1.7   0.3   0.32  0.20   1.6             980     57
scatter                      68   11.4  1.5  -0.7  -0.31  0.19  -1.6             828    100
sniper                       65   11.1  1.5  -0.9  -0.04  0.20  -0.2            1163    129
sticky                       63   10.9  1.5  -1.0  -0.08  0.20  -0.4            3540     51
arc                          62   10.6  1.5  -1.2  -0.34  0.20  -1.7            1121     78
```
Changes: ball ram against vehicles 4.6 to 3.6, health 385 to 365. It took the most rivals out, and each one is worth a lot of XP.

## Cells and pairs, rounds 3 to 5 together (100 matches; the numbers moved a little between them)
Every cell and pair is what is left after its two parts are taken out, pulled towards 0 by what the data allows (`cells=1 pairs=1`). No cell and no pair stands out: the largest |z| is 1.5, and a real spread of 0.11 to 0.16 in strength means about 1 to 2 points of win rate.
```
fit, 100 matches: vehicle     n   win%  +-     z     lv    +-     z   dmg/min units rivals
ball                        112   15.7  1.6   2.1   1.20  0.18   6.7            5100    293
heli                        114   13.3  1.4   0.6  -0.66  0.18  -3.8            3899    132
bike                        111   13.2  1.4   0.5  -0.33  0.18  -1.9            4066    207
hover                       116   12.6  1.4   0.1  -0.52  0.18  -3.0            4003    200
car                         112   11.7  1.3  -0.6  -0.23  0.18  -1.3            4276    195
truck                       121   11.1  1.2  -1.1   0.13  0.18   0.7            4813    221
mech                        114   10.5  1.2  -1.6   0.42  0.18   2.4            5025    258

fit, 100 matches: weapon      n   win%  +-     z     lv    +-     z   dmg/min units rivals
sniper                      179   14.2  1.4   1.3  -0.03  0.15  -0.2            1271    132
disc                        178   13.4  1.3   0.7   0.12  0.15   0.8            2085     59
launcher                    177   13.4  1.3   0.7   0.06  0.15   0.4            1603     25
rifle                       181   13.3  1.3   0.6   0.16  0.15   1.0             673     62
swarm                       178   12.3  1.2  -0.2   0.15  0.15   1.0            2090     96
sticky                      178   12.1  1.2  -0.4   0.11  0.15   0.7            3639     59
scatter                     185   12.0  1.2  -0.4  -0.30  0.15  -2.0             784     95
flame                       175   11.4  1.2  -0.9   0.05  0.15   0.3             962     65
arc                         169   10.7  1.1  -1.5  -0.31  0.15  -2.0            1021     73

vehicle x weapon, parts taken out    n   win%  +-     z     lv    +-     z
hover+disc                   26   13.4  1.2   0.8   0.06  0.16   0.4
heli+rifle                   27   13.3  1.2   0.7   0.10  0.16   0.6
bike+sniper                  25   13.1  1.1   0.5  -0.00  0.16  -0.0
truck+arc                    23   13.0  1.1   0.5   0.12  0.16   0.7
bike+launcher                28   13.0  1.1   0.4   0.08  0.16   0.5
mech+disc                    26   12.9  1.1   0.4   0.03  0.16   0.2
car+sniper                   17   12.8  1.1   0.3   0.04  0.17   0.2
truck+rifle                  38   12.8  1.1   0.3   0.06  0.16   0.4
ball+sticky                  30   12.8  1.1   0.3   0.05  0.16   0.3
heli+scatter                 24   12.8  1.1   0.3  -0.18  0.16  -1.1
hover+arc                    18   12.8  1.1   0.2   0.02  0.17   0.1
ball+launcher                15   12.8  1.1   0.2   0.02  0.17   0.1
hover+sticky                 20   12.7  1.1   0.2   0.07  0.17   0.4
truck+disc                   26   12.7  1.1   0.2   0.03  0.16   0.2
mech+sniper                  30   12.7  1.1   0.2   0.04  0.16   0.3
mech+swarm                   20   12.7  1.1   0.2  -0.01  0.17  -0.1
bike+flame                   31   12.7  1.1   0.2   0.03  0.16   0.2
ball+swarm                   25   12.7  1.1   0.2  -0.02  0.16  -0.1
heli+flame                   32   12.7  1.1   0.2  -0.06  0.16  -0.4
heli+sticky                  22   12.7  1.1   0.1   0.10  0.17   0.6
car+flame                    23   12.6  1.1   0.1  -0.08  0.16  -0.5
mech+scatter                 35   12.6  1.1   0.1   0.07  0.16   0.5
heli+swarm                   23   12.6  1.1   0.1   0.13  0.16   0.8
ball+disc                    25   12.6  1.1   0.1   0.00  0.16   0.0
car+scatter                  28   12.6  1.1   0.1   0.05  0.16   0.3
car+swarm                    25   12.6  1.1   0.1   0.03  0.16   0.2
heli+launcher                24   12.6  1.1   0.1   0.04  0.16   0.3
car+launcher                 32   12.6  1.1   0.1   0.03  0.16   0.2
ball+flame                   27   12.6  1.1   0.1   0.04  0.16   0.2
hover+scatter                26   12.5  1.1   0.0   0.06  0.16   0.4
bike+swarm                   28   12.5  1.1   0.0   0.01  0.16   0.1
bike+sticky                  23   12.5  1.1   0.0   0.01  0.16   0.1
ball+arc                     25   12.5  1.1   0.0   0.01  0.16   0.0
truck+scatter                37   12.5  1.1   0.0  -0.02  0.16  -0.1
mech+rifle                   20   12.4  1.1  -0.1   0.00  0.17   0.0
car+rifle                    20   12.4  1.1  -0.1  -0.12  0.17  -0.7
mech+launcher                30   12.4  1.1  -0.1  -0.04  0.16  -0.3
heli+sniper                  19   12.4  1.1  -0.1   0.04  0.17   0.3
truck+flame                  17   12.4  1.1  -0.1   0.04  0.17   0.3
car+arc                      31   12.4  1.1  -0.1   0.02  0.16   0.1
bike+arc                     24   12.4  1.1  -0.1  -0.10  0.16  -0.6
hover+flame                  25   12.4  1.1  -0.1   0.07  0.16   0.4
ball+scatter                 14   12.4  1.1  -0.1  -0.02  0.17  -0.1
mech+arc                     22   12.4  1.1  -0.1   0.01  0.17   0.1
car+sticky                   25   12.3  1.1  -0.2  -0.06  0.16  -0.4
truck+sniper                 24   12.3  1.1  -0.2  -0.05  0.16  -0.3
hover+sniper                 30   12.3  1.1  -0.2  -0.05  0.16  -0.3
truck+sticky                 33   12.3  1.1  -0.2  -0.10  0.16  -0.6
hover+rifle                  26   12.3  1.1  -0.2  -0.01  0.16  -0.1
truck+swarm                  25   12.3  1.1  -0.2   0.04  0.16   0.3
bike+disc                    21   12.3  1.1  -0.2  -0.08  0.17  -0.5
ball+rifle                   29   12.3  1.1  -0.2  -0.07  0.16  -0.4
truck+launcher               19   12.2  1.1  -0.3  -0.11  0.17  -0.7
mech+sticky                  25   12.2  1.1  -0.3  -0.07  0.16  -0.4
mech+flame                   20   12.1  1.1  -0.3  -0.03  0.17  -0.2
car+disc                     23   12.1  1.1  -0.4   0.09  0.16   0.5
hover+swarm                  32   12.1  1.1  -0.4  -0.20  0.16  -1.2
bike+scatter                 21   12.1  1.1  -0.4   0.03  0.17   0.2
bike+rifle                   21   12.0  1.1  -0.4   0.04  0.17   0.2
heli+arc                     26   12.0  1.1  -0.4  -0.07  0.16  -0.4
hover+launcher               29   12.0  1.1  -0.5  -0.02  0.16  -0.1
ball+sniper                  34   11.9  1.1  -0.5  -0.02  0.16  -0.1
heli+disc                    31   11.5  1.0  -0.9  -0.12  0.16  -0.7
real spread between them, in strength: 0.11

weapon pair, parts taken out    n   win%  +-     z     lv    +-     z
arc+launcher                 26   13.7  1.7   0.7   0.11  0.16   0.7
launcher+rifle               19   13.6  1.8   0.7  -0.01  0.16  -0.1
flame+swarm                  19   13.6  1.8   0.6   0.05  0.16   0.3
arc+rifle                    20   13.5  1.7   0.6   0.02  0.16   0.1
flame+rifle                  29   13.2  1.7   0.4   0.18  0.16   1.2
sticky+swarm                 30   13.2  1.7   0.4   0.07  0.16   0.4
sniper+sticky                27   13.2  1.7   0.4   0.02  0.16   0.1
disc+scatter                 28   13.2  1.7   0.4  -0.03  0.16  -0.2
launcher+sticky              20   13.1  1.7   0.4  -0.02  0.16  -0.1
disc+sticky                  22   13.1  1.7   0.3  -0.02  0.16  -0.1
flame+scatter                19   13.0  1.7   0.3  -0.10  0.16  -0.6
disc+sniper                  16   13.0  1.7   0.3   0.03  0.16   0.2
arc+flame                    16   13.0  1.7   0.3  -0.10  0.16  -0.7
sniper+swarm                 22   12.9  1.7   0.2  -0.01  0.16  -0.0
scatter+sticky               20   12.9  1.7   0.2   0.04  0.16   0.3
rifle+swarm                  22   12.7  1.6   0.2  -0.09  0.16  -0.5
flame+sniper                 22   12.7  1.6   0.1  -0.05  0.16  -0.3
arc+scatter                  20   12.7  1.6   0.1  -0.00  0.16  -0.0
disc+swarm                   18   12.6  1.6   0.1  -0.03  0.16  -0.2
launcher+sniper              25   12.5  1.6   0.0  -0.01  0.16  -0.1
rifle+scatter                27   12.5  1.6  -0.0  -0.06  0.16  -0.4
flame+sticky                 24   12.4  1.6  -0.1   0.04  0.16   0.3
disc+rifle                   27   12.3  1.6  -0.1   0.03  0.16   0.2
arc+disc                     26   12.3  1.6  -0.2   0.02  0.16   0.1
arc+sticky                   21   12.2  1.6  -0.2   0.00  0.16   0.0
launcher+scatter             22   12.2  1.6  -0.2   0.07  0.16   0.4
rifle+sniper                 23   12.2  1.6  -0.2   0.04  0.16   0.3
disc+launcher                19   12.2  1.6  -0.2  -0.02  0.16  -0.2
launcher+swarm               22   12.1  1.6  -0.2  -0.07  0.16  -0.4
scatter+swarm                24   12.0  1.5  -0.3   0.08  0.16   0.5
arc+sniper                   19   11.9  1.6  -0.4  -0.04  0.16  -0.2
scatter+sniper               25   11.7  1.5  -0.5   0.01  0.16   0.0
disc+flame                   22   11.5  1.5  -0.6   0.02  0.16   0.1
arc+swarm                    21   11.0  1.4  -1.0  -0.01  0.16  -0.1
flame+launcher               24   10.8  1.4  -1.1  -0.05  0.16  -0.3
rifle+sticky                 14   10.2  1.4  -1.5  -0.13  0.16  -0.8
real spread between them, in strength: 0.16

|z| over 2                    n   win%  +-     z     lv    +-     z
v ball                      112   15.7  1.6   2.1   1.20  0.18   6.7
v heli                      114   13.3  1.4   0.6  -0.66  0.18  -3.8
v hover                     116   12.6  1.4   0.1  -0.52  0.18  -3.0
g scatter                   185   12.0  1.2  -0.4  -0.30  0.15  -2.0
g arc                       169   10.7  1.1  -1.5  -0.31  0.15  -2.0
v mech                      114   10.5  1.2  -1.6   0.42  0.18   2.4
of 230 numbers about 10 are this far out by chance
```

## Does a short match rank like a full one?
12 full matches (fast=1, seeds 80700-80711, 1244 s each) against the short rounds 4 and 5 (701 s). The numbers differ slightly: the ball was lowered in between.
- The differences between full and short are about as large as chance makes them: mean square z 1.35 for the win strength and 1.10 for the level, where 1 is pure chance. Two short rounds against each other give 0.77 and 1.11.
- The levels correlate 0.51 (two short rounds: 0.77), the win strength 0.12 (two short rounds: 0.31). Everything is close to even, so there is little ranking left to agree on.
- Largest differences: the rifle won less in full matches (6.1 +-1.8%, short 13 to 14), the helicopter levelled better.
So nothing says that short matches mislead, but 12 full ones can't prove that they don't. The rifle is worth 40 full matches.

### Round 6: the lowered ball, 12 matches, seeds 80800-80811
```
fit, 12 matches: vehicle      n   win%  +-     z     lv    +-     z   dmg/min units rivals
truck                        16   18.8  5.2   1.4   0.83  0.37   2.2            4813    265
hover                        13   15.2  4.1   0.7  -0.41  0.42  -1.0            4408    200
heli                         14   14.1  3.9   0.4  -0.75  0.40  -1.9            3901    163
car                          14   13.8  3.6   0.4   0.26  0.38   0.7            4269    276
bike                         12   11.7  3.2  -0.2  -0.15  0.41  -0.4            4207    219
mech                         13    9.9  3.4  -0.7  -0.00  0.42  -0.0            4945    277
ball                         14    7.2  2.5  -1.7   0.22  0.41   0.5            4463    265

fit, 12 matches: weapon       n   win%  +-     z     lv    +-     z   dmg/min units rivals
arc                          22   19.4  4.5   1.8   0.77  0.36   2.1            1248    117
rifle                        22   14.3  3.7   0.5  -0.16  0.36  -0.4             524     59
swarm                        23   12.6  3.1   0.0   0.64  0.34   1.9            2096    102
scatter                      18   12.6  3.2   0.0   0.13  0.38   0.4             966    125
launcher                     22   12.6  3.2   0.0  -0.06  0.36  -0.2            1798     37
disc                         20   11.7  3.2  -0.2  -0.19  0.35  -0.5            1906     51
sniper                       22   11.7  2.9  -0.3  -0.56  0.34  -1.6            1140    137
flame                        21   11.5  3.0  -0.3  -0.11  0.35  -0.3             880     68
sticky                       22    8.3  2.4  -1.5  -0.46  0.35  -1.3            3466     55
```
The ball's level went from +1.09 to +0.22. Its win rate was 7.2 +-2.5% here and 20.8 +-5.4% in the full matches with the same numbers: too few to say more.

### Farm 1: all augments, 590 matches on build 28c7d10, eight machines, none lost
All files together (`balance/F1.jsonl.gz`): vehicles 12.1 to 12.5%, helicopter 13.5 +-0.6; rifle 14.0, sniper 13.1, scatter and flame 12.6, launcher 12.3, swarm 12.2, sticky 12.1, arc 12.0, disc 11.9, each +-0.5. Level: Flak +2.0, Hard light and Gunner +0.7. The changes below were made after 424 of them.

After 424:
Vehicles 11.8 to 12.8% except the helicopter at 13.9 +-0.7. Weapons: rifle 14.2, sniper 13.5, scatter 13.0, flame 12.9, launcher 12.3, swarm 12.1, arc 11.9, sticky 11.6, disc 11.2, each +-0.5. Augments 12.0 to 13.0, combinations 12.2 to 13.3 (shrunk).
Changes: disc damage 44 to 47, sticky 74 to 77, arc 5.2 to 5.4, helicopter health 305 to 292. The rifle waits for the full-length matches.

### Round 7: full length, 48 matches (fast=1, seeds 85000-85047)
```
fit, 48 matches: vehicle      n   win%  +-     z     lv    +-     z   dmg/min units rivals
truck                        58   15.1  2.3   1.2   0.04  0.18   0.2            7918    319
ball                         54   14.5  2.3   1.0   0.40  0.19   2.1            7722    349
heli                         54   14.1  2.2   0.8  -0.02  0.19  -0.1            6710    175
car                          53   13.4  2.1   0.5   0.11  0.19   0.6            6568    293
hover                        54   10.7  1.8  -0.9  -1.18  0.20  -6.1            6144    229
mech                         56   10.4  1.7  -1.1   0.42  0.19   2.3            7862    323
bike                         55   10.1  1.7  -1.2   0.23  0.19   1.2            6937    288

fit, 48 matches: weapon       n   win%  +-     z     lv    +-     z   dmg/min units rivals
swarm                        85   14.6  1.9   1.2   0.40  0.16   2.5            3370    130
flame                        85   13.7  1.8   0.7  -0.02  0.16  -0.1            1419     79
disc                         90   13.7  1.7   0.7   0.02  0.16   0.2            3590     96
sniper                       83   13.0  1.7   0.3  -0.00  0.16  -0.0            2124    170
scatter                      87   12.6  1.6   0.1  -0.28  0.16  -1.8            1276    128
arc                          85   12.4  1.6  -0.1  -0.07  0.16  -0.4            2007    123
sticky                       85   12.1  1.6  -0.2   0.00  0.16   0.0            5197     68
rifle                        86   11.8  1.6  -0.4   0.01  0.16   0.1            1620    109
launcher                     82    9.2  1.3  -2.1  -0.07  0.16  -0.4            1911     38
```
Largest |z| of a win rate among cells and pairs: 1.0. With the 12 full matches from before (60 in all): ball 15.2 +-1.7, rifle 10.5 +-1.1, both within the noise. The rifle's 6.1% was chance. Clear in full matches: the hovercraft levels slowly (-1.14, z -7.8), the launcher is a little weak (10.2 +-1.1), the missile pod levels a little fast (+0.41).

Changes: hovercraft health 310 to 345, crash damage 1.8 to 1.5. Launcher damage 66 to 68, rate 0.8 to 0.85, blast 5 to 5.5 m. Missiles 34 to 32.

### The bots, second look
`botlab` now also prints how long a bot stands still, has no target, and what costs it health. The three least human habits, all fixed:
- It parked in a ring it was taking, up to 41% of its time standing still. Now it circles in the ring (that helicopter: 2%).
- It took a pack for one unit when it chose its distance, and units cost it the most health. Now it counts them.
- It fought units until it died, and never hid. Below 35% health it breaks off, behind a hill or a building if there is one.
Still missing: bait, feints, catching up with where a rival will be after a turn, and short-range bots still spend much of a drive out of reach.

### Round 8: full length, new bots and numbers, 32 matches (fast=1, seeds 85100-85131)
```
fit, 32 matches: vehicle      n   win%  +-     z     lv    +-     z   dmg/min units rivals
mech                         39   16.2  3.1   1.3   0.55  0.31   1.8            8093    372
heli                         34   14.7  3.0   0.8   0.13  0.32   0.4            7505    160
ball                         38   14.1  2.7   0.6   0.56  0.31   1.8            7817    361
truck                        35   13.1  2.7   0.2  -0.42  0.32  -1.3            7700    320
bike                         38   12.3  2.5  -0.1   0.36  0.31   1.2            6831    283
hover                        35   10.3  2.2  -0.9  -1.18  0.31  -3.7            5923    245
car                          37    8.3  1.9  -1.8   0.00  0.32   0.0            6986    272

fit, 32 matches: weapon       n   win%  +-     z     lv    +-     z   dmg/min units rivals
rifle                        55   14.9  2.7   0.9  -0.05  0.26  -0.2            1466    100
arc                          58   14.7  2.6   0.9  -0.18  0.25  -0.7            1894    133
disc                         55   14.5  2.6   0.8   0.11  0.26   0.4            3800    104
scatter                      56   13.3  2.4   0.3  -0.13  0.26  -0.5            1454    148
sniper                       57   12.8  2.3   0.2   0.12  0.25   0.5            2224    169
sticky                       58   12.4  2.3  -0.1  -0.31  0.26  -1.2            5818     73
swarm                        57   12.0  2.2  -0.2   0.50  0.26   2.0            2903    120
flame                        61    9.7  1.8  -1.4  -0.43  0.25  -1.7            1307     85
launcher                     55    9.4  1.8  -1.5   0.37  0.26   1.4            2647     43
```
Largest |z| of a win rate among cells and pairs: 1.0. The table stands with the better bots: no win rate is outside the noise.

The hovercraft still levels slowly (-1.18), so health was not the reason. In full matches it does about a fifth less gun damage than the others and dies most. Tried: its bot circles at 60% speed in a fight. 12 short matches each way against bikes only, same seeds: level -0.04 to +0.19 +-0.2, gun damage +6%, so not proven; kept. Against bikes in short matches it is even.

## Where it stands
- Win rates: all nine weapons, all seven vehicles, every cell and every pair within the noise in 32 full matches (vehicles +-2 to 3 points, weapons +-2 to 3).
- Open: the hovercraft's level. The car (8.3 +-1.9), the launcher (9.4) and the flamethrower (9.7) are at the low end; the launcher was low twice.
- Measured on bots only. They don't bait or feint, so the sniper, disc catches, sticky traps and helicopter height may be stronger with people.

### Why the hovercraft levelled slowly
`tools/minute.mjs` compares vehicles minute by minute in one match with the same weapons. Not the aim, not the distance, not crates or deaths: from minute 9 one of the two hovercraft fired nothing at all, for ten minutes. That was the bug above. With it fixed the hovercraft makes 932 XP a minute, bike 889, car 913, truck 988 (one match of 9 minutes).

### Flamethrower and launcher
`tools/calib.mjs` sets what a weapon does against what bots expect of it (`dps`). It was the bots:
- The flamethrower does 190 to 200 a second to a pack, they expected 130 to 145, and on the way to a crate, half of their time, they never stopped for raiders. Letting them, except on the run-up to the jump, is ready too.
- They expected two to three times too much of slow shots (launcher, sticky bombs, disc, missiles) against rivals. `vs:[units, rivals]` in `WP` holds the measured shares; with that bots take the other weapon.
- The launcher's aim error was put on the launch angle and became metres of range. A player sees where the grenade lands, so the error belongs on that spot.
- What is left is the weapon: against moving rivals a grenade does 3 to 10 damage a second whoever throws it that well. That is its gap.

These bot changes are held back (commit b0328e9) until the combined table of the fixed build is there. No numbers changed.

### Do bots keep shooting after tricks?
Share of its time a living bot has a target, same match before and after the fix (one match each, 14 minutes, rifle and scattergun for all): hovercraft 87 to 87%, car 79 to 90, bike 79 to 84, truck 58 to 83, helicopter 88 to 89, ball 83 to 85, mech 85 to 86. Which vehicle was hit is chance in a single match (in another the hovercraft had 32%, the car 51%); after the fix all are at 83 to 90%.

### The two BLIND seats of G1, and the level cap
- Both were helicopters over a guarded place. Bots leave a fixed guard alone when it is more than 13 m above or below them, and they circled about 15 m up, so they flew round it for up to 116 s without a shot. Over a guard they now stay 7 to 10 m above it. Same two seeds and two more on the new build: the longest time without a target is 26 s (32 seats).
- Four full matches on that build: level 10 at minute 3.5, 20 at 10.2, 30 at 17.3 (first seat 15.8, last 18.9; 31 of 32 get there). The match lasts 20.8 minutes, so 16% of it, the last three and a half minutes, is played without a new card from levels.
- `arena.mjs` now records total XP and these times; with them the fit uses XP against the match's mean instead of the level.

### G1: plain, full length, build 88e4261 (bots that keep shooting after tricks)
142 matches in the end (balance/G1-*.jsonl): every weapon between 11.0 (scattergun) and 13.6 (flamethrower), vehicles between 10.1 (helicopter, z -2.7) and 14.6 (hovercraft, z 2.2), +-1. The first 100 had the missile pod at 15.1, which is why it went from 32 to 30; with all of them it is 13.1, so look at that cut again after G2.
100 matches (balance/G1-*.jsonl). Hovercraft 15.2 and missile pod 15.1 are the only ones past z 2; the rest lies between 10.6 (helicopter) and 13.9 (flamethrower), +-1. Changes: hovercraft health 345 to 320 (it was raised on bad data), missiles 32 to 30.
Where a seat starts matters more: base 0 wins 4%, base 5 21%. Being worked on.

### After the strict review: bonuses add up
Strongest of ~146,000 builds against its plain weapon x24.2 to x7.4, builds over x3 10.4% to 3.0%, the median x1.38 to x1.35 (tools/power.mjs). Healthy to gone within 1 s: 8.1% of 322 vehicles to 0 of 208. A disc called back does half damage on the way home (165 a second at one target before). Trick shot, Sawn-off, Sky barrage, Powder saw, Blender and Sky hunter lowered. Farm results with augments from before this are not comparable.

### The helicopter's missing XP, and arc's row in `vs`
- G2 had the helicopter 9.7% under the mean in XP. Its gun damage to units is as high as the others' and it has a target 97% of the time. By source (four matches of 11 minutes, 5 helicopter seats): from units 777 a minute, like everyone (708 to 916); from rivals 75, others 118 to 211. It had a rival as its target 5% of the time, others 5 to 11%.
- Why: from the air a bot nearly always sees some raider that is nearer than the rival, and bots took what was near. A rival is worth hundreds of XP, a raider 22. Now a rival counts as less than half as far away (.45, was .75). Same four matches: helicopter from rivals 116, in all 1023 (was 925); the mean of the other vehicles stayed about the same.
- `SOLO=arc node tools/calib.mjs SEED MIN` measures a weapon that is never swapped, so its row in `vs` doesn't depend on how often bots pick it. Damage a second at levels 1 to 10, units / rivals: flame 203 / 116, sticky 125 / 21, arc 76 / 67, launcher 57 / 21, sniper 53 / 49, swarm 44 / 25, scatter 40 / 41, rifle 38 / 33 (disc: another agent). Arc's row was right within 10%. It is starved only next to sticky bombs and the disc, which do more to units at the same range; against rivals only the flamethrower beats it.
- Rows set again: arc .7/.6, sticky 1.65/.25, sniper 1.6/1.2, rifle 1.4/1, scatter .8/.65. The lob's error is on the landing spot again (lost when bots and people got one `shoot()`).

## G2: without augments, 210 full-length matches on 0a6f5f1 (bots fixed)
Fitted win rate, even is 12.5, about +-0.8.

| vehicle | win% | weapon | win% |
|---|---|---|---|
| truck | 14.6 (z 2.5) | flame | 14.0 (z 2.1) |
| ball | 13.5 | scatter | 13.6 |
| hover | 13.1 | arc | 12.6 |
| car | 13.0 | sniper | 12.5 |
| bike | 12.7 | disc | 12.3 |
| mech | 11.2 | rifle | 12.2 |
| heli | 9.9 (z -3.6) | swarm | 12.0 |
| | | launcher | 11.8 |
| | | sticky | 11.7 |

Vehicle with weapon and pairs of weapons (first 160 matches): as spread as chance gives. Left to fix: the helicopter, little damage, maybe how bots fly it (plain-balance agent). Places by base: 3.91 (base 3) to 5.62 (base 0) (ball agent).
- Checked on 16 full matches (seeds 89100-89115, commit ee9cbba): the helicopter is 4.9% +-1.6 under the mean in XP, in G2 it was 9.7% +-1.0. Rival damage 222 a minute (192), knockouts 6.7 a match (5.9), others about 10. So about half of the gap was the bot. The rest isn't explained: it still hits rivals a third less than the others. The launcher earns more with its lob on the spot (+3.5% +-1.4, G2 -0.4%), arc (-4.9%) and scatter (-4.2%) are low. No vehicle in `deaths.mjs 1` went from healthy to gone within 1.5 s.

### What the helicopter still lacks
`tools/duels.mjs` compares fights with rivals by vehicle, on build c09213a.
- It now has a rival as its target as often as the others (9.5%, others 6 to 13%) and hits as well: on the same kind of target at the same distance its rifle does the same damage a shot as from the ground.
- It is seldom close. Within 45 m of a rival it spends about 29 s in six minutes, the others 50 s, and a shot from under 25 m does up to twice what one from 25 to 45 m does. In one set of four matches it fought at 64 m on average, bike and car at 38 to 45.
- It can't choose its fights: 23 m/s against rivals at 30 and more. Bots that boost towards a rival didn't help (rival damage 191 to 114 a minute in four matches, noisy), so that is out again.
- So what is left is the vehicle: it lacks speed to catch or leave, not damage.

### G3: full length, build c09213a, 120 matches on two machines (seeds 92000-92059 and 92200-92259), none lost
lv is total XP against the match's mean, in tenths (1 = 10% more).
```
fit, 120 matches: vehicle     n   win%  +-     z     lv    +-     z   dmg/min units rivals
ball                        139   13.5  1.4   0.7   0.41  0.08   5.1            8670    405
bike                        133   13.5  1.5   0.7  -0.04  0.08  -0.5            7486    312
mech                        142   12.8  1.4   0.2   0.25  0.08   3.2            8306    360
truck                       142   12.5  1.3   0.0   0.26  0.08   3.3            8770    316
hover                       135   12.2  1.3  -0.3  -0.08  0.08  -1.0            7686    314
car                         130   11.7  1.3  -0.6  -0.02  0.08  -0.3            7638    311
heli                        139   11.4  1.3  -0.8  -0.78  0.08  -9.8            6894    203

fit, 120 matches: weapon      n   win%  +-     z     lv    +-     z   dmg/min units rivals
rifle                       218   14.5  1.2   1.8   0.54  0.09   5.8            1795    187
flame                       211   14.2  1.2   1.5   0.15  0.09   1.6            1681     91
scatter                     221   13.1  1.1   0.6  -0.25  0.09  -2.7             836    141
sniper                      216   13.1  1.1   0.6   0.03  0.09   0.3            2814    304
disc                        207   12.7  1.1   0.2  -0.05  0.09  -0.5            4231     77
arc                         209   12.3  1.1  -0.2  -0.23  0.09  -2.4            1108    111
sticky                      218   11.7  1.0  -0.7  -0.36  0.09  -3.8            6358     42
swarm                       213   11.1  1.0  -1.4  -0.02  0.09  -0.2            2859    137
launcher                    207   10.3  0.9  -2.2   0.20  0.09   2.1            4538     36
```
- Win rates: nothing beyond |z| 2.2 (launcher 10.3). Vehicles 11.4 to 13.5, weapons 10.3 to 14.5. No cell and no pair stands out.
- XP beyond |z| 2.5: helicopter -7.8%, rifle +5.4%, ball +4.1%, sticky bombs -3.6%, truck +2.6%, mech +2.5%, scattergun -2.5%. 
- The start base still matters more than any of it: base 3 wins 20%, base 0 7.5% (+-3).
- Two of 960 seats were BLIND (up to 103 s). Not looked into.

Changed, small steps, only where the win rate leans the same way as the XP: helicopter speed 23 to 24.4 (32 with boost, the bike does 36), because speed is what it lacks (see above), not damage. Rifle damage 13 to 12.5. Ball health 365 to 350. Sticky bombs 77 to 80. Left alone: truck, mech and scattergun (their win rates are even), launcher (its XP is over the mean).

### G4: the check of those four steps, 40 full matches (seeds 92100-92139, commit 768096f, none lost)
This build also has what else was merged after c09213a, so it isn't those four numbers alone.
```
fit, 40 matches: vehicle      n   win%  +-     z     lv    +-     z   dmg/min units rivals
ball                         49   15.0  2.1   1.3   0.39  0.11   3.7            8591    370
truck                        46   14.5  2.0   1.0   0.19  0.11   1.8            9253    329
heli                         48   14.3  1.9   1.0  -0.82  0.11  -7.7            6692    199
bike                         41   12.5  1.8   0.0  -0.04  0.11  -0.4            7260    312
hover                        45   11.1  1.7  -0.8   0.08  0.11   0.8            7354    299
car                          47   10.9  1.6  -0.9  -0.09  0.11  -0.8            7752    310
mech                         44   10.0  1.6  -1.5   0.28  0.11   2.5            8715    315

fit, 40 matches: weapon       n   win%  +-     z     lv    +-     z   dmg/min units rivals
sniper                       71   16.1  2.0   2.0  -0.04  0.09  -0.4            2478    261
disc                         73   14.6  1.8   1.3   0.32  0.09   3.4            5098    117
arc                          71   14.6  1.8   1.3  -0.28  0.10  -3.0            1307    115
flame                        72   13.2  1.6   0.4  -0.01  0.09  -0.1            1828     89
rifle                        74   12.2  1.5  -0.2   0.48  0.09   5.1            1732    178
launcher                     64   11.8  1.5  -0.5   0.35  0.10   3.6            5580     41
swarm                        76   11.5  1.4  -0.7   0.00  0.09   0.0            2856    130
scatter                      70   11.3  1.4  -0.8  -0.42  0.10  -4.4             992    140
sticky                       69    8.7  1.2  -2.6  -0.41  0.09  -4.4            7606     39
```
**The four steps did nothing that can be measured.** XP before and after, +-1: helicopter -7.8 and -8.2%, rifle +5.4 and +4.8, ball +4.1 and +3.9, sticky bombs -3.6 and -4.1. The helicopter's damage to rivals (202 and 198 a minute) and knockouts (6.1 and 6.0) are the same too, so the idea that speed is what it lacks is not confirmed: its cause is open.
Win rates: 8.7 to 16.1%. Only sticky bombs are beyond |z| 2.5 (8.7 +-1.2; in G3 11.7 +-1.0). The helicopter wins 14.3 +-1.9: less XP doesn't cost it matches. XP and place hardly go together in full matches (correlation 0.14 to 0.19).

The helicopter's speed is back at 23 (it didn't help, and it was once called too fast). Rifle, ball and sticky bombs keep their steps. No more tuning on XP.

### Start bases, before and after they were evened out (b8afcf1)
Win% and mean place by base. G3 (120 matches, before, +-3.0 and +-.21), G4 (40 matches, after, +-5.2 and +-.36):
| base | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---|---|---|---|---|---|---|---|
| G3 win% | 7.5 | 15.8 | 8.3 | 20.0 | 10.0 | 12.5 | 8.3 | 17.5 |
| G3 place | 5.42 | 4.32 | 4.83 | 3.83 | 4.72 | 4.15 | 4.65 | 4.07 |
| G4 win% | 12.5 | 12.5 | 22.5 | 10.0 | 15.0 | 10.0 | 15.0 | 2.5 |
| G4 place | 4.58 | 4.50 | 4.03 | 4.58 | 4.50 | 4.97 | 4.10 | 4.75 |

Spread of the places against chance (chi square on 7, over 14.1 is unlikely by chance): 36.6 before, 4.6 after. The wins: 15.2 and 7.2. With 40 matches a base can still be off by half a place without showing.

### Picks between the augments

Level-up hands with only small percents and ranks: 24 of 65 in 8 matches of 8 minutes (`tools/picks.mjs`, seeds 41-48, a player who takes what changes most), 14 of 32 at levels 11-14, up to 180 s without anything new. Since then a mixed hand always holds one of the ten cards that give you something new to do or see (`FRESH` in `S.offer`), as long as you're missing one. Same seeds after it: 0 of 62 hands without, at most 75 s. Bots choose at random, so for them little changes: new picks 35 to 46% of their mixed hands, three or more small ones in a row in 21 of 56 seats before and after.

- Open: from about level 17 those cards run out, and hands are small percents and ranks again. Ranks you can see, as the roof gun's second one has (anti-air), would help there. Left as it is for now.
### G5, my part of the last round: with all augments, build 0b3173a, 60 full matches (seeds 93000-93059, none lost, no BLIND seats)
lv is total XP against the match's mean, in tenths.
```
fit, 60 matches: vehicle      n   win%  +-     z     lv    +-     z   dmg/min units rivals
mech                         67   17.2  2.2   2.4   0.67  0.31   2.1            7599    294
truck                        67   12.7  1.7   0.1   0.10  0.32   0.3            7109    292
bike                         65   12.2  1.7  -0.2  -0.22  0.33  -0.7            6692    335
ball                         69   12.0  1.7  -0.3   0.19  0.32   0.6            7135    312
car                          71   11.9  1.6  -0.3  -0.14  0.31  -0.5            6516    306
heli                         73   11.2  1.6  -0.8  -0.30  0.32  -0.9            6459    268
hover                        68   11.0  1.5  -0.9  -0.30  0.31  -1.0            6603    312

fit, 60 matches: weapon       n   win%  +-     z     lv    +-     z   dmg/min units rivals
sniper                      108   17.4  2.0   2.9   0.87  0.27   3.2            3172    267
flame                       110   14.7  1.8   1.3   0.55  0.28   1.9            1811     87
rifle                       110   14.4  1.7   1.2   0.41  0.27   1.5             908     96
swarm                       103   12.3  1.5  -0.2  -0.16  0.28  -0.6            2674    121
arc                         106   12.2  1.5  -0.2  -0.56  0.27  -2.0             919     70
launcher                    110   11.8  1.5  -0.5   0.02  0.28   0.1            3985     60
disc                        102   11.1  1.4  -0.9   0.08  0.28   0.3            2925     86
sticky                      109   10.7  1.3  -1.3  -0.42  0.27  -1.5            4982     65
scatter                     102    9.5  1.2  -2.1  -0.80  0.28  -2.9             864     97
```
- Of 240 numbers in this fit four are beyond |z| 2, about 11 would be by chance alone. Beyond 2.5 only the sniper (17.4%) on wins, and on XP the sniper (+8.7%) and the scattergun (-8.0%).
- No augment stands out in its slot and no combination once its parts are taken out. Most have few seats and are pulled towards 0, so this can miss a strong one; the joint fit of all machines decides.
- Start bases 8.3 to 18.3% (+-4.3), places 4.10 to 5.03 (+-.30).
- Matches last 19.4 minutes. Level 30 at 16.7, reached by 53% of seats, and 7% of the match is played at the cap (plain G4: 93%, 14%). XP and place go together much more than before (0.80, plain G4 0.14), so with the new end of a match XP counts.

### G5 together: with all augments, build 0b3173a, three machines, 162 full matches of normal bots, 60 of experts, 60 with half the seats without cards
Normal bots, win% (+-0.8 to 1.2, even is 12.5): mech 16.5 (z 3.7), ball 13.3, bike 12.7, truck 12.1, car 11.9, hover 10.9, heli 10.9 | sniper 15.9 (z 3.7), rifle 13.6, flame 13.3, disc 12.9, swarm 12.8, launcher 11.5, arc 11.4, sticky 11.0, scatter 10.8 (z -2.1). No augment out in its slot, no combination out with its parts taken out (12.2 to 13.1).
Experts: sniper 29.6 (z 7.4) with every one of its augments, rifle 20.4 (z 4.0), flame 13.9, swarm 11.2, arc 10.8, disc 10.3, launcher 9.4, scatter 9.3, sticky 7.2 (z -4.3); mech 16.9.
Half the seats with only power, health, crit and reload: the others win 54 of 60.
**Step after it (23047f0):** sniper rate .95 -> .8 (its 94 damage stays: exactly one runner), rifle dmg 12.5 -> 11.5, scatter dmg 11.5 -> 12.4, sticky dmg 80 -> 86, mech health 395 -> 365. Not `vs`: that is only what bots expect (afe7f8a had that mistake, nothing was measured on it).
Also new from there on: a mixed hand always holds a new card, bots with Juggler time their catches.

### G7: after the step, build 23047f0, seven machines, 267 full matches of normal bots, 42 of experts
Normal, win% (+-0.7 to 1.2): mech 17.2 (z 4.5), heli 13.0, ball 12.5, bike 12.0, car 11.8, truck 11.2, hover 10.6 (z -2.2) | swarm 15.4 (z 3.3), sniper 14.6 (z 2.5), flame 12.8, rifle 12.3, scatter 12.3, disc 12.2, sticky 11.3, arc 11.2, launcher 11.1.
Experts: sniper 24.6 (z 5.6), rifle 15.9, scatter 13.1, swarm 12.8, disc 12.6, flame 11.1, sticky 11.0, arc 9.1, launcher 7.7 (z -3.8); mech 15.7. The expert hand aims with a fifth of the normal error and no reaction time, which overstates the sniper.
Early leaders (`tools/snowball.mjs`, 40 matches): XP against place .01 at minute 5, .16 at 8, .34 at 12; the leader at 8:00 wins 18% +-6 (chance 12.5). With G8's 20 matches on top (60): .10, .22, .36, the leader at 8:00 wins 22% +-5: a mild help, not a runaway. The .8 with the final level is players who are out no longer levelling.
**Last step (e5b2174):** mech health 365 -> 300, stomp 34-105 -> 30-90; swarm dmg 32 -> 30; sniper rate .8 -> .74; launcher dmg 68 -> 73.

### G8: the last check, build e5b2174, eight machines, 149 full matches of normal bots, 20 of experts
Normal, win% (+-0.8 to 1.1): hover 14.0, truck 14.0, mech 13.3, heli 13.1, ball 12.9, bike 11.5, car 9.4 (z -3.4) | flame 14.4, sniper 13.6, swarm 13.5, launcher 13.3, scatter 12.1, disc 11.9, rifle 11.9, sticky 11.8, arc 10.4 (z -2.5).
Experts (+-2 to 5): sniper 28.7 (z 4.4), rifle 17.9, scatter 13.6, swarm 13.4, arc 13.3, launcher 9.4, disc 8.9, flame 8.1, sticky 7.8; mech 9.7.
After it, not measured any more: car health 370 -> 400, arc dmg 5.4 -> 5.8 (arc was 11.4, 11.2, 10.4 in the three rounds).
**Open: the sniper in expert hands.** 29.6, 24.6, 28.7% at rates .95, .8, .74, although its damage on units fell by 45%: slower fire is not the lever. Range, or damage on players far away, is the next thing to try, best against real people.
