# Performance: what was measured, fixed and left

Measured on a 4-core server. Chromium there draws in software, so for the graphics card only counts are given, not times. Tools: `tools/bench.mjs` (rules: ms a step and a hash of the whole match), `tools/split.mjs` (which part of a step), `tools/frame.mjs phone|desktop` (counts per picture on the page), `tools/prof.mjs` (reads a CPU profile).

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

## Only a real phone can tell
Pictures a second and heat after 15 minutes, battery use with and without the saver, whether 1.25 dots per CSS pixel is limited by the graphics card or the processor, whether the 1024 shadows look rough, how even 90 Hz screens feel.

## Left
- Rapier spends about 0.4 ms a step on 1,489 trees, walls and rocks that never move (measured by switching them off: 0.02). One mesh per square of trees would save most of it, but could change how a bike hits a tree.
- Physics of far bots at half the steps: would touch how bots drive, so not without balance runs.
- Rules in a worker, drawing in another (OffscreenCanvas): the page reads the match state directly in hundreds of places.
- Models from mods are one drawing per box until they set `bake:1`.
- Every new match in the same tab leaves about 25 small shapes on the graphics card (bases, prizes).
