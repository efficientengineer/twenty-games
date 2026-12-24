# Daily and social: what brings people back without pressure

Scope: daily puzzles, shareable results, io games, incremental games, score chasing. Researched 24 December 2026, about 80 web calls (the cap).

How to read this: pages were read through a fetch tool that returns extracts and reports. "Partial" means the tool cut the page off. Prior-art checks on the candidates are mostly search listings, not play sessions, and say so. Links are to the page read.

## Findings

**1. A hard daily limit made Wordle social, and the social part was not planned.**
The 2013 prototype was endless. Josh Wardle moved to one a day after playing the New York Times' daily puzzles, wanted about "three minutes of your time a day", and found that everyone sharing one puzzle created the conversation.
*For us:* the daily seed is a separate, single event with one shared answer to talk about. Endless runs sit beside it and never count toward it.
Source: [Game Developer on Wardle's GDC talk](https://www.gamedeveloper.com/marketing/josh-wardle-reflects-on-the-the-unconventional-road-to-wordle-s-success), [PocketGamer.biz](https://www.pocketgamer.biz/news/78481/gdc-josh-wardle-shares-his-incorrect-tips-for-wordles-success/). Confidence: high.

**2. Players invented the share grid. It shows the path, not the answer.**
Players typed their results in emoji by hand and Wardle then built it in. He left the link out because it made the grid look "crappy", and because he was uneasy pushing people to share for the game's benefit. The Times later noted how many Connections players share their similar colour-block result.
*For us:* the share text should be a small picture of how the run went, spoiler-free, readable by a non-player. A bare score is weak. In playtests, look for what people describe or screenshot unprompted and build that.
Source: [Axios](https://www.axios.com/2022/03/25/wordle-wordlist-josh-wardle-gdc), [Game Developer](https://www.gamedeveloper.com/marketing/josh-wardle-reflects-on-the-the-unconventional-road-to-wordle-s-success), [Nieman Lab](https://www.niemanlab.org/2023/09/the-new-york-times-finds-a-match-with-the-word-game-connections/). Confidence: high on origin; medium on why it spreads.

**3. Losing to something you could not have known feels like cheating.**
Wordle began with about 13,000 words. Rare ones turned deduction into blind guessing, and Wardle worried a new player would feel "cheated". Algorithms failed to filter the list; his partner sorted it by hand by whether she knew each word.
*For us:* on the losing screen, everything needed to win must already have been visible. Seeded content needs a filter for solvable and familiar, not just random.
Source: [Game Developer](https://www.gamedeveloper.com/marketing/josh-wardle-reflects-on-the-the-unconventional-road-to-wordle-s-success), [Kotaku](https://kotaku.com/wordle-development-prototype-josh-wardle-nyt-new-york-t-1848704099). Confidence: high.

**4. Overlap makes depth out of simple parts.**
Connections gets its difficulty from words that plausibly fit several groups. Joel Fagliano, who tests and edits the boards: "More overlap makes a harder puzzle." Wyna Liu adds that a board that is too easy gives no sense of accomplishment. One board takes her about two hours.
*For us:* get difficulty from objects that belong to two or three sets at once, before adding speed or new object types. Pieces should be instantly readable alone and ambiguous together.
Source: [IEEE Spectrum](https://spectrum.ieee.org/connections-puzzle), [Slate](https://slate.com/life/2024/07/connections-nyt-today-wordle-wyna-liu.html), [NYU](https://tisch.nyu.edu/itp/news/fall-2024/connecting-with-the-editor-of-connections--wyna-liu--14). Confidence: high.

**5. io games hold together when success makes you exposed.**
Matheus Valadares, who made Agar.io, says the more successful you are, the bigger a target you become. In Agar.io mass decays over time. In Slither.io, boosting burns your own length and drops it as food, and a small snake kills a large one if the large one's head touches its body.
*For us:* score, health and threat can be one visible object. Let the player spend score for safety. No server needed for that part.
Source: [Apple's .io story, with Valadares](https://apps.apple.com/ca/story/id1273615890), [Slither.io](https://en.wikipedia.org/wiki/Slither.io), [Agar.io](https://en.wikipedia.org/wiki/Agar.io). Confidence: high on Valadares' view; medium on mechanics (secondary source).

**6. Slither.io's maker loved encirclement most.**
Steve Howse calls coiling round someone and squeezing "the greatest move in the game". He also wanted a giant realm rather than a cramped box, and said the hardest work was keeping 600-player servers stable.
*For us:* trapping beats chasing, because the player plans it, watches it close and owns the result. The crowd is the expensive part, so make the crowd from something other than live players.
Source: [Pocket Gamer interview](https://www.pocketgamer.com/slither-io/interview-the-future-of-slither-io-and-tips-direct-from-the-developer). Confidence: high.

**7. Incremental games run on exponential cost against slower income, and an obvious best purchase breaks them.**
Anthony Pecorella (Kongregate): costs grow exponentially and production linearly. If the top tier is always the best buy, there may be a balance problem. For resets he suggests a gain of roughly 50% to 200% of prestige currency.
*For us:* the choice worth having is when to stop growing and cash in. In a three-minute run a reset can happen every 20 to 40 seconds (our extrapolation, not his). Have a bot try "always buy the biggest"; if it wins, retune.
Source: [Quest for Progress, GDC Europe 2016](https://www.slideshare.net/slideshow/quest-for-progress-gdc-europe-2016/65405507) (partial: slides 1 to 59). Confidence: high.

**8. Punishing absence can lose even the expert player.**
Pecorella says Egg Inc.'s two-hour cap on offline earnings was a mistake and that he quit largely because of it. Reporting on his 2015 talk credits idle games' appeal to progress without interaction and a natural pause built into play.
*For us:* nothing decays, expires or fills up while the player is away. Unlocks wait.
Source: [Quest for Progress](https://www.slideshare.net/slideshow/quest-for-progress-gdc-europe-2016/65405507), [Game Developer, 2015](https://www.gamedeveloper.com/design/the-rise-of-games-you-mostly-don-t-play). Confidence: medium (one expert's own case).

**9. A broken streak pushes people away, even when it broke through a glitch.**
In a fitness-app study by Silverman and Barasch, about 66% chose the same kind of exercise again with an intact streak, against about 58% when a "glitch" broke it. The authors warn these were very short lab streaks. Duolingo reports that allowing two streak freezes raised daily active learners by 0.38%.
*For us:* count days played, never days in a row. A total cannot be broken. The brief's ban on streak guilt has evidence behind it.
Source: [Psychology Today on the study](https://www.psychologytoday.com/us/blog/ulterior-motives/202306/how-broken-streaks-sap-motivation), [University of Colorado](https://www.colorado.edu/business/news/2023/04/20/research-streaks-marketing-tech-barasch), [Duolingo](https://blog.duolingo.com/how-duolingo-streak-builds-habit). Confidence: medium (small effect; paper itself not read).

**10. For skill games, the best daily shape is free practice, then one recorded attempt.**
OlliOlli gave unlimited practice and one live run; John Ribbins of Roll7 says the tension came from doing it live on that attempt. Caveblazers allows one run so players value their lives. Dead Cells allows unlimited tries to open the mode up, while its designer warns that learning a level by heart gives an unfair edge.
*For us:* practise on other seeds, then take one marked shot at today's. After it, replay freely, unmarked.
Source: [Game Developer, "The 24-hour ticket"](https://gamedeveloper.com/design/the-24-hour-ticket-examining-daily-runs-). Confidence: high on what each studio did; the combination is our inference.

**11. Global ranking makes most players feel bad.**
Critic Adrian Hon praises Puzzmo's puzzles but says its scores and leaderboards spoil them; seeing "I'm in the bottom 20%" bummed him out. He prefers feedback about your own trend. Separately, a critic of Spelunky's daily argues that one shared leaderboard forces players to bet on every risk paying off.
*For us:* compare with your own past, or with one friend's shared result. No percentile, no global table. This also fits the no-network rule.
Source: [mssv](https://mssv.net/2023/11/21/puzzmo/), [The Ludite](https://theludite.com/2014/06/23/spelunky-when-scoring-goes-bad/) (partial). Confidence: low to medium (two critics).

**12. A copied daily format spikes, then sinks.**
Heardle fell from 69 million monthly visits in March 2022 to 41 million just before Spotify bought it that July, and closed in May 2023. HQ Trivia peaked at 2.3 million concurrent players; its July 2019 downloads were 8% of the year before. The Times closed Digits after a four-month public beta. Its head of games says a new game will probably fail.
*For us:* "X, but daily" is not an idea. The verb has to be good on day 30 without the format. Kill weak games early.
Source: [TechCrunch on Heardle](https://techcrunch.com/2023/04/14/spotify-is-shutting-down-heardle-the-wordle-like-music-guessing-game-it-bought-last-year), [on HQ](https://techcrunch.com/2020/02/14/hq-trivia-shuts-down), [on Digits](https://techcrunch.com/2023/07/26/rip-digits-the-new-york-times-math-game/), [Axios](https://www.axios.com/2023/04/13/the-new-york-times-digits-wordle-jonathan-knight). Confidence: high on numbers; medium on the lesson (HQ also had funding and management trouble).

**13. Slow reveals make a tiny game feel large, but the first seconds must already pay.**
Amir Rajan calls A Dark Room "all about slow reveals": a fire, a stranger, then building, then a map. Some players quit before the fire even lit the room. His rule for mobile is to build a 20-second experience first.
*For us:* start with one object and one input, and let each new rule arrive through play. The first reveal comes inside 20 seconds.
Source: [PocketGamer.biz](https://www.pocketgamer.biz/shedding-light-the-making-of-a-dark-room), [CoRecursive](https://corecursive.com/a-dark-room-with-amir-rajan/) (partial). Confidence: high.

**14. One restriction finished Threes; extra features had not.**
The team added walls, arrows, a monster and power-ups because the game was too easy, then removed them. The rule that only twins merge took it, they say, from about 10% done to 90%. It took 14 months. Clones 1024 and 2048 followed within weeks.
*For us:* when the grey box is dull, add a restriction before adding content. Also expect a bare rule to be copied, so the look and feel must carry identity.
Source: [PocketGamer.biz](https://www.pocketgamer.biz/fighting-the-monsters-the-making-of-threes), [Game Developer](https://gamedeveloper.com/design/understanding-i-threes-i-developers-release-design-archives). Confidence: high.

**15. The makers themselves draw a line between compelling and harmful.**
Dong Nguyen pulled Flappy Bird, saying it had become an addictive product and the guilt cost him sleep. Frank Lantz wanted Universal Paperclips to hypnotise, but consensually, and gave it an ending. Zach Gage caps Pile-Up Poker at five hands and would prefer three. Cookie Clicker's creator says repetition turns abusive when it lacks substance and sincerity.
*For us:* every run ends in a real finish, and the end screen is a comfortable place to stop. Restart is one input, never automatic.
Source: [Flappy Bird](https://en.wikipedia.org/wiki/Flappy_Bird), [Lantz at Y Combinator](https://www.ycombinator.com/blog/frank-lantz-director-of-nyus-game-center-and-creator-of-universal-paperclips) (partial), [Gage at Six Colors](https://sixcolors.com/post/2024/08/interview-game-developer-zach-gage-on-pile-up-poker-and-resisting-dark-patterns/), [Vice on Cookie Clicker](https://www.vice.com/en/article/cookie-clicker-wasnt-meant-to-be-fun-why-is-it-so-popular-8-years-later). Confidence: high on their views; no data on the effect.

## Conflicts

- **One attempt or many.** Caveblazers and Spelunky use one so each life matters; Dead Cells allows many so the mode is open to more people. One attempt suits a run whose outcome is a story; many suits a game people are still learning. Practice on other seeds plus one marked attempt serves both.
- **Do streaks help?** Duolingo links a seven-day streak to finishing courses (correlation) and gained from freezes. Silverman and Barasch show the cost when one breaks. Streaks may help someone reach a goal they already hold, such as a language. A three-minute game has no such goal, so the cost is harder to justify.
- **Limit play or leave it open.** Wardle and Gage limit it; idle and arcade games do not. Limits suit a puzzle with one answer. Practice suits a physical skill. For the brief, limit only the daily.
- **Were they designed to hook?** Orteil says Cookie Clicker was a joke and its pull accidental; Lantz set out to hypnotise. Both worked, so intent predicts little. Substance and an ending are what we control.
- **Is challenge the draw?** Nguyen found an easier Flappy Bird boring and tightened it. [Terry Cavanagh](https://www.timeextension.com/features/the-making-of-super-hexagon-the-game-terry-cavanagh-never-expected-anyone-else-to-get) distinguishes disliking frustration from disliking challenge. High difficulty is fine if the failure is legible.
- **Numbers that disagree.** Wikipedia's Agar.io page gives Slither.io over 60 million *daily* players in June 2016; its Slither.io page gives about 67 million browser plays by September 2017; [GamesBeat](https://gamesbeat.com/the-surprising-momentum-behind-io-games-like-agar-io/) gives about 86 million web visits a *month* in 2017. The daily figure looks doubtful; don't quote it. IEEE Spectrum's 2.3 billion Connections plays is second-hand from Axios.
- **Shares are not players.** Wordle tweets fell from 500,000 to about 200,000 a day between January and May 2022, but [TechCrunch](https://techcrunch.com/2022/05/04/wordle-new-york-times-user-growth) cautions that this doesn't show fewer players.

## Games studied

"Our reading" marks analysis that no maker stated.

| Game | Core verb | Decision every few seconds | Why people replay | What makers say changed |
|---|---|---|---|---|
| Wordle | Guess | Test new letters or commit to an answer (our reading) | One shared puzzle a day; comparing paths | Endless became daily; 13,000 words cut by hand; player-made grid built in |
| Connections | Group | Which plausible group is the decoy (our reading) | New handmade board; comparison | Name changed (Group Think, Grouper and Matchbox considered); planned take-down after beta reconsidered as it took off |
| Agar.io | Eat | Split to catch prey or stay whole and safe (our reading) | Rise from nothing; success brings danger | No maker account of development found |
| Slither.io | Coil | Boost and burn length, or hold the line (our reading) | A small snake can fell a giant | Waited for WebSockets over Flash; six months' work; stability first, friend mode and server choice planned |
| Cookie Clicker | Click, buy | Buy now or save for the next tier (our reading) | Growth, surprises, resets | Made in an evening as a joke; tweaked for years. No maker account of specific changes found |
| Universal Paperclips | Allocate | Where the next unit of resource goes (our reading) | The goal keeps changing scale; it ends | Lantz says the shape was clear from the start; no list of cuts found |
| A Dark Room | Stoke, gather, explore | Which task or trip next (our reading) | Finding out what the game is | Larger exploration plan reduced; iOS version paced for mobile, second ending added |
| Threes | Slide | Which merge to give up for space (our reading) | High score from a tiny rule | Walls, arrows, monster, power-ups cut; twins-only rule adopted |
| Super Hexagon | Rotate | Which gap, which way round (our reading) | Mastery | Jam game expanded; shading and 3D effects mostly cut; tuned to his improving reflexes |
| Pile-Up Poker | Place | Which line each card serves (our reading) | A few hands a day, then done | Five-card hands cut to four, three was too simple; short deck makes great hands common |
| **Heardle** (faded) | Listen, guess | Guess now or hear more | Familiar format; recognition is luck of taste (our reading) | Visits fell 41% in months; Spotify refocused on in-app discovery |
| **HQ Trivia** (failed) | Answer live | Pick before the timer | Event and prize money | Funding ended; cheats, copycats, slow product work reported |
| **Digits** (closed) | Combine numbers | Which operation nears the target (our reading) | Daily target | Beta tested comprehension and solve rate; the Times gave no clear reason for closing it |

## Candidates

Ranked. "Closest" notes marked † come from search listings or general knowledge and need ten minutes of play before anyone builds.

### 1. `old-selves`: "The arena is full of snakes. They're all you."
- **Familiar start, one twist:** a slither-style snake. Every 20 seconds you restart in the middle and all your earlier snakes replay their exact routes around you. Trap them to score.
- **Core verb:** coil.
- **Choice every few seconds:** cut across an old self's remembered route now, or keep eating and grow long enough to ring two of them. Boosting burns length.
- **How you lose, and why it's clear:** your head hits a body. That body is coloured by round, so it says "you, round 3". The hit freezes with that line lit.
- **Run shape:** up to eight rounds of 20 seconds, under three minutes. Greedy, tangled early routes become the late maze, and the last round is the peak. An early crash ends the run.
- **Run 10 against run 1:** you steer early rounds as bait, laying routes you know you can trap later. Unlocks alter the self you leave behind: one that leaves gaps, one that runs backwards, one that boosts, one that splits, one that circles, one that drops double food.
- **Still:** eight ribbons knotted together, each a different brightness and pattern, one closing a ring round another.
- **Thumb / mouse:** drag anywhere to steer, second tap-and-hold in the same thumb stroke to boost / head follows pointer, hold button to boost.
- **Share:** one symbol per round for selves trapped, ending with the round that got you.
- **From findings:** 5, 6, 2, 14.
- **Closest and what differs:** *[Avoid Your Past](https://beetrootpaul.itch.io/avoid-your-past-beetpx)* (page read) spawns memories of your movement as hazards to dodge while collecting coins. Here past selves are prey, and the skill is planning a route you will later ambush. *Time Travel Snake*† was not opened.
- **Cheapest test:** circles and lines, no food types, five rounds. If testers never deliberately shape a round for later by their fifth run, or kills feel accidental, drop it.

### 2. `whole-loaf`: "Get the bread home. Every gull in town wants it."
- **Familiar start, one twist:** carry the thing home past chasers. The cargo is your score, your health and what attracts the flock, and crumbs you tear off steer it.
- **Core verb:** toss (while moving).
- **Choice every few seconds:** tear off a crumb to pull gulls aside, or keep it and squeeze through. Cash a small loaf at a near nest, or carry a huge one further.
- **How you lose, and why it's clear:** gulls peck the loaf to nothing. You watch it shrink bite by bite, and its size is the only meter.
- **Run shape:** two to three minutes, dawn to dusk. Each delivery brings a bigger loaf and more gulls; the last is absurdly large.
- **Run 10 against run 1:** you throw crumbs to stack the flock behind a wall, not in panic. Unlocks: sticky crust, a decoy bun, a baguette that blocks alleys, a bagel you can roll, stale bread gulls ignore at first, a second bird to pass to.
- **Still:** a tiny sparrow under an enormous loaf, white gulls spiralling in.
- **Thumb / mouse:** drag to fly, quick flick to toss in that direction / pointer to fly, click to toss at the pointer.
- **Share:** loaf size left after each delivery as a shrinking or growing bar.
- **From findings:** 5, 7, 3.
- **Closest and what differs:** *King of the Crumbs*† and *Seagulls vs Bread Man*† share the theme by title only; neither was opened. The difference to protect is one object being score, health and lure.
- **Cheapest test:** a dot, a shrinking circle and 30 boids. If holding on to everything, or throwing constantly, scores as well as mixing the two in a bot run, the choice is false. Drop it if two retunes don't fix that.

### 3. `knock-it-down`: "Build it tall. Then ruin it on purpose."
- **Familiar start, one twist:** the one-tap block stacker. A standing tower is worth nothing; only one you demolish yourself pays, and its rubble widens the next base.
- **Core verb:** drop (and one big topple).
- **Choice every few seconds:** one more floor or knock it down now. Value climbs faster than height, and so does the wobble.
- **How you lose, and why it's clear:** if it falls on its own, that tower pays nothing and leaves no rubble. The slipping block flashes and the lean was visible throughout. Three such falls end the run; sunset ends it at three minutes.
- **Run shape:** a topple every 20 to 40 seconds, each bigger, with a final one at sunset.
- **Run 10 against run 1:** you aim the fall, to hit a bell, bridge a gap or crush last round's stump. Unlocks: bouncy floors, a wrecking ball, glass that chains, a counterweight, magnets, a leaning start.
- **Still:** a crooked tower mid-topple against a low sun, over the heaped remains of earlier ones.
- **Thumb / mouse:** tap to drop, swipe to shove in that direction / click, drag to shove.
- **Share:** a skyline of bars, one per tower, cracked where it fell by accident.
- **From findings:** 7, 15, 2.
- **Closest and what differs:** ordinary stackers score height; here height is only stored risk. *Infinite Topple*† and *Tower of Rubble*† appeared in search and were not opened. This is the one most likely to have been done, so check them first.
- **Cheapest test:** boxes and simple tilt maths, no physics library. If most testers settle on the same floor count every time, the push-your-luck is solved and it dies. If the topple isn't fun ten times running, it also dies.

### 4. `round-up`: "One loop. Everything inside must match."
- **Familiar start, one twist:** circle the matching things. Pieces drift, each belongs to several groups at once (shape, fill, size), and you choose the group by what the loop contains.
- **Core verb:** encircle.
- **Choice every few seconds:** take a safe three now, or wait for a fourth to drift in while an odd one drifts too. Line length is limited, so a wide loop costs reach.
- **How you lose, and why it's clear:** a loop with an outsider snaps, and the outsider stays lit while its mismatched trait pulses. The field fills; when it's full, the run ends.
- **Run shape:** two to three minutes. New pieces arrive faster, and later ones share more traits.
- **Run 10 against run 1:** you leave ambiguous pieces near each other to feed a later big loop. Unlocks: a loop that pushes outsiders away, a figure-eight for two groups, a wild piece, a piece counting as its opposite, a longer line that burns, a freeze after a five.
- **Still:** one glowing hand-drawn ring holding six different-looking pieces that all turn out to be striped.
- **Thumb / mouse:** draw with the thumb / draw with the button held.
- **Share:** one symbol per loop for the shared trait and one digit for how many.
- **From findings:** 4, 3, 2.
- **Closest and what differs:** *Set* asks for exact triples on a still table (from memory). *Groops*† and *Find the Sets*† appeared in search and were not opened. The difference is drifting pieces and a loop whose size you gamble on.
- **Cheapest test:** 20 drifting shapes with three traits. If players look for one trait only and never switch, or a thumb hides too much at 360 px, drop it.

### 5. `full-pond`: "They double. You scoop. Don't blink."
- **Familiar start, one twist:** the incremental number that keeps growing, except the number is a pond of real creatures with a hard limit. Growth is both income and the thing that kills you.
- **Core verb:** scoop.
- **Choice every few seconds:** how much to take. Leave many and they double sooner toward overflow; take too many and growth crawls.
- **How you lose, and why it's clear:** the pond overflows. Crowding is visible as density, and ripples and pitch warn on the last doubling.
- **Run shape:** two to three minutes in three ponds, each larger and faster, ending with one last full scoop.
- **Run 10 against run 1:** you ride just under the limit and scoop in rhythm with the doubling. Unlocks: a slow kind worth more, a kind that eats others, a second linked pond, a net with holes, a lily pad that protects a few, a kind that doubles only alone.
- **Still:** a round black pond packed edge to edge with glowing dots, one clean swipe cut through it.
- **Thumb / mouse:** swipe through the pond / drag through it.
- **Share:** pond fullness at each scoop, showing how close you rode it.
- **From findings:** 7, 13, 15.
- **Closest and what differs:** ordinary idle games let the number grow without danger. *Pond Scum*† and *Overgrown Underfed*† appeared in search and were not opened.
- **Cheapest test:** a bot that always scoops at 60% full. If it comes within 10% of a mixed strategy, there is no decision and it dies.

### 6. `nearest-bell`: "Each ring tells the truth about only one bell."
- **Familiar start, one twist:** hot-and-cold treasure hunting. Several bells are buried, and each ping draws a ring at the exact distance to the nearest one, without saying which.
- **Core verb:** ping.
- **Choice every few seconds:** spend a ping to split two readings of the rings, or dig where they seem to cross. Digging right refunds pings.
- **How you lose, and why it's clear:** you run out of pings. The bells are then shown beneath your rings, so the misread ring is obvious.
- **Run shape:** three to five fields in two to four minutes, from one bell to four.
- **Run 10 against run 1:** you ping in the empty areas to rule them out. Unlocks: a ping that reports the farthest bell, a half-circle ping, two at once, a moving bell, a ping that also counts, a wall that blocks sound.
- **Still:** thin gold circles crossing on midnight blue, one point where three meet.
- **Thumb / mouse:** tap to ping, hold to dig, with a loupe above the thumb / click, hold.
- **Share:** ring sizes in order, from wide to a bell.
- **From findings:** 3, 4, 1, 2.
- **Closest and what differs:** *Daily Treasure Hunt*† and *Treasure Guessr*† appeared in search and were not opened. Distance-to-target is common; ambiguity between several targets is the only new part.
- **Cheapest test:** paper and a pair of compasses with three bells. If people dig at every crossing by habit, or can't say why they were wrong, drop it.
- **Weakest fit:** calmer than the brief's feel rules, and the best suited to a single daily.

### Attacked and dropped
- **Sell your own controls to survive.** Replaced by `knock-it-down`. *Consumable Controls*, *Power Forsaker* and *Out of Control* turned up in one search, so it is a worn jam premise. It also hides state, against the brief.
- **Daily blind number ranking** (place numbers in order as they arrive). A known social-media format, and luck decides too much (finding 3).
- **Fire in the dark with slow unlocks.** Too close to A Dark Room.

## Kill list

- **Another five-letter or guess-the-thing daily.** Heardle's visits fell 41% in about four months despite a famous format (finding 12). The [2026 indie dailies](https://www.indie-exposure.com/6-indie-daily-games-worth-playing-in-2026/) already include guess-the-song and guess-the-game.
- **Daily arithmetic target.** The Times built it, tested it publicly and closed it.
- **Hand-written word or trivia dailies.** A Connections board takes an expert about two hours. We have no editor for day 60.
- **Live event game with prizes.** HQ Trivia: cheats, cost and a collapse in downloads.
- **Real-time multiplayer arena.** Server stability was Howse's hardest work, attention concentrates on a few hits, and the brief bans network requests. Take the tension, not the server.
- **Bots pretending to be people.** Our judgement, not a sourced finding: it's dishonest, and `old-selves` offers a crowd that isn't.
- **An idle game that runs for weeks.** It can't show its best in five minutes, and Lantz's shows the strength of an ending.
- **Offline earnings, energy, or anything that fills while away.** Finding 8.
- **Consecutive-day streaks, repairs and freezes.** Finding 9. Show total days played.
- **Global leaderboard on the daily.** Finding 11, plus cheating: even in Wordle, [one analysis](https://arxiv.org/pdf/2309.02110) found 0.2 to 0.5% solve on the first guess, against 0.04% expected by chance.
- **Daily poker with multipliers.** [Hand Daily](https://handdaily.itch.io/hand-daily/devlog/1524279/day-0-hand-daily-is-live) already does it, and Pile-Up Poker covers the calm version.
- **A bare sliding or merging number grid.** Threes was cloned within weeks; we'd be the clone.

## Gaps in the evidence

- **No retention data by genre.** Both Kongregate decks most likely to hold it (GDC 2015 "Idle Games" and GDC 2016 "Idle Chatter") were blocked to the fetch tool. No figures are filled in from memory.
- **No primary recordings.** Wardle's talk was read through four press reports, not the video.
- **No maker account** of Agar.io's development, or of specific Cookie Clicker changes. Michael Townsend's side of A Dark Room comes through Rajan.
- **Little on short action games as dailies.** The daily evidence is from word puzzles and longer platform or roguelike runs. Whether a three-minute arcade daily brings people back is untested here, and all six candidates rely on it.
- **Prior art is thin.** Only Avoid Your Past was opened. Play the † games before building.
