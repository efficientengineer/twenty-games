# Not Me, Officer

**Hook:** You did it. Swap faces until they arrest someone else.

**Experience:** the nerve of keeping just enough of the evidence on your own face while the finger is still on your neighbour.

**5-second clip:** the finger swings to you, you drag your circled hat onto the creature next door, the finger swings to them, cage drops.

Play link (private): https://claude.ai/artifact/1ZPayahyEmPzz8i3zocVtZ

## Rules
- The witness fills in a sketch: hat, eyes, ears, nose, mouth. Matches get a red circle, and each head shows its count.
- After each clue, one swap: trade a feature with any neighbour, in either direction. Or keep your face.
- The finger always hovers over whoever would be arrested now. Dragging previews the result. A tie that includes you is you.
- Walk while wearing N matches: earn N x N dollars and N swaps back (start 3, hold 5). Walk clean: nothing.
- Nine witnesses. The framed neighbour leaves; the line refills after three. Later witnesses give 2, then 3 clues at a time.

## Controls
- Touch or mouse: drag a feature to a neighbour, or a neighbour's onto you. Or tap the feature, then the face. Big button keeps your face.
- Keys: up/down feature, left/right neighbour, Enter swap, Space keep or play again, P pause, M mute.

## Kill test
Bot loot is an average over 1,000 runs. `node sim/bots.js 1000` runs the engine that ships inside index.html; `sim/results.txt` is the last output.

**The concept as written failed.** With one free swap per clue, always swapping the newest match survived 100% of 1,000 runs, same as the planner.

**Rule change 1:** swaps are limited, and matches you still wear when you walk pay them back. Newest-swap dropped to about 10% of the planner, but skilled runs never ended (about 40 to 60 witnesses, the simulator's cap).

**Rule change 2:** nine witnesses, squared loot, and clues that come in bunches. This passed:

| Bot | Loot | % of planner | Survives all 9 |
|---|---|---|---|
| never swap | 6.4 | 9 | 1% |
| random | 7.0 | 10 | 1% |
| always swap | 6.5 | 9 | 1% |
| newest match (concept's test) | 9.1 | 13 | 36% |
| greedy (most matches while safe) | 40.5 | 58 | 64% |
| dump when in danger, grab on last clue | 54.3 | 78 | 97% |
| planner (24 sampled futures) | 69.9 | 100 | 97% |

Most common planner action is keeping your face, 38%, so no option is right over 80% of the time.

Caveats: about 20 parameter variants were compared in the simulator while making these two changes, so the numbers are tuned, not a blind test. The planner is approximate. The 78% rule is two rules joined and needs careful counting, but it is close to the 85% line.

All six tricks were tested too (200 runs each). Best simple rule: 71 to 83% of the planner. Two planned tricks were thrown out for failing: "nine swaps, no refunds" and "swaps copy instead of trade".

## Closest games checked
Suspect Sketch, Sketchy Individuals, Mugshot, Line Up: Draw the Criminal, Line-up (DawnWorks). In all of them you play the police, artist or witness. None describes trading features so someone else gets picked. Checked from their pages, not by playing them.

## Passes
Passes 3 to 5 share the last commit.
1. **Wrong:** sketch hid the progress dots, end card hid the face, small faces drowned in circles. **Changed:** layout, thinner circles, compact card. **Deleted:** long neighbour bodies.
2. **Wrong:** walking free looked like losing; swaps shown twice. **Changed:** win gets its own ending, arrow tokens for swaps. **Deleted:** glove art, number counter, leftover sketch and neighbours on the win screen.
3. **Wrong:** title collided in landscape, short phones hid the caught face, verdicts couldn't be skipped. **Changed:** scene slides up for the card, tap skips a verdict once paid.
4. **Wrong:** circles on both ears looked like two matches; tap-selection was hard to see; late game dragged. **Changed:** selected feature swells, last line-up gives 3 clues then 2. **Deleted:** second ear circle. Tried five clues at once and rejected it: some hands couldn't be survived.
5. **Wrong:** "Nose counts double" inflated the shared best score. **Changed:** best score per trick. **Deleted:** the shared best.

Checked in headless Chromium: real mouse, touch and keyboard, at 390x844, 360x640, 844x390, 820x1180 and 1440x900. No console errors. Drawing takes under 1 ms a frame; at 4x CPU slowdown with software rendering, half the frames were on time at 60 fps and the slowest 5% took 33 ms. Not run on a real phone.

## Known weaknesses
- **A careful player rarely loses.** Bots that dump whenever the finger is on them survive 97% of runs. After a few games the threat is a low score, not arrest.
- At 200x112 the still shows the line-up, the finger and who is caught. It doesn't show that you swap features.
- On narrow phones the sketch hides part of the hand when it points at the middle neighbours.
- Neighbour ties go to the leftmost, which is shown by the finger but never explained.
- Small red circles crowd a neighbour's face at 4 or 5 matches; the count carries it.

## A human must judge
- Is dragging features fun for 60 seconds, muted, before you care about score?
- Do new players work out unaided that keeping matches pays, and that they can steal them?
- Does the choice stay tense, or turn into arithmetic because the finger shows everything?
- Do people restart five times?
- All sound: it was written blind and never heard.
- Is a run 2 to 3 minutes for a person? A bot moving instantly takes 40 seconds.

## Assets
Everything is drawn and synthesised in code. No libraries. Creatures only, no real people.
