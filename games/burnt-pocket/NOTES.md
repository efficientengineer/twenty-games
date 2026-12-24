# Burnt Pocket

**Hook:** Your cue ball burns the next hole.
**Play:** open `index.html`, or the owner-only artifact: https://claude.ai/artifact/C2cNERMnMGPjw3CC5DqRzi
**Experience sentence:** I pot the easy ball, then see where my cue ball is going to stop, and change my mind.
**5-second clip:** one pull. A ball drops, the cue ball rolls between two others, the cloth burns open under them, and all three are gone: +6. It is the first shot of a new player's first run.

## Rules
- One pocket. When the balls stop, a new one burns where the cue ball rests, and the cue ball comes up out of the old one.
- Balls touching the new hole fall in and score. 1, 2, 3, 4 balls in a shot pay 1, 3, 6, 10.
- Dashed rings mark where the next balls land. Usually one, later two or three, and always enough to bring the table back to five. A ring caught by the new hole adds no ball and no points.
- Cue ball in the pocket: the pocket stays put and you replay from the same spot.
- 12 balls and the run is over.

## Controls
- Touch or mouse: pull back anywhere, let go. A tiny pull cancels. You can aim while balls roll; the shot queues.
- Keys: left/right aim, up/down power, Shift for fine, Space shoots, R restart, M mute, P pause.

## Kill test: PASSED for bots, not yet tried with people
Settle time averages 1.1 s; none of the bots' shots on the plain table took over 3 s (limit 3 s).
Bots play the page's own simulation with random aim error. Plain cue, 0.8 degrees and 3% power error:

| Bot | Runs | Mean score | Share of planner |
|---|---|---|---|
| never press | 1000 | 0.0 | 0% |
| random | 1000 | 0.8 | 4% |
| always the same full shot | 1000 | 1.0 | 5% |
| nearest ball, full power | 1000 | 3.1 | 14% |
| straight at the ball nearest the hole | 1000 | 2.3 | 11% |
| park the hole on the ring | 1000 | 0.6 | 3% |
| greedy: most pots, ignores the next hole | 1000 | 13.0 | 60% |
| fewest balls left on the table | 1000 | 16.8 | 77% |
| greedy: most points, counts the new hole | 1000 | 17.0 | 78% |
| planner: searches two shots ahead | 300 | 21.8 | 100% |

- The limit is 85%. Ignoring where the cue ball stops costs 40% of the score, which is the thing the test asks about.
- With steadier aim (0.3 degrees, 200 runs) point-greedy reaches 79%. The planner makes the same shot as point-greedy 34% of the time.
- The "greedy" bots try about 90 simulated shots each turn, so they are much stronger than any rule a person could follow.
- Other cues, point-greedy as a share of planner (40 to 60 runs, so rough): heavy 63%, stick 83%, wide 73%, wrap 79%, pull 64%, tilt 67%. **Stick is close to the limit.**
- The planner is a simple search, not a perfect player.

Rerun: `node tools/bots.mjs [runs] [cue 0-6] [aim error in degrees] [bot,bot]`

## Closest games
Opened: One Pocket Pool (GMTK 2019; its hole jumps, players say unpredictably), Rock It Or Pocket (pockets are redrawn at random after a pot), Pocket-Run Pool (score multipliers rotate, pockets stay), Reverse Pool, Cue Room, CUELESS, 3D Bumper Billiards. None puts the pocket where the cue ball stops. That is no proof that no such game exists.

## Passes
1. **Grey box.** Wrong: parking the hole on the ring was a safe way to stall and still score. Changed: caught balls pay nothing. The parking bot fell from 10 points to 1.
2. **Look and sound.** Wrong: score sat on top of the rack on wide screens; the ghost of the next hole often didn't show. Changed: score moved to the side panel, ghost shown through three contacts, first shot chosen to show the whole idea. Deleted: the hidden extra ball after potting the cue ball.
3. **Unlocks and small phones.** Wrong: three unlocks in the first shot, buttons overflowing at 360 px. Changed: harder unlocks, a compact layout, smaller wide hole.
4. **Late game.** Wrong: accurate play emptied the table to two balls, leaving no danger and no choice; the score popup hid the cue ball. Changed: rings refill to five, popup moved, rail flash off with reduced shake. Deleted: the "leave two balls" unlock.
5. **Daily and cues.** Wrong: "Again" could leave the daily by accident; Hole pulls scored about 100 for the planner. Changed: daily replays stay daily, share falls back to copy, Hole pulls is weaker with a rack of 9.

Checked in headless Chromium with mouse, touch and keyboard at 390x844, 360x640, 844x390 and 1440x900: no page errors, 60 fps on this machine, under 0.5 ms average to draw a frame while aiming. No real phone was used. The 200x112 still shows a hole, a cue ball and an aim line; that a full table loses is only clear in the loss still.

## Unlocked cues
Ploughs through (score 8), Stops on contact (burn under four in a run), Big hole with a rack of 9 (pot four together), Walls wrap round (score 15), Hole pulls with a rack of 9 (score 25), Table tilts (last 20 shots). The daily picks its own cue.

## Known weaknesses
- The ghost hole makes the next position easy to see, so careful players may sweep the aim slowly instead of reading the table. No clock pushes back on that.
- The first eight shots add one ball each and can feel gentle for a good player.
- A long run covers the cloth in scorch marks, which lowers contrast.
- The dashed rings are never explained in words.
- Sound was made without anyone hearing it.

## A person must judge
- Is pulling and shooting pleasant for 60 seconds, muted, with no goal?
- After five shots, can a new player say where the next hole will be? Do they start choosing shots for it?
- Do they sweep the aim until the ghost looks good, and is that fun or a chore?
- Are click, burn and bass pleasant, and balanced, on a phone speaker?
- Is the thumb steady enough for aiming on a small phone?

Art and sound are made in code. No libraries, no outside assets.
