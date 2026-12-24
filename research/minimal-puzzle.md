# Minimal puzzle and strategy games

Researched 24 December 2026, 80 web calls (the full budget). Pages were read through a page-reading helper that returns reports, not raw text, so check a quote against its page before publishing it.

**Not reached**
- Zach Gage's GDC talk: the video wasn't watched, and the one full set of notes needs JavaScript. Findings on it rest on a Gigazine write-up, a blurb and a case study.
- The Threes email archive (asherv.com): access wasn't granted. Threes findings rest on press interviews with the makers.
- The Into the Breach GDC talk video, the Rock Paper Shotgun UI interview and the Gamasutra piece on failure.
- No source gave session lengths or retention curves for any game here.

Lines marked "from memory" weren't checked.

## Findings

1. **When a small game is dull, change its base rule instead of adding things.** Threes tried walls, arrows, a monster and power-ups. The makers later called these band-aids on a boring game. Stripping back to numbers led to "only twins can merge", which Vollmer says took the design from 10% to 90% complete.
   - *For us:* if the grey-box verb is dull after a day, rewrite the rule. No items until it's fun.
   - [PocketGamer.biz, making of Threes](https://www.pocketgamer.biz/fighting-the-monsters-the-making-of-threes). High.

2. **Show the consequence, and cut whatever can't be shown.** Subset dropped weapons that playtesters couldn't read. Ma: "We would sacrifice cool ideas for the sake of clarity every time." A short animation taught a weapon after three sentences of text had failed.
   - *For us:* preview the result of a move on the board itself. If a rule needs a sentence, cut the rule.
   - [Game Developer, UI interview](https://gamedeveloper.com/design/-i-into-the-breach-i-dev-on-ui-design-sacrifice-cool-ideas-for-the-sake-of-clarity-every-time-). High.

3. **Telegraphed threats make a loss feel earned.** Enemy intent became a core mechanic because the team wanted less randomness than FTL and deaths that felt like the player's fault. Ma notes that this pushes the game towards a puzzle.
   - *For us:* put randomness before the decision (what arrives), not after it (whether it works).
   - [Road to the IGF, Into the Breach](https://gamedeveloper.com/game-platforms/road-to-the-igf-subset-games-i-into-the-breach-i-). High.

4. **Survival or protection can be a better goal than killing.** Surviving a turn with little damage can matter more than a kill. A big final boss was dropped because the game is about defence, and some squads couldn't have killed one.
   - *For us:* a weak or unarmed player creates decisions without needing a weapon list.
   - [IGF interview](https://gamedeveloper.com/game-platforms/road-to-the-igf-subset-games-i-into-the-breach-i-), [FTL to Into the Breach](https://gamedeveloper.com/business/how-subset-games-made-the-jump-from-i-ftl-i-to-i-into-the-breach-i-). High.

5. **Shrink the board until space is the problem.** Brough prototyped Imbroglio at 5x5, found it "way too big", and shipped 4x4. He says the smaller grid solved several problems at once. 868-HACK used 6x6.
   - *For us:* start at 5x5 or 6x6 and try one size smaller. It also gives bigger touch targets at 360 px.
   - [Game Developer, Imbroglio](https://gamedeveloper.com/design/freedom-through-constraints-the-design-of-michael-brough-s-i-imbroglio-i-). High.

6. **Start from something people already know, then break one rule.** Really Bad Chess keeps the board and the moves and randomises only the pieces. Gage argues that a mobile audience knows balls, billiards, cards and dice, not game genres.
   - *For us:* the familiar object is the tutorial. One break only.
   - [Game Developer, Really Bad Chess](https://gamedeveloper.com/design/how-zach-gage-breaks-all-of-the-rules-in-i-really-bad-chess-i-), [familiar objects](https://gamedeveloper.com/design/using-familiar-objects-to-enhance-the-raw-accessibility-of-games). High.

7. **The idea is quick, the right kind of randomness is slow.** The Really Bad Chess prototype took 10 minutes and $25. Refining it took three to four months, including a generator that sometimes tries up to 10,000 boards to match a rank.
   - *For us:* generate many starts, score them with a bot, serve one that fits. Ban known-bad cases, as Gage banned front-row queens.
   - [Game Developer, Really Bad Chess](https://gamedeveloper.com/design/how-zach-gage-breaks-all-of-the-rules-in-i-really-bad-chess-i-). High.

8. **Design the screen in three reads.** First what grabs you, then the main rules, then details. Gage watches strangers play on the subway. Readable screens need less tutorial and are easier to watch and market.
   - *For us:* a stranger should be able to say what is happening from one still. Score and buttons are the third read.
   - [Gigazine on the talk](https://gigazine.net/gsc_news/en/20180501-game-design-subway-legibility), [case study](https://mgmarlow.pages.dev/words/2023-01-15-case-study-zach-gage). Medium: secondary accounts.

9. **One move should do two jobs.** In Hoplite, walking is also attacking: which enemies you hit depends on the hex you leave and the hex you enter. Every step is a position choice and an attack choice.
   - *For us:* with one thumb there's room for one verb, so that verb must carry both risk and reward.
   - [Tom Francis on Hoplite](https://www.pentadact.com/?p=6934). Medium: a designer's analysis, not the maker's.

10. **Generated starts and short sessions suit repeat play.** Mini Metro banned hand-built levels, heavy art and reliance on audio before prototyping. Its makers say it was designed to be played repeatedly. A playable web build at the front of their site built its audience.
    - *For us:* these are nearly our own limits, and they produced a hit. Put the playable game first.
    - [Mini Metro postmortem](https://www.gamedeveloper.com/audio/postmortem-dinosaur-polo-club-s-i-mini-metro-i-). High.

11. **A physical, visible limit explains failure without words.** Suika ends when fruit goes over the top of the box. Mini Metro is about stopping stations overcrowding. Suika also shows the next fruit and has no timer.
    - *For us:* the loss condition should be an object on screen filling up, not a number.
    - [Suika Game](https://en.wikipedia.org/wiki/Suika_Game), [MCV on Mini Metro](https://www.mcvuk.com/business/going-underground-the-story-of-dinosaur-polo-clubs-mini-metro). Medium.

12. **Approachable with a distant goal beats easy to finish.** 2048 came from roughly a weekend to five days of work. Cirulli said about 1% of some 100 million games were won. He had added animation because the earlier version was hard to follow without it.
    - *For us:* show a goal that most runs miss. Movement tweens are part of legibility, not polish.
    - [CNBC](https://www.cnbc.com/id/101526616), [Hey, Good Game](https://www.hey.gg/blog/2048), [TechCrunch](https://techcrunch.com/?p=977218). High for his account; the counts vary by source.

13. **Information can be the reward.** In Cinco Paus you learn what a wand does by using it, so each turn is a safe weak move or a gamble that teaches you something. Brough says a lot of space isn't needed for interesting interactions.
    - *For us:* a guess should pay out knowledge even when it misses.
    - [Game Developer, Cinco Paus](https://www.gamedeveloper.com/design/how-michael-brough-s-love-of-exploring-a-single-game-mechanic-beget-i-cinco-paus-i-). High.

14. **Let the player choose when to cash in.** Into the Breach moved from a run length set at the start to choosing mid-run between the finale and another island.
    - *For us:* a "one more, or bank it now" choice gives a short run its own rising curve.
    - [FTL to Into the Breach](https://gamedeveloper.com/business/how-subset-games-made-the-jump-from-i-ftl-i-to-i-into-the-breach-i-). High.

15. **Rigged randomness is a trust risk.** A developer who decompiled Block Blast says it can deal unplaceable pieces to trigger a revive ad. The studio describes such things as experiments. The claim got over 15 million views. The game still reports 70 million daily players, so this harms trust, not provably reach.
    - *For us:* a seeded, fixed deal that ignores the player's score, and say so.
    - [The Star](https://www.thestar.com.my/tech/tech-news/2026/10/28/is-block-blast-rigged-a-developer-decompiled-the-viral-game-to-find-out), [studio figures](https://www.businesswire.com/news/home/20260108572322/en/Block-Blast-Scales-to-70M-DAU-as-Hungry-Studio-Runs-Over-10000-Experiments-in-a-Single-Year). Medium: one person's decompile.

## Conflicts

- **No luck or some luck?** Into the Breach reduced it (3); Suika and Really Bad Chess live on it (7, 11). Both agree on placement: luck sets up the problem. Cut luck in the outcome of a move when a loss must feel fair. Suika's bounce is the exception, and it works because the mess stays visible.
- **Depth or ease?** The Threes team spent 14 months and called 2048 a simpler, easier form of their game ([TechCrunch](https://techcrunch.com/?p=979943)). 2048 took days, was free and open, and spread further. Ease and a free web page win reach. Threes still reached number one in 60 countries as a paid app, so depth can win sales.
- **Few rules or explained rules?** Gage and Subset want the screen to teach. Cinco Paus deliberately explains little, and many store reviewers were frustrated. Mystery suits a devoted audience, not a 3-second hook.
- **Add or strip?** Threes improved by stripping. Triple Town improved by adding a poker-style set rule. The useful line: change the core rule, don't bolt on exceptions.
- **Trust taste or test?** Ma and Davis threw out builds on judgement. Block Blast's studio runs over 50 tests a week and says about 97% fail ([mobilegamer.biz](https://mobilegamer.biz/block-blast-maker-hungry-studio-a-b-tested-its-way-to-the-top-of-the-charts/)). With no audience yet, we have only taste, a bot and a few strangers.
- **Source clashes:** 2048's making is "a weekend" in the press and about five days in Cirulli's account. Mini Metro's jam origin is Ludum Dare 26 according to its makers; MCV also mentions a later jam.

## Games studied

| Game | Core verb | Choice every few seconds | Why people replay | What changed in development |
|---|---|---|---|---|
| Threes | Slide | Which way to shift everything without splitting pairs | Beating your best tile | Walls, monster, power-ups and food art cut; twins-only merge added; 14 months |
| 2048 | Slide | Keep order or take a merge now | A goal about 1% of games reach | Remix of an earlier clone; animation and warm colours added; touch and best score came from contributors |
| Into the Breach | Push | Which threat to redirect, which damage to accept | Squads, islands, no-damage turns | City-building, research and events cut, about 60% of the game; almost 4 years |
| Mini Metro | Draw a line | Which station to connect or reroute | New growth pattern each run | From weekend jam to full visual redesign; free-to-play rejected |
| Hoplite | Step | Which enemies this step hits and exposes you to | Self-imposed achievements such as a 150-turn run | Began as a seven-day roguelike; no maker account of later changes found |
| Really Bad Chess | Move a piece | Ordinary chess choices with absurd armies | Every start differs; rank rises | Rank system and board generator added; front-row queens banned |
| Imbroglio | Step and fight | Which tile's weapon to fight from | High score, rebuilding the board | 5x5 cut to 4x4; one weapon's growth rule became the rule for all |
| Suika Game | Drop | Where to drop, given the next fruit | Score marks such as 3,000; streamers | Projector app, then Switch; multiplayer added later |
| Dorfromantik | Place a tile | Match edges now or save a gap for a quest | New map each time, unlocks | One of 10+ prototypes; quests moved onto the board |
| Block Blast | Place a piece | Clear now or keep space | High score | Constant A/B testing; grew to several modes |
| **Triple Town** (under-earned) | Place and merge | Where to build the next set | Doing better without paying | Kindle to web to mobile; rushed by clones. The studio said it wasn't the big success people assumed ([PocketGamer.biz](https://www.pocketgamer.biz/gdc-2013-triple-town-not-the-massive-success-people-think-it-is-admits-spry-fox)) |
| **Panda Poet** (failed twice) | Spell | Which letters to use | Little evidence | Two versions preceded Alphabear, which the studio feared would be "the third failure". Alphabear was losing players until late fixes; its shareable talking bears drove its spread ([Alphabear talk](https://www.pocketgamer.biz/david-edery-alphabear-postmortem/)) |

Triple Town's and Panda Poet's problems were earnings and retention. Neither proves that the rule itself was bad.

## Candidates

Novelty was checked with one search each for the first five, from titles and snippets, plus one page read. The sixth wasn't searched. None has been played or simulated.

### 1. `kingbait`: make them hit each other
- **Hook:** You're a lone king with no attacks. Every piece pounces on the square you just left.
- **Familiar / twist:** Chess pieces and moves / they strike where you *were*, and pieces that land together smash.
- **Verb:** Step one square.
- **Rules:** On a 6x6 board, pieces that can reach you light up their path. You step. They all travel to your old square, and two or more arriving together are destroyed. A lone attacker lands and stays there, right beside you. New pieces arrive on squares marked a turn ahead.
- **Choice:** Leave now, or stand where a second piece will also see you.
- **Losing:** You step into a lit path, or no unlit square is left. The paths were painted before you moved.
- **Run 10 v run 1:** You herd pieces for three- and four-way smashes. Unlocked arrival sets change the mix, such as all knights or two queens.
- **Still:** A tiny king with bright lines converging on it from every side.
- **Controls:** Swipe or tap a neighbouring square / click or arrow keys.
- **From:** 2, 3, 4, 5, 6, 9.
- **Closest:** [King Chesscape](https://arhundev.itch.io/king-chesscape) (dodge chess pieces; its page doesn't say whether they can destroy each other), Robots/Daleks (chasers collide) and Shotgun King (armed king), the last two from memory. The difference is aiming several real chess lines at one square.
- **Cheapest test:** Paper board and a chess set, 15 minutes. It fails if fleeing the nearest piece works as well as baiting, or if players can't predict a smash by turn 5.

### 2. `tipping-point`: one more domino, or tip it now?
- **Hook:** Build a domino run, then knock it down before you trap yourself.
- **Familiar / twist:** Matching dominoes and toppling dominoes / they are the same line.
- **Verb:** Place.
- **Rules:** A 6x6 grid and three visible dominoes. Extend the line from its open end with a matching number. Tap the first tile at any time to topple everything. The score grows with the square of the length and the squares clear. Each topple leaves one fallen tile as rubble.
- **Choice:** Which domino, which way to bend, and whether to bank.
- **Losing:** No domino fits and the standing line is too short to topple (under 4). The blocked end flashes.
- **Run 10 v run 1:** You plan spirals and save doubles for forks. Unlocks are tiles with one clear job, such as a splitter or a bridge.
- **Still:** A long spiral mid-collapse, half standing and half fallen.
- **Controls:** Drag, or tap a domino then a square; tap the first tile to topple / the same with a mouse.
- **From:** 1, 2, 5, 6, 12, 14.
- **Closest:** Domino solitaires ([Pagat](https://pagat.com/domino/solitaire)), DOMISNAKE on Steam (seen in search only, so check it first) and Snake for the self-trapping. The difference is choosing when to topple.
- **Cheapest test:** Real dominoes on a drawn grid. It fails if players always bank at the same length, or if the topple animation isn't worth repeating in grey boxes.

### 3. `burnt-pocket`: your cue ball makes the next hole
- **Hook:** Pool with one pocket, and it moves to wherever your cue ball stops.
- **Familiar / twist:** Pool / every shot also chooses the next target.
- **Verb:** Aim and shoot.
- **Rules:** When the balls stop, the pocket opens where the cue ball rests, and the cue ball moves to where the old pocket was. Every shot adds a ball at a spot marked in advance. The rack at the edge has room for 12.
- **Choice:** Take the easy pot, or leave the cue ball near a cluster for the next one.
- **Losing:** The table reaches 12 balls. The rack fills visibly.
- **Run 10 v run 1:** You play for position and clear clusters. Unlocked balls behave differently, such as heavy, splitting or sticky.
- **Still:** One glowing hole in a small crowded table with a dotted aim line.
- **Controls:** Drag back anywhere and release / the same with a mouse.
- **From:** 2, 6, 8, 9, 11.
- **Closest:** Pocket-Run Pool and other solo pool games. The search showed no moving-pocket rule in titles or snippets, but the games weren't opened.
- **Cheapest test:** A grey-box table with real physics, one evening. It fails if players ignore where the cue ball stops, or if waiting for balls to settle takes over 3 seconds.

### 4. `loose-ladders`: snakes and ladders with choices
- **Hook:** You pick the die. The snakes move too.
- **Familiar / twist:** Snakes and ladders / three visible dice, and the snakes slide after each turn.
- **Verb:** Pick a die.
- **Rules:** The board scrolls upward. Use one of three dice and a new one is dealt. Each snake then slides one square the way it faces. Water rises one row every few turns.
- **Choice:** Spend the big die now, or set up a ladder two turns away.
- **Losing:** The water reaches you, often after a snake you chose to risk. Each die previews its landing square.
- **Run 10 v run 1:** You chain ladders and ride snakes on purpose to reach a better one. Unlocked dice have distinct jobs, such as odd-only, backward or copy.
- **Still:** A crooked board of snakes with water lapping at the lowest row.
- **Controls:** Tap one of three dice / click or keys 1 to 3.
- **From:** 3, 6, 7, 11, 12.
- **Closest:** Existing digital snakes and ladders. The search found variants and I didn't open them.
- **Cheapest test:** A bot comparison: random, greedy and three-turn lookahead. It fails if lookahead doesn't climb clearly further than greedy, because then the choice is fake.

### 5. `sonar-fog`: shrink the places it could be
- **Hook:** You can't see the submarine. You can see everywhere it might be.
- **Familiar / twist:** Battleship / the target moves, and the game draws every possible position.
- **Verb:** Drop a charge.
- **Rules:** A 7x7 sea. A miss tells you the distance to the submarine, so the fog shrinks to the matching squares. Then the submarine moves one square and the fog spreads. It's heading for your harbour.
- **Choice:** Drop where you'd learn most, or where you might hit.
- **Losing:** The submarine reaches harbour. A replay shows its real path through your fog.
- **Run 10 v run 1:** You trap fog against coastlines. Later hunts add islands, a second submarine and charges with different shapes.
- **Still:** Glowing fog squeezed into a corner beside a tiny harbour.
- **Controls:** Tap a square / click.
- **From:** 2, 5, 6, 8, 11, 13.
- **Closest:** Battleship, Sub Search and Subhunt on itch.io (not opened). The difference is that the game does the bookkeeping and makes the uncertainty the thing you play with.
- **Cheapest test:** A bot plus five players. It fails if the best square is always the middle of the fog, or if losses are called bad luck.

### 6. `top-floor`: success makes the job harder
- **Hook:** One lift. Every full load you deliver adds a floor.
- **Familiar / twist:** A lift in a building / you build your own problem.
- **Verb:** Send the lift.
- **Rules:** People wait on landings, each showing the symbol of their floor. Tap a floor and the lift goes there, picking up and dropping off on the way. It holds four. Real time. Each floor has room for six.
- **Choice:** Finish this trip, or turn back for a landing about to overflow.
- **Losing:** A landing overflows. Its row fills and shakes for several seconds first.
- **Run 10 v run 1:** You batch trips and choose when to grow. Unlocks change the building, such as a sky lobby, express doors or a second small lift.
- **Still:** A tall, thin, glowing tower in cross-section with one overcrowded floor.
- **Controls:** Tap a floor / click or arrow keys.
- **From:** 4, 6, 8, 10, 11.
- **Closest:** Mini Metro for the pressure; Elevator Saga and SimTower (from memory). The difference is growth caused by your own deliveries. This is the weakest on novelty.
- **Cheapest test:** Grey boxes and a bot that sweeps up and down. It fails if the sweep does as well as a person.

**Build order:** `kingbait`, `tipping-point`, `burnt-pocket`, then the rest.

### Dropped while attacking the list
- **Fixed-length rope around moving sheep:** crowded. One search turned up [enclose.horse](https://enclose.horse/) and several loop-jam herding games, such as Made Ewe Loop and Shepherds Loop.
- **Folding a paper grid so equal numbers merge:** a 2048 variant that needs explaining.
- **Cards into columns that clear at 21:** many versions exist (from memory).
- **Minesweeper where you lay the mines:** existing reversals and roguelikes (from memory), and it assumes Minesweeper knowledge.
- **One train line of fixed length:** Mini Metro with a handicap.

## Kill list

- **Another sliding merge game.** Clones of Threes appeared within three weeks of its release and dozens followed ([TechCrunch](https://techcrunch.com/?p=979943)). The space is full, and the originals are free or known.
- **Another drop-and-merge physics game.** In October 2023 more than half of Japan's top five free iOS games were reported to be Suika fakes ([Wikipedia](https://en.wikipedia.org/wiki/Suika_Game)).
- **Another block-placement grid.** Block Blast's studio itself called the casual market saturated and credits heavy paid advertising for its growth ([mobilegamer.biz](https://mobilegamer.biz/block-blast-maker-hungry-studio-a-b-tested-its-way-to-the-top-of-the-charts/)).
- **A strategy layer around a small tactics game.** Subset repeatedly threw out months of work on one and cut about 60% of the game ([PC Gamer](https://www.pcgamer.com/au/into-the-breach-originally-had-city-building-and-tech-trees-creators-reveal/)).
- **Power-ups to rescue a dull grid.** See finding 1.
- **Secretly adjusting the deal to keep people playing.** See finding 15. It would also break the daily seed.
- **Energy timers.** Triple Town's designer said its turn limit restricts people from playing, and players resented the store ([making of](https://www.pocketgamer.biz/feature/40406/colonisation-cloning-and-rethinking-genre-the-making-of-triple-town/), [studio head](https://gamedeveloper.com/business/free-to-play-tips-from-i-triple-town-i-s-studio-head)). The brief bans them too.
- **Rules hidden for mystery.** Cinco Paus frustrated many reviewers (13), and our game has 3 seconds.
