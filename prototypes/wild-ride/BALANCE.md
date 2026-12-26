# Plain balance: 4 vehicles x 5 weapons, no augments

How to repeat it: `node tools/arena.mjs run 40 out.jsonl seed=80000`, then `node tools/arena.mjs show out.jsonl` (`cells=1` for every vehicle with every weapon). `node tools/botlab.mjs SEED MIN` shows what each bot does in one match: speed, distance, hits, crashes.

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
