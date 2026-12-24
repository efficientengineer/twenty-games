# Load-Bearing

**Hook:** Break the floor before the pile reaches you.
**Play (private to the owner):** https://claude.ai/artifact/JsVn55gNDCXPKWHm3YNf6d
**Experience:** You feel the building strain under what you've piled up, then choose the one thing that brings it all down.
**5-second moment:** A safe lands on a floor bent almost double, its eyes screw shut, and six storeys go at once.
**Still:** `still.png`. Checked at 200x112: the crane, the bending floors and the red line all read.

## Rules
- Drop the held thing. Enough weight on a floor snaps it, and what was on it falls and hits the next one.
- What falls through a floor smashes where it lands, so each crash spends its pile.
- The crane sinks a notch per drop. You lose when the pile, or a floor you left whole, reaches the red line.
- Score is floors fully cleared. Thicker floor = stronger. Darker thing = heavier.

## Controls
Touch: drag, lift to drop. Mouse: move, click. Keys: left/right, space, P pause, M mute.

## Kill test: base game PASSED by a thin margin, all unlocks on FAILED
The bar: a one-line rule must score under 85% of the best bot, and random under 70% of careful play.

Final rules, no unlocks, a drop about every 1.2 s, 1,000 runs each on seeds not used for tuning (40001 to 41000):

| Bot | Mean floors | Share of best |
|---|---|---|
| Thoughtful (fill, predicted break, landing, headroom; hand-tuned weights) | 20.9 | 100% |
| Highest floor, best match of weight to need | 17.2 | 82% |
| Highest floor, most bent | 16.6 | 79% |
| Random | 3.4 | 16% |
| Greedy, always the most bent | 0.0 | 0% |
| Always-press, same spot | 0.0 | 0% |

- Never-press scores 0. Nothing moves until you drop, so waiting is safe. This one was reasoned, not run.
- The best bot is only the best I found. A better one would lower the shares.
- "Which plank breaks next": the on-screen warning is right 94 to 97% of the time when it says break, and about 96% when it says hold (`src/guess.js`). No human has been asked.

**How it got there, including what failed**
1. The first rules sat on the line: the one-liner got 84.4% of the thoughtful bot over 1,000 runs. An earlier 40-seed check against a weaker planning bot had it at about 90%, which would be a fail.
2. Tried: weight counts more in the middle of a plank, with mixed plank widths. Planner and one-liner tied. Deleted.
3. Tried: big crashes push the crane back up. No better. Deleted.
4. An 80-seed decider on the first rules gave 84.2%, so I went on. Three of four extra one-line rules, run to try to break the pass, scored 66% to 80%; the fourth scored 0.
5. During the build, making thin, medium and thick floors equally common widened the gap. I picked that mix from about a dozen settings, then confirmed it on fresh seeds (81.5%, then the table above after one more rule change).

**With all six unlocks on it FAILS the bar:** the one-liner scores 87% of the thoughtful bot (35.9 against 41.0 floors, 500 runs each, final rules; random 5.2). That covers the daily, which has them all. The unlocks add variety but narrow the choice, and the bots know nothing about the special pieces. Fix this first if the game is kept.

## Closest games opened
[Stevedore](https://apps.apple.com/gb/app/stevedore/id1441883318), [ABRISS](https://randwerk.itch.io/abriss), [Collapsen't](https://elendow.itch.io/collapsent), [Stack Stack Boom](https://pandaandcrow.itch.io/stack-stack-boom), [Stackdrop Chaos](https://xeraesh.itch.io/stackdrop-chaos). None of their pages describes breaking your own floor by weight. Pages only, not played.

## Unlocks (by best depth, on from the next run; the daily has all of them)
B2 long floors, B5 anvil (survives one crash), B8 ice (melts in four drops), B12 powder keg (explodes where it lands after a fall), B16 glass (only blows count), B20 hinged floors (tip their load sideways).

## Passes
1. **Wrong:** score and "next" covered the driver, old rooms cluttered the top. **Changed:** solid crane housing, more headroom. **Deleted:** the view above the crane.
2. **Wrong:** dropping every half second reached B141, because blows stacked and falling junk never smashed. **Changed:** junk smashes on a timer once it lands, the next drop waits for the last to land, floor strengths spread wider. **Deleted:** rapid fire. Hammering is still worth about 1.9x with the final rules (31.0 floors against 16.8 when waiting for things to settle, 200 runs each), down from about 10x.
3. **Wrong:** the crash number hid the crash, the held thing vanished during reload, a loss outlined only one of the floors at fault. **Changed:** all three. Nothing deleted.
4. **Wrong:** "will break" was false 17% of the time. **Changed:** a promised break now happens on a near miss. **Deleted:** false promises, mostly.
5. **Wrong:** a buffered tap could restart by itself, x2 popped constantly, Share failed inside the artifact frame. **Changed:** restart always needs a tap, share falls back to a text box, daily label. **Deleted:** the x2 pop, dead code, the grey-box page.

## Checked
Headless Chromium with mouse, keys and touch, at 360x640, 390x844, 1440x900 and 844x390. No console errors, no network requests, 339 KB. At 4x CPU slowdown on an emulated phone, median draw 2.1 ms and physics 0.5 ms a step; worst single spikes 13 and 23 ms, so a big crash may drop a frame. Not run on a real phone.

## Known weaknesses
- With every unlock on, and so in the daily, the main choice is close to fake (87%).
- Dropping as fast as the crane allows beats waiting, by about 1.9x.
- "Work on the highest floor" is most of good play. The skill above it is worth about a fifth more depth.
- A first run spent drilling one column ends at B0 after 19 drops, even with big crashes. It may feel harsh.
- Long chains fall off the bottom of the screen on short displays.
- Piles stay small because crashes spend them, so the crammed-building picture appears only near a loss.
- Phone landscape works but is tiny.

## A human must judge
- Can you say which floor breaks next, and do you ever save one for a bigger crash?
- Is dropping pleasant for 60 seconds with the sound off?
- All sound. It was written blind and nobody has heard it.
- Does the wait between drops (about 0.65 s) feel like weight or like lag?
- Does losing at B0 teach "clear the sides", or just annoy?

## Files
`index.html` is the game. `python3 src/build.py` rebuilds it from `src/`. Bots: `node src/bots.js 1000` (`FAST=70` for human pace, `SEED=n` to shift seeds), `src/deep.js` (planner), `src/tune.js`, `src/guess.js`. Physics is [planck.js](https://github.com/piqnt/planck.js) 1.4.2, MIT, inlined with its licence. All art and sound are made in code.
