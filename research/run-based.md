# Run-based games

How build variety can fit into runs of 1 to 5 minutes. Researched 24 December 2026, using the full budget of 80 web calls.

**Short answer:** none of the famous games does it in under 5 minutes, so a scaled-down copy won't work. Short runs need choices that happen inside the action, change a rule rather than a number, and pay off while there is still time to use them. That conclusion is my inference from the findings below, not something a source states.

Labels: **[calc]** is my arithmetic or inference. **[from memory]** was not checked against a source.

## Findings

**1. Choose items by two numbers: how often they are picked, and how often they are in winning builds.** Mega Crit treated a card that is rarely picked as effectively not in the game, and one that is common in winning decks as too strong. They also logged what each pick was chosen over.
- For us: with a small item pool, every dead option is felt. Have the tuning bot log offered, picked and won for each item, then cut or change outliers.
- Source: [Game Developer, 2018](https://gamedeveloper.com/design/how-i-slay-the-spire-i-s-devs-use-data-to-balance-their-roguelike-deck-builder). Confidence: high.

**2. Aim for distinct jobs, not equal power, and let strong combinations exist.** Mega Crit call strong synergies a hallmark of their process, and say a single-player game avoids the usual harm of strong combos. They still work to make infinite combos really rare.
- For us: allow a broken combination, but make it end with the run. Reject any item described only by a percentage.
- Sources: [Road to the IGF, 2020](https://gamedeveloper.com/game-platforms/road-to-the-igf-mega-crit-games-i-slay-the-spire-i-), [Game Developer, 2018](https://gamedeveloper.com/design/how-i-slay-the-spire-i-s-devs-use-data-to-balance-their-roguelike-deck-builder). Confidence: high.

**3. An easy winning route stops people exploring.** LocalThunk describes overpowered combinations as a path of least resistance, and cut Jokers that were overpowered, unpopular or too niche. DiIorio deliberately makes forced strategies in Luck Be a Landlord work less often, so that a run mixes several.
- For us: a build that works every time kills run 10. Limit what is offered so the best plan depends on the seed.
- Sources: [Game Informer, 2024](https://www.gameinformer.com/interview/2024/03/21/balatro-was-almost-called-joker-poker-and-other-details-from-its-creator), [DiIorio Q&A, 2023](https://blog.trampolinetales.com/questions-and-danswers/). Confidence: high.

**4. Text is a budget, and complexity should arrive late.** Balatro's target was four lines and 20 words per Joker (its maker says it has probably been exceeded). Luck Be a Landlord's first spins offer only simple Common symbols.
- For us: 20 words is still too slow for a 2 minute run. Use a shape plus a visible effect, with 3 words at most, and unlock odd items later.
- Sources: as finding 3. Confidence: high for the facts; the 3-word limit is my judgement.

**5. A build needs time to pay off before the end.** A critic of Ravenswatch, whose runs last about 24 minutes, argues it stops just as builds get good. He still wants a definite endpoint, because that is what makes broken builds safe.
- For us: give the first pick within 10 to 15 seconds and the last by about 60% of the run. **[calc]** Eight pauses of 4 seconds use 32 seconds, or 18% of a 3 minute run, so choices should be part of the action where possible.
- Source: [The Escapist, 2023](https://www.escapistmagazine.com/ravenswatch-time-limit-too-short-runs-end-before-best-roguelike-part/). Confidence: low (one opinion piece).

**6. Position can be the build.** In Imbroglio every tile holds a different weapon, and where you stand decides which one you use. Brough cut the board from 5x5 to 4x4 because the larger one was far too big.
- For us: this gives a build with no inventory screen, and moving becomes the choice. Start with the smallest board that works.
- Source: [Game Developer, 2016](https://gamedeveloper.com/design/freedom-through-constraints-the-design-of-michael-brough-s-i-imbroglio-i-). Confidence: high.

**7. Give one input two jobs.** Downwell's boots attack and also steer in mid-air, and jump and fire share a button because Fumoto capped mobile controls at three inputs. Ammo limits slowed it down and a stamina wait broke the tempo, so ammo now refills on landing.
- For us: each input should attack and move, or score and endanger. Refill resources through play, never by waiting.
- Source: [Thumbsticks on the GDC 2016 talk](https://www.thumbsticks.com/gdc-2016-ojiro-fumoto-on-polishing-downwells-gun-boots/). Confidence: high (detailed notes on the maker's talk).

**8. Temptation makes decisions.** Spelunky puts treasure beside danger, lets you rob shops at a lasting cost for that run, and sends a deadly ghost if you linger. Yu wanted to force difficult decisions.
- For us: put the best reward where the clock or threat is worst. A visible pursuer ends runs on time without a countdown.
- Source: [Game Maker's Toolkit transcript quoting Yu's book](https://amara.org/subtitles/p6MHlmreohsY/en-gb/1/download/How%20and%20Why%20Spelunky%20Makes%20its%20Own%20Levels%20%20Game%20Makers%20Toolkit.en-gb.txt). Confidence: medium (I did not read the book).

**9. Random runs feel fair when the parts are handmade and the danger is visible.** Spelunky mixes handmade room templates on a 4x4 grid and guarantees a path. Arrow traps can be seen in advance. DiIorio gives a player who hits 0 coins one more coin so they can still spin.
- For us: use seeded handmade chunks, not raw noise. Never let an offer or layout decide the loss alone.
- Sources: the transcript in finding 8, [Jon Shafer, 2013](https://gamedeveloper.com/design/fairness-discovery-spelunky), [DiIorio Q&A](https://blog.trampolinetales.com/questions-and-danswers/). Confidence: medium.

**10. Shortening means removing whole systems.** Desktop Dungeons aimed at ten-minute sessions. It fitted the dungeon on one screen, made enemies stay still and made exploring restore you. Any choice that was a no-brainer was removed.
- For us: take one idea from a long game and delete the rest. If the bot or player always chooses the same option, delete the choice.
- Source: [Road to the IGF, 2011](https://gamedeveloper.com/game-platforms/road-to-the-igf-the-quick-burst-roguelike-fun-of-i-desktop-dungeons-i-). Confidence: high (the 10 minute average is the writer's figure).

**11. Short sessions and depth are a proven pairing.** The 20 Minutes Till Dawn demo had a median play time of 1 hour 15 minutes. The game sold 220,523 units in four days. Demo feedback asked for more build variety, enemy variety and difficulty.
- For us: short sessions don't limit total play. When a core works, spend next on kinds of build and enemy, not length.
- Source: [How To Market A Game, 2022](https://howtomarketagame.com/2022/06/14/20-minutes-till-dawn/). Confidence: high for figures; it doesn't prove that short runs caused the sales.

**12. Permanent stat upgrades wear out.** Archero's day-1 retention was nearly 80% at launch and later in the mid-40% range, with day-30 around 10%. Income peaked, fell and flattened. The analysts blame the clash between run-based play and a power grind.
- For us: unlock new ways to play, never permanent damage or health. That also keeps daily scores comparable.
- Sources: [Naavik, 2022](https://naavik.co/deep-dives/survivorio-archeros-footsteps/), [Deconstructor of Fun, 2019](https://www.deconstructoroffun.com/blog/2019/8/9/why-archero-banked-25m-but-leaves-25m-hanging-hlx9n). Confidence: medium (third-party estimates; cause is opinion).

**13. The special idea must appear immediately.** Risk & Riches' demo had a median play time of 14 minutes, while its selling points came more than 30 minutes in. Its maker calls the opening too slow. The game had sold 0 copies on itch when he wrote.
- For us: the twist must happen in the first 10 seconds of run 1, not after an unlock.
- Source: [Growlery Games postmortem, 2025](https://itch.io/devlog/956226/postmortem-risk-riches.amp). Confidence: high (the zero is itch only, not Steam).

**14. Web players give you little time.** Poki's survey says the most common session is 11 to 20 minutes across two or three games. In one port, cutting median load from 29.5 to 3.7 seconds raised conversion to play from 50% to 72%.
- For us: **[calc]** that is roughly 4 to 10 minutes per game, so perhaps two or three runs. Run 2 must already look different from run 1.
- Sources: [Poki report, 2026](https://poki.com/blog/state-of-web-gaming-report-2026), [Poki on quality](https://poki.com/blog/what-makes-high-quality-browser-game). Confidence: medium (platform's own data; self-reported sessions).

**15. Daily runs are cheap, and the attempt rule sets the mood.** Caveblazers built its daily in a weekend and allows one try, so lives feel valuable. Dead Cells allows unlimited tries and keeps the best, which its designer calls more welcoming but easy to abuse.
- For us: allow unlimited tries and show the attempt number in the shared result. That suits the brief's rule against punishing players.
- Source: [Game Developer, 2017](https://gamedeveloper.com/design/the-24-hour-ticket-examining-daily-runs-). Confidence: high.

## Conflicts

| Question | One side | Other side | When each is right |
|---|---|---|---|
| Short or long runs? | Flanne: an audience wants depth in short sessions. Galante planned Vampire Survivors as something short to play. | The Escapist: a 24 minute limit cuts off the best part. | Short works if the build is active early. Long is right when power grows by many small steps. |
| Small or large pool? | Brough cut hundreds of cards to 32 weapons and 8 heroes. | [Slay the Spire 2 testers](https://www.pcgamer.com/au/games/roguelike/slay-the-spire-2-dev-says-an-early-idea-was-to-actually-reduce-the-card-pool-but-players-hated-it-we-need-new-stuff/) rejected fewer cards for returning characters. | A small pool works when position or order multiplies it. Sequels to a known game need novelty. We should start with 8 to 12 items. |
| Allow broken builds? | Mega Crit welcome strong combos. | LocalThunk warns they become the easy route. | Allow them if rare and seed-dependent. Stop them if the same one can be forced every run. |
| Automatic or active attack? | Vampire Survivors and Archero automate shooting. | Flanne disliked auto-shooting and made players aim and reload. | Automate when moving is the decision. Go active when timing or aiming is. One thumb can't do both well. |
| One daily try or many? | Caveblazers: one makes it matter. | Dead Cells: many is more welcoming. | One suits skilled regulars. Many suits strangers arriving from a link. |
| Is "roguelike deckbuilder" a selling point? | DiIorio (2023): say it clearly, it sells. | Slothwerks (2025): people are fatigued with it. | True early in the genre's growth, weaker once crowded. Don't rely on the label now. |

## Games studied

Bramble Royale and Risk & Riches failed commercially. Archero faded from its peak.

| Game | Core verb | Decision every few seconds | Why people replay | What makers say changed |
|---|---|---|---|---|
| Slay the Spire | Play a card | Attack or block with this turn's energy **[from memory]** | New card combinations; the maker says replayability was very high in early tests | Dual Wield was restricted after it broke the game; whole archetypes were thrown away. [Enemy intents weren't there at the start](https://nintygamer.com/slay-the-spire-war-stories/) (secondary source) |
| Balatro | Pick and play a poker hand | Play now or discard for better **[from memory]** | Jokers, surprise strategies, shared seeds | [Began without Jokers or blinds](https://localthunk.com/blog/balatro-timeline-3aarh); chips x mult was there from the first prototype. A second currency was scrapped; planned Jokers went from 120 to 150 |
| Vampire Survivors | Move | Which gap to take, which gem to risk **[from memory]** | Unlocks and progression ([writer's view](https://www.gamesradar.com/games/roguelike/on-steam-alone-i-probably-have-3-000-hours-nobody-loves-vampire-survivors-more-than-its-creator-who-once-thought-nobody-would-play-it-for-more-than-two-hours-and-ironically-says-short-games-rule)) | Planned as a short game; Galante expected nobody to exceed two hours. Slot-machine experience [reportedly shaped only the chest openings](https://gamedeveloper.com/design/vampire-survivors-development-sounds-like-an-open-source-fueled-fever-dream) |
| Luck Be a Landlord | Spin, then add a symbol | Which symbol to add, or skip **[from memory]** | Mixing strategies within a run | Forced strategies made weaker; one-coin rescue; items add variety without diluting the reel |
| Spelunky | Jump and whip | Grab the treasure or stay safe | Surprise from interacting parts; learning | The [2008 prototype](https://gamedeveloper.com/design/explorer-gmk-an-excerpt-from-the-spelunky-book) had random levels and bombs before the whip existed |
| Downwell | Jump and shoot down | Fire to steer, or save ammo and land | Combos; [5 to 20 minute runs](https://gamedeveloper.com/design/elegance-not-simplicity-devs-weigh-in-on-i-downwell-s-i-irresistible-charm) (another developer's estimate) | Stamina wait removed; combos cut, then restored after watching testers; levels opened up |
| Imbroglio | Step onto a tile | Which weapon tile to fight from | Your own tile layout; score per hero | 5x5 became 4x4; [hundreds of cards became 32 weapons](https://gamedeveloper.com/design/road-to-the-igf-michael-brough-s-i-imbroglio-i-); a rotating set was added later |
| 20 Minutes Till Dawn | Aim and move | Shoot, reload or run | Power fantasies such as lightning or burning | [Demo made in two weeks](https://www.gamebusiness.jp/article/2022/06/15/20252.html), then more builds and enemies after feedback |
| Desktop Dungeons | Reveal and fight | Explore for recovery or fight now | Random dungeons and permanent death | Roguelike systems removed to fit one screen; about half a year of testing with a free alpha |
| Super Hexagon (no build, comparison) | Rotate | Left or right | Mastery; the last mode unlocks after 60 seconds on the hardest level | [3D and shading mostly removed](https://timeextension.com/features/the-making-of-super-hexagon) in favour of colour |
| Archero (faded) | Move, stop to shoot | Stay and shoot or dodge | One of three abilities each roll; the player [only fires when still](https://gamedeveloper.com/design/finding-the-fun-archero-part-1---gameplay) | No maker account found |
| Bramble Royale (failed) | Play cards on a grid | Card and position **[inferred]** | Hero teams, rule-changing wild cards | Scope grew to cutscenes and voice acting over about 4 years. [621 units in week one](https://slothwerks.substack.com/p/bramble-royale-steam-launch-retro), $7,100 gross; blames fatigue and no clear hook |
| Risk & Riches (failed) | Play cards, build a town | Which card **[inferred]** | Decks, characters, New Game+ | One character and a planned mode were cut; the slow demo opening is blamed |

## Candidates

All are untested. "Really different" means different from the games I found, not proven unique. Run lengths and item counts are starting guesses.

### 1. `last-three`: you are the last three things you ate
- **Familiar start and twist:** big creature eats small creature. The twist: your last three meals are your body, and a fourth pushes out the oldest.
- **Core verb:** steer into food. Meals give traits: beetle (shell takes one hit), wasp (sting behind you), firefly (attracts food and hunters), frog (hop), snail (sticky trail).
- **Choice every few seconds:** eat what is nearest and lose a trait you need, or go hungry and hunt for the right one.
- **Losing:** something bigger touches you with no shell. The view freezes on the attacker and your three traits.
- **Run 10 against run 1:** food mix varies by seed, and traits combine. **[calc]** Ten traits give 120 different sets of three, or 720 if order matters. New meals unlock.
- **Still image:** an ink blob with a beetle back, wasp tail and frog legs, fleeing a huge mouth.
- **Controls:** thumb drag anywhere, or follow the mouse.
- **From findings:** 2, 5, 6, 7, 13, 14.
- **Closest games:** eat-to-grow fish games and enemy-copying platformers **[from memory]**. Here eating is movement, score and build at once, and you can't keep what you like.
- **Cheapest test:** circles and five traits, 60 seconds. It fails if players eat whatever is nearest and can't name their current three.

### 2. `ballast`: throw away your best gear to stay in the sky
- **Familiar start and twist:** a hot-air balloon dropping sandbags. The twist: the sandbags are your weapons, and you begin with all of them.
- **Core verb:** drift left and right. Gear works by itself: fan, anvil, umbrella, lantern, harpoon, bell.
- **Choice every few seconds:** which item to cut. It frees lift and falls as a one-time bomb, but its power is gone.
- **Losing:** the storm rising below touches the basket. A lift gauge on the balloon shows why.
- **Run 10 against run 1:** different starting loads, winds and birds, so a different last item survives. Unlocks are new gear and baskets.
- **Still image:** a small balloon hung with absurd gear, an anvil falling through a flock above a black storm.
- **Controls:** drag to drift and tap an item to drop it; or mouse to drift and click.
- **From findings:** 5 (full build at second 0), 7, 8, 10.
- **Closest games:** [Everything to Lose](https://tinyevilwizard.itch.io/everything-to-lose) and [Ascend](https://callofthevoid.itch.io/ascend) also remove abilities, so subtraction is not new. Here it is real-time, chosen by the player, and each loss is also an attack.
- **Cheapest test:** four boxes of gear and one bird type. It fails if everyone drops in the same order, or if the late game with little gear is duller than the start.

### 3. `up-in-the-air`: juggle whatever you were foolish enough to add
- **Familiar start and twist:** juggling. The twist: you choose each new object, and the objects affect each other.
- **Core verb:** move your hands under a falling object to toss it.
- **Choice every few seconds:** which object to save first. About every 12 seconds, catch one of two new objects thrown in. The harder one multiplies the score more.
- **Losing:** three drops. Each fallen object stays on the floor where it landed.
- **Run 10 against run 1:** a new mix makes a new rhythm. Feathers float, bowling balls drop fast, a magnet pulls metal, a candle lights fireworks, an egg hatches.
- **Still image:** a tiny performer beneath a bowling ball, lit candle, egg and chainsaw.
- **Controls:** thumb slides both hands, or mouse moves them.
- **From findings:** 2, 4, 5, 7, 8. Choosing your own hazards replaces a power build.
- **Closest games:** ordinary juggling and keep-it-up games **[from memory]**; [Scarlet Skips](https://gamingph.com/2026/04/scarlet-skips-turns-a-simple-jump-rope-game-into-a-roguelike-score-chaser/) adds random upgrades to skipping. Here the build is the danger. I had no calls left to search for a juggling roguelike.
- **Cheapest test:** three weights of ball and no art. It fails if the best play is always the easy object, or if five objects are unreadable at 360 px.

### 4. `floor-show`: the tile under your feet is your weapon
- **Familiar start and twist:** the floor is lava. The twist: each tile fires its own weapon while you stand on it, and burns out if you stay.
- **Core verb:** hop between nine tiles.
- **Choice every few seconds:** stay for more shots, or hop before the tile burns out and enemies close in.
- **Losing:** hit three times. The final hit shows the attacker's path and the burned-out tiles you could not use.
- **Run 10 against run 1:** after each wave a new tile lands and you choose which old one it crushes. Neighbours interact: fan beside fire makes a flame jet.
- **Still image:** nine bright tiles, each a different weapon, one firing a ring around a small dancer.
- **Controls:** swipe to hop, or click a neighbouring tile or use arrow keys.
- **From findings:** 1, 6, 7, 10.
- **Closest games:** Imbroglio is the clear parent: turn-based, 4x4, with a layout you customise. This is real-time, uses cooling tiles and changes the board mid-run. Archero shares the stay-or-move tension.
- **Cheapest test:** four tile types and one enemy. It fails if circling the tiles in a fixed loop survives. Have a bot try exactly that.

### 5. `one-breath`: everything you grab helps you and drags you down
- **Familiar start and twist:** holding your breath to fetch treasure. The twist: treasure is both your equipment and your weight.
- **Core verb:** steer the diver down, then back up.
- **Choice every few seconds:** take this item, or turn back now. A lantern shows gems and draws eels; a bell scares fish and uses air; an idol pulls coins and mines.
- **Losing:** air runs out. A ghost line shows the point where turning back would have worked.
- **Run 10 against run 1:** seeded handmade caves, different relics, and different routes up because heavy divers can't use some currents.
- **Still image:** a tiny diver dragging a glowing hoard up from darkness with one bubble left.
- **Controls:** thumb drag or mouse; release to sink.
- **From findings:** 5, 7, 8, 9.
- **Closest games:** many freediving games exist, such as [Free Dive](https://gekidoslair.itch.io/freedive) and [Treasure of the Deep](https://flamingsparrow.itch.io/treasure-of-the-deep). I saw them in search only and did not check their rules, so this has the highest clone risk here.
- **Cheapest test:** one cave, five items, an air bar. It fails if players always turn back at the same air level whatever they carry.

### 6. `last-domino`: build the line, push once, watch it all go
- **Familiar start and twist:** toppling dominoes. The twist: the line stays between pushes, and you keep replacing pieces to reach a higher bell.
- **Core verb:** place a piece, then push.
- **Choice every few seconds:** which of three pieces to place and where. Splitter, spring, heavy, slow, and one that topples twice.
- **Losing:** the chain stops before ringing the bell. The camera ends on the exact gap. One spare piece per run allows a rescue.
- **Run 10 against run 1:** piece offers and table shapes vary, so lines favour splits, speed or loops.
- **Still image:** a rainbow curve of dominoes in mid-fall, one giant leaning over a bell.
- **Controls:** drag a piece to a glowing slot and tap the first domino; the same with a mouse.
- **From findings:** 1, 3, 5, 9, 13.
- **Closest games:** Ballionaire and Luck Be a Landlord for building an engine **[from memory]**. [Dominocalypse](https://store.steampowered.com/app/4245340/Dominocalypse/) is a domino roguelike about matching tiles, not toppling. Other domino games appeared in search and were not opened.
- **Cheapest test:** eight slots, four pieces, three pushes. It fails if players skip watching the third push, or if placement order doesn't change the result.

### What I dropped
- **Jump rope where you add ropes:** Scarlet Skips already makes jump rope a roguelike. Its self-chosen danger moved to `up-in-the-air`.
- **Darts with a changing board:** [Greedy Darts](https://store.steampowered.com/app/3212590/Greedy_Darts/?l=koreana) already has dartboard upgrades and card packs.
- **Snake with weapons for a tail:** too close to SNKRX **[from memory]**.

**Suggested order:** `last-three`, `ballast`, `up-in-the-air`, `floor-show`, `last-domino`, `one-breath`. The first two put the build in play from the opening seconds.

## Kill list

- **A small deckbuilder.** Slothwerks had a successful series and still sold 621 units in week one, blaming genre fatigue (a commercial result, so only indirect evidence for a free web game). Reading cards also uses up a short run.
- **Poker, blackjack or dice with modifiers.** Balatro's maker says it didn't need to be poker. Copying the card theme copies the part he considered replaceable.
- **A 3 minute Vampire Survivors.** The design relies on slow growth to a flood of effects (finding 5), and followers were already selling in 2022 (finding 11).
- **Peg or pinball score engines.** [Nubby's Number Factory](https://en.wikipedia.org/wiki/Nubby%27s_Number_Factory) already covers this, and it draws criticism for balance and replay value.
- **Very short runs that feed a permanent upgrade tree.** A [machine summary of Nodebuster reviews](https://vaporlens.app/app/3107330/nodebuster.md) reports low replay value as a recurring complaint (low confidence). Archero shows the same risk at scale.
- **Permanent health or damage unlocks.** They turn losses into grinding and make daily scores unfair (finding 12).
- **Items that only add a percentage.** They give no new job (finding 2) and can't be seen in a silent clip.
- **A pause menu every 15 seconds.** **[calc]** At 4 seconds each, that is over a fifth of the run spent in menus.

## Gaps in the evidence

- **Biggest gap:** I found no maker data on build variety in runs under 5 minutes. The closest are Desktop Dungeons (about 10 minutes) and the 20 Minutes Till Dawn demo. The rules for shorter runs are inference.
- I found no measured restart rates, choice times or picks per run.
- The Slay the Spire GDC talk was only available to me as machine summaries, so I used the developers' interviews instead. I did not read Yu's book or watch the Noclip films.
- These did not load: NME's Galante interview, GameDiscoverCo's article on a deckbuilder that failed to scale, and the Peglin story. Nothing here relies on them.
- I found no maker explanation for Vampire Survivors' run length, Minit's 60 seconds or Archero's decline.
- Pages were read through a page-reading tool that returned detailed notes, so check quotes and figures at the links before publishing them.
