# Spoils

**Hook:** Your next shot is whatever the last one knocked loose.
**Experience:** "I need that tower down, but I need its rubble to land on my side first."
**Play:** https://claude.ai/artifact/3YAm8eeTFzMnEWumHshjg1 (private to the owner), or open `index.html`.
**The 5-second clip:** a king topples, lands in your cart, and gets fired screaming at the next king.

## Rules
Rubble that lands on your bank goes in the cart (6 slots). Stone, brick and most pieces that hit the moat are gone; wood and ice float back. Drop the king to move on; he becomes your next shot. Empty cart and the king still up: run over.

## Controls
- Touch or mouse: drag back anywhere, release to fire. Tap a cart slot to load it.
- Keys: arrows aim, Space fires, 1-6 load a slot, P pause, M mute, R restart.

## Kill test: PASSED after two rule changes
Mean kings felled. "Best bot" simulates 12 random reachable shots and weighs ammo against progress. Runs stop at 15 kings or 70 shots, so its score is an underestimate (19 of 150 hit the stop).

| Bot | Runs | Kings | % of best | Dry within 3 shots |
|---|---|---|---|---|
| never fires | 1000 | 0 | 0 | - |
| random aim | 1000 | 0.52 | 7 | 22% |
| always the same shot | 1000 | 0.95 | 13 | 22% |
| random block | 300 | 1.29 | 18 | 12% |
| always the front-most block | 300 | 0.32 | 4 | 20% |
| always the lowest block | 300 | 0.82 | 11 | 1% |
| always at the king | 300 | 1.96 | 27 | 16% |
| always the king's tower | 300 | 2.63 | 36 | 17% |
| under 3 shots: gallery, else tower | 1000 | 3.29 | 45 | 1% |
| simulates 12 shots, only cares about the king | 60 | 5.97 | 81 | 6% |
| best bot | 150 | 7.37 | 100 | 1% |

- Fake-choice limit is 85% for a one-line rule: the best simple rule reaches 45%. The 81% bot is not a one-line rule, since it tries each shot in the simulator first, but it is close to the limit.
- The best bot's most common target (a pillar of the king's tower) is 36% of its shots; the limit is 80%.
- With all six unlocks on: best bot 10.3 (60 runs), simple mixed rule 3.8, always-at-the-king 2.7 (200 runs each). The unlocks make a run longer, so an unlocked player has an easier game.

What failed on the way:
1. A plain castle: everything fell away from you and runs lasted one shot. Added a gallery hanging over the moat and a slope that throws rubble across it.
2. Then "always shoot at the king" got 85 to 100% of the best bot. Changed two rules: the king's tower stands apart from the gallery, and a cliff stands behind it so shoving it backwards no longer works.

`node src/bots.js 100 mix,thoughtful` reruns it; `P=1` turns the unlocks on.

## Closest games checked
Three searches and seven pages; two pages did not load ([Castle Sling](https://marconathan.itch.io/castle-sling) and one Steam listing). Nearest is [Teardown by Carvi](https://frederic-kuemmel.itch.io/teardown): skulls of beaten skeletons become catapult ammo. Its page doesn't say castle rubble does. [Sieger](https://games.jayisgames.com/review/sieger.php), [Castle Demolition](https://lavenderflorence.itch.io/castle-demolition), [Catapult Legend](https://store.steampowered.com/app/4506920) and [Slingshot Fortress](https://kiz10.com/slingshot-fortress/) don't mention it either. Twist kept.

## Passes
1. Grey boxes to playable. Wrong: the king as ammo won castles by himself, phone view wasted space, slots overlapped the moat. King made light, framing tightened, moat made shallow.
2. Castles ramped too slowly and desktop slots ran off screen. Steeper ramp, smaller margins, end card shows fired and returned.
3. Building the next castle took up to 300 ms on a slowed CPU. It is now built a little each frame while you play. Spring shots made heavier.
4. A bare hand hint didn't teach the pull. Replaced with the sling itself pulling back and showing its arc. Cart icons now show true size, because size is power.
5. Deleted the red "sunk piece" ghosts in the moat: unreadable, and the empty red slot already says why you lost. The sunk count now covers the whole run. 25 random runs in the page: no errors, none stuck.
6. The new castle rose through the old one and the king showed twice. The old one now sinks first.

## Unlocks (total kings felled)
Iron 2, keg 6, hook 11, ice 17, spring 24, balloon 32. Each appears in castles and works as ammo. The daily castle uses all six.

## Known weaknesses
- **Biggest: planning for ammo matters less than it should.** A bot that simulates its shots but ignores ammo still gets 81% of the best bot, because most good hits shed rubble your way anyway. No simple rule does that, but the "damage or ammo" choice is softer than the concept promises.
- The dotted arc shows exactly where the shot lands, so all the skill is in choosing the target. Experts may want less help.
- Best bots reach the 15-king stop, so a strong player's run can pass 5 minutes.
- Castles share one shape: gallery in front, tower behind. Run 10 differs by pieces more than by layout.
- The daily can differ slightly between browsers, because the physics uses floating-point maths.
- Frame rate was checked only in headless Chromium (16.8 ms at the 95th percentile, normal CPU), not on a phone.
- At 200x112 the pull and the target read well. How you lose (last slot turns red) is weak.
- Sound was written but never heard.

## For a human to judge
- Is the pull pleasant for 60 seconds, muted?
- Do people notice that rubble on their side becomes ammo, without being told?
- Do they say "I'll take the gallery first", or just shoot at the king?
- Do they ever tap a slot to change the order?
- Is the wait for rubble to settle exciting or slow?
- Does it feel different from load-bearing?

## Source
`src/` holds the parts; `sh src/build.sh` joins them into `index.html`. Physics: Planck.js 1.4.2, MIT, inlined. All art and sound are made in code.
