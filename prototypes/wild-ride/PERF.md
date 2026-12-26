# Performance: what was measured, fixed and left

Measured on a 4-core server. Chromium there draws in software, so for the graphics card only counts are given, not times. Tools (second pass: `tools/slow.mjs` script time a picture on a slowed-down processor, `tools/parts.mjs` which function takes it, `tools/leak.mjs` what piles up, `tools/idle.mjs` what runs at rest): `tools/bench.mjs` (rules: ms a step and a hash of the whole match), `tools/split.mjs` (which part of a step), `tools/frame.mjs phone|desktop` (counts per picture on the page), `tools/prof.mjs` (reads a CPU profile).

## The day in one table
Phone page, first version against now. Script times with the processor 4 times slower and drawing left out, two runs each. The quiet scene is minute 7, the fight minute 13 with units and bots put around you.

| | Quiet, first | Quiet, now | Fight, first | Fight, now |
|---|---|---|---|---|
| Script time a picture, median | 47 to 54 ms | 20 to 22 | 56 to 63 | 25 to 26 |
| Slowest 5% begin at | 56 to 69 ms | 26 to 30 | 70 to 75 | 36 to 38 |
| Rules in it | 17 to 22 ms | 8 | 21 to 25 | 9 to 10 |
| Drawings + shadow | 526 + 136 | 97 + 22 | 385 + 191 | 95 + 48 |
| Work for a dot of the screen (an estimate) | 528 | 177 | 556 | 188 |

| | First | Now |
|---|---|---|
| Start button on Slow 4G, processor 4 times slower | 12.5 s | 6.4 s |
| First picture of a match, pressed at once | 13.0 s | 8.8 s |
| On the graphics card, without the picture itself | 238 MB | 77 MB |
| Script time a second: start screen, playing | 120, 413 ms | 28, 206 |
| Paused | not measured | 3 pictures, 19 ms |

16 ms at 4 times slower was the aim and is not reached. Nothing here was measured on a real phone.

## Before and after
| | Before | After |
|---|---|---|
| A step of the rules, early in a match | 5.9 ms | 3.2 ms |
| middle | 6.0 ms | 2.4 ms |
| late | 6.0 ms | 2.0 ms |
| Whole bot matches (6 before, 11 after) | 4.3 ms | 2.0 ms |
| Drawings a picture, phone / desktop | 580 / 612 | 214 / 205 |
| Triangles a picture | 632,000 / 611,000 | 228,000 / 258,000 |
| Sent to the graphics card a picture | 799 / 746 KB | 80 / 92 KB |
| Script time a picture, phone page (rules, render, rest) | 8.9 + 10.8 + 8.2 ms | 2.7 + 5.5 + 3.4 ms |
| Loading until the start screen, phone / desktop | 3.0 / 3.1 s | 1.3 / 3.3 s |

One run each, seed 90001 for the rules, seven minutes into a match for the pictures. Times on the page move by about a third from run to run; the counts don't.

With the first new vehicles and weapons merged (hovercraft, ball, mech, missiles, arc gun, discs, sticky bombs) a step takes 3.8 / 3.9 / 2.8 ms early, middle and late. The same game with only the first simulation commit takes 4.2 / 4.7 / 4.0.

## Ranked, biggest first
| # | What it was | Before | After | How |
|---|---|---|---|---|
| 1 | Every unit looked through every other unit, vehicle and base (`unitStep`) | 4.3 to 5.5 ms a step | about 0.5 | Squares of 30 m and 3 m in plain arrays (`gridUnits`, `unitsNear`, `foesNear`) |
| 2 | 700 raiders standing at home did all of that too | in the row above | about 120 of 860 units run in a step | They sleep from one look around to the next. Units over 120 m from every player and vehicle take one step of four, four times as long |
| 3 | `Math.hypot` | 74 ns a call | 25 ns | A plain square root. Changes the last digits, so a seed plays out differently than before |
| 4 | Ice: every unit against every piece of every strip | 14 to 19% of a step | about 6% | A circle round each strip |
| 5 | 6 boxes a unit, each placed in JavaScript and sent every picture | about 750 KB sent a picture, all buffers together | 80 to 90 KB | One mesh per kind; the shader moves legs and wings (`unitMesh`) |
| 6 | 30,000 grass tufts, all trees, the whole railway drawn everywhere | 620,000 triangles | 230,000 | Squares and arcs, only those in view (`tufts`) |
| 7 | Vehicles, trains, poles, sky island: a drawing per box, twice with shadows | 560 to 600 drawings | about 210 | `bake`, `fuse`, `many` |
| 8 | Ground picture of 6144 dots a side | 151 MB, and as much again on the graphics card | 38 MB on phones (3072) | `TX` |
| 9 | Shaders built in the middle of a fight, the page waiting for each | 19% of the page's own script time in a short run | not in that list any more | Built while loading, no waiting for errors (`checkShaderErrors`) |
| 10 | Rapier's small objects each told to the garbage collector | 8 to 9% of a step was garbage collection (all causes) | 3 to 5% | No FinalizationRegistry while Rapier loads. It frees them itself |
| 11 | 120 Hz phones drew 120 pictures, a paused game kept drawing at full speed | 120, 60 | 60, 8 | `frame`. Battery saver in the pause screen: 30 pictures, one dot per CSS pixel |
| 12 | HUD: the same words written again, minimap 30 times a second | | words only when they change, minimap 15 times on phones | `txt1`, `htm1` |

Also: 1024 shadow map with the cheaper filter on phones, sounds too quiet to hear are not made, sound stops while paused or hidden, particles, spikes and barrels are only sent when they change, wheels far away raise no dust.

When a phone can't keep up (under 50 pictures a second for 3 s) sharpness goes first, then shadows, then more sharpness (`setQ`).

## Same game?
- Rows 1 (without sleeping), 4 and 10: same state hash before and after, one seed, three stretches of 25 s.
- Sleeping units change which random numbers bots get, so matches differ one by one. Bot matches with all cards, half length, 6 old against 11 new: length 707 +-4 s against 708 +-3, level 18.5 +-0.2 against 18.4 +-0.2, kills a seat 5.8 +-0.3 both, prizes 3.3 +-0.2 against 3.2 +-0.1. Too few to compare single vehicles or weapons.
- `drives.mjs` speed, corner, drift, crash, roll: same output. heli: same until a bot in the player's seat picks another vehicle. lap, dirt and jump crash in the old version too (they expect the Eight bases map), so they show nothing.
- Pictures of the same scene before and after, desktop and phone, compared by eye.

## What the choices rest on
Read as search summaries, not in full, unless it says measured.
- Heat: [Lineage W on a Pixel 6](https://developer.android.com/stories/games/lineagew-adpf) fell from 60 to 32 pictures a second within minutes. [Android's thermal guide](https://developer.android.com/games/optimize/adpf/thermal) says to lower the load before that point. Hence the 60 cap and the saver.
- Phone graphics cards draw in tiles: overdraw costs less than on a PC but is not free ([Khronos](https://docs.vulkan.org/guide/latest/tile_based_rendering_best_practices.html)), many tiny triangles in one spot are bad ([Godot](https://docs.godotengine.org/en/4.7/tutorials/performance/gpu_optimization.html)). Hence the near grass only.
- Memory and errors: [MDN, WebGL best practices](https://developer.mozilla.org/en-US/docs/Web/API/WebGL_API/WebGL_best_practices).
- Hidden tabs: browsers stop `requestAnimationFrame` there ([MDN](https://developer.mozilla.org/docs/Web/API/Window/requestAnimationFrame)). Sound has to be stopped by the page.
- `Math.hypot`: [6 times slower in Firefox's own report](https://bugzilla.mozilla.org/show_bug.cgi?id=1937103). Measured here: 3 times.
- Blur behind elements is costly over a moving canvas. The page has none, so nothing to fix.
- Judgment, no source: distances (120 m, 70 m, 130 m, 200 m), 3072 dots, 15 minimaps a second, the order in `setQ`.

## Second pass
Script time a picture on the phone page, seven minutes into a match, drawing calls left out, median / 95th percentile:

| | First version | Start of this pass | Now |
|---|---|---|---|
| Processor 4 times slower | 50.6 / 60 ms | 22 to 24 / 29 to 31 | 17 to 21 / 22 to 32 |
| Same, in a fight | | 26 to 37 / 37 to 48 | 20 to 21 / 28 to 29 |
| Server speed | | 5.1 / 7.5 | 3.7 / 5.3 |
| Slowest picture, server speed | | 11 to 17 | 7 to 9 |

The aim was under 16 at 4 times slower. It is not reached. Runs differ by about 15%, the ranges are a few runs each. What is left is flat: rules 7 to 8.5, three.js 6 to 7, the rest 5 to 5.5, and no function of ours above 4%.

| What it was | Before | After | How |
|---|---|---|---|
| Drawings, with shadows, in a fight | about 330 | about 190 | One for the whole ground (`GROUND`), tracers and blasts one each, riders, fists, crates and bases baked, `bake:1` for ball and hovercraft |
| Every see-through shape with two sides drawn twice, its shader looked up each time | | once | `forceSinglePass` |
| Shaders looked up again when single and repeated shapes share a paint | | none | Paint of their own for `InstancedMesh`, also in the shadow pass |
| Any special weapon anywhere kept all units awake | 710 of 710 awake | about 130 | Only units near it wake |
| 1,489 trees, walls and rocks in every step of Rapier | 0.4 to 0.5 ms a step | 0.2, vehicles included | Off by squares unless a vehicle or the player is near; rays there are worked out in `sqRay`. Same match hash, and `rays.mjs`: 6,000 rays, none differ |
| Shaders built during play | 22 in 150 s | 1 | One of each kind made while loading and kept |
| Shapes left on the graphics card | 623 after 8 minutes | about 180, steady | `sweep` |
| Page laid out for a size nobody changed, in every picture with a ping | | gone | `HUDW` |

Memory stays at 25 MB of scripts through 8 minutes and 5 matches.

Units waking only near a special weapon changes single matches, so 22 old against 22 new bot matches (seeds 91000 to 91021, all cards): length 699 +-3 s against 700 +-3, level 20.9 +-0.2 against 21.0 +-0.2, kills 6.2 +-0.2 against 6.5 +-0.2, crates 3.1 both. No difference beyond chance. 2.9 ms a step against 2.0. `arena.mjs run` always takes the current page: to compare versions use `GAME=<folder> NOBUILD=1 node tools/arena.mjs one <seed> aug=1`.

Script time a second: playing 401 ms at first, 176 now. Saver 152 (the rules still run 60 times). Start screen 119, now 33. Paused 24. Muted sound is switched off, not just silent.

A phone whose processor is the slow part now first gets slower maps and numbers and fewer far units, then no shadows (`lite`), before it loses sharpness.

## Third pass: the graphics card
Counted with `tools/pixels.mjs` (dots painted by each drawing) and `tools/ops.mjs` (what each compiled shader works out for a dot). Phone page, 1055 x 487 dots, eight pictures from seven minutes into a match. These are counts and a software renderer, not a phone.

| | Before | Now |
|---|---|---|
| Work for a dot of the screen (sums + 4 x slow functions + 16 x texture reads, the weights are a guess) | 550 to 590 | 175 to 180 |
| Texture reads for a dot of the screen | 15 to 16 | 5 |
| Drawing a million more dots in software | 140 ms | 87 ms |

- Solid things paint 0.8 to 0.85 of the screen: hardly any overdraw, so sorting has nothing to win. See-through things paint 0.2 to 0.7. Before, 95% of the work was lit ground and objects.
- Shadows were 17 reads a dot. The shadow map is now a depth picture the card compares and smooths itself: 4 reads (`SUND`).
- Light, tone mapping and colour space are worked out per corner, in the sun and in the shade; a dot only mixes the two (`cheap`). The ground keeps its tones per dot, because its picture is in between. Flat-shaded and two-sided things keep the old way.
- Old and new pictures of the same scene, phone and desktop: mean difference 0.2 to 0.3 of 255 where nothing moved. The fine grain of the ground is a touch softer far away on phones.
- While you are down a phone draws 30 pictures a second. Script time a second: start screen 35 ms, playing 165, saver 137, paused 22.
- Script time a picture did not change in this pass: 16 to 20 ms at 4 times slower, before and after.

Tried and left out:
- Far bots' vehicles worked out at half the steps: 60 matches with, 60 without. Length, level and kills the same, but 5% off the rules (2.27 to 2.15 ms a step) and fewer crates for bots (3.20 +-0.06 to 3.00 +-0.05). Not worth it.
- 30 pictures a second while nothing moves: your own troops are nearly always close by, so it hardly ever happened.
- Shadows every second picture, not tried: a fast vehicle moves over half a metre between two pictures, so its shadow should jump.

**Speed test** (start screen, or the pause screen of a match against bots): the same 20 seconds of a busy match, driven by itself, then one screenful of numbers to send as a screenshot.

## Fourth pass: late fights, long matches, memory, coming back
**Script time: no gain that shows.** A fight at minute 13 with about 850 units, 4 times slower, three runs each side by side: before 21.3 to 26.1 median and 29 to 38 at the 95th percentile, now 21 to 22.9 and 30. The aim of 16 at the 95th percentile is far off. Where it goes, 60 seconds at server speed, 4.2 ms a picture:

| Rules | three.js and WebGL | Drawing code | HTML and HUD | Physics | Garbage | Sound |
|---|---|---|---|---|---|---|
| 1.40 | 1.26 | 0.67 | 0.51 | 0.29 | 0.03 | 0.00 |

Fifteen largest by own time, ms: unitStep 0.198, one inside three.js 0.140, draw of the map 0.110, S.step 0.085, draw 0.081, vehicleStep 0.064, wr 0.059, drawUnits 0.058, bufferSubData 0.057, renderBufferDirect 0.056, a Rapier one 0.051, bil 0.050, txt 0.048, updateMatrixWorld 0.048, another three.js one 0.047. The largest is 5%: taking any one away would not be felt. Small vectors are not worth hunting, garbage is under 1%. What would help is structure: fewer units awake, rules in a worker, or 30 pictures a second (the saver).

| | Before | Now |
|---|---|---|
| Drawings, quiet minute (picture + shadow) | 93 + 30 | 74 + 17 |
| Drawings, fight (one scene) | 163 + 48 | 83 + 32 |
| Triangles (picture + shadow) | 172,000 + 48,000 | 164,000 + 41,000 |
| Pictures and shapes on the graphics card | 75 MB | 73 MB |
| Canvases in the page | 9.3 MB | 1.3 MB |
| Copy of the ground picture in memory | 36 MB | gone after loading |

- Trees, rocks, fences, posts, walls and poles are one drawing cut into 36 squares (`PROPS`), shockwaves one, barrels one instead of three. It saves work in the graphics driver, which the script times here leave out.
- Button words were written anew in every picture, which made the browser check every rule with `:has`. Now only when they change (`tx`). Layout and style are 10 to 25 ms a second either way.
- Phones that say they have 3 GB or less get a ground picture of 2048 dots: 21 MB instead of 48. iPhones do not say.
- Largest on the card: the ground 48 MB. In all about 95 MB with the picture itself, plus 28 MB of scripts (`tools/mem.mjs`).
- Twenty minutes, then two more matches (`leak.mjs 20 2`): scripts 18 to 28 MB and flat from minute 12, shapes 110 to 230 going up and down, listeners 91 throughout. A picture takes 4.4 ms at minute 2 and 5.0 at minute 20, with more units about.
- Lost graphics card: the game pauses, paints the ground again and comes back whole. Turning the phone works. In the background a phone pauses and stops its sound, online too. Tried with simulated events, not on a phone.

## Fifth pass: units, and a steady rate
**Units further off at half the steps: tried, taken out.** Units over 120 m from every vehicle already took one step of four and raiders at home sleep, so 150 to 200 of 600 step at a time in minute 13. With one of two between 60 and 120 m: 24 matches each, seeds 93000 to 93023, all cards. Length 700 +-3 s against 694 +-3, level 21.4 against 21.3, kills and deaths 6.1 +-0.2 against 5.9 +-0.2, all within chance. But 2.26 against 2.23 ms a step, and `unitStep` in minute 13 over three seeds 0.50 against 0.48. Nothing gained.

**A steady 30 instead of a jumping 45** (`pace`). A phone that misses its rate by more than 8% for three seconds in a row gives way in this order:
1. What is hardly seen: fewer dots if the graphics card is slow, slower maps and fewer far units if the scripts are.
2. Every second picture. The rules keep their 60 steps, things are drawn in between.
3. Only if 30 is not held either: more of 1, shadows, sharpness. A blurry picture is seen all the time, an even 30 is not.

It tries 60 again after two minutes without trouble and with scripts under 11 ms. If that lasts less than five minutes it goes back, and the next try takes twice as long, up to 32 minutes. `tools/pace.mjs` plays made-up phones: a slow one settles in 6 to 15 s and stays, one that keeps getting better and worse changes 6 times in 20 minutes. A 90 Hz screen gets 45, a 120 Hz screen 60. The battery saver (off at first) was there already and keeps 30.

Finger to picture, measured on the page: the camera turns with every picture at 30 too. The finger's place is 5 ms old in a picture at 60, 7 at 30. The picture then stays up to 33 ms instead of 17.

**The small ground** (2048 dots, phones with 3 GB or less) against the normal one, phone size: seen on asphalt, where the middle line and the white edges are softer. Dirt road and base look the same.

Sources: [Android frame pacing](https://developer.android.com/games/sdk/frame-pacing), read in full: uneven pictures are felt as stutter. As search summaries only: [Unreal](https://dev.epicgames.com/documentation/en-us/unreal-engine/animation-optimization-in-unreal-engine) (far characters at 15 a second or less), Factorio [67](https://www.factorio.com/blog/post/fff-67) and [148](https://www.factorio.com/blog/post/fff-148) (things with nothing to do sleep until a neighbour wakes them). StarCraft 2 and crowd games on phones were not looked up.

## Sixth pass: resting, the step, loading
**When nobody drives** (`tools/idle.mjs`), pictures a second and script ms a second:

| | Before | Now |
|---|---|---|
| Start screen, also waiting for others | 30, 36 ms | 20, 28 |
| Cards open, standing still | 60, 151 | 30, 113 |
| Big map | 55, 262 | 30, 210 |
| Down | 30, 193 | 30, 226 |
| Paused | 7, 33 | 3, 19, rules stopped |
| Four seconds after the end | 30, 121, rules running | 3, 12, rules stopped |

Down did not change, the difference is how much runs vary. Online the rules cannot stop.

**The step**, minute 13, 2.85 ms: units 0.89, vehicles 0.64 without physics, bots 0.31, Rapier 0.21, economy 0.12, helpers 0.09, keepers 0.07, barrels and spikes 0.06, the rest 0.5 in twenty pieces. Vehicles is the largest piece after units, and inside it nothing is above 4% of the step: wheels, ground height, limits, asking Rapier for places and speeds. Nothing taken out.

**Rapier.** All world pieces far from vehicles are off already, so solver settings can only work on 0.2 ms. `rapier3d-simd-compat` 0.19.3 exists on npm. Three runs: 0.18 to 0.15 ms in Rapier, the whole step 2.25 to 2.11, part of that because the match goes another way. The speed, drift, crash and roll drives come out the same, matches do not. Left out: about 1% of a picture, for a second build to keep and a fallback for phones without SIMD. It would not have to agree online, as every page works out its own vehicle. Not checked: Safari, and the CDN (not reachable from here).

**First visit** (`tools/start.mjs`), processor 4 times slower:

| | Before | Now |
|---|---|---|
| Slow 4G, start button | 11.5 s | 6.1 to 6.4 |
| Fast 3G, start button | 12.9 s | 6.6 |
| No network wait | 4.6 s | 3.8 |

1,120 KB packed: physics 689, page 270, three.js 159. They came one after another and the world was built last. Now three.js loads along with the page, and the world is built while the physics comes. Whoever presses Play before it is there sees "Loading…" and starts when it is, about 2.3 s when pressed at once. The font no longer holds up the first words, and the rocks are painted as one small picture (0.7 s less at 4 times slower).

## Only a real phone can tell
Pictures a second and heat after 15 minutes, battery use with and without the saver, whether 1.25 dots per CSS pixel is limited by the graphics card or the processor, whether the 1024 shadows look rough, how even 90 Hz screens feel.

## Left
- Rules in a worker, drawing in another (OffscreenCanvas): the page reads the match state directly in hundreds of places.
- On a phone the choice of nine weapons runs off the bottom of the screen.
