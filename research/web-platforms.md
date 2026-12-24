# Web platforms: what Poki, CrazyGames, itch.io and YouTube Playables publish

Researched 24 December 2026.

**How far to trust this.** Pages were read through a page-reading tool that returned detailed notes, many from stored copies a few hours to weeks old. I haven't played the games for this study. Poki, CrazyGames, Mediacube and Playgama all gain from developers believing them, so "high" below means "the maker's or platform's own account", not "independently checked". None of them publishes a controlled study, and most give no sample size.

**What a "play" is.** On CrazyGames a play lasts until the player leaves the page or is idle for 30 minutes ([data dictionary](https://docs.crazygames.com/resources/data-dictionary/)). "Average playtime 9 minutes" is therefore a whole visit, not one run. For runs of 1 to 5 minutes it means roughly 2 to 9 runs per visit.

## Findings

1. **Load time decides whether there is a player at all.** The Stickman Hook port went from 40 MB and a 29.5 s median load to 6 MB and 3.7 s; the share of clickers who started playing rose from 50% to 72%. Poki reports this as 22% more plays, but 50 to 72 is 22 percentage points, so the wording is unclear.
   - *For us:* the 5 MB cap is right, and code-made art should land far below it. Treat every load second as lost players.
   - Source: [Poki, high-quality browser game](https://poki.com/blog/what-makes-high-quality-browser-game). Confidence: high.

2. **Good conversion to play is about 70 to 80%.** Cannon Clash's developer calls 70% solid and 80% exceptional, and reached 81% at 2.4 MB. CrazyGames says top titles pass 80%, counting only visitors who play for at least a minute.
   - *For us:* the first minute is the test. Being loaded isn't enough.
   - Sources: [Cannon Clash](https://poki.com/blog/how-we-made-cannon-clash-load-fast-and-boosted-conversion), [CrazyGames Basic Launch](https://docs.crazygames.com/resources/basic-launch-metrics/). Confidence: high.

3. **Text in front of play drives people out.** About half of Vortella's Dress Up testers left at a text pop-up, even one offering a gift. Cannon Clash cut its story intro after playtests, and Poki's docs tell developers to skip title screens and level selects for new players.
   - *For us:* no words before the first input. Teach by letting the first action work.
   - Sources: [Vortella's Dress Up](https://poki.com/blog/i-quit-my-job-to-make-a-dress-up-web-game-and-it-blew-up), [Poki easy access](https://developers.poki.com/guide/easy-access). Confidence: high.

4. **Removing friction has beaten adding content.** Mibbon cut tutorial steps in Swarm Assault and sessions went from 1 to 2 minutes up to 7. OnRush locked the mouse while shooting and engagement went from about 2 minutes to 10. BMG Ragdoll Car Race made its physics friendlier and went from 2.5 minutes to 4.
   - *For us:* when a prototype loses people, look for the confusing input before adding a system. These are single before-and-after figures, not controlled tests.
   - Sources: [Mibbon](https://poki.com/blog/developer-spotlight-mibbon), [OnRush](https://poki.com/blog/higher-success-rates-with-playtests), [BMG](https://playgama.com/blog/main/10m-gameplays-in-two-months-how-bmg-ragdoll-car-race-scaled-on-youtube-playables-with-playgama/). Confidence: high on what they report, medium on cause.

5. **One verb, with depth coming from how it's used.** The maker of Stickman Hook and 12 Blumgi games says his simplest games earn most, and that his attempt at a deeper one only became more complicated. Players found bounce and skip exploits in Stickman Hook; he kept them because people were proud of finding them.
   - *For us:* one input, and physics or rules loose enough to allow clever routes. Don't patch out a harmless exploit.
   - Sources: [Blumgi part 1](https://poki.com/blog/developer-spotlight-blumgi-games-part-1), [part 2](https://poki.com/blog/developer-spotlight-blumgi-games-part-2). Confidence: high (one developer, long record).

6. **Surprise and reward hold a broad audience better than difficulty.** Blumgi says challenge filters players out by skill. Level Devil kills constantly, yet its deaths are the joke: its maker says he aims for humour, and it holds 4.4 from 4.4 million votes on Poki.
   - *For us:* a loss should be funny or informative. Something unexpected should happen in every run.
   - Sources: [Blumgi part 2](https://poki.com/blog/developer-spotlight-blumgi-games-part-2), [App Store editorial](https://apps.apple.com/lb/ipad/story/id1732098061), [Level Devil on Poki](https://poki.com/en/g/level-devil). Confidence: high on the claims, medium on the general rule.

7. **Open strong.** Poki's principal engineer compares web players to TikTok viewers and suggests a survivors-style game hand over strong abilities for about 10 seconds, then take them away.
   - *For us:* start at a peak. "Weak now, fun later" is the wrong shape for a 2 minute run.
   - Source: [Poki, building web games in 2026](https://poki.com/blog/building-web-browser-games-2026). Confidence: medium (expert advice, no test data).

8. **Physical chaos with an instant retry is a proven web formula, and the winner takes most of it.** Drive Mad has 23.2% of plays among 154 car games on Poki US, nearly four times the next. Its developer calls it simple, funny and a bit chaotic, and fast restarts are cited. Platform games are 7% of titles but 30% of plays.
   - *For us:* use the ingredients (visible physics, comic failure, instant retry), not the format. A Drive Mad-like competes with Drive Mad.
   - Source: [Poki car games report](https://poki.com/blog/game-intelligence-car-games). Confidence: high on shares, medium on why.

9. **Freedom beat scripted rounds twice.** Vortella's early version had pass or fail scenarios; simpler sandbox builds held people longer. BMG found free driving with destruction was the core, not its scripted crash runs.
   - *For us:* give a run a space to mess about in and let the goal pull, rather than a list of tasks. Vortella's later 12 minute 40 second average also includes multiplayer and a larger world, so don't credit it to freedom alone.
   - Sources: [Vortella](https://poki.com/blog/i-quit-my-job-to-make-a-dress-up-web-game-and-it-blew-up), [BMG](https://playgama.com/blog/main/10m-gameplays-in-two-months-how-bmg-ragdoll-car-race-scaled-on-youtube-playables-with-playgama/). Confidence: medium.

10. **Next-day return is low in every casual genre, so win the visit first.** CrazyGames' top games by genre:

    | Genre | Average play | Day 1 return |
    |---|---|---|
    | Hypercasual | 8.6 min | 6% |
    | .io | 9 min | 5.7% |
    | Clicker | 15 min | 6.6% |
    | Puzzle | 21 min | 6.2% |

    - *For us:* "one more run" now matters more than a daily hook. A daily seed is a bonus for the few who return. Puzzles hold a visit longest.
    - Sources: [hypercasual and .io](https://docs.crazygames.com/resources/monetizing-hypercasual-io/), [clicker](https://docs.crazygames.com/resources/monetizing-clicker/), [puzzle](https://docs.crazygames.com/resources/monetizing-puzzle/). Confidence: high (platform data, but "top games", undated, no sample size).

11. **The picture has to explain the game when tiny.** Larss IO got 23 clicks from 6,100 impressions (0.4%). Its maker blames a cover that showed no pieces at carousel size, and the wrong category. Poki says bright, colourful art tends to earn more plays, while muted, dark or pixel art struggles to stand out. Blumgi uses few colours, high contrast and logo-like shapes.
    - *For us:* check a still at 200 x 112 px. If the verb can't be guessed, change the concept or the framing.
    - Sources: [Larss devlog](https://fxf8.itch.io/larss-io/devlog/1586849/launching-a-1v1-strategy-game-on-crazygames-04-ctr-and-what-im-learning), [Poki quality](https://poki.com/blog/what-makes-high-quality-browser-game), [Blumgi part 2](https://poki.com/blog/developer-spotlight-blumgi-games-part-2). Confidence: medium.

12. **Portrait and touch are half the job.** Blumgi saw players move from about 80% desktop to an even split. Poki requires every submission to work in portrait. YouTube requires all aspect ratios, and both touch and mouse for every interaction.
    - *For us:* design in portrait at 360 px first, then widen. Never depend on hover, right-click or a second finger.
    - Sources: [Blumgi part 2](https://poki.com/blog/developer-spotlight-blumgi-games-part-2), [Poki 2026](https://poki.com/blog/building-web-browser-games-2026), [YouTube design requirements](https://developers.google.com/youtube/gaming/playables/certification/requirements_design?hl=en). Confidence: high.

13. **On Playables, instantly readable toys and one-finger puzzles lead.** Mediacube ranks draw and one-finger puzzles as the strongest group among mid-2026 releases, and RPG, strategy and multiplayer as weakest. Independent counts of public play counters show crowd, growth, stealth and DIY toys on top: Tall Man Run 116M, Snake Clash 114M, Dessert DIY about 101M.
    - *For us:* drawing, dragging, growing and tidying need no explanation. The charts are full of established mobile publishers' games, so popularity isn't proof that the mechanic caused it.
    - Sources: [Mediacube mechanics](https://mediacube.io/en/blog/youtube-playables-game-mechanics), [TubeGames](https://playables.games/best/), [Playables Radar](https://playablesradar.com/games). Confidence: medium on counts, low on cause.

14. **itch.io rewards being playable in the browser, but attention is very uneven.** In a survey of 169 developers the median game had 1,582 views and 590 browser plays (37% of views); median downloads were about 7% of views. The mean was 24,428 browser plays, so a few hits carry the average.
    - *For us:* judge an itch test by plays per view, not raw plays. Low traffic alone doesn't show that a game is bad.
    - Source: [How To Market A Game survey](https://howtomarketagame.com/2025/05/12/benchmark-itch-io-traffic/). Confidence: medium (self-reported; some figures differ between its text and table).

15. **The same build can succeed on one site and fail on another.** SuperWEIRD's makers saw sessions of over an hour on itch and a few minutes on CrazyGames. Tiny Kingdom did well on itch, then sold weakly on Steam; its developer blames launch balance that was too hard and cozy marketing for a strategic game.
    - *For us:* a cute look promises a gentle game. Match the first minute to what the still promises.
    - Sources: [80.lv](https://80.lv/articles/how-this-indie-dev-kept-their-game-on-the-front-page-of-itch-for-an-entire-month), [itch to Steam](https://howtomarketagame.com/2025/05/22/more-games-that-made-the-itch-io-to-steam-transition/). Confidence: medium.

## Conflicts

- **Tutorial or none?** YouTube's [best practices](https://developers.google.com/youtube/gaming/playables/certification/best_practices_design) suggest a brief tutorial or onboarding level; Poki warns against text and pop-ups. Both work if the first level *is* the tutorial. YouTube also says not every game needs one. For one-verb games, follow Poki.
- **Simple or deep?** Blumgi says complexity is fatal on Poki. CrazyGames wants instant play plus layers of depth, and Poki praises Retro Bowl for exactly that. Blumgi is right about what you see in the first minute; CrazyGames is right about minute ten. Depth should come from combinations, not extra buttons.
- **Hard or gentle?** Blumgi prefers surprise to challenge, yet Level Devil and Drive Mad are built on failing. Difficulty works when deaths are quick, funny and cost seconds. It fails when a loss throws away progress.
- **Small or big download?** Accepted limits are generous: CrazyGames allows 50 MB at first load and YouTube 30 MiB. Successful examples are far smaller. Limits say what gets accepted, not what performs.
- **What should retention be?** CrazyGames' launch guide says strong games reach 10 to 15% next-day return, but its genre pages put top games near 6%. The guide describes strong individual games and the genre pages describe averages. Use 6% as normal and 10% as excellent.
- **Is multiplayer good?** Mediacube ranks it among the weakest on Playables; it lifted Vortella from about 8:30 to 10:36 on Poki. It helped a game people already understood. It doesn't rescue a cold start, and it doesn't fit our no-network rule.
- **Pixel art?** Poki says it stands out less; Gamblers Table, tagged pixel art, reached 10,000 wishlists from itch in about 18 days ([devlog](https://greenpixels.itch.io/gamblers-table/devlog/945763/wishlists-0-to-10000-in-just-three-weeks-)). itch's audience differs from Poki's. For a broad audience, go bright and bold.

## Games studied

"From memory" marks details that weren't in a page I could reach.

| Game | Core verb | Decision every few seconds | Why people replay | What changed in development | Result |
|---|---|---|---|---|---|
| [Stickman Hook](https://poki.com/blog/developer-spotlight-blumgi-games-part-2) | Hold to hook, release to fly | When to let go | Flow, plus bounce and skip routes players find | Unplanned exploits were kept; web version rebuilt from 40 MB to 6 MB | Its co-creator's most successful game |
| [Drive Mad](https://poki.com/blog/game-intelligence-car-games) | Drive forward or back | How much throttle keeps the car upright (from memory) | Comic crashes, fast restarts, short levels | No development account found | 23.2% of Poki US car-game plays |
| [Level Devil](https://poki.com/en/g/level-devil) | Run and jump | Rush, or test the ground | To see the next trick; over 200 very short levels; keys that need a deliberate death | Grew from a goal in the maker's earlier game that slowly moved off screen | 4.4 from 4.4M votes |
| [Sort the Court](https://poki.com/blog/developer-spotlight-graeme-borland) | Say yes or no | Accept this visitor's request? | Seeing consequences and new visitors | 72-hour jam game; web rebuild added quests, saves and very large buttons | 7M plays on launch platforms |
| [Cannon Clash](https://poki.com/blog/how-we-made-cannon-clash-load-fast-and-boosted-conversion) | Aim and fire cannons | Which target to fire at (inferred) | Waves that add one system at a time | Story intro and start menu removed; story moved into the world | 81% conversion; no playtime published |
| [Vortella's Dress Up](https://poki.com/blog/i-quit-my-job-to-make-a-dress-up-web-game-and-it-blew-up) | Walk about and pick clothes | What to wear next | Self-expression, later being voted on | Dropped scenarios, click-to-move and text pop-ups; added multiplayer | 16M plays a month, 12:40 average (May 2025) |
| [BMG Ragdoll Car Race](https://playgama.com/blog/main/10m-gameplays-in-two-months-how-bmg-ragdoll-car-race-scaled-on-youtube-playables-with-playgama/) | Drive and smash | Hold the line or cause a crash (inferred) | Cars coming apart | Physics simplified; 2.5 to 4 minute sessions | Rejected by Poki, small on Yandex, then 10M plays on Playables |
| [Tiny Kingdom](https://howtomarketagame.com/2025/05/22/more-games-that-made-the-itch-io-to-steam-transition/) (**underperformed**) | Place city cards | Which card to place (inferred) | Strategic building; over 1 hour median demo play | Grew from a jam prototype; developer says launch was too hardcore for its cozy pitch | 141,000 itch browser plays, then 107 Steam reviews |
| [Larss IO](https://fxf8.itch.io/larss-io/devlog/1586849/launching-a-1v1-strategy-game-on-crazygames-04-ctr-and-what-im-learning) (**weak launch**) | Place block pieces on a shared board | Clear cells or block the rival | Deterministic mastery | Maker planned a new cover, a quick-match button and a shorter tutorial | 0.4% click rate, 4:19 average on day 2; final decision not found |
| [Flufftopia](https://www.gamedeveloper.com/business/flufftopia-postmortem-an-itch-io-game-by-the-numbers) (**web version pulled**) | Buy buildings, assign workers | What to buy next | Little replay: a 20 to 30 minute story with a turn | Second mode and saves cut before release | 2,727 downloads in about 4 weeks; web players skipped the text the ending relied on |

Also relevant: Reef by Numbers was turned down after CrazyGames' trial for missing its benchmarks, with a 16 MB first download and about 25 s to playable. That comes from [an AI-written post by its own studio](https://dev.to/askbobbin/what-crazygames-poki-and-playgama-publish-about-first-load-size-and-loading-time-2hmd), so confidence is low.

## Candidates

CANDIDATES_HERE
