# Parcel Hop

**Hook:** Every hop throws a parcel.
**Experience:** the wobbly greed of carrying a tower that is your score, your ammo and your life, and choosing when to let it take a hit.
**Play:** https://claude.ai/artifact/MgMKFAVwUnKFpaKeccfpUU (private artifact), or open `index.html`.

## Controls
Tap, click, Space or Up: hop, and throw the top parcel. P or Esc pauses, M mutes. The first top button turns shake down.

## Rules
- Hop beside a yellow door: delivery, pays tower height x multiplier.
- A hop that hits a door or grabs a bundle raises the multiplier, more if it clears other things too. A hop that hits nothing resets it.
- Pothole on the ground: three parcels lost and you slow down. The multiplier survives.
- Bridge: takes everything above its edge. Doomed parcels turn red with a cross. Hopping lifts the tower into it.
- No parcels left: run over.

## Kill test: PASSED after one rule change
Same rules as the shipped game, `node bots.js 1000`. Every row is 1,000 runs.

| Bot | Mean score | % of best | Median secs |
|---|---|---|---|
| never press | 0 | 0 | 8 |
| random | 14 | 1 | 9 |
| always press | 35 | 2 | 14 |
| potholes only | 128 | 6 | 53 |
| novice (greedy, laggy, misses 1 in 5) | 457 | 21 | 35 |
| bundles only | 470 | 21 | 53 |
| doors + potholes | 472 | 21 | 36 |
| doors only | 541 | 24 | 24 |
| greedy (all three) | 1158 | 52 | 64 |
| greedy, not under bridges | 1167 | 53 | 64 |
| **doors + bundles, best one-line rule** | **1315** | **59** | 42 |
| thoughtful (looks 1.5 s ahead, up to 50 ms late) | 2213 | 100 | 88 |

What the thoughtful bot does at a pothole: takes the bump 31%, hops it together with a door 49%, spends a parcel only to clear it 20%.

**Read this with care:** the 80% rule holds for potholes only. It takes 88% of doors and 99% of bundles, so those are timing targets, not choices.

- First grey box: a bonus for two jobs in one hop. Greedy scored 48% of the best bot, but a bump was right only 2% of the time, so "hop or bump" was fake.
- Rule change 1: bonus deleted, replaced by the multiplier that an empty hop resets. Bumps became right about 30% of the time.

Loads, 60 runs each: best one-line rule against the thoughtful bot. Rubber 56%, Eggs 43%, Balloons 73%, Bricks 33%, Boomerangs 71%, Pizza 57%. Bumps are right 11% of the time with Eggs and 62% with Bricks.

## Closest games checked
9 web calls. [In Transit](https://blackflypress.itch.io/in-transit) (one-tap throwing, no hop described), [Package Toss](https://kettemakesgames.itch.io/package-toss) (aimed from a truck), [Parcel Run](https://horsehead.itch.io/parcel-run) (jump and throw are separate keys, hearts for health), [Pedal Panic](https://fnelix.itch.io/ld53-pedal-panic) (steer and throw, carry three), [Courier Dash](https://henke-makes.itch.io/courier-dash) (open-world driving). None says the jump is the throw or the stack is health. Read from their pages, not played.

## Passes
1. **Look, sound, loads, end card.** Wrong: the card hid the crash, the sunburst went muddy, the rider was small, restart wasn't under the thumb. Changed all four. Deleted the two-job score bonus.
2. **Loads.** Wrong: road manholes looked like potholes; Bricks killed a simple rider in 8 s. Deleted the manholes. Bricks starts with 12 parcels.
3. **Small and wide screens.** Wrong: short phones still hid the crash, pops were tiny on phones held sideways. The street now lifts above the card. Title and hook are painted on the road. Deleted the bridge-cleared sound.
4. **Opening.** Wrong: the novice bot lasted 24 s. Start with 9 parcels, wider gaps, more bundles at first. Novice now lasts 35 s.
5. **Replay on both sizes.** Wrong: big score pops were cut off at the left edge. Clamped.

Checked in headless Chromium with touch, mouse and keyboard at 360x640, 390x844, 844x390, 1280x720 and 1440x900: no console errors, 16.7 ms frames. At 4x CPU slowdown the phone sizes held 16.7 ms; 1440x900 dropped to 33 ms with software rendering. Not run on a real phone. The 200x112 still reads: red parcels, red line, low bridge.

## Contents
- Unlocks, by total doors delivered: Rubber 10, Eggs 25, Balloons 50, Bricks 80, Boomerangs 120, Pizza 170.
- Daily: same street and same load for everyone that day, unlimited tries, days played counted. Copy gives a text picture of tower height at each bridge.
- Palette: ink, mint, cream, yellow, cardboard, red, plus two darker mints for the skyline. Red means danger, though the bike and helmet use it too.
- All art and sound are made in code. No libraries.
- 5-second clip: a 19-parcel tower turns red and hits a bridge marked 5.

## Known weaknesses
- Bundles are always worth taking (99%), so "skip the refill, a bridge is coming" never happens.
- Beginners probably last about half a minute, under the brief's one minute.
- The multiplier reaches its cap of 9 in about four good hops, then has nowhere to go.
- The reset rule is only shown by the badge dropping to x1. Some players may not link it to the wasted throw.

## Only a human can judge
- Is hopping pleasant for 60 seconds, muted, with nothing to hit?
- Do people ever choose the bump on purpose, or hop every pothole by reflex? This is the real kill test.
- Do they work out by run 3 that an empty throw resets the multiplier?
- The sound: levels and music were never heard, only run without errors.
- Is the crash funny the tenth time?
