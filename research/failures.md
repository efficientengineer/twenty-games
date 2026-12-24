# Failures: why small games die, and how to see it early

Researched 24 December 2026, about 80 web calls. Confidence: high = maker's own account or data; medium = solid secondary source; low = opinion. "Inference" marks my own reading.

**Short version.** Small games mostly die from a weak or lopsided core decision that its makers then cover with features, theme, polish or content. All of those are visible within a day of prototyping. Going viral, being daily and being juicy don't protect a game.

## Findings

### Weak cores and what gets piled on top

1. **Needing more features is the warning sign, not the cure.** Early Threes was too easy, so it got walls, arrows, a monster and powerups, which Vollmer later called band-aids. Progress came from removing them. He says one rule, only twins merge, took it from 10% to 90% complete.
   - *For us:* if pass 2 wants a new system to stay interesting, change the core rule instead. Unlocks come after the bare rule holds up.
   - [The making of Threes](https://www.pocketgamer.biz/fighting-the-monsters-the-making-of-threes). **High.**

2. **Theme and polish don't rescue a bad idea.** In the Experimental Gameplay Project (over 50 games, each under a week), "Spin to Win" was heavily themed to hide that it wasn't fun and became one of the site's most hated games. The team says polish did improve feel, but couldn't salvage a design. World of Goo's Kyle Gabler repeated the point at GDC 2011 about a game that lost six months before anyone had a playable prototype.
   - *For us:* judge the grey-box version, muted, before any art.
   - [Prototype in under 7 days](https://www.gamedeveloper.com/game-platforms/how-to-prototype-a-game-in-under-7-days), [GDC 2011 failure session](https://www.gamedeveloper.com/game-platforms/gdc-2011-game-designers-confront-learn-from-failure). **High.**

3. **Juice raised ratings in lab studies, but didn't bring players back in the one browser test found.** Hicks put plain and juicy versions of a browser game online. First sessions averaged 234 s plain and 217 s juicy, and only 1 of 35 players came back, from the plain version. The sample is tiny, the game was incomplete, and the reported statistics look wrong for a between-groups design. It shows no benefit; it doesn't prove there is none.
   - *For us:* "it feels better now" isn't evidence that anyone wants another run. Compare voluntary restarts with juice on and off.
   - [Hicks thesis, chapter 5](https://core.ac.uk/download/492524999.pdf). **Medium**: primary data, weak power.

4. **Feedback has to follow success.** In a pre-registered study (n=1,699, action RPG), amplified feedback lowered felt competence (-.43) and effectance (-.19) against the standard version. Feedback tied to success raised competence (.45), effectance and curiosity.
   - *For us:* scale the biggest effect to the quality of the play. If a bad move and a good move look equally loud, that is a bug.
   - [Kao et al., CHI 2024](https://publikationen.bibliothek.kit.edu/1000171104/152952099). **High** for action games; the authors say puzzle games need their own test.

5. **Curiosity predicted extra playtime; enjoyment didn't.** In the same study curiosity strongly predicted voluntary play (.86), while enjoyment had no significant effect on it. Voluntary play ranged from 6.2 min in the standard version to 10.2 min in the best amplified one, so amplification isn't simply bad.
   - *For us:* ask testers what they want to try next, not whether it was fun. No answer means no run 2. (Inference: the test question is mine.)
   - Same source. **High** for the result, **medium** for carrying it to web arcade games.

6. **Adding content or tweaks doesn't fix a repetitive loop.** Supercell tried several strategy changes and updates on Rush Wars, then closed the beta after about three months because players still found it repetitive. A tiny itch.io cleaning game had the same complaint and cut itself to 30 orders with the odd ones moved earlier.
   - *For us:* run 10 must differ because decisions interact, not because there is more stuff. Otherwise make the game end sooner.
   - [Supercell's closing post](https://supercell.com/en/news/rush-wars-closing), [Wash the WHAT?! postmortem](https://shinbubu.itch.io/wash-the-what/devlog/1883585/postmortem-a-stress-relief-game-that-doesnt-get-boring). **High.**

7. **One dominant strategy empties a game, and a dumb bot can find it.** Vollmer called 2048 broken because a script that mostly alternates two directions can beat it. Soren Johnson makes the general case with Civilization examples: a dominant strategy removes choice.
   - *For us:* write three one-line bots on day one. If a rule such as "always take the biggest" gets near the score of a thoughtful bot, the choice is fake.
   - [Game Informer on Threes and 2048](https://gameinformer.com/b/news/archive/2014/03/28/threes-developer-speaks-out-against-flood-of-clones), [Water Finds a Crack](https://www.designer-notes.com/game-developer-column-17-water-finds-a-crack/). **High** as maker accounts; Vollmer is also a rival of 2048.

8. **Complexity kills faster than shallowness on the web.** The maker of Stickman Hook says a game he made deeper by adding complexity got zero engagement, and that his simplest, fastest-built games earn most. Zach Gage cancelled Pile-Up Poker's third prototype for having too many permutations. George Fan's Cat-Mouse Foosball failed because too much was going on.
   - *For us:* depth must come from one rule meeting itself. Count the things a new player must track; aim for three at most (my number).
   - [Blumgi interview](https://poki.com/blog/developer-spotlight-blumgi-games-part-1), [Pile-Up Poker](https://www.gamedeveloper.com/design/how-pile-up-poker-survived-cancellation-to-become-a-puzzmo-hit), GDC 2011 above. **High.**

### Losing the player before the core shows

9. **The first minute is the harshest filter.** Blumgi's rule from tests of about 500 players: if fewer than half pass the first minute, either onboarding or fun has failed. Vortella's Dress Up lost half its testers at one text box. CrazyGames says top games turn 80%+ of visits into at least a minute of play.
   - *For us:* no words before the first success. The first input must do something good.
   - Blumgi above, [Vortella's Dress Up](https://poki.com/blog/i-quit-my-job-to-make-a-dress-up-web-game-and-it-blew-up), [CrazyGames metrics](https://docs.crazygames.com/resources/basic-launch-metrics/). **High**; thresholds are each platform's own.

10. **Some apparent boredom is a control accident.** OnRush watched recordings, saw the pointer leaving the game and clicking other thumbnails, locked the mouse, and reports engagement going from 2 to 10 minutes.
    - *For us:* before redesigning, watch where sessions end. Prefer verbs that work when the pointer or thumb drifts outside the play area.
    - [OnRush on playtests](https://poki.com/blog/higher-success-rates-with-playtests). **High** as a maker's report, but one game.

11. **Difficulty and control swaps are poor rescue tools.** Chain Cube tried three difficulty increases and none worked; swapping swipe for tap lowered every metric. Removing forced ads, saving progress and dozens of A/B-tested changes did help.
    - *For us:* find the right input in the toy stage. Don't answer "boring" with "faster".
    - [Chain Cube account](https://gamedeveloper.com/business/developing-a-hyper-casual-project-that-got-turned-down-by-a-publisher-because-of-the-metrics). **High** for that game.

12. **A fun that needs other people often never gets seen.** In StarLicker only 6.8% of matches ended normally and almost 65% ended in an automatic forfeit. In Gasketball the design pushed people to multiplayer that very few tried; 0.7% of 200,000+ downloads paid.
    - *For us:* the first solo run must contain the best part. A daily seed adds to it and can't be the reason to play.
    - [StarLicker postmortem](https://www.gamedeveloper.com/business/reflections-on-an-indie-failure-starlicker-postmortem), [Gasketball numbers](https://www.pocketgamer.biz/in-app-purchase-pain-how-to-avoid-releasing-the-next-popular-failure). **High** / **medium.**

### Markets, clones and time

13. **Viral daily games shed most of their crowd.** Heardle went from 69M monthly visits in March 2022 to 6M in March 2023 (Similarweb), then closed. Public Wordle grids on Twitter fell from over 300,000 a day to about 30,000 between February and September 2022. That measures sharing, not playing, and the NYT says a large daily audience stayed.
    - *For us:* the share text brings people once. A daily seed isn't a retention plan, so the endless mode must stand alone.
    - [TechCrunch](https://techcrunch.com/2023/04/14/spotify-is-shutting-down-heardle-the-wordle-like-music-guessing-game-it-bought-last-year), [MBW](https://musicbusinessworldwide.com/spotify-to-shutter-music-trivia-game-heardle-less-than-a-year-after-acquiring-it), [Slate](https://slate.com/human-interest/2022/09/wordle-nytimes-game-users-interview.html). **Medium.**

14. **Simple gets copied, and copies mostly don't stick.** 1024 arrived within weeks of Threes and 2048 soon after. In early 2014 a third of new iOS games in one 24-hour window were reported as Flappy Bird-inspired; Giant Bomb judged that none of Ketchapp's had really taken off. One hobbyist dropped his gravity-flip platformer on noticing he was remaking VVVVVV.
    - *For us:* if the honest pitch is "X but prettier", stop. Expect to be copied; launch the version that is already tuned.
    - [Meet the Clones](https://giantbomb.com/articles/meet-the-clones), [MacRumors](https://macrumors.com/2014/03/11/flappy-bird-dong-nguyen-interview), [Two failed ideas](https://itch.io/blog/655650/two-failed-game-ideas). **Medium.**

15. **More time doesn't make a prototype better.** The Experimental Gameplay team saw no link between build time and success, and lost a week salvaging a toy that took hours to make. Derek Yu describes two traps: restarting forever, and polishing with only sympathetic feedback.
    - *For us:* set the kill test before building. A fix may remove or change a rule once or twice; after that, bin it.
    - 7 Days article above, [Death Loops](https://derekyu.com/makegames/deathloops.html). **High** for the first, **low** (experienced opinion) for the second.

## Early warning signs to check in a prototype

Thresholds marked * are my proposals, not published figures. Run them in this order; the first costs an hour.

| Check | How | Stop or change the rule if | From |
|---|---|---|---|
| Toy test | Grey boxes, sound off, no score, 60 s | You stop touching it before 60 s | 1, 2 |
| Dumb bots | Random, greedy, safest and a mixed bot, 1,000+ runs each | A one-line rule reaches 85%* of the best bot's score | 7 |
| Dead choices | Log each decision's options and results | One option is best over 80%* of the time | 7, 8 |
| Silent start | Hand it to someone and say nothing | No deliberate success in 10 s*, or under half pass one minute | 9 |
| Name the death | Ask "why did you lose?" each time | Fewer than 4 of 5* match the log | 4, 8 |
| Next-run question | Ask "what will you try next?" | "Do better" or a shrug, rather than a plan | 5 |
| Unprompted restart | Say nothing after a loss; count restarts | Most stop before run 3* | 5, 6 |
| Juice off | Same testers, effects toggled | Restarts depend on the effects | 3, 4 |
| Run 10 | Compare decisions in runs 1 and 10 | Same choices, only faster | 6, 11 |
| Fix log | List what each pass added | Two passes in a row add systems | 1, 15 |
| Exit log | Record the last input before quitting | Exits cluster on a control slip, not a loss | 10 |

A bot can prove a choice is fake. It can't prove a game is fun; the human rows decide that.

## Conflicts

- **Does juice help?** Hicks' VR experiment (n=36) had plain at 2.8 and juicy at 5.6 out of 7 for enjoyment ([paper](https://core.ac.uk/download/228131996.pdf)), and the 7 Days team recommends generous feedback. Findings 3 and 4 found no return visits and lower felt competence. Both fit: juice improves how a moment feels, not whether there is a reason to continue. Use it freely on success, sparingly elsewhere.
- **Is a dominant strategy fatal?** Vollmer says it breaks 2048, yet 2048 became hugely popular. Players who haven't found the trick still have a game. It hurts most in our case, a score chase meant for run 10 and beyond.
- **Deeper or simpler?** Threes got better by adding a restriction; Blumgi's game died from added depth. Restricting a move adds depth at no learning cost; adding objects and systems adds load.
- **Kill or keep iterating?** [Voodoo](https://www.deconstructoroffun.com/blog/2025/06/02/how-voodoo-builds-hits-four-product-lessons-from-a-2000-prototypes-a-year-machine) cuts prototypes that don't look exceptional. Pile-Up Poker came back from cancellation and Chain Cube needed 50+ updates. The difference: colleagues kept playing Pile-Up Poker after it was cancelled, and Chain Cube already had 39% day-one retention. Iterate when people play unasked; kill when only the maker does.
- **Are crowded genres closed?** Zukowski wrote in 2023 that indie games aren't winner-take-all ([post](https://howtomarketagame.com/2023/01/09/are-vampire-survivor-likes-dead/)); by 2025 he describes three titles holding over 75% of Vampire Survivors-like players ([post](https://howtomarketagame.com/2025/11/12/the-cycle-of-a-hit-genre/)). Early in a cycle the first is right, late the second. This is paid Steam data, so only a rough guide to free web games.
- **Is Supercell's bar ours?** No. It closes games that won't last for years. Only the complaint, repetition after updates, transfers.

## Games studied

Core verb, choice and replay columns are partly my reading where makers didn't spell them out.

| Game | Verb | Choice every few seconds | Why replay | What makers say changed | Outcome |
|---|---|---|---|---|---|
| Threes | Slide | Merge now or keep the board loose | Higher tiles, visible mistakes | Band-aid features removed; twins-only rule; about 14 months | Hit, then overshadowed |
| 2048 | Slide | Which side to lock tiles against | Next tile looks close | Cirulli calls it an indirect clone; he hadn't played Threes | Hit with a known dominant strategy |
| Pile-Up Poker | Place cards | Which cards to place or discard | Better hands, daily deal | 5x5 to 4x4, three-card hands, discard hand, corner scoring | Cancelled, rescued; most-played daily title on Puzzmo after launch |
| Stickman Hook | Hook and release | When to let go | Flow, found shortcuts | A rope from another game cut to one button; an exploit was kept | His biggest success |
| Chain Cube | Shoot cubes | Which cube to hit | Merge chains | Forced ads removed; 50+ updates | Below 2 stars to 4.3 |
| Vortella's Dress Up | Dress and compete | Which item to wear | Expression, rivals | Text, scenarios and point-and-click removed; 3D world, then multiplayer | About 2 min to 12 min sessions |
| Heardle | Guess a song | Guess now or hear more | One a day, sharing | Bought by Spotify; no dedicated team | **Faded**: 69M to 6M visits, closed |
| Rush Wars | Pick and deploy units | Army make-up | Collecting | Strategy changes and updates didn't cure repetition | **Failed**: beta closed |
| StarLicker | Command units in 1v1 | Which unit to move | Beating a person | A 3-month plan grew; test feedback dismissed | **Failed**: about 11K downloads, under $300 |
| Spin to Win | Spin | Little real choice | None found | Theme added to hide the core | **Failed**: among the site's most hated |
| Frogged Cubed | Hop | When to cross | Levels | Plain and juicy versions compared | **Didn't hold players**: 1 of 35 returned |
| Flappy Bird | Tap | When to flap | Instant restart, clear death | Not covered in the source read | Pulled by its maker |

## Candidates

Ordered by how much I trust them. None has been played. "Sim" is a throwaway script I ran on simplified rules (3,000 to 4,000 runs per bot); it tests whether the choice is real, not whether it is fun.

### 1. `counterweight`
- **Hook:** Match blocks on a scale, but every match makes the scale lurch.
- **Familiar + twist:** Balance scale and match-three. Two blocks arrive together; you pick which goes left and the other goes right.
- **Verb:** Send left or right.
- **Choice:** Take the match and lose that pan's weight, or stay level and wait.
- **Loss:** The beam passes a marked angle and spills. The last lurch is replayed as a ghost beam.
- **Run 10 vs run 1:** At first you balance. Later you overload a pan on purpose before clearing it. Unlocks change block behaviour, such as balloons that pull up or glass that shatters under weight.
- **Still:** A steeply tilted beam, two tall coloured stacks, one block about to vanish from the wrong side.
- **Controls:** Thumb: tap the left or right half to swap or confirm. Mouse: the same, or arrow keys.
- **From:** 1, 7, 8, 9.
- **Closest:** Balance of Blocks and Balance Blox (seen in search only); [Scaletris](https://gamehearth.itch.io/scaletris), falling blocks on a scale. The page describes choosing a side for one piece. Here one choice loads both pans, and success is what unbalances you.
- **Sim:** With three colours, a balance-only bot lasted 78 pairs and scored 6.1 clears; a match-first bot lasted 48 and scored 12.0; a mix scored 12.5. Survival and score do pull apart.
- **Attack:** The simple match-first bot gets 96% of the best score, which fails my own 85% check as tuned. Scoring must reward big or risky clears more.
- **Cheapest test:** Grey boxes plus bots in a day. If no scoring rule pushes the match-first bot under 85%, or testers don't see why they tipped, drop it.

### 2. `same-spark`
- **Hook:** Several fuses, one firework. Make every spark arrive together.
- **Familiar + twist:** Lit fuses. Tap a loop in a cord to pinch it shut and jump that spark ahead.
- **Verb:** Pinch loops.
- **Choice:** Which spark is late, and whether to spend a loop now or save it for the finish.
- **Loss:** A spark that arrives alone burns a dud mark; three duds end the run. The gap is drawn on the shell.
- **Run 10 vs run 1:** Two cords become four, with crossings, damp stretches and splits. Unlocks change the tools: wet a cord, splice two, relight one.
- **Still:** Bright sparks racing down tangled cords to one dark shell.
- **Controls:** Thumb or mouse: tap loops with large targets.
- **From:** 2, 4, 8, 9. Burst size equals timing quality, so the loudest effect is always earned.
- **Closest:** [FireworkFuse](https://apps.apple.com/pt/app/fireworkfuse/id1497765688?l=en-GB), which is about rotating pieces to connect a path. This is about arrival time.
- **Attack:** It may collapse to "always pinch the last-placed spark". Loops must differ in length so overshooting is possible.
- **Cheapest test:** Straight lines and dots. If a "pinch the slowest" bot matches a planner, or testers watch rather than act, drop it.

### 3. `habit-keeper`
- **Hook:** The goalkeeper remembers every shot you take.
- **Familiar + twist:** Penalty shoot-out. The goal glows where you shoot most, and the keeper leans there. Coins move between zones each shot.
- **Verb:** Flick to shoot.
- **Choice:** The rich zone he expects, or a cheap shot elsewhere to pull him away.
- **Loss:** Three saves. Each save shows the heat you made.
- **Run 10 vs run 1:** You move from dodging him to baiting him. Keepers differ in memory: long, short, only corners, expects the opposite.
- **Still:** A keeper stretched toward a red-hot corner while the ball goes into the cold one.
- **Controls:** Thumb: flick or tap a zone. Mouse: click a zone.
- **From:** 5, 7, 8, 9.
- **Closest:** Many penalty games on portals. I found no confirmed one with a visible habit map, but only checked search results.
- **Sim:** Random scored 24, always richest 39, always coldest 40, weighing value against risk 58. Neither lazy rule works.
- **Attack:** If the glow shows everything, it's arithmetic; if it hides too much, saves feel unfair. The football look is also crowded, so it needs its own face.
- **Cheapest test:** Five boxes with colours and numbers. If testers never take a cheap shot to move the keeper, the twist is invisible; drop it.

### 4. `ripple-skip`
- **Hook:** Skip a stone on the waves your own skips made.
- **Familiar + twist:** Stone skipping. Each touch sends out a real wave, and landing on a rising face throws you further.
- **Verb:** Tap to dip.
- **Choice:** Touch now for a small hop and a new wave, or glide on to catch a crest.
- **Loss:** Speed runs out or you hit a trough and sink. The wave shape at impact freezes on screen.
- **Run 10 vs run 1:** You start laying waves for later. Ponds differ in shore echoes, wind and reeds; stones differ in weight.
- **Still:** A stone above overlapping glowing rings, one crest curling up beneath it.
- **Controls:** One button anywhere, so a drifting pointer does no harm.
- **From:** 2, 5, 6, 10.
- **Closest:** [Plip Plop](https://discourse.threejs.org/t/plip-plop-stone-skipping-on-photo-real-lakes-in-three-js-custom-water-shader-mobile/95774), swipe then timed taps; its maker describes ripples only as visuals. Here the waves are the terrain.
- **Attack:** The stone may outrun its own waves, which would kill the twist and leave a timing game that already exists.
- **Cheapest test:** A line, a dot and a 1D wave. If a fixed-rhythm tapper does as well as a wave-reader, drop it.

### 5. `last-lift`
- **Hook:** You control one thing: when the lift doors close.
- **Familiar + twist:** Holding a lift for someone running. Every second you wait annoys everyone already inside.
- **Verb:** Hold to keep the doors open; release to go.
- **Choice:** Wait for the runner or leave with what you have.
- **Loss:** Someone's patience runs out and they storm off; three walkouts end the shift. The culprit's face turns red first.
- **Run 10 vs run 1:** You learn who is worth waiting for. Passengers affect each other: a crying baby, a storyteller who calms people, a mover with a sofa.
- **Still:** A packed lift of glaring faces and one tiny figure sprinting down the hall.
- **Controls:** Hold anywhere with thumb, mouse or space.
- **From:** 8, 9, 10, 12.
- **Closest:** Several lift games on itch.io (seen in search only), typically about choosing floors. Only the door matters here.
- **Attack:** Could be a one-line rule: always wait for anyone closer than X. Passenger effects must change that answer.
- **Cheapest test:** Circles and patience bars. If a fixed-distance bot reaches 85% of the best bot, drop it.

### 6. `crease`
- **Hook:** Fold the paper so matching marks meet, before you run out of paper.
- **Familiar + twist:** Folding paper as a score chase. Marks that land on their twin turn gold; mismatches stain. Every fold shrinks the sheet.
- **Verb:** Drag an edge over.
- **Choice:** A big fold with many matches now, or a narrow one that keeps paper for later.
- **Loss:** No clean fold remains. The stained pairs that cost you stay visible.
- **Run 10 vs run 1:** You start planning the second and third fold. Papers differ: see-through, two-sided, torn.
- **Still:** A half-folded sheet with gold marks showing through where they meet.
- **Controls:** Drag from an edge with thumb or mouse, with a live preview.
- **From:** 1, 4, 7, 8.
- **Closest:** [Cartapli](https://discord.com/game/cartapli-fold-quest-1473517593242505245), folding to move and defeat enemies; Origami Match and Fold Match (seen in search only, so overlap is unverified).
- **Attack:** The highest clone risk here, and mirrored positions may be hard to read quickly.
- **Cheapest test:** Real paper and a pen, ten minutes. If the widest matching fold is nearly always best, drop it. Open Fold Match first.

### Dropped while attacking the list
- **Thin ice that cracks where you walked:** a well-worn mechanic (from memory), so a clone.
- **Reveal a picture and guess early:** depends on a content supply, like Heardle, and code-made silhouettes run out.
- **Two parcels, keep one and dodge the other:** needed explaining; its useful half became `counterweight`.
- **Race recordings of your past self:** already in the discarded brainstorm, with no finding asking for it.

## Kill list

- **Another merge grid or number slider.** Copied within weeks, with a known dominant strategy (7, 14).
- **One-tap gap flyer.** The market was flooded in weeks (14).
- **Small Vampire Survivors-like.** Late in its cycle, with three titles holding most players on Steam (Conflicts). A web version starts from "X but smaller".
- **"Wordle but for X".** Heardle lost about 91% of its visits in a year with a major company behind it (13). It also needs a content supply.
- **Anything whose fun needs live opponents.** Empty lobbies hide it (12). Vortella's shows multiplayer can lift a game that already holds people alone.
- **Audio-only play.** Two Experimental Gameplay attempts were called utter failures (2), and phones are often muted.
- **"All juice" toy with a score attached.** No evidence it brings anyone back (3).
- **Spectacle simulation without a decision.** The 7 Days authors describe technically rich toys with no gameplay (2).
- **A dull loop with 50 unlocks.** Added content didn't save Rush Wars (6).
- **Two genres bolted together with both full rule sets.** Overload is a repeated cause of death (8).

## Gaps

- The Threes email archive on asherv.com couldn't be opened, so its full list of rejected designs is missing. Rule details come from interviews.
- No measured player counts for the decline of .io games. The articles found rest on a student feature, so I drew no finding from them.
- Failures are under-reported: survivors write postmortems, and portals publish success stories. Poki's articles also promote its tools.
- Tim Ruswick's abandoned-prototype video was only available as a summary, so it isn't used.
- Nothing found measures replay in 1 to 5 minute web games against design choices. The link from these findings to "one more run" is reasoning, not proof.
