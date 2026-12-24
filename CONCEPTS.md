# Concepts

Twenty picks from the 72 candidates in `research/`. Scores are the selector's judgement, not data, and nobody has played any of these. The kill test decides.

Columns: **G** readable in one still, **C** a real choice inside the action, **L** a loss the player can see coming, **D** run 10 differs from run 1, **N** no close match found. 0 to 2 each.

**Checks made while picking.** All 12 areas supplied at least one pick. Extra clone searches covered parcel-hop, load-bearing, bridges-up, not-me-officer, last-three, old-selves, last-wheel, ballast and last-chair. They removed last-wheel and ballast. Three key source pages (feedback study, Holedown, Downwell) could not be reopened by the selector; several researchers read them separately and report the same facts. A search that finds nothing doesn't prove an idea is new.

## Picks

| # | Slug | Research file | G C L D N | Total |
|---|---|---|---|---|
| 1 | `not-me-officer` | `research/marketability.md` | 2 2 2 2 2 | 10 |
| 2 | `leftovers` | `research/motivation.md` | 2 2 2 2 2 | 10 |
| 3 | `bridges-up` | `research/marketability.md` | 2 2 2 1 2 | 9 |
| 4 | `last-chair` | `research/design-books.md` | 2 2 2 1 2 | 9 |
| 5 | `rattle` | `research/game-feel.md` | 2 2 2 1 2 | 9 |
| 6 | `kingbait` | `research/minimal-puzzle.md` | 2 2 2 2 1 | 9 |
| 7 | `burnt-pocket` | `research/minimal-puzzle.md` | 2 2 2 2 1 | 9 |
| 8 | `load-bearing` | `research/physics-toys.md` | 2 2 2 2 1 | 9 |
| 9 | `spoils` | `research/physics-toys.md` | 2 2 2 1 2 | 9 |
| 10 | `bad-floor` | `research/web-platforms.md` | 2 2 2 2 1 | 9 |
| 11 | `old-selves` | `research/daily-and-social.md` | 2 2 2 2 1 | 9 |
| 12 | `last-three` | `research/run-based.md` | 2 2 1 2 1 | 8 |
| 13 | `floor-show` | `research/run-based.md` | 2 2 1 2 1 | 8 |
| 14 | `kickback` | `research/game-feel.md` | 2 2 2 1 1 | 8 |
| 15 | `parcel-hop` | `research/one-button-arcade.md` | 2 2 2 1 1 | 8 |
| 16 | `outrun-tide` | `research/motivation.md` | 2 2 2 1 1 | 8 |
| 17 | `habit-keeper` | `research/failures.md` | 2 2 1 2 1 | 8 |
| 18 | `early-hand` | `research/finding-the-fun.md` | 2 1 2 1 2 | 8 |
| 19 | `overgrowth` | `research/physics-toys.md` | 2 1 2 2 1 | 8 |
| 20 | `whole-loaf` | `research/daily-and-social.md` | 2 2 2 1 1 | 8 |

### 1. `not-me-officer`
Full design: the `not-me-officer` section in `research/marketability.md`.

- **From:** Show the failure; people share a story about themselves (marketability 1, 8). [Source](https://is.com/community/academy/hyper-casual/how-to-run-marketability-tests-for-your-prototypes)
- **Closest games:** Suspect Sketch, Line Up: Draw the Criminal. There you find the culprit; here you are the culprit.
- **Kill test:** A 100-line bot that always swaps the newest match. Fails if it wins about as often as a planner.
- **Must hold:** Cartoon creatures only, no real people or ethnic features.

### 2. `leftovers`
Full design: the `leftovers` section in `research/motivation.md`.

- **From:** Curiosity, not enjoyment, predicted extra play; one deep rule beats features (motivation 2, minimal-puzzle 1). [Source](https://www.pocketgamer.biz/fighting-the-monsters-the-making-of-threes)
- **Closest games:** Blokus, polyomino packers. None found that turns gaps into pieces.
- **Kill test:** Bots: random, tidy, hole-planning. Fails if tidy always wins.
- **Must hold:** Pieces must be readable above the thumb.

### 3. `bridges-up`
Full design: the `bridges-up` section in `research/marketability.md`.

- **From:** A bystander should see the trouble coming; one input doing two jobs (marketability 11, one-button-arcade 1). [Source](https://jesperjuul.net/handmadepixels/interviews/foddy.html)
- **Closest games:** Bridge-operator games where only open and shut matter. Search was swamped by draw-a-bridge games, no match seen.
- **Kill test:** One ship lane, one car lane, 60 s. Fails if players only use fully open and fully shut.
- **Must hold:** Half-open angles must be worth the most.

### 4. `last-chair`
Full design: the `last-chair` section in `research/design-books.md`.

- **From:** Start from something known and break one rule (minimal-puzzle 6, finding-the-fun 3). [Source](https://gamedeveloper.com/design/how-zach-gage-breaks-all-of-the-rules-in-i-really-bad-chess-i-)
- **Closest games:** Many musical-chairs games, all from the dancer's side; none seen where you run the music. Merged with `rigged-chairs` in finding-the-fun.
- **Kill test:** Dots on a circle, one tap. Fails if tapping at the first safe moment always wins.
- **Must hold:** Read both write-ups; pick whichever player role gives the better choice.

### 5. `rattle`
Full design: the `rattle` section in `research/game-feel.md`.

- **From:** Contact and release verbs feel good alone; tension belongs inside the verb (game-feel 13, 8). [Source](https://www.gamedeveloper.com/game-platforms/how-to-prototype-a-game-in-under-7-days)
- **Closest games:** Breakout, Holedown. There the wait comes after the shot; here you hold the tension before it.
- **Kill test:** One ball, two bars, no blocks, no sound. Fails if people stop squeezing within 60 s.
- **Must hold:** Shots must be limited or runs never end (Holedown).

### 6. `kingbait`
Full design: the `kingbait` section in `research/minimal-puzzle.md`.

- **From:** Telegraphed threats make losses feel earned; one move, two jobs (minimal-puzzle 3, 9). [Source](https://gamedeveloper.com/game-platforms/road-to-the-igf-subset-games-i-into-the-breach-i-)
- **Closest games:** King Chesscape, Robots, Shotgun King. Difference: aiming several real chess lines at one square.
- **Kill test:** Fails if a bot fleeing the nearest piece lasts as long as one that baits.
- **Must hold:** Playable by someone who does not know chess: always draw the paths.

### 7. `burnt-pocket`
Full design: the `burnt-pocket` section in `research/minimal-puzzle.md`.

- **From:** Familiar objects are the tutorial; show the consequence (minimal-puzzle 6, 2). [Source](https://gamedeveloper.com/design/using-familiar-objects-to-enhance-the-raw-accessibility-of-games)
- **Closest games:** Pocket-Run Pool and other solo pool games. No moving pocket seen.
- **Kill test:** Fails if players ignore where the cue ball stops, or balls take over 3 s to settle.
- **Must hold:** Allow aiming during the tail of a shot.

### 8. `load-bearing`
Full design: the `load-bearing` section in `research/physics-toys.md`.

- **From:** Leftovers and supports create decisions (physics-toys 4, 11). [Source](https://www.gamedeveloper.com/design/the-ins-and-outs-of-bouncing-balls-in-the-joyful-brick-breaker-i-holedown-i-)
- **Closest games:** Suika Game, Stevedore, ABRISS. None seen where breaking your own floor is the goal.
- **Kill test:** Fails if testers can't say which plank breaks next, or random drops reach 70% of careful depth.
- **Must hold:** Circles and boxes first; nothing merges.

### 9. `spoils`
Full design: the `spoils` section in `research/physics-toys.md`.

- **From:** Leftovers as the next decision; a control that looks like its force (physics-toys 4, 6). [Source](https://apps.apple.com/gb/story/id1414205579)
- **Closest games:** Angry Birds, Crush the Castle. They hand you ammunition; here destruction supplies it.
- **Kill test:** Fails if players run dry within three shots over half the time, or always hit the same block.
- **Must hold:** Must not feel like load-bearing: this one is about aiming.

### 10. `bad-floor`
Full design: the `bad-floor` section in `research/web-platforms.md`.

- **From:** Comic failure with instant retry is a proven web formula (web-platforms 6, 8). [Source](https://poki.com/blog/game-intelligence-car-games)
- **Closest games:** Level Devil (you're the victim), Trap Loop (title only, open it first).
- **Kill test:** One room, five tiles. Fails if players spring traps the moment anyone steps on one.
- **Must hold:** Show what each hero has learned.

### 11. `old-selves`
Full design: the `old-selves` section in `research/daily-and-social.md`.

- **From:** Success makes you exposed; trapping beats chasing (daily-and-social 5, 6). [Source](https://www.pocketgamer.com/slither-io/interview-the-future-of-slither-io-and-tips-direct-from-the-developer)
- **Closest games:** Time Travel Snake, Ouroboros and Avoid Your Past replay past selves as hazards. Here they are prey. Crowded: the trapping must be the game.
- **Kill test:** Five rounds, circles and lines. Fails if nobody shapes a route for later by run 5.
- **Must hold:** If past selves end up as things to dodge, it is a clone: stop.

### 12. `last-three`
Full design: the `last-three` section in `research/run-based.md`.

- **From:** Position and order can be the build, active from the first seconds (run-based 5, 6). [Source](https://gamedeveloper.com/design/freedom-through-constraints-the-design-of-michael-brough-s-i-imbroglio-i-)
- **Closest games:** Eatvolve, Devour, Feeding Frenzy-style games. Difference: the fourth meal always pushes out the oldest.
- **Kill test:** Circles, five traits, 60 s. Fails if players eat what is nearest and can't name their three.
- **Must hold:** The three traits must show on the body, not in a menu.

### 13. `floor-show`
Full design: the `floor-show` section in `research/run-based.md`.

- **From:** Where you stand decides your weapon (run-based 6). [Source](https://gamedeveloper.com/design/freedom-through-constraints-the-design-of-michael-brough-s-i-imbroglio-i-)
- **Closest games:** Imbroglio (turn-based, 4x4). Difference: real time, tiles burn out.
- **Kill test:** Fails if a bot circling the tiles in a fixed loop survives.
- **Must hold:** Write that bot first.

### 14. `kickback`
Full design: the `kickback` section in `research/game-feel.md`.

- **From:** Make one action do several jobs; refill by playing, not waiting (game-feel 5, one-button-arcade 2). [Source](https://www.thumbsticks.com/gdc-2016-ojiro-fumoto-on-polishing-downwells-gun-boots/)
- **Closest games:** Recoil shooters, single-arrow games. Difference: you aim two bodies at once.
- **Kill test:** Empty rink, one ball. Fails if catching on purpose works less than 1 time in 3 after two minutes.
- **Must hold:** Generous automatic catch.

### 15. `parcel-hop`
Full design: the `parcel-hop` section in `research/one-button-arcade.md`.

- **From:** The best one-button verb does several jobs with one limit (one-button-arcade 1, 4). [Source](https://www.thumbsticks.com/gdc-2016-ojiro-fumoto-on-polishing-downwells-gun-boots/)
- **Closest games:** Paperboy, In Transit, Package Toss. None seen where the dodge is the throw and the stack is health.
- **Kill test:** Fails if players hop every pothole and ignore doors, or a masher bot wins.
- **Must hold:** Space obstacles from current speed, 0.6 s warning minimum.

### 16. `outrun-tide`
Full design: the `outrun-tide` section in `research/motivation.md`.

- **From:** Easy to operate, player-chosen risk (motivation 4, 5). [Source](https://repository.tudelft.nl/record/uuid:c8957097-737e-4587-9ec8-c42984c48957)
- **Closest games:** Tidal Rush (endless runner), Tide Shift. Neither describes going out and back.
- **Kill test:** Ten waves. Fails if most people turn at the same depth every wave.
- **Must hold:** The pull-back must honestly predict the wave.

### 17. `habit-keeper`
Full design: the `habit-keeper` section in `research/failures.md`.

- **From:** A dominant strategy empties a game, and bots find it (failures 7). [Source](https://www.designer-notes.com/game-developer-column-17-water-finds-a-crack/)
- **Closest games:** Penalty games on portals; none confirmed with a visible habit map.
- **Kill test:** Five boxes, colours, numbers. Fails if nobody takes a cheap shot to move the keeper.
- **Must hold:** The researcher's simulation had weighing value against risk score 58 against 39 and 40 for the lazy rules. Keep that gap. Avoid a plain football look.

### 18. `early-hand`
Full design: the `early-hand` section in `research/finding-the-fun.md`.

- **From:** Remove what blocks you in a game everyone knows (finding-the-fun 3). [Source](https://jesperjuul.net/handmadepixels/interviews/gage.html)
- **Closest games:** No direct match found; parry and reaction games are nearest.
- **Kill test:** Three hand poses blended over 900 ms. Fails if players settle on one answer time, or feints feel like coin flips.
- **Must hold:** Every feint needs a visible tell.

### 19. `overgrowth`
Full design: the `overgrowth` section in `research/physics-toys.md`.

- **From:** Few marked targets, readable first bounce (physics-toys 1, 2). [Source](https://www.pcgamer.com/the-making-of-peggle/2/)
- **Closest games:** Peggle, Peglin, Holedown. Their boards wait or advance; this grows from what you missed.
- **Kill test:** Fails if aiming at mother plants survives no more than 1.5x random aim.
- **Must hold:** Bright garden, not a dark one; settle shots in about 3 s.

### 20. `whole-loaf`
Full design: the `whole-loaf` section in `research/daily-and-social.md`.

- **From:** Score, health and threat as one visible object (daily-and-social 5). [Source](https://apps.apple.com/ca/story/id1273615890)
- **Closest games:** King of the Crumbs, Seagulls vs Bread Man (titles only, open them first).
- **Kill test:** A dot, a shrinking circle, 30 boids. Fails if hoarding or constant throwing scores as well as mixing.
- **Must hold:** Loaf size is the only meter.

## Not picked

Reserves replace a pick that fails its kill test, in order.

| Slug | Area | G C L D N | Total | Why not |
|---|---|---|---|---|
| firewood | design-books | 2 2 2 1 1 | 8 | RESERVE 1. Cargo as a resource overlaps parcel-hop |
| snowbound | finding-the-fun | 2 2 2 1 1 | 8 | RESERVE 2. Never searched for clones |
| ink-debt | web-platforms | 2 1 2 2 1 | 8 | RESERVE 3. Crowded draw-a-line group |
| fell-swoop | physics-toys | 2 2 2 1 1 | 8 | RESERVE 4. A third collapse game |
| round-up | daily-and-social | 1 2 2 2 1 | 8 | RESERVE 5. A thumb may hide too much at 360 px |
| rigged-chairs | finding-the-fun | 2 2 2 1 2 | 9 | Merged into last-chair |
| shove-off | design-books | 2 1 2 1 1 | 7 | Close to kingbait |
| crowd-pleasers | design-books | 1 1 2 1 1 | 6 | Its own bot found that chains don't happen |
| house-rules | design-books | 1 2 1 2 0 | 6 | Existing versions; first rule may feel like guessing |
| tall-order | design-books | 2 1 2 1 0 | 6 | Waiter and plate-stacking games are common |
| hairline | game-feel | 2 1 1 1 2 | 7 | Hard to predict which piece falls |
| piano-run | game-feel | 2 1 2 1 1 | 7 | Not searched; weaker choice than parcel-hop |
| pluck | game-feel | 2 1 1 1 2 | 7 | Aim through a wave is hard to read |
| fell | game-feel | 2 1 1 1 1 | 6 | Close to Domino Trees; chain length looks like luck |
| ballast (gear) | run-based | 2 2 2 1 0 | 7 | Balloon To The Moon already sheds weapons to climb |
| ballast (bombs) | finding-the-fun | 2 2 2 0 0 | 6 | Several balloon-cargo games already do it |
| up-in-the-air | run-based | 2 1 1 2 1 | 7 | Five objects may be unreadable at 360 px |
| one-breath | run-based | 2 1 1 1 0 | 5 | Many freediving games |
| last-domino (run-based) | run-based | 2 1 2 1 1 | 7 | Domino games are crowded; three researchers proposed one |
| last-domino (finding-the-fun) | finding-the-fun | 2 1 2 1 1 | 7 | Same, with Dominontinue very close |
| tipping-point | minimal-puzzle | 2 1 2 1 1 | 7 | Same; the topple is a separate cash-out |
| high-pressure | one-button-arcade | 2 2 2 1 0 | 7 | Jetpack Firefighter exists, unopened |
| brolly | one-button-arcade | 2 1 2 1 1 | 7 | Umbrella Drop is near; may reduce to alternating |
| tailgate | one-button-arcade | 2 1 2 1 1 | 7 | One safe distance likely wins |
| double-dutch | one-button-arcade | 2 1 2 1 0 | 6 | Most crowded theme in its area |
| wake-the-deep | one-button-arcade | 2 2 2 1 0 | 7 | Get Rich / Dive Trying has the same control |
| loose-ladders | minimal-puzzle | 2 1 1 1 1 | 6 | Choice may be fake; dice variants exist |
| sonar-fog | minimal-puzzle | 1 2 1 1 1 | 6 | Needs explaining |
| top-floor | minimal-puzzle | 2 1 2 1 0 | 6 | Weakest novelty in its area |
| last-wheel | web-platforms | 2 2 2 1 0 | 7 | A jam game about wrecking your truck to reach the finish turned up |
| room-on-the-raft | web-platforms | 2 1 2 1 0 | 6 | Close to Too Large for the Barge |
| snowball-in-july | web-platforms | 2 2 2 1 0 | 7 | Snowball games are crowded |
| sticker-case | web-platforms | 1 1 1 1 0 | 4 | Crowded; clearing rule must be discovered |
| last-metre | motivation | 2 1 2 1 1 | 7 | One launch distance may win |
| punch-hole | motivation | 2 1 2 1 0 | 6 | Its own author calls it nearest to a clone |
| warmer | motivation | 1 2 1 1 1 | 6 | Colour reading needs explaining |
| beat-juggler | motivation | 1 2 1 2 1 | 7 | Never searched; hard for a new player |
| under-dragon | physics-toys | 2 1 2 1 0 | 6 | Dragon-hoard theme is crowded |
| dont-wake-it | marketability | 2 1 2 1 0 | 6 | Same idea as under-dragon, with a cash-out button |
| cairn-shot | physics-toys | 2 1 2 1 1 | 7 | Shortest safe throw may always win |
| everyone-smile | marketability | 2 1 2 1 1 | 7 | Waiting may score as well as acting |
| last-to-pull | marketability | 2 1 2 1 0 | 6 | Crash-betting feel; one height may win |
| overpacked | marketability | 2 1 2 1 1 | 7 | Rests on soft bodies |
| near-miss | finding-the-fun | 1 1 1 1 1 | 5 | Its own simulation: careful play won only 59% |
| nearest-bell | daily-and-social | 1 1 1 1 1 | 5 | Calm; distance hunts are common |
| knock-it-down | daily-and-social | 2 1 2 1 1 | 7 | Crowded stackers; same floor count each time |
| full-pond | daily-and-social | 2 1 2 1 1 | 7 | Fixed scoop level may win |
| counterweight | failures | 1 2 2 1 1 | 7 | Its simple bot reaches 96% of the best score |
| same-spark | failures | 2 1 1 1 2 | 7 | May collapse to pinching the slowest spark |
| ripple-skip | failures | 2 1 1 1 1 | 6 | Stone may outrun its own waves |
| last-lift | failures | 2 1 2 1 1 | 7 | May be a one-line distance rule |
| crease | failures | 2 1 2 1 0 | 6 | Highest clone risk in its area |
