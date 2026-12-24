# rattle

Trap a ball between two walls, squeeze until it screams, then let it rip.

**Play:** https://claude.ai/artifact/GUXLiz12tb7mvRJzuLMkHB (private), or open `index.html`.

**Experience:** holding your nerve while the thing that gives you power breaks the thing that keeps you alive.

**Silent clip:** a white zigzag climbs between two cracking walls, the shot tears a line through ten blocks, and one wall bursts on the next squeeze.

## Rules
- Hold: the ball rattles. Each rattle adds 1 power and takes 1 from a wall. The line shows exactly where that power runs out.
- Let go: the ball breaks blocks until its power is spent, then drops. Each block in a shot scores one more than the last.
- Catch: repairs 2, plus 1 per 2 blocks broken, plus 6 per green block. A miss repairs nothing and drops the blocks two rows.
- A block that gets past the bottom row takes 1 from the wall below it. Run ends when a wall breaks.

## Controls
- Mouse: hold to squeeze, point to aim, let go to fire, move to catch.
- Touch: hold anywhere, drag to aim, let go, then touch and drag to catch.
- Keys: space, left and right. P pauses, M mutes.

## Kill test: passed by bots after 2 rule changes
1,000 seeded runs per bot on the final brick rules. Bots have aim noise, a 25% chance of one rattle too many and 6% missed catches. Run `node tools/bots.js 1000 '{}' 0`.

| Bot | Score | Of best |
|---|---|---|
| Thoughtful (repair need, low rows, score, wall cost) | 364 | 100% |
| Greedy (most blocks this shot) | 300 | 82% |
| Squeeze half your walls, best aim | 272 | 75% |
| Best fixed squeeze (10), best aim | 256 | 70% |
| Random | 105 | 29% |
| Squeeze 6, straight up | 36 | 10% |
| Never (one rattle, straight up) | 11 | 3% |
| Always (never let go) | 0 | 0% |

The most common squeeze in thoughtful play is 1 rattle, 21% of shots, so no length is right over 80% of the time. Greedy is close to the 85% limit. It searches the board at every 4 degrees, which a person cannot do. The thoughtful bot's weights were tuned by random search, so it is not a proven best.

What failed, and the rule that changed:
1. A block reaching the bottom ended the run. Every bot died near shot 15 and greedy scored 81 to 100% of the best, depending on tuning. Now a landed block cracks the wall below it, so there is one health bar and one way to lose.
2. Repair was one chip per catch plus long chains only. Now green blocks repair far more, so where you aim competes with how many you hit.

Other walls, 100 to 150 runs each, greedy as a share of thoughtful: rubber 59%, wedge 86%, bell 69%, moss 70%, kettle 96%, fuse 71%. **Kettle and wedge are over the limit**: on those, hitting the most blocks is nearly always right.

## Closest games
- [Holedown](https://gamedeveloper.com/design/the-ins-and-outs-of-bouncing-balls-in-the-joyful-brick-breaker-i-holedown-i-): the wait comes after the shot. Its maker says unlimited shots made rounds drag, so here every shot brings a row down.
- [Pong Twist](https://johnbrazell.itch.io/pong-twist), [Slappy Brick](https://griffinkat.itch.io/slappy-brick), [Arka](https://magicsofa.itch.io/arka), [Break-In](https://pered.itch.io/break-in): page descriptions read, none mentions trapping a ball to charge it.
- Three searches found no match. That does not prove there is none.

## Passes
1. **Look, sound, unlocks.** Wrong: grey box had no weight. Added palette, pitch-climbing rattle, chain notes, hit pause, daily, share. Deleted: instant death by block.
2. **Zigzag.** Wrong: the zigzag was a white blob, and balls at the edges could not be caught. Now six clean strokes, wider catch. Added the side zigzags on wide screens. Deleted: the line's kink inside the barrel.
3. **Balance.** Wrong: runs ended in 10 to 20 dull one-rattle shots with walls at 1. Base repair 1 to 2 and denser rows cut this from 5% to 2% of shots. Deleted: glass wall (squeezing 8 every time scored 90% of the best), replaced by moss. Fuse blast cut from 8 neighbours to 4.
4. **Fairness and clutter.** Wrong: the mouse had aiming dots before the squeeze, which gave free aim that touch did not get. Deleted the dots. Days played now counts any mode. Zigzag no longer resets mid-squeeze.
5. **Loss you can see.** Wrong: wall damage was hard to read at thumbnail size. Bites now show dark, cracks and numbers are bigger. Deleted the native-share dead end inside sandboxed pages (falls back to copy).

## Checked
Mouse, touch and keyboard input in headless Chromium at 390x844 and 1440x900; menus at 360x640 and 844x390. No console errors. 90th-percentile frame 16.7 ms. Drawing averages 0.7 ms with a 4x CPU slowdown. Not run on a real phone. File is 30 KB, no libraries, no outside assets. Bot runs through real mouse input took about 130 to 140 seconds.

At 200x112 you can tell you aim a shot from a small cannon at blocks. How you lose is weaker: the cracked walls are only a few pixels.

## Known weaknesses
- The line shows the exact result, so careful players may stall and plan. Planning before the squeeze is free.
- Catching is easy (a third of the width), so the second half of each shot has little tension.
- A beginner's run may be under a minute.
- Best score is per wall type, and scores between walls are not comparable.
- In phone landscape the field is only about 200 px wide.

## A human must judge
- Does anyone stop squeezing within 60 seconds? This is the concept's own kill test and it has not been run.
- Do people let go at different times, and can they say why?
- Does the rattle sound good or annoying after ten runs? Nobody has heard it.
- Does a first-time player work out catch and green blocks without help?
- Touch delay and thumb comfort on a real phone.
