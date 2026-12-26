# Up the food chain, in C: brief

Goal: the whole game in C. One program for the browser (WebAssembly) and Android (native), and the same rules on the server. 1024 players at 60 a second on a mid-range phone, up to 8192 on a computer.

"Read" = I read the page. "Extract" = only a search summary. "Own" = my judgment.

## What it is based on

| Finding | Source | For us |
|---|---|---|
| Every WebGL call has a fixed price, and a call out of WebAssembly costs more than one inside. Fewer, bigger calls | [Emscripten](https://emscripten.org/docs/optimizing/Optimizing-WebGL.html) extract | At most 60 GL calls a frame, whatever the number of balls |
| Google recommends GameActivity for new C and C++ games. Input is queued to the game's own thread | [Android](https://developer.android.com/games/agdk/game-activity) read | The core takes plain input calls and knows no platform |
| Sending frames as fast as possible fills the queue: uneven frames and later input. Swappy paces them | [Android](https://developer.android.com/games/sdk/frame-pacing) read | Rules at a fixed 60 a second, picture in between, pace from the platform |
| Watch the heat before the phone slows down by itself | [Android, ADPF](https://developer.android.com/games/optimize/adpf) read | One quality number the platform can lower: resolution first |
| Vulkan needs Android 7 | [Android](https://developer.android.com/ndk/guides/graphics/getting-started) read | OpenGL ES 3 first: nearly the same as WebGL 2, so one renderer and one set of shaders. Behind one small file, so Vulkan can follow |
| A match in one flat block, nothing allocated while it runs | our own C server, measured | The same here |

## Rules for the code

1. No memory is taken after start. Everything in fixed arrays, a match is one flat struct that can be copied as bytes.
2. Nothing compares everybody with everybody. One grid, built once a step.
3. One height function for physics and picture.
4. One truth: the rules never know who is "me". A person and a bot are the same to them.
5. The renderer gets a match and draws it. One draw call a kind of thing, one upload a frame.
6. No library in the core. The platform gives it: a GL context, input, a clock, one decoded picture.

## Many players

The map is one tile of 320 m. A match of more than 256 repeats it K times each way (up to 6), so there is room for all, and only what is within 330 m is drawn. When enough are out, the world folds to K-1: everybody keeps their place inside their tile, and people from other tiles are suddenly there.

Measured in WebAssembly under node on a shared 2.1 GHz server core, 1920 by 1080, without the graphics card (`tools/speed.mjs`):

| players | ms a step of rules and bots | ms a frame with a step | draws | triangles |
|---|---|---|---|---|
| 32 | 0.04 | 0.15 | 42 | 128,000 |
| 200 | 0.15 | 0.24 | 36 | 118,000 |
| 1024 | 0.9 | 1.1 | 43 | 156,000 |
| 2048 | 2.2 | 2.7 | 40 | 138,000 |
| 4096 | 4.2 | 4.9 | 44 | 169,000 |
| 8192 | 9.1 | 10.8 | 43 | 158,000 |

Not measured: any real phone or graphics card.

## Growing (`Match.grow`), an experiment

One looping world, four sizes, each about ten times the last: small (0.2 to 0.4 m), middle (2 to 3 m), giant (20 to 30 m), colossus (160 to 240 m, half a map tile and more). Same moves at each. Scrap makes you grow; a knockout, or too much damage (140, 300, 500%), drops you one size and scatters your scrap. Your hook pulls those up to 2.5 times your size to you; on anyone bigger it pulls you to them. A match starts with the mix bots settle at, as if it were running.

The small have a layer of their own: meadows taller than they are, pebbles that stop them, mushrooms that throw them up, flowers to hook, crumbs to eat. It is a fixed table, one thing or none in each square of 5 m of the map, so it costs no memory a match and is the same for everybody. A colossus neither sees nor touches it. Speed is hump-shaped, as with animals (Hirt et al. 2017, https://www.nature.com/articles/s41559-017-0241-4, abstract read only): flat-out 55 km/h small, 133 middle, 68 giant, 34 colossus. The clock a big one lives by (turning, winding up, punching) slows with size^.35; film models use size^.5 (https://cinematography.net/edited-pages/MiniatureFormula.htm), which left a colossus with a 5 s punch: too long to play.

Everybody sees everybody; the bigger you are, the further the horizon.

Why: Spore's designer blames shallow stages on "making five games at once" ([Johnson](https://www.designer-notes.com/spore-my-view-of-the-elephant/)). Katamari's director wanted big balls to crumble small again and could not ([Takahashi](https://www.gamedeveloper.com/design/postmortem-the-singular-design-of-namco-s-katamari-damacy-2004-)). In slither.io the small can kill the big, and the dead are food ([analysis](https://www.gamedeveloper.com/design/what-can-teach-us-slither-io-about-game-design-and-what-would-i-change-)).

Bots only, 2048 players, after 200 s: 1578 small, 447 middle, 19 giants, 4 colossi. The small start and come back near others, or they would never meet. No ending yet, and no reward at the top.

## Files

| | |
|---|---|
| `tools/bake.mjs` | takes the map and the look out of `../wild-smash/index.html` into `build/world.bin` and `build/ground.jpg` |
| `core/base.h` | types and maths |
| `core/sim.h`, `core/sim.c`, `core/bots.c` | rules and physics, bots |
| `core/draw.c` | the picture |
| `core/ui.c` | menus, text, map, touch buttons |
| `core/game.c` | steps, camera, input, what events look and sound like |
| `core/snd.c` | sound |
| `web/` | the page around it |
| `android/` | the app around it |
