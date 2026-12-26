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
