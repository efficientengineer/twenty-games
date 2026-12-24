# Habit Keeper

**Hook:** The octopus remembers every throw. Build a habit, then break it.

**Experience sentence:** You train a smug stall-keeper to guard the wrong hole, then hit the one he left open.

**Play:** https://claude.ai/artifact/5WMbt31QqZBvqTPM7Gdgov (private), or open `index.html`.

## Rules
- Six holes with prizes. Tap a hole to throw. The ball lands exactly where you tapped, 0.36 s later, so you lead the swaying arms.
- He puts an arm on every hole you throw at. He has five; the oldest moves (it goes striped when it is next).
- The biggest pile of arms is the multiplier for every other hole. The discs always show the final payout.
- 18 balls. Each throw costs one. A ×3 throw gives the ball back, ×4 gives two, ×5 three (white pips under the disc). A grab costs two and makes his arms fatter for the rest of the run.
- Out of balls, run over. The holes then fill with the balls you threw, and your favourite shows gold. He starts the next run already leaning there.
- Wait more than 2.5 s and he gets suspicious: narrowed eyes, faster arms.

**Five-second clip:** three throws into one hole, arms pile up, ×3 on the hat, ball into the open 8, +24, his face.

**Look:** six colours. Teal, light teal, navy, yellow, cream, and red, which is only used for him and for low balls.

## Controls
- Touch or mouse: tap a hole. Tap the board to go again.
- Keys: Q W E / A S D or 1 to 6 throw. Hold left or right arrow to land off-centre. Space goes again, P pauses, M mutes.

## Stalls (unlock on best score)
Five arms, Short memory (3 arms, ×2 returns the ball), Gold every 4th (that ball pays double), No repeats (last hole shut), Guarded prizes grow, Two at once (an arm goes next door too), Long memory (8 arms). Daily uses one stall and one seed per date, unlimited tries, and counts days played.

## Kill test: passed after one rule change
`node tools/bots.js 1000` plays the real rules with noisy hands. Hand speed and aim error are my guesses, not measured from people.

**First version failed.** Three lives, no ball rack. Avoiding him ("best payout, never where two arms are") got 85 to 97% of the best bot, and only 1 to 3% of the best bots' throws were cheap bait. Nobody needed the twist.

**Change:** lives deleted, throws cost balls, only ×3 or better gives them back. While tuning it, a one-ball grab with six or seven fixed arms let a one-line rule beat the planner, so a grab costs two and he has five arms.

Mean score, 1,000 runs each, five-arm stall:

| Bot | Clumsy | Ordinary | Expert |
|---|---|---|---|
| Never press | 0 | 0 | 0 |
| Always press (no aim, no wait) | 99 | 101 | 101 |
| Same hole every time | 18 | 19 | 19 |
| Always coldest hole | 63 | 63 | 62 |
| Always richest prize | 92 | 96 | 99 |
| Random hole, aimed | 110 | 115 | 118 |
| Best payout now (greedy) | 138 | 152 | 161 |
| Best one-line rule found ("pile to 4, then cash") | 228 | 253 | 267 |
| Planner, 4 throws ahead | 426 | 515 | 595 |
| **One-line rule as % of planner** | **54%** | **49%** | **45%** |

- 28% of the ordinary planner's throws were cheap bait: a guarded hole that paid less than an open one.
- What the planner does: 28% feed the pile, 14% cash into an empty hole, 58% cash into a lightly guarded hole, which starts the next pile. It takes the top payout 46% of the time.
- Best simple rule on the other stalls, 150 runs: Short memory 54%, Gold 42%, No repeats 76%, Guarded prizes 67%, Two at once 16%, Long memory 60%. The first "prizes ripen" stall failed at 91% and was replaced.
- A run is about 21 throws at random and 71 for the planner: roughly 1 to 3 minutes.

## Passes
1. **Grey box.** Wrong: no reason to bait. Changed: ball rack instead of lives. Deleted: lives, growing arm count.
2. **Art and sound.** Wrong: the first hint line crossed other holes, a grab was unclear, the end panel hid the board. Changed: a wordless four-throw hint in run 1, the ball is dragged to his mouth, the end shows your throws, he remembers your last run. Deleted: ripening prizes.
3. **Small screens.** Wrong: holes poked past the board, the panel covered half of 320x568, runs were short. Changed: 18 balls, board slides up at the end. Deleted: a row of panel buttons, the prize discs and score line on the end screen.
4. **Character.** Wrong: he read as a red ball, the hit flash looked muddy, No repeats was close to a one-line rule (81%). Changed: hat carries the multiplier, solid flash. Deleted: No repeats' easy ball returns.
5. **Clarity.** Wrong: big score pops and dark confetti hid the arms you time next, ×3 was a blob. Changed: smaller, shorter pops drawn where you scored; plain hat number; background on its own canvas. Deleted: navy confetti and about half the particles at high multipliers.

Checked in Chromium with real touch, mouse and keys at 390x844, 1440x900, 320x568 and 844x390. No console errors. Median frame 16.7 ms unthrottled. With a 6x slower CPU and no GPU it was 28 ms; the game code is about 0.1 ms of a normal frame, the rest is software drawing. Not tested on a real phone.

## Closest games
- [KickOff AI Arena](https://www.framer.com/community/contests/agents-hackathon/submissions/HLgVDsqn1SkA7UB5wiKYfx/): a five-shot penalty round whose keeper studies your pattern. Nearest match. Its page mentions prediction feedback but no map, changing values or bait. Read as a description only, not played.
- [PPPenalties](https://gojur.itch.io/pppenalties): a keeper that predicts shots; the page doesn't say from what.
- [AI Rock Paper Scissors](https://slapbatt.itch.io/rockscissory) and [Shannon's 1953 mind-reading machine](https://boingboing.net/2023/06/20/can-you-beat-this-mind-reading-machine-invented-in-1953.html): they learn your habits, but keep the memory hidden.
- What differs here: his memory is the obstacle, it is always visible, and piling it up is how you score. No football.

## Known weaknesses
- The planner gets twice the score of a simple rule. That depth may be invisible to people: "seed the next pile while cashing this one" is never explained.
- Arms are easy to dodge one at a time, so the first throws carry little danger.
- At 200x112 you can tell it is an octopus guarding holes and see the score pop. You can't tell that you lose by running out of balls.
- Holding a thumb over a hole hides its arms at the moment of the tap.
- Sound was never heard by anyone, only checked for errors.
- Keyboard aim has three landing spots per hole; mouse and touch are finer.

## A human must judge
- Is throwing at the arms pleasant for 60 seconds, muted, ignoring score?
- With no help, does a new player pile arms on purpose by run 2? If nobody takes a cheap throw to move him, the twist is invisible: drop it.
- Do grabs feel like your own mistake, or like luck, with three or more arms?
- After a loss, can they say why, and what they will try next?
- Is 0.36 s the right flight time on a real phone? Is the music welcome after five runs?
- Are the unlock scores (70 to 400) reachable at a good pace?
