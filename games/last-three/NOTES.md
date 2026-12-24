# KILL TEST FAILED

Two rule changes, still failing, so this stops at grey boxes: no art, sound, unlocks, daily seed or polish.

**A one-line rule ("only eat blue") scores 850. The best bot that thinks about its body scores 804.** The limit was 85% of the best bot; here the one-liner is the best bot.

Final version, 1,000 runs per bot, same seeds for all, half portrait and half landscape. Bots decide 10 times a second and act 0.2 s late. Runs stop at 300 s.

| Bot | Mean score | Median | Median run (s) |
|---|---|---|---|
| Only eat blue | **850** | 608 | 189 |
| Thoughtful (body, crowds, danger) | 804 | 591 | 100 |
| Always eat a kind you don't have | 739 | 511 | 94 |
| Nearest bug, dodging | 564 | 398 | 98 |
| Same kind as last meal | 444 | 341 | 137 |
| Always press (nearest, no dodging) | 70 | 37 | 31 |
| Never eat | 8 | 0 | 9 |
| Random | 6 | 4 | 19 |

- A planner that imagines 6 s ahead for each of six plans scored 747 over 150 runs, no better than the one-liners.
- The other half of the test passes: no plan was the planner's pick over 80% of the time (highest, "nearest", about 30%).

## Why
- Dodging decides the score, not the menu. The same dodging code gives very different food rules similar scores, and planning adds nothing on top.
- Colours are interchangeable. Sticking to one leaves two thirds of the mouths uninterested, so runs last twice as long. That is the opposite of the concept.

## Each version

| Version | Only blue | Thoughtful | Different kinds |
|---|---|---|---|
| Original: a bug scores the number of mouths chasing you, a swallowed mouth scores 10, 20, 30 | 628 | 552 | 577 |
| Change 1: swallowed mouths also multiply by the size of the chase; mouths come faster | 905 | 705 | 698 |
| Change 2: an eaten bug is replaced by a different kind, so a favourite gets fished out | 850 | 804 | 739 |

First two rows are 200 runs per bot, the last is 1,000. The changes were first judged on 16 to 40 runs, then rerun at these sizes. The thoughtful bot's weights are the best of 120 random settings tuned on change 2, so it may be undersold in the first two rows. A smarter bot could exist; I didn't find one.

## What was built
You are the last three things you ate. Each mouth wants one kind of bug, so your body decides who hunts you. Eat three of a kind in a row and you can swallow the mouths that hunt it. Beetle: survives one bite. Wasp: shoves mouths back when you eat. Frog: faster. Go hungry and the oldest meal drops off; empty and hungry, you starve.

- **Play:** https://claude.ai/artifact/HWtRik44VTCj5jAZ7LK1Fw (private)
- **Controls:** mouse to steer, or arrows/WASD; on a phone drag a thumb anywhere. P pauses. Tap, click or Space to go again.
- **Tested:** headless Chromium with real mouse, keyboard and touch input at 390x844 and 1440x900; no console errors, 16.4 ms a frame. Never tried on a real phone.
- `index.html` also holds code for six more bugs (snail, bomb, cricket, jelly, firefly, chameleon). They are switched off and untested.
- **Bots:** `tools/par.sh 1000 0,1,2`, one bot with `ONLY=planner node tools/bots.js 40`. `tools/tune.sh` tunes the thoughtful bot.

## Closest games
- [Eatvolve](https://papadar.itch.io/eatvolve): eat critters, steal their abilities. [Devour](https://itkdog.itch.io/devour-7drl-2021): a body part you eat replaces one of yours. [feederRL](https://ldd.itch.io/feederrl): eaten enemies become abilities in your belly.
- None of those pages mentions a three-meal limit or the oldest being pushed out. I read the pages, not the games. Morph Devour's page would not load.

## For a human to judge
- The concept's own test: after 60 s, can a player name their three meals, or did they just eat what was nearest?
- Is luring a crowd and then turning on it fun anyway? The bots measure choice, not feel.
- Do players see without being told that a red mouth wants the bug drawn on it?

## If someone picks this up (untested guesses)
- Make each kind do a job no other can, so a one-colour body gets stuck.
- Make ignored mouths dangerous, so a one-colour body isn't the safe one.
