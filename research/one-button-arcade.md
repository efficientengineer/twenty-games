# One-button arcade

One-input skill games: mastery, dual-purpose controls, instant restart. Researched 24 December 2026, 80 web calls (the full budget).

**How to read this.** Pages were read through a fetch helper that reported facts and short quotes; quotes were not re-checked against the raw page a second time. "From memory" marks anything not in a source opened in this session. "Inference" marks my own reasoning.

**Not reached**
- Fumoto's GDC talk on Downwell: the [Vault page](https://www.gdcvault.com/play/1023533/Polishing-the-Boots-Designing-Downwell) shows only the abstract. Two independent write-ups of the talk are used instead.
- Hipster Whale's and Halfbrick's GDC talks: write-ups only. The Jetpack Joyride one covers little besides its store, so that game supports no finding here.
- Red Bull's Crossy Road interview: page came back empty.
- The AppStories interview with Team Alto: audio only, no transcript.
- The last quarter of Saltsman's 2013 interview and of Green's essay, and the end of Wikipedia's Flappy Bird page, were cut off. Nothing from those parts is used.

## Findings

**1. The best one-button verb does several jobs at once, and its limits come from the same verb.**
Downwell's jump became a mid-air downward shot after testing showed jump was the button players used most. One press attacks, slows the fall and moves you. Fumoto linked it to Miyamoto's advice that a good idea solves several problems.
*For us:* before building, list what one press does. If it is only "avoid", change the verb. The jobs should sometimes want opposite timing, because that conflict is the choice (inference).
Sources: [Thumbsticks on the GDC talk](https://www.thumbsticks.com/gdc-2016-ojiro-fumoto-on-polishing-downwells-gun-boots/), [Famitsu on the GDC talk](https://www.famitsu.com/news/201603/16101475.html). Confidence: **high** (maker's talk, two reports agree).

**2. Refill the resource through play, never through waiting.**
Fumoto found that unlimited ammo became bullet hell and scarce ammo made people hoard. A refill timer broke the tempo. Refilling on landing fixed it.
*For us:* no cooldown bars. Tie the refill to a risky or rhythmic act such as landing, touching or passing.
Sources: the same two reports as finding 1. Confidence: **high**.

**3. The verb takes most of the time, and it can force the level to change.**
About 10 months of Downwell went on the gunboots and about 5 on areas, power-ups, music and tuning. The early Spelunky-like layouts were too cramped for the new verb, so he opened the space and added floating enemies.
*For us:* tune the verb in an empty box first, then design the space around it. Don't reuse a level layout from the reference game.
Source: [Famitsu](https://www.famitsu.com/news/201603/16101475.html). Confidence: **high**.

**4. Let one number be health, difficulty and score pace.**
Canabalt has no health bar. Hitting a box costs 30% of your speed, so a mistake also makes the game easier, and players can clip boxes on purpose. Difficulty was first tied to distance, then moved to speed.
*For us:* a mistake should cost progress and buy breathing room. This gives beginners longer runs without an easy mode.
Sources: [Saltsman, Tuning Canabalt](https://gamedeveloper.com/design/tuning-canabalt), [Engadget on the GDC postmortem](https://www.engadget.com/2010-03-11-gdc-2010-canabalt-postmortem.html). Confidence: **high**.

**5. Generated levels feel fair when they are computed from what the player can do now.**
Canabalt caps gaps at about two thirds of current speed, so one crate hit still leaves the jump possible. Special hazards are 3 to 8 plain buildings apart, roughly 10 seconds of rest. Its 480 px view gives 0.6 s of warning at top speed. Obstacle hitboxes are 2 px tall, and the runner's is about half the sprite.
*For us:* derive spacing from the player's current state, keep at least 0.6 s of warning, and schedule rests. On a 360 px wide portrait screen, travel vertically or zoom out to protect that warning time.
Source: [Tuning Canabalt](https://gamedeveloper.com/design/tuning-canabalt). Confidence: **high**.

**6. Restart should erase the feeling of loss, not only the wait.**
Super Hexagon restarts quickly and starts the music at a random point, so a new try feels like carrying on. Cavanagh said players don't feel they lose progress even after a 59-second run.
*For us:* keep music, camera drift and colour moving through death. Never replay an intro.
Source: [Engadget, Cavanagh live session](https://www.engadget.com/2012-09-21-terry-cavanagh-goes-inside-super-hexagon.html). No source gives a restart time in milliseconds. Confidence: **high** for the choice, **medium** for its effect.

**7. Mastery comes from a small vocabulary of patterns shuffled together.**
Cavanagh describes learnable waves and modes that train you to recognise them. The pieces repeat while their order changes. Harder modes change the mix.
*For us:* write 8 to 12 named patterns and shuffle them. Run 10 differs from run 1 because the player reads a phrase, not single obstacles.
Source: [Engadget, Cavanagh live session](https://www.engadget.com/2012-09-21-terry-cavanagh-goes-inside-super-hexagon.html). The 8 to 12 figure is my inference. Confidence: **high**.

**8. Hard works only when the rules are few and constant.**
Flappy Bird has one bird, one tap and one kind of obstacle; Nguyen refused to add elements as players progressed. Its sequel, Swing Copters, added skidding, speed-dependent slowing and swinging hammers. A reviewer gave it 2.5 out of 5, too demanding for most people and too simple for experts. The sequel was slowed and made more predictable about four days after release.
*For us:* one moving rule for the player and constant physics. New hazards must not change how the button feels.
Sources: [Kushner's Rolling Stone feature](https://davidkushner.substack.com/p/masters-of-disruption-how-the-gamer-a9b), [Pocket Gamer review](https://www.pocketgamer.com/swing-copters/review/), [9to5Mac on the patch](https://9to5mac.com/2014/08/25/swing-copters-update-makes-flappy-bird-sequel-slightly-less-impossible/). Confidence: **high** for the facts, **medium** for the cause.

**9. Players forgive a hit they can see.**
Crossy Road's Andy Sum wanted obvious hit boxes and sharp edges so hops could be judged exactly. The Swing Copters reviewer felt cheated by hits that looked like misses, with no freeze frame to check.
*For us:* the visible shape is never smaller than the hitbox. Freeze about 150 ms on the contact point at death (the length is my inference).
Sources: [Pocket Gamer.biz, making of Crossy Road](https://www.pocketgamer.biz/making-of-crossy-road/), [Pocket Gamer review](https://www.pocketgamer.com/swing-copters/review/). Confidence: **high** for Crossy Road, **medium** for Swing Copters.

**10. Make failing funny.**
Hipster Whale wanted failure to be funny, not unfair; Sum's grandmother laughed after tapping into a car. Nguyen tried several bird deaths before choosing a faceplant and went through hundreds of sounds.
*For us:* budget real time for the death. It is the most-seen animation and the natural shareable clip.
Sources: [Thumbsticks on the Crossy Road GDC talk](https://www.thumbsticks.com/crossy-road-how-hipster-whale-reinvented-free-to-play/), [Kushner](https://davidkushner.substack.com/p/masters-of-disruption-how-the-gamer-a9b). Confidence: **high**.

**11. Let experts choose their own danger during the run.**
Downwell's combo was cut, then restored when Fumoto noticed he kept stomping enemies. Beginners can ignore it; players who chain kills without landing raise the difficulty and the payout. Game Maker's Toolkit calls it a hidden difficulty setting.
*For us:* put the greedy line inside normal play, not in a menu.
Sources: [Famitsu](https://www.famitsu.com/news/201603/16101475.html), [Game Maker's Toolkit transcript](https://amara.org/subtitles/ugr1vJiH2Dpo/en-gb/1/download/Downwells%20Dual%20Purpose%20Design%20%20Game%20Makers%20Toolkit.en-gb.vtt). Confidence: **high** for the history, **medium** for the reading.

**12. Add depth through the world, not through inputs.**
Alto's Odyssey added wall riding, moving rails, tornados and rushing water, and its makers say none needed a new control. Green's early essay on one-button games warns that a toggle confuses people because the same press doesn't always do the same thing.
*For us:* unlocks should change what the button meets. Prefer hold/release to toggles.
Sources: [iMore, Team Alto Q&A](https://www.imore.com/the-evolution-altos-odyssey-q-and-a), [Green, One Button Games](https://gamedeveloper.com/design/one-button-games). Confidence: **high** for Alto, **medium** for the toggle warning.

**13. Test with a masher and a holder before testing with people.**
Kenta Cho, with about 200 one-button games made, warns that mashing or holding can score endlessly and tells designers to test both. He also says having one button does not decide whether a game is exciting.
*For us:* the first bot script is three players: always mash, always hold, random. If one gets past a set score, the rules are broken.
Sources: [Cho on one-button actions](https://dev.to/abagames/how-to-realize-various-actions-in-a-one-button-game-fak), [his collection](https://dev.to/abagames/ive-made-111-one-button-mini-games-into-a-collection-out-of-200-created-3k8k). Confidence: **high** (maker).

**14. The score distribution shows the difficulty curve.**
Isaksen and Nealen treat score as survival time. In their model, constant difficulty gives a constant chance of dying per point, and steadily rising speed gives a rising one. In 175 million plays of a Flappy Bird web version, that chance fell quickly at higher scores. They suggest practice and weak players leaving, but call that a hypothesis.
*For us:* log deaths per second of play. A spike means one unfair pattern; a huge pile of zeros means the opening is too hard.
Source: [Isaksen and Nealen, AIIDE 2015](https://cdn.aaai.org/ojs/12846/12846-52-16362-1-2-20201228.pdf). Confidence: **high** for the data, **medium** for the explanation.

**15. On the web, loading is the first obstacle.**
Poki reports one game going from 40 MB and a 29.5 s median load at 50% conversion to 6 MB and 3.7 s at 72%. CrazyGames says top titles turn 80% or more of visits into a play of at least a minute. It counts 10 or more minutes of average play time as a good sign.
*For us:* our code-only games start with an advantage. A 90-second run needs roughly 7 runs per visit to reach 10 minutes, so the restart loop is what we are really building (inference).
Sources: [Poki on quality](https://poki.com/blog/what-makes-high-quality-browser-game), [CrazyGames launch metrics](https://docs.crazygames.com/resources/basic-launch-metrics/). Confidence: **high** for the figures; the Poki pair was also a rebuild, so load time may not be the only cause.

## Conflicts

| Question | One side | Other side | When each is right |
|---|---|---|---|
| Should difficulty rise? | Flappy Bird stays constant (8, 14) | Canabalt and Cho's games speed up (4, [Cho's method](https://dev.to/abagames/i-have-created-139-games-in-one-year-by-patterning-my-game-making-gc2)) | Constant suits runs of seconds, where each point is a milestone. Our 1 to 5 minute runs need a rise, preferably one the player can slow. |
| Start hard or gentle? | Cavanagh calls his first two modes practice, and testers who found it too hard later finished it | The Swing Copters launch was too hard and was softened in days | Start hard only if the rules are already obvious and patterns can be learned. Otherwise the first run must last about 20 seconds (my figure). |
| Is one tap always simplest? | Nguyen thought tapping the simplest phone input | Crossy Road began as one tap, which felt wrong, and constant swiping was tiring | One tap suits one axis. Crossy Road needed direction, so forcing one button would have hurt it. |
| Plan it or find it? | Illiger says Tiny Wings changed little from his first idea over [7 months](https://appagent.com/blog/andreas-illiger-tiny-wings-success-was-scary/) | Downwell had no design document; Ridiculous Fishing threw out about 90% | Planning works when one person already knows the feel, and Tiny Wings built on another game, [Wavespark](https://killscreen.com/one-andreas-illiger). Otherwise expect to throw work away. |
| Instant restart or lasting loss? | Super Hexagon removes the sense of loss | Getting Over It is built on losing progress and was [made to hurt](https://gamedeveloper.com/design/pain-difficulty-and-getting-over-it) | Lasting loss needs long sessions and a chosen audience. It is wrong for a short web run. |

## Games studied

"What players decide" and "why they replay" are my reading unless a finding is cited.

| Game | Core verb | Decision every few seconds | Why replay | What changed in development |
|---|---|---|---|---|
| Super Hexagon (2012) | Rotate (two directions, not strictly one button) | Which gap, and which way round | You recognise patterns sooner; quick restart (6, 7) | [From a three-hour jam](https://www.timeextension.com/features/the-making-of-super-hexagon-the-game-terry-cavanagh-never-expected-anyone-else-to-get), refined for months. Difficulty was the hardest task and he tuned it to his own growing skill. |
| Downwell (2015) | Jump that also shoots down | Fire, stomp or land to reload | Combos, varied upgrades | Three buttons became a double-use jump. Timed ammo, cramped levels and an early combo were cut; the combo returned (1, 2, 3, 11). |
| Canabalt (2009) | Jump, longer if held | When to jump, and whether to clip a crate to slow down | Distance score, new skyline each time | Difficulty moved from distance to speed (4). Built in about five days. |
| Flappy Bird (2013) | Flap | Tap now or a moment later | Runs of seconds, plain score | The [first version was easier](https://en.wikipedia.org/wiki/Flappy_Bird) and bored its maker, so he tightened it. Death animation went through several versions. |
| Crossy Road (2014) | Hop | Go now or wait, with an eagle punishing delay | Characters, funny deaths, sharing | One tap, then swipe, then an endless road-crossing game. The rotated camera and generated levels were turning points. Six planned weeks became twelve. |
| Ridiculous Fishing (2013) | Tilt to dodge, then to catch, then tap to shoot | How deep to go, which fish to take | Each phase pays for the next | [About 90% scrapped](https://www.gamedeveloper.com/business/-i-ridiculous-fishing-i-the-game-that-nearly-ended-vlambeer), including shop, interface and endgame. Fishing felt great but shooting didn't. |
| Alto's Odyssey (2018) | Jump, hold to flip | One more flip or land safely | Goals, calm mood, scoreless Zen mode | Extended past its 2017 target to about three years. New terrain, no new inputs (12). |
| Tiny Wings (2011) | Hold to dive | When to press on the slope | Flow, racing the night (from memory) | Only small changes from the first idea, by its maker's account. |
| **Swing Copters (2014), failed** | Tap to reverse sideways flight | When to reverse against your own skid | Little beyond stubbornness; reviewed at 2.5/5 | Slowed and made more predictable about four days after release (8). |
| **One-tap hyper-casual (2021 to 2023), faded** | Usually tap or hold | Often almost none (from memory) | Cheap ads kept installs coming | A genre, not one game. [Install share fell](https://www.pocketgamer.biz/hypercasuals-not-dead-but-it-is-slowing-down/) from 50% to 30% in two years, partly from ad-tracking changes. A [2026 publisher view](https://www.pocketgamer.biz/what-happened-to-hypercasual-the-markets-evolution-over-the-past-year/) says it is evolving, not dying. |

Only one failure here has good design evidence: Swing Copters. The second is a genre, because I found no maker's account of another failed one-button game.

## Candidates

All use one input: hold or tap anywhere on a phone; mouse button or Space on desktop. No aiming, so mouse position never matters. Listed in order of preference.

### 1. `parcel-hop`: Every hop throws a parcel
- **Hook:** Your bike is stacked sky-high with parcels, and hopping is the only way to deliver them.
- **Familiar start, one twist:** a paper round. The hop that clears a pothole also flings the top parcel at whatever is beside you.
- **Core verb:** tap to hop and throw.
- **Choice every few seconds:** a pothole and a doorstep rarely line up. Spend a parcel to stay safe, or hold on for the door and take the bump.
- **How you lose, and know why:** a pothole visibly spills three parcels and slows you. A low bridge clips everything above its edge. The run ends when the stack is empty.
- **Run 10 against run 1:** you spot spacings where one hop does both jobs, and you grab big refills knowing a bridge may follow. Unlocks change the load: parcels that bounce to a second door, eggs, balloons that lengthen the hop.
- **The still:** a tiny cyclist under a swaying tower of parcels, heading for a low bridge.
- **Controls:** one thumb: tap. Mouse: click.
- **From findings:** 1, 2, 4, 5, 10, 11.
- **Closest games:** Paperboy (from memory) and hop-over-obstacle runners. The difference is that ammunition, health, score and height are the same stack, and avoiding spends it. **I ran out of calls before searching for this exact idea, so check that first.**
- **Cheapest test:** grey boxes, one lane, one stack. Log how many hops do two jobs. If players hop at every pothole and ignore doors, or a masher bot wins, drop it.

### 2. `high-pressure`: The hose is your jetpack
- **Hook:** Fly on the recoil of your own fire hose, over a street that is burning.
- **Familiar start, one twist:** hold-to-rise flying. The jet that lifts you also puts out the fires, and rising heat was giving you free lift.
- **Core verb:** hold to spray down and rise; release to sink.
- **Choice every few seconds:** douse this fire for points and lose its lift, or ride the heat and leave it burning.
- **How you lose, and know why:** you sink into flames or hit a wall. Water shows as a tank on your back and refills when you land on rooftop tanks.
- **Run 10 against run 1:** you chain updrafts to save water and put out only the last fire before each landing. Unlocks change the jet: wide spray, burst nozzle, foam that makes a brief platform.
- **The still:** a firefighter balanced on a white column of water above an orange street.
- **Controls:** one thumb: hold and release. Mouse: the same with the button.
- **From findings:** 1, 2, 5, 9, 11.
- **Closest games:** Jetpack Joyride (from memory), and a small itch.io game called [Jetpack Firefighter](https://fundamental-phantom.itch.io/jetpack-firefighter) that I saw in search but did not open. The intended difference is that putting out a target removes your lift.
- **Cheapest test:** build with updrafts on and off. If players can't tell the versions apart after three runs, the twist isn't working and it is only a jetpack game.

### 3. `brolly`: Shield above, spear below
- **Hook:** Open, your umbrella floats and shields. Closed, it drops you like a spear.
- **Familiar start, one twist:** falling with an umbrella. Open protects only your head, closed attacks only what is under you.
- **Core verb:** hold to open, release to dive.
- **Choice every few seconds:** hail from above wants it open, crows below want it closed, and both are on the way. Wind pushes you sideways only while open.
- **How you lose, and know why:** something hits the unprotected end. The death freezes on the contact point.
- **Run 10 against run 1:** you read mixed patterns, dive for speed and open at the last instant. Chaining spear hits without opening pays more. Unlocks change the umbrella: a bounce, a gust when opened, a hooked handle.
- **The still:** a bright umbrella against slanting hail, with crows rising underneath.
- **Controls:** one thumb: hold and release. Mouse: the same with the button.
- **From findings:** 1, 5, 7, 9, 11.
- **Closest games:** Downwell, and [Umbrella Drop](https://apps.apple.com/us/app/umbrella-drop/id1416569296), whose listing describes timing falls through gaps and smashing obstacles at speed. The difference is two opposite threats read at once instead of gaps.
- **Cheapest test:** one column, hail and crows only. If holding open wins, or players alternate without looking, drop it.

### 4. `tailgate`: Ride the slipstream
- **Hook:** Race a bicycle in the pocket of air behind a speeding lorry. Closer is faster.
- **Familiar start, one twist:** slipstreaming. The whole game is one distance: you to the bumper.
- **Core verb:** hold to pedal, release to coast.
- **Choice every few seconds:** creep closer for speed and score, or drop back before the brake lights. When the lorry turns off, sprint across open air to the next one.
- **How you lose, and know why:** you hit a bumper you could see, after brake lights you could see; or you fall out of the draft and the wind stops you.
- **Run 10 against run 1:** you learn how each vehicle brakes: the nervous van, the smooth coach, the tractor that drops hay. Unlocks change the bike: a sail, a bell that makes drivers speed up, a heavy frame.
- **The still:** a tiny cyclist a hand's width behind a wall of lorry, lit red.
- **Controls:** one thumb: hold and release. Mouse: the same with the button.
- **From findings:** 4, 5, 7, 8, 11.
- **Closest games:** [Slipstream](https://shoebear.itch.io/slipstream), a prototype with lanes, brakes and fuel. The difference is no steering at all and score from closeness.
- **Cheapest test:** two rectangles and a red light. If players settle at one safe distance and stay there for 20 seconds, drop it.

### 5. `double-dutch`: The ropes are the music
- **Hook:** Two ropes, one jumper. Hold a trick longer and hope the next rope is late.
- **Familiar start, one twist:** playground double dutch. How long you stay up is your bet.
- **Core verb:** tap for a quick hop; hold for a longer, higher trick.
- **Choice every few seconds:** the safe hop, or a spin that must clear two rope passes for far more points.
- **How you lose, and know why:** the rope catches your ankle and everything freezes there. The turners' arms show each change before it arrives.
- **Run 10 against run 1:** you know the rope phrases by arm movement and sound and fit tricks into them. Unlocks are new turners with different phrases, and a second jumper.
- **The still:** two huge glowing arcs crossing around an upside-down figure.
- **Controls:** one thumb: tap or hold. Mouse: click or hold.
- **From findings:** 6, 7, 9, 10, 11.
- **Closest games:** [Jump Doper](https://cozygamepals.itch.io/jump-doper-demo), a jump-rope reflex game tagged one button, plus other small rope games. The difference is readable phrases and a chosen trick length. This is the most crowded theme of the six.
- **Cheapest test:** two sine-wave arcs and a click track. If players never risk long tricks, or it is unplayable with sound off, drop it.

### 6. `wake-the-deep`: Your way down builds your way up
- **Hook:** Everything you pass on the way down wakes up. Now swim back.
- **Familiar start, one twist:** diving for treasure. Your descent creates the obstacles for your return.
- **Core verb:** hold to sink, release to rise. You drift from wall to wall on your own.
- **Choice every few seconds:** go deeper past another sleeper for better treasure, or turn back while the route is thin. Treasure also makes you rise more slowly.
- **How you lose, and know why:** you are caught by a creature you saw asleep and woke yourself. Reaching the surface banks the haul.
- **Run 10 against run 1:** you steer around sleepers going down because you are planning the way back. Unlocks change the dive: a decoy light, a heavier belt, one creature that stays friendly.
- **The still:** a small diver with a gold sack below a dark column of opening eyes.
- **Controls:** one thumb: hold and release. Mouse: the same with the button.
- **From findings:** 1, 4, 5, 11, and the phase loop in Ridiculous Fishing.
- **Closest games:** [Get Rich / Dive Trying](https://cruxial-x.itch.io/get-rich-dive-trying) has the **same control**, with currents moving you sideways. The difference rests entirely on the waking rule, so this is the weakest on originality.
- **Cheapest test:** compare sleepers that wake with ones that were always awake. If players don't change their route down by run 5, drop it.

### Dropped after attacking them
- **Conga-line runner** (everyone jumps at once, the tail falls into gaps): too close to Zombie Tsunami (from memory).
- **Snowball that shrinks when it jumps:** [Snowball Effect](https://westicles.itch.io/snowball-effect) already makes size your health, damage and progress, and the theme is crowded.
- **Lantern that rises when lit and burns fuel:** the search showed many lantern and balloon games, and it overlaps this repo's Last Light branch.
- **Lighthouse with a stoppable beam:** one search returned about ten small lighthouse games.
- **Crossroads traffic light:** familiar as an existing traffic-control game (from memory).

## Kill list

| Sounds good | Why not |
|---|---|
| Flappy Bird plus extra hazards or physics | Swing Copters: same designer, same audience, more variables, 2.5/5 and a softening patch within days (8). |
| One tap and nothing else, made very hard | Flappy Bird [sat unnoticed for about eight months](https://davidkushner.substack.com/p/masters-of-disruption-how-the-gamer-a9b) before it spread. Its fame can't be planned for. |
| A one-button Crossy Road | Its makers started there and it didn't feel right (Conflicts, row 3). |
| Three different minigames in one run | Ridiculous Fishing's shooting lagged behind its fishing, and most of the work was thrown out. Too much for a small prototype. |
| Ammo or stamina that refills on a timer | Tried in Downwell and removed because waiting broke the tempo (2). |
| A press that toggles between two hidden states | Green warns the same press then means different things (12). |
| Purely random obstacles | Canabalt's gaps are computed from speed (5), and Super Hexagon's waves are learnable (7). |
| Losing long progress as the hook | Works in Getting Over It for a chosen audience; wrong for a 1 to 5 minute run. |
| Shallow one-tap game carried by quantity | That model relied on cheap ads, and its install share fell from 50% to 30% (Games studied). |

## Biggest gaps
1. No source measures how restart time affects how often people play again. The belief is universal; the evidence here is designers' judgement.
2. No maker's account of a failed one-button game other than Swing Copters, and that case rests on a review and a patch.
3. No play-session data for one-button games on the web. Portal figures cover all genres.
4. `parcel-hop` has had no search for existing versions, and `high-pressure` has one similar title nobody has opened.
