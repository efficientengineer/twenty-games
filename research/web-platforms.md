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

Ranked, strongest first. All are untested ideas. Existing games marked "title only" turned up in search but I didn't open their pages.

### 1. `bad-floor`
- **Hook:** You are the trap room. Drop the floor under the heroes, but survivors remember.
- **Familiar thing and twist:** a trap-filled platform level, played from the level's side. Anyone who sees a trap fire will jump that spot from then on.
- **Core verb:** tap a trap to spring it.
- **Choice every few seconds:** spring now for one sure hero, or wait for three to bunch up and risk one reaching the door.
- **Losing, and why:** three heroes reach the door. Each escape replays for a second, showing the trap that hero had learned.
- **Run 10 against run 1:** the player plans the order in which to reveal traps and baits heroes into jumping onto a second one. Unlocks add traps with new uses (spring, swinging sign, fake door) and heroes who copy, dawdle or panic.
- **Still:** a bright cutaway room, a queue of tiny heroes in mid-stride, one square of floor gone and a leg vanishing into it.
- **Controls:** thumb taps the trap; mouse clicks it. Whole room fits in portrait on stacked floors.
- **From findings:** 3, 5, 6, 8, 11.
- **Closest games:** Level Devil (you're the victim there); Trap Loop (title only). Dungeon-defence games also have you set traps, but are about building beforehand (from memory). The difference here is live timing against a crowd that learns.
- **Cheapest test:** one room, five floor tiles, box heroes. Give it to five people without a word. It fails if they tap as soon as anyone steps on a tile and never wait for a bunch.

### 2. `last-wheel`
- **Hook:** Your truck is your fuel. Blow off the back to jump the gap.
- **Familiar thing and twist:** a bumpy physics drive, but the only boost comes from ejecting a piece of your own vehicle.
- **Core verb:** tap to eject the rearmost section. The truck drives itself.
- **Choice every few seconds:** spend a section on this gap or shortcut, or try to roll through and keep it. A long truck is stable but heavy; a short one is quick and flips.
- **Losing, and why:** the cab lands upside down, or meets a gap with nothing left to eject. The wreckage behind you shows where you spent it all.
- **Run 10 against run 1:** the player saves sections, times ejections in mid-air to rotate, and steers ejected parts into obstacles. Unlocks are section types with different kicks (spring, balloon, fireworks, anchor), chosen in order before a run.
- **Still:** half a truck in mid-air over a canyon, its back end exploding away behind it.
- **Controls:** one tap anywhere; click or space.
- **From findings:** 5, 7 (you start with nine sections, at your strongest), 8, 9, 11.
- **Closest games:** Drive Mad (balance with throttle) and BMG Ragdoll Car Race (damage is spectacle). Here damage is the resource and there is no throttle. Escape Velocity (title only) should be checked.
- **Cheapest test:** grey rectangles, one hill, three gaps. It fails if ejecting isn't enjoyable on flat ground, or if saving sections never beats spending them at once.

### 3. `ink-debt`
- **Hook:** Draw a ramp, sink the ball. Every line you ever drew stays.
- **Familiar thing and twist:** draw a line to guide a falling ball into a cup, but nothing is erased and the cup moves. Your old answers become the maze.
- **Core verb:** draw one stroke.
- **Choice every few seconds:** a long safe ramp that clutters the page, or a short risky flick that leaves room.
- **Losing, and why:** three balls miss. The ball's path stays drawn, so you see which of your own lines threw it off.
- **Run 10 against run 1:** the player reuses old lines and draws for the next cup as well as this one. Unlocks are inks: bouncy, slippery, one-way, burns after one touch.
- **Still:** a white page with a dense, bright tangle of strokes, one ball threading it towards a cup.
- **Controls:** drag with thumb or mouse. The ball drops from the top, out of the thumb's way.
- **From findings:** 5, 9, 11, 12, 13.
- **Closest games:** Draw into Cup and SketchBump (titles only) and other draw-a-line puzzles, a crowded group with separate levels as far as I know. The difference is one continuous page that fills with your own mistakes.
- **Cheapest test:** one ball, one moving cup, permanent lines. It fails if by round eight people say the page is unfair rather than blaming their own lines, or if one scribbled funnel always wins.

### 4. `room-on-the-raft`
- **Hook:** Everyone wants on your raft. Say yes until it tips.
- **Familiar thing and twist:** yes-or-no visitor requests, but each yes is a body with weight that moves about.
- **Core verb:** tap the left or right of the raft to seat the next swimmer there. Doing nothing is a no.
- **Choice every few seconds:** take this passenger, on which side, or let them drift past. Every passenger aboard pays at the next dock, so greed is visible.
- **Losing, and why:** the raft tips over. The tilt is the only meter, and the last passenger to move is in full view.
- **Run 10 against run 1:** the player knows habits: the seal slides downhill, the goat walks to the highest edge, birds leave together when startled. Unlocks are raft shapes and new passengers with one physical habit each.
- **Still:** a small raft at a steep angle, piled with worried animals, a bear in the water politely raising a paw.
- **Controls:** thumb taps left or right half of the screen; mouse click or arrow keys.
- **From findings:** 5, 6, 10, 11, 12.
- **Closest games:** Sort the Court (consequences are kingdom stats) and [Too Large for the Barge](https://alackaday-games.itch.io/too-large-for-the-barge), an untimed puzzle about working out animal weights and balancing two sides. That is close. The real differences are live flow, refusing passengers, and passengers who move after boarding. If the last one is cut, drop the game.
- **Cheapest test:** a tilting plank and three passenger types. It fails if people simply alternate left and right and survive.

### 5. `snowball-in-july`
- **Hook:** You start enormous. Everything you smash makes you smaller.
- **Familiar thing and twist:** a grow-bigger rolling game run backwards. Size is what you spend, not what you collect.
- **Core verb:** drag to roll.
- **Choice every few seconds:** smash this for points and lose size, or go round. Big breaks walls and small fits alleys, and each opens different routes.
- **Losing, and why:** you melt to nothing. The wet trail thins along your whole route, so the costly stretches are visible.
- **Run 10 against run 1:** the player chooses what to break while still big and finishes through small gaps. Shade slows melting and ice carts restore some size. Unlocks change the core left at the centre (rock, magnet, spring).
- **Still:** a house-sized snowball looming over a sunny beach town, parasols flying.
- **Controls:** drag anywhere to steer; mouse drag.
- **From findings:** 7, 9, 11, 13.
- **Closest games:** Hole.io and Snowball Evolution (title only) are about growing. [MeltDown!](https://calistusjay.itch.io/meltdown) is a snowman stealth adventure with a melt meter and shade, so shade alone is not new. The difference is smashing as spending.
- **Cheapest test:** a shrinking circle and boxes of three sizes, 90 seconds. It fails if shrinking feels like punishment, or if smashing everything in reach scores as well as choosing.

### 6. `sticker-case`
- **Hook:** Peel a sticker, slap it on your suitcase. Don't run out of suitcase.
- **Familiar thing and twist:** peel from a messy pile, but stickers go wherever you like on one shared surface instead of into a tray.
- **Core verb:** drag a sticker from the pile to the case.
- **Choice every few seconds:** which sticker to peel, since that frees the ones beneath, and where to put it. Three touching stickers of one colour peel off together and give the space back.
- **Losing, and why:** the last free sticker doesn't fit. Its outline flashes over the full case.
- **Run 10 against run 1:** the player reads two layers down the pile and leaves gaps shaped for awkward pieces. Unlocks are stickers with rules: foil matches any colour, a big one pays more, a scratch-off reveals the pile.
- **Still:** a battered suitcase packed edge to edge with bold, coloured shapes, one corner curling up.
- **Controls:** drag with thumb or mouse, with the held sticker drawn above the thumb.
- **From findings:** 10 (puzzles hold visits longest), 11, 13.
- **Closest games:** Sticker Jam and Sticker Away, which appear from their titles to be sorting games (pages not opened), and merge-in-a-box games such as Suika Game (from memory). The difference is free placement and gaps of your own making. This is the weakest candidate: the field is crowded and the three-touching rule must be discovered.
- **Cheapest test:** flat shapes, four colours, one pile. It fails if a new player hasn't found the clearing rule within 20 seconds, or always uses the nearest gap.

## What I dropped from my own list

- **One-button swinging with a new skin:** a Stickman Hook clone.
- **Platformer with hidden traps:** Level Devil already owns it. Turned round, it became `bad-floor`.
- **Throttle-balancing car with odd vehicles:** Drive Mad with different art. Replaced by `last-wheel`.
- **Yes-or-no ruler with four meters:** Sort the Court again, and it relies on reading. Replaced by weight and tilt in `room-on-the-raft`.
- **Raft puzzle about animal weights:** Too Large for the Barge already does this, so passengers now move and arrive live.

## Kill list

- **Dress-up or salon game.** Huge on Poki and Playables, but Vortella's success came with 3D worlds, multiplayer and constant new content. We have no network, little art volume, and it has no natural way to lose. (9, 13)
- **Idle or tycoon game.** Average plays are long, at 15 minutes, and the pleasure is accumulation. In a 1 to 5 minute run it ends before it pays off. (10)
- **Multiplayer .io arena.** Breaks the no-network rule, and Mediacube ranks multiplayer among the weakest on Playables. (13)
- **Story game with a clever ending.** Flufftopia's web version was pulled because players skipped the text and disliked the end. (3)
- **Abstract strategy board.** Larss IO had 0.4% click-through; its maker blamed an unreadable cover and too many options. One case, so it's a warning rather than proof. (11)
- **Cute-looking game that is secretly hard.** Tiny Kingdom's developer blames that mismatch for a weak launch. (15)
- **Straight Drive Mad or Level Devil imitation.** Each has a dominant original with years of levels behind it. (6, 8)
- **Dark, muted atmosphere piece as a broad-audience game.** Poki says such art struggles to be noticed. It may still suit itch. (11)
- **Slow-start upgrade game.** Starting weak wastes the seconds in which players decide to leave. (7)

## Gaps in the evidence

- **Nothing here isolates run length or restart speed.** Platforms measure visits, so no source shows that 1 to 5 minute runs perform better or worse, or how many runs people play.
- **Failures are under-reported.** Platforms publish winners. Two failure accounts, a [solo tower defence launch](https://itch.io/t/6645181/launch-week-postmortem-solo-browser-td-product-hunt-a-portal-rejection-and-a-flagged-show-hn-numbers-inside) and a [664-play game](https://medium.com/@froessell/my-claude-code-game-got-664-plays-and-earned-0-fewer-than-2-in-100-players-came-back-the-next-day-4997c2e825ec), couldn't be opened.
- **Poki doesn't publish its pass marks.** Its [Web Fit page](https://sdk.poki.com/web-fit-help) names click-through, playtime and conversion, without thresholds.
- **YouTube publishes requirements, not performance.** No official retention or playtime figures turned up. Play counts come from third parties.
- **itch.io publishes no benchmarks that I found.** That section rests on one outside survey.
- **No full design account for Drive Mad or Level Devil,** the two most relevant hits. I found short quotes only. The Poki-hosted copy of a CrazyGames interview led to an empty preview page.
- **Novelty checks are shallow.** One search per candidate and two pages opened. Check the title-only games before building.
