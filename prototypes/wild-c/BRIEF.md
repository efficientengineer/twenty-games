# Wild smash in C: brief

Goal: the whole game in C. One program for the browser (WebAssembly) and Android (native), and the same rules on the server. 100 balls at 60 a second on a mid-range phone, 200 without falling apart.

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

## Budget, 200 balls, mid-range Android phone (estimates, not measured)

| | ms a frame |
|---|---|
| rules, physics, bots | 1.0 |
| picture, processor side | 1.5 |
| screen text and map | 0.5 |
| graphics card | 8 |

## Files

| | |
|---|---|
| `tools/bake.mjs` | takes the map and the look out of `../wild-smash/index.html` into `build/world.bin` and `build/ground.jpg` |
| `core/base.h` | types and maths |
| `core/sim.h`, `core/sim.c` | rules, physics, bots |
| `core/draw.c` | the picture |
| `core/ui.c` | menus, text, map, touch, input |
| `core/snd.c` | sound |
| `web/` | the page around it |
| `android/` | the app around it |
