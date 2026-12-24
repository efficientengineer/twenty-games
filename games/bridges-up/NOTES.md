# Bridges Up

**Hook:** Raise the bridge for the ships. The cars aren't stopping.
**Play:** https://claude.ai/artifact/PH8TU5ajURL5Wb9CPw6Eh3 (private) or open `index.html`.
**Experience:** You run a drawbridge as a ramp, always asking "how much higher dare I go?"
**5-second clip:** a yellow bus leaves the half-open bridge, sails over a passing mast and lands.
**Signature look:** the bridge is the needle of a giant gauge; red hatching is where it must not be. Palette: teal, sand, yellow, navy, white, and red for danger only.

## Controls
Hold anywhere, left mouse, Space, Enter, Up or W to raise. Release to lower. P or Esc pauses, M mutes, ≋ turns shake off.

## Rules
- Ships need a minimum angle at the bridge. Vehicles have a maximum they can climb. The dotted line shows where the next one lands at the current angle.
- Points = height of the jump × chain (up to 5), doubled over a ship. A flat crossing scores 1 and ends the chain.
- Three wrecks end the run. Ten jumps in a row repair one.
- Raising the bridge as a vehicle leaves it flicks it further.
- Unlocks, by total jumps: bike 8, ambulance 20, spring bridge 38, tanker 60, blimp 90, feather bridge 130. The daily picks its own bridge and traffic, so it is the same for everyone and may show things not unlocked yet.

## Kill test: PASSED (by bots; no human has played it)
1,000 runs per bot; full tables in `tools/kill-test.txt`. Rerun with `node tools/bots.js 1000`.

| Bot | Average score, starting traffic | % of best |
|---|---|---|
| Best planner | 610 | 100% |
| Simulated human (160 ms lag, 3° aim noise) | 494 | 81% |
| Best one-line rule: best angle for the next car, ignore ships | 403 | 66% |
| Best fixed angle (30°) | 197 | 32% |
| Only fully open or fully shut | 35 | 6% |
| Random / never press / always press | 14 / 5 / 0 | 2% / 1% / 0% |

- The one-line rule reaches 76% at worst (feather bridge, all traffic unlocked). Limit: 85%.
- No 10° band holds more than 48% of the best bots' launches. Limit: 80%.
- Aiming 45% to 60% of the way up a vehicle's safe range beats both timid and maximum angles.
- "Best planner" is the best bot I wrote, not a proven optimum, so real percentages could be lower.

## Passes
1. **Grey box to 3D.** Early control was too twitchy for a lagged player, so bridge speed was cut from 62 to 46°/s up and 52 to 40°/s down. Deleted the grey-box page.
2. **Readability.** The score collided with the buttons and the next car's arc drew over the car in the air. Moved the score into the sky, hid the arc while something is airborne, removed the tree that hid the landing road.
3. **Deaths.** The end card covered the splash and "too steep" didn't show what was safe. Delayed the card, added the safe-angle slice, tilted the camera down.
4. **Balance.** Ignoring ships reached 79% of best. Cut fast cars late on, added trucks and clippers. Softened the spring bridge, where the simulated novice got 5% of best.
5. **Finish.** Sunk vehicles clipped into the banks or vanished upside down. Fixed that, removed the ship slice from steepness deaths, made the live slice stronger.

## Checks
- Played in headless Chromium with real mouse, keyboard and touch events at 390x844 and 1440x900; looked at 360x640 and 740x340. No console errors, no network requests, 592 KB.
- About 30 draw calls, 10,000 triangles, 0.5 ms of script per frame on this machine. Software rendering took 35 to 140 ms a frame, so **60 fps on a phone is not verified**.
- Still at 200x112: the bus jumping over the sail reads. How you lose does not read as well, because the red slice fades once the bridge is high enough.

## Closest games
- [Bridge Control: Traffic Mayhem](https://nielsmeijer.itch.io/bridge-control-traffic-mayhem) and [Bridge Keeper](https://chensugames.itch.io/bridge-keeper): open and shut a bridge for boats and cars. Their pages mention no partial angles and no jumping.
- [Bridge 'Em](https://alexropergames.itch.io/bridgeem): hold to set a bridge's length, not its angle.
- Pages read, games not played. Twist unchanged.

## Known weaknesses
- Holding a middle angle means tapping in pulses. This is the biggest risk: it may feel fiddly.
- Bot runs average about a minute, the short end of the 1 to 5 minute target.
- The chain stops growing at ×5, so long runs lose some climb.
- Most deaths are masts, so late runs may feel alike.
- Emoji in the unlock and bridge buttons look different on each device.

## A human must judge
- Is raising and lowering the empty bridge pleasant for 60 seconds, muted?
- Does holding a middle angle feel skilful or annoying?
- Does a new player find the jump, and notice the red slice, without help?
- Do they restart five times? Can they predict a wreck before it happens?
- Sound: nobody has listened to it.
- Frame rate and thumb comfort on a real phone.

## Build
Source is in `src/`. `DEPS=<folder with three and esbuild installed> sh tools/build.sh` writes `index.html`.
Library: three.js, MIT licence, inlined. All art and sound are made in code.
