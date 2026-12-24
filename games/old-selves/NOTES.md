# Old Selves
**Rope the runs you left behind.**

Play (private artifact): https://claude.ai/artifact/D3jxXFEWBiqBWyenJ2khTp

**Experience:** the mess in the arena is all your own doing, and you laid some of it on purpose.

**5-second clip:** time rewinds, your white rope turns into a worm, then one loop closes round five old selves and swallows them.

## Rules
- Eight rounds of 12 seconds. After each one your run comes back as a worm on its exact route.
- Close your rope round two or more worm heads to take them, for good. One alone doesn't count.
- Points: each worm is worth 1 + what it ate, and every worm past the second doubles the ring.
- Touch a worm with your head and the run ends. Your own rope is safe to cross.

## Controls
- Thumb: drag anywhere, the direction of the drag steers. Mouse: the head follows the pointer. Keys: arrows or WASD.
- Space or tap restarts, P pauses, M mutes. Buttons for shake, mute and pause.

## Kill test: PASSED by bots after two rule changes. The human half is still open
1. **Fail.** An old self that hit your rope was caught, slither-style. Every bot got its catches by accident and no ring ever closed. Changed: only closing a ring catches.
2. **Fail.** Roping each self as it came scored 70; the best planner scored 82 (85%). Changed: a ring needs two or more.
3. **Pass.** Numbers were also tuned after change 2: each extra self doubles, old selves got shorter, rope got longer, opening orbit got tighter. Rope length was raised after a scripted player couldn't get round the first pair.

1,000 runs each on the shipped rules:

| Bot | Mean | Median | Died |
|---|---|---|---|
| random, always turn, never turn, nearest food | 0 to 0.1 | 0 | 100% |
| careful eater that never aims a ring | 5.8 | 0 | 2% |
| rope any pair at once (`myopic`) | 67.9 | 70 | 5% |
| same rule, better ring finder (`z2`) | 67.3 | 64 | 3% |
| wait for five, no route shaping (`t5n`) | 81.4 | 73 | 7% |
| wait for five, route shaped to meet (`t5`) | 109.5 | 90 | 11% |
| wait for six, route shaped to meet (`t6`) | 116.6 | 83 | 10% |

- Best one-line rule gets 58% of the best bot (limit 85%).
- Waiting beats roping at once on 63% of seeds (limit 80%), so neither is always right.
- Shaping a route for later is worth 35% on the mean (`t5` against `t5n`).
- Caution: medians are much closer than means. A big part of the planner's lead is rare huge rings.
- Bots know every future route exactly. A person only has the dots and the lines on the floor.

Rerun: `dev/r.sh 1000 myopic t5 t5n t6 z2`. Real-input check: `node dev/input.js <outdir>`.

## Closest games (pages read, not played)
- [Time Travel Snake](https://gohgames.itch.io/time-travel-snake), [Echo Battle](https://kaifkhalifa.itch.io/echo-battle), [LoopDodge](https://benjatk.itch.io/loopdodge): past selves are only hazards.
- [There Can Only Be One](https://worldenddisk.itch.io/there-can-be-only-one): the nearest. You hunt past selves there too, but by shooting them one at a time. Here you gather them and the group is the point.

## Passes
1. Worm and rope art, sound, rewind, end screen. Fixed: route map went stale between rounds, last self drawn twice at the end. Deleted before art: boost, catching by contact.
2. Rings with one self failed silently: added "1 of 2". Points were unreadable inside the ring: bigger and yellow.
3. End panel could hide what killed you: the arena now slides to show it. Daily rule was invisible: named at the start.
4. First ring was nearly impossible with real input (rope too short for the orbit): longer rope, tighter orbit. Mouse, touch and keys now all close it in about 5 seconds. Fixed sound unlock on phones.
5. Old selves looked friendly though touching one kills: angry brows. Cut the burst particles by about half, they covered the score.

## Checks
- Headless Chromium: 16.7 ms median frame at 390x844, canvas calls about 0.3 ms of script. At 1440x900 some frames took 33 ms with software rendering while bots used the CPU. No real phone was tested.
- 27 KB, no network requests, no libraries, no outside assets.
- 200x112 still: the rope round the worms reads. How you lose only reads on a death frame.

## Unlocks
Each changes how old selves replay or how you grow: stop halfway, eat to grow rope, mirrored twins, run backwards, half speed, double back. The daily picks one of the seven rules by date.

## Known weaknesses
- Rope a pair early and the next round has one worm and nothing to score. It's the round to set up the next meeting, but a new player may just find it empty.
- Waiting means several rounds with no points at all.
- Unlock balance was only checked on 24 runs each, before the rope was lengthened. Twins scores about double.
- The score spread between runs is wide.

## A human must judge
- The concept's own test: by run 5, do you shape a route on purpose so you can rope it later? If not, drop it.
- Is steering alone pleasant for 60 seconds, muted?
- Do you understand from the opening loop that you circle two?
- Does a death feel like your fault?
- Sound: nobody has heard it. Check the beat, ring and rewind levels.
- Thumb steering on a real phone.
