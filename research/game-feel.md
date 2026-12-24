# Game feel and juice

Evidence gathered 24 December 2026. Every source is linked where it is used.

Read limits:
- **Not watched:** the Nijman, Jonasson and Purho, Berbece and Kelly talks. The YouTube pages could not be opened and the GDC Vault pages showed only the overview. Technique lists come from a university lecture's notes on the talks, so nothing here is a transcript.
- **Partly read:** "extract" marks figures that came from a machine extract of a long page, not from its verbatim text.
- **"Inference"** marks my own reasoning.

## Findings

1. **Tie big feedback to success, not to every input.** In a pre-registered study of one action RPG (1,699 players), success-dependent feedback raised competence, effectance and curiosity. Amplified feedback lowered competence and effectance. The authors suspect the amplified effects weakened the sense of agency. The longest average voluntary play came from amplified feedback that did depend on success: 10.18 minutes, against 6.17 for the standard version (extract). *For us:* a miss is quiet and a clean hit is loud; the difference between them is the information. [Kao et al., CHI 2024](https://publikationen.bibliothek.kit.edu/1000171104/152952099). **High** for direction, medium for transfer to our genres.
2. **Curiosity keeps people playing; enjoyment ratings do not predict it.** In the same study curiosity was the strongest predictor of enjoyment and the only predictor of free-choice playtime. Rated enjoyment did not predict playtime (extract). *For us:* spend effort on "what happens if I hit it there?", not on a fourth particle layer. [Abstract](https://spiral.imperial.ac.uk/entities/publication/253c32f5-d124-4a23-88b5-9aaaf114608d). **High** (one game, short session).
3. **Juice does not rescue or improve a verb by itself.** Two small research games tested with 40 people looked better when juicy, with no gain in enjoyment, competence or performance. A Quake III test with 32 people did show gains (extract). *For us:* judge the verb with grey boxes and sound off first. [Hicks thesis, 2020](https://core.ac.uk/download/492524999.pdf). **High** for the null result, medium for the Quake one.
4. **Few inputs, rich reaction.** Swink got a better feel from the same four keys by adding ramp-up and settling. He found direct mouse-style control had almost no weight. *For us:* a thumb supplies one simple signal, so mass, lag, slosh or stretch must supply the expression. [Principles of Virtual Sensation](https://www.gamedeveloper.com/design/principles-of-virtual-sensation). **High** (designer's own experiments).
5. **Make one action do several jobs.** Downwell's shot attacks and steers the fall through recoil, and touching ground reloads it. Fumoto tried a waiting-based ammo refill and removed it because it broke the tempo. *For us:* recovery must be something the player does, never something they wait for. [GDC 2016 write-up](https://www.thumbsticks.com/gdc-2016-ojiro-fumoto-on-polishing-downwells-gun-boots/). **High** (maker's talk, reported).
6. **Fudge timing and position towards intent.** Celeste widens almost every window a little: late jumps, early jumps, clipped corners, wall jumps from 2 pixels away on a 320x180 screen. Thorson credits this for a hard game feeling kind. *For us:* resolve near misses in the player's favour, and never tell them. [Celeste & Forgiveness](https://maddymakesgames.com/articles/celeste_and_forgiveness/index.html). **High** (maker).
7. **Let a mistake lower the difficulty.** Canabalt first got harder with distance, then switched to running speed. A stumble costs 30% of speed, which also makes the next jumps easier. Its obstacle hitboxes are only 2 pixels tall. *For us:* one resource can be score, danger and health at once. [Postmortem](https://www.engadget.com/2010-03-11-gdc-2010-canabalt-postmortem.html), [Tuning Canabalt](https://gamedeveloper.com/design/tuning-canabalt). **High** (maker).
8. **Aim for the pocket, then watch.** Holedown clicked when rounded corners created small pockets where balls rattle wildly. Jonasson calls the bouncing hypnotic. Unlimited shots made rounds drag on, so shots were capped. *For us:* a short skilled input can buy several seconds of spectacle, if inputs are scarce. [Holedown interview](https://gamedeveloper.com/design/the-ins-and-outs-of-bouncing-balls-in-the-joyful-brick-breaker-i-holedown-i-). **High** (maker; he also co-gave the juice talk).
9. **Randomness needs a readable first bounce and a generous finish.** Peggle dropped spinning crosses because bounces could not be anticipated. It dropped "clear every peg" because the last one was miserable, and set 25 target pegs instead. *For us:* never make players hunt the final leftover. [The Making of Peggle](https://pcgamer.com/the-making-of-peggle). **High** (makers).
10. **Hit stop, coherent sound and camera control go with "impact".** Researchers classified 281,720 Steam comments on 96 action games and compared the best and worst rated. Those three features separated them most. *For us:* build these before particles. [Lin et al., 2022](https://arxiv.org/pdf/2208.06155). **Medium**: correlation, Chinese-language comments, no significance tests.
11. **Juice must fit the material.** Kelly's counter-talk objects to dust where there is no dust and bouncy tweens on hard rocks. *For us:* give each game one material and derive every effect from it. [GDC Vault overview](https://gdcvault.com/play/1020861/Don-t-Juice-It-or). **Medium** (his argument, overview only).
12. **Much of "screenshake" is design change, not effects.** The noted steps of Nijman's demo include lower enemy health, faster bullets, less accuracy, knockback, a short pause on hits and lasting corpses and shells. *For us:* tune time-to-result first, and leave permanent marks so the screen records the run. [Lecture notes on the talk](https://medienwissenschaft.uni-bayreuth.de/wp-content/uploads/GxD-10-Game-Feel.pdf), [report](https://gamedeveloper.com/design/vlambeer-co-founder-shares-advice-on-building-better-action-games). **Medium** (secondary).
13. **Lead with contact and release verbs.** An Experimental Gameplay Project prototype worked because sticking fingers in bubbles was satisfying, while a technically neat soft-body potato was no fun. Zip Zap's whole control is touch to contract, release to let go. *For us:* pressing, stretching and letting go are strong starts, but technology alone is not a verb. [Prototype in 7 days](https://www.gamedeveloper.com/game-platforms/how-to-prototype-a-game-in-under-7-days), [Zip Zap](https://gamedeveloper.com/design/game-design-deep-dive-creating-a-one-touch-platformer-in-i-zip-zap-i-). **High** (makers), small sample.
14. **A good verb still fails if the stakes cannot be seen.** Gunhouse's block sliding was fun alone, but players could not see its jammer blocks and found the stakes vague. *For us:* the thing you can lose sits at the point of touch, not in a corner. [Gunhouse deep dive](https://gamedeveloper.com/business/game-design-deep-dive-the-creation-of-gunhouse). **High** (maker).
15. **Design the death as its own moment.** Berbece's talk rebuilds one weak death animation in stages, through sound, shake, particles and composition. Nguyen tried an explosion, a bounce and a pulp for Flappy Bird before choosing a faceplant, then went through hundreds of sounds. *For us:* death gets one readable image and one sound, and it must show the cause. [Talk report](https://gamedeveloper.com/design/video-understanding-why-your-game-feels-bad-and-how-to-fix-it-), [Nguyen profile](https://davidkushner.com/article/the-flight-of-the-birdman/). **Medium** for Berbece (report only), **high** for Nguyen (interview).

## Conflicts

- **More juice or less?** Jonasson and Purho say to add it to anything; Kelly says it breaks immersion when it ignores context. A [survey of game feel research](https://ar5iv.arxiv.org/html/2011.09201) reports an earlier Kao study in which medium and high juice beat both none and extreme. The 2024 study found amplification lowered competence. They fit together if juice is moderate, tied to success and true to the material. More is right for a silent clip; less is right when the screen must be read quickly.
- **Forgiving or strict?** Celeste fudges in the player's favour. Nguyen tuned Flappy Bird so a slightly wrong tap kills. Strictness can work with one verb, one obstacle and an instant restart. Forgiveness is right once the player's intent is more complex than a tap. Swing Copters kept the strictness and slid down the charts within days, so strictness is not the reusable part.
- **Random or predictable?** Peggle's makers embraced randomness but removed bounces nobody could anticipate. Nijman's steps lower gun accuracy. Random is right in the outcome and texture, wrong in the first consequence of an aimed input.
- **Slow the player or keep the tempo?** Research links hit stop to impact, yet Fumoto removed a wait because it broke tempo. A few frozen frames after a success read as weight; a pause before the next allowed input reads as punishment.
- **Unlimited or limited action?** Endless shots made Holedown drag, and limited ammo first made Downwell slow. A limit works when skilful play refills it.

## Games studied

"(memory)" marks text not covered by the pages read. Unmarked entries come from the sources linked in the last column or under Findings.

| Game | Core verb | Choice every few seconds | Why people replay | What the makers say changed |
|---|---|---|---|---|
| Downwell | Shoot downwards | Fire to kill, fire to brake, or save ammo and land | Random levels; chaining kills without landing | Slow insta-death platformer first; stamina-style ammo tried and dropped; levels opened up; combos removed, then restored after playtests |
| Canabalt | Jump | When to jump and how long to hold | What the next building will be; reactive city | Difficulty moved from distance to speed; hitboxes cut; tuned by hand until it felt right |
| Holedown | Aim and fire balls | Which pocket to aim for with scarce shots | Hypnotic bouncing; upgrades | Shooting flipped from up to down; shots capped; rounded corners added; bombs and damage upgrades cut; a cash-out checkpoint cut because nobody used it |
| Peggle | Aim and drop a ball | Which first peg opens the best path (memory) | Lucky chains and the big finish (inference) | About 300 variants; spinning crosses dropped; clear-all became 25 targets; pachinko-style fever ending added |
| Fruit Ninja | Slice | Slice now or wait for a multi-slice, and avoid bombs (waiting: memory) | Halfbrick wanted every slice to satisfy; [over 300 million downloads by 2012](https://gamesradar.com/sweet-success-how-fruit-ninja-sliced-top) | Article gives no prototype changes; the team chose updates over a sequel |
| Celeste | Jump and dash | Which route, and when to spend the dash (memory) | Hard but kind (maker); mastery (memory) | Article lists the forgiveness systems, not the order they arrived |
| Super Hexagon | Rotate | Which gap, and which way round (memory) | Cavanagh wanted something to [obsess over and master](https://timeextension.com/features/the-making-of-super-hexagon) | Began as a 12-hour jam game; line art became filled shapes; most shading and 3D cut; difficulty rose with his own reflexes |
| Flappy Bird | Flap | When to tap | Easy to learn, hard to master; modelled on paddleball | Kept to two elements; heavy gravity; several deaths and hundreds of sounds tried. Withdrawn by its maker after more than 50 million downloads |
| Swing Copters (**faded**) | Reverse direction | When to flip (memory) | Little beyond beating a tiny score (inference) | About five days after launch it had peaked at US No. 2 and was [falling fast elsewhere](https://bgr.com/general/flappy-bird-vs-swing-copters/). An update [slowed it and eased the start](https://9to5mac.com/2014/08/25/swing-copters-update-makes-flappy-bird-sequel-slightly-less-impossible/) |
| Spin to Win (**failed**) | Spin (inferred from the title) | Not described | They did not: one of the site's most hated games | Its makers use it to show that heavy theming [cannot save a weak idea](https://www.gamedeveloper.com/game-platforms/how-to-prototype-a-game-in-under-7-days) |
| Gunhouse (troubled development) | Slide blocks | Which gun to load, and when to fight | Sliding was fun by itself | First prototype and five more ideas failed; three months became almost 18; matching was simplified after testers were lost |

## Candidates

All six are untested. Differences from existing games rest on one search each plus memory, except where noted.

### 1. `rattle`
- **Hook:** Trap a ball between two walls, squeeze until it screams, then let it rip.
- **Starts from / twist:** Breakout. You charge the ball by squeezing it instead of only returning it.
- **Core verb:** squeeze and release.
- **Choice:** one more second of squeeze for a faster, deeper shot, or release before your walls crack.
- **Losing:** every rattle chips your two walls, and the crack grows where the ball hits. When a wall breaks, the ball flies out through the hole. A caught return shot repairs one chip.
- **Run 10 against run 1:** six wall types change the squeeze: rubber stores more, a wedge splits the ball, a bell stuns blocks. Block layouts form pockets worth aiming into.
- **Still:** a white-hot zigzag jammed between two cracked bars, under a wall of blocks.
- **Controls:** thumb or mouse x moves the pair; hold to squeeze; release to fire. The ball leaves along the drag offset.
- **Findings:** 1, 4, 8, 12, 13.
- **Closest:** Breakout variants and Holedown. In those the wait happens after the shot; here the tension comes before it and is held by the player.
- **Cheapest failing test:** one ball, two bars, no blocks, no sound. If testers stop squeezing within 60 seconds, drop it.

### 2. `hairline`
- **Hook:** Tap the glass, watch the crack run, and don't drop what's frozen in it.
- **Starts from / twist:** tapping a frozen pane. Cracks run until they meet an edge or another crack, and any piece fully cut off falls.
- **Core verb:** tap, holding for a longer crack.
- **Choice:** take a safe sliver, or a huge slab that passes close to a frozen lantern.
- **Losing:** drop three lanterns and the pane goes dark. The crack that freed each one stays lit. Heat steadily adds stress, so waiting makes cracks run further.
- **Run 10 against run 1:** panes with grain, bubbles that bend cracks and wire that stops them; chisels that split three ways or crack in curves.
- **Still:** a glowing pane split like lightning, one great slab tipping out, three warm lanterns still held.
- **Controls:** tap or click for the start; drag for direction; hold for force. A faint preview shows only the first part of the crack.
- **Findings:** 2, 6, 9, 11, 12, 14.
- **Closest:** Qix (memory) and [Thin Ice](https://arcade.pirillo.com/thin-ice.html), a turn-based block-tapping game. Here the player draws irregular cuts in one continuous sheet, in real time.
- **Cheapest failing test:** a plain polygon that cracks and drops area. If players cannot predict which piece falls by their fifth tap, drop it.

### 3. `kickback`
- **Hook:** You have one cannonball. Firing it throws you the other way. Go and catch it.
- **Starts from / twist:** a cannon on ice. The shot is weapon, engine and ammunition, and catching it is the reload.
- **Core verb:** fire and catch.
- **Choice:** the best line for the target, or the line that brings the ball back to you.
- **Losing:** the ice shrinks and rivals shove you while you are unarmed. You sink where you slid off, with your last recoil line drawn on the ice.
- **Run 10 against run 1:** balls that curve, split on a bank shot or drag you along; rinks with bumpers and holes.
- **Still:** a tiny cannon sliding backwards towards black water, its ball mid-ricochet across scarred ice.
- **Controls:** drag back and release anywhere, or the same with a mouse. The catch is automatic and generous.
- **Findings:** 5, 6, 7, 8, 12.
- **Closest:** recoil shooters such as [Fire at me](https://store.steampowered.com/app/4064390), and single-arrow games such as Titan Souls (memory). The difference is aiming two bodies at once and meeting your own rebound.
- **Cheapest failing test:** an empty rink with one ball. If catching it on purpose is not satisfying, or happens less than one time in three after two minutes, drop it.

### 4. `piano-run`
- **Hook:** Steer a runaway piano downhill and arrive with as much piano as you can.
- **Starts from / twist:** a downhill dash. The vehicle is the score and the health: each crash knocks parts off, making it lighter, easier to steer and worth less.
- **Core verb:** dig in a heel.
- **Choice:** hold speed for the clock and tips, or drag a heel to make the turn.
- **Losing:** the last board comes off, or the runaway cart behind catches you. Broken parts stay strewn up the hill, so the pause view shows each mistake.
- **Run 10 against run 1:** different loads handle differently: a harp catches wind, a drum kit rolls apart, a double bass needs wide turns. Routes branch by width.
- **Still:** a grand piano airborne over a steep street, keys streaming behind it like birds.
- **Controls:** hold the left or right half to dig that heel, which turns and slows; release to roll. Arrow keys do the same, and the mouse uses screen halves.
- **Findings:** 4, 7, 11, 12, 14, 15.
- **Closest:** Canabalt for the speed rule, and downhill runners (memory). The difference is a body that comes apart and changes how it handles. This candidate had no search of its own.
- **Cheapest failing test:** a heavy box on a slope with three weights. If the heavy one is only annoying and not a proud challenge, drop it.

### 5. `pluck`
- **Hook:** Everything is falling and all you have is one guitar string.
- **Starts from / twist:** the firemen's trampoline. The net is a string: pluck it anywhere, and the wave also throws whatever else is resting on it.
- **Core verb:** pull and let go.
- **Choice:** where to pluck and how deep, given what the wave will do to the other passengers.
- **Losing:** three passengers slide off an end or land on a slack, just-plucked stretch. A dropped one leaves a gap in the melody and a mark where it fell.
- **Run 10 against run 1:** heavy, bouncy and sleeping passengers; strings of gut, steel or elastic; a second string in late runs.
- **Still:** one bright line bent into a deep V under a thumb, small round sleepers flung above it.
- **Controls:** drag the string down and release, with thumb or mouse. The grab zone covers the lower half of the screen.
- **Findings:** 1, 4, 6, 10, 11, 13.
- **Closest:** trampoline-rescue arcade games (memory). In those a paddle moves; here a travelling wave links every rescue. This candidate had no search of its own.
- **Cheapest failing test:** one string and three discs. If players cannot aim a disc at a marked spot after a minute, drop it.

### 6. `fell`
- **Hook:** One cut. How much of the forest can you bring down?
- **Starts from / twist:** toppling dominoes. The dominoes are trees of different heights and weights, and you choose each hinge.
- **Core verb:** swipe to cut.
- **Choice:** cut now for a sure short chain, or spend a cut trimming one tree to bridge a gap for a long one.
- **Losing:** five cuts per run; a long chain earns one back. Trunks that hit a nest tree cost a cut. Fallen trunks stay, so the broken link is visible.
- **Run 10 against run 1:** new species (springy birch, rolling log, hollow trunk that splits), wind, slopes, and saws that change the hinge.
- **Still:** from above, a whole hillside felled in one spiral, with a single tree left standing at its end.
- **Controls:** swipe across a trunk; swipe direction sets the fall. Mouse drag does the same.
- **Findings:** 2, 8, 9, 12.
- **Closest:** [Domino Trees](https://apps.apple.com/us/app/domino-trees/id1553438503), where one felled tree topples separate dominoes to reach a goal. This differs in making the forest the chain, with repeated cuts and an open score. It is the weakest of the six on originality.
- **Cheapest failing test:** 40 sticks seen from above. If the chain length looks like luck to someone watching their own replay, drop it.

### Dropped after attack
- **Carry a brimming glass through a crowd.** [Slosh](https://www.crazygames.com/game/slosh) already has 96 levels of careful water-carrying, and the search also showed several waiter-and-tray games. Replaced by `piano-run`.
- **Peel tape in one strip without tearing.** The search returned several peeling games, including [i Peel Good](https://apps.apple.com/app/i-peel-good/id1471374791). Replaced by `pluck`.

## Kill list

- **Another one-tap precision game.** Swing Copters had the same maker, huge publicity and a similar pitch, and still slid within days. Flappy Bird is not a repeatable recipe.
- **A game whose pitch is its effects.** Juice alone gave no enjoyment gain in the 40-person test, and amplification lowered competence (findings 1 and 3).
- **A soft-body or spring toy with no goal.** The makers of the Potato and spring prototypes each lost a week to them (finding 13).
- **"Clear every last piece" goals.** Peggle removed this because the final peg was miserable (finding 9).
- **Cooldowns or waiting to reload.** Fumoto cut his because it broke the tempo (finding 5).
- **Unlimited shots in a bounce game.** Holedown's rounds stopped ending (finding 8).
- **A mid-run "cash out and leave" button as the main tension.** Jonasson removed Holedown's because nobody used it. Release timing, as in `rattle`, keeps the tension inside the verb.
- **Limb-by-limb muscle control.** Zip Zap's early version was too delicate to be fun, and a tester found it impossible (source in finding 13).
- **Constant shake and full-screen flashes.** The survey warns that juice can hide which parts of the game matter. Keep big effects for rare successes and offer a reduced setting.

## Gaps

- The four talks were not watched, so step order and the speakers' own reasoning are second-hand.
- No source measures which verb feels best alone. The ranking of verbs here is inference from makers' accounts.
- The full 2020 Kao study was not reachable; its result comes from the survey.
- Swink's response-time thresholds are named in the survey without numbers, so none are given here.
- Nothing here covers touch latency in mobile browsers. Measure it on a real phone.
