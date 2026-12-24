# Outrun Tide

**Hook:** The sea holds its breath while you loot it. Turn your back and it wakes.

**Experience sentence:** Greedy on the way out, sorry on the way back.

**Play:** open `index.html`, or the private artifact: https://claude.ai/artifact/GQ1vzfiQbav6yVJThsWCmq

**5-second clip:** a tiny runner with a tower of loot turns round; the sleeping sea opens its eyes and rears up as a mouth.

## Controls
- Touch or mouse: hold to run out, slide to steer, let go to run home. Once the sea wakes you always run home and a touch only steers.
- Keys: Space, Up or W to run out; Left/Right or A/D to steer; P pause; M mute.

## Rules
- Ten waves, about 9 s each. Caught ends the run; banked score stays.
- One number per swell sets the pull-back speed and the wave speed, so the pull-back is an honest forecast. The brows tilt with it. The eyelids lift as the breath runs out.
- The further the sea is drawn, the faster the wave and the further up the beach the red line moves.
- Loot is worth more further out. Boots are heavy and worth nothing. Wave 1 has no boots, pools drag from wave 4, a strip of firm sand speeds you from wave 7.
- After a loss, "turn here" marks the last point from which you would have made it, on the speed and load you had.
- Six kits, one at a time, each with its own best: bucket, net, board, stilts, flippers, moon.

## Closest games, and the changed twist
Pages read, games not played: Tidal Rush, Tide Shift, Tidewalk Treasure, Treasure Coast, Tidelands, Shiny Shores. **Shiny Shores** (Brackeys 12 jam) already has shells grabbed between crashing waves, so running out and back is not new. Changed twist: the wave is not on a timer, your own turn wakes it, and how far you drew the sea out sets its size. None of the six pages describes that. This is not proof that nobody has done it.

## Kill test: passed on the bot measures, after two rule changes
`node tools/bots.js 1000 v`. All rules share the same steering and the same 8% misjudgement; only the turn rule differs.

| Version | Best one-line rule / thoughtful bot | Most turns within 15% of one depth |
|---|---|---|
| 1. First grey box (300 runs) | 1.10, **fail**: always turn at 25 m won | 48% |
| 2. Wider swells, lighter load (300 runs) | 0.77, but grabbing the nearest item beat choosing by value | 34% |
| 3. Boots and clustered loot (1,000 runs) | 0.77 | 38% |
| 4. Shipped rules (1,000 runs) | **0.70** (limit 0.85) | **35%** (limit 80%) |

Shipped rules, mean score: thoughtful 160, turn at 3 s 112, turn at 35 m 108, grab 10 points 99, always press 13, random 12, greedy 0.1, never press 0. Thoughtful turn depth, 10th/50th/90th percentile: 24, 36, 60 m.
- The lazy rules on version 4 were run with the better steering only, which favours them.
- The bot settings were tuned by hand between versions 2 and 3, so read the ratios as rough.
- The concept's own test (do most *people* turn at the same depth over ten waves?) still needs people.

## Passes
1. **Grey box to picture.** Eyes sank into the mouth on wide screens, foam doubled, the hint thumb showed while banking. Fixed all three.
2. **Touch.** You could not steer home on touch, because letting go is going home. Now a touch only steers after the sea wakes. Deleted: running back out at a woken wave. The board was redesigned around that. The death view now fits above the panel.
3. **First minute.** Deleted boots from wave 1, and the kit picker from pause, where it threw away your run.
4. **Temptation.** Crowns were grabbed 0.07 times a wave, so they were no temptation. Moved crowns and pearls nearer; crowns doubled to 0.15 and the lazy rule's share fell.
5. **Ending.** The winner stood on wet sand. Now home is dry. Removed unused drawing state.

## Checked
Headless Chromium with real mouse, touch and keyboard events at 390x844, 360x640, 844x390 and 1440x900: no console errors. Median frame 16.7 ms; drawing at 4x CPU slowdown took 1.2 ms median, 5 ms at the 95th percentile, 43 ms worst. Not run on a real phone. A 200x112 still shows a small runner, a toothed wave and the red line. Daily seed gives the same beach after reload.

## Known weaknesses
- **Steering matters much less than turning.** Grabbing whatever is nearest still gets 90% of the thoughtful score.
- The median turn is 36 m, so most waves play in the near half. The far crowns stay rare.
- Kits were balanced with bots that don't know the kit. Moon scored highest (about 25% over bare hands); the board changed after that check and was not re-measured.
- "Turn here" ignores boots picked up on the way home, so those losses say "Those boots" instead.
- Kit labels are three words, and "Deep waves carry" (caught past 40 m, you ride home once) may not explain itself.

## For a human to judge
- Do you turn at the same depth every wave? After a loss, can you say what you misread?
- Does the pull-back speed read as a forecast without being told?
- Is it clear that turning wakes the sea? Is the wake-up funny on the tenth time?
- Sound: levels do not clip, but nobody has heard the mix or the loop.
- Thumb comfort, and whether the armful hides what matters.

All art and sound are made in code. No libraries.
