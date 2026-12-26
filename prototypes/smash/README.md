# Smash ride (prototype)
Vehicles as platform fighters: floating stage, pits and sky, damage that makes you fly further, four melee weapons, three kinds of traps, no guns, squads or bases. One player and bots, up to 64.

- `core/smash.c`: all the rules, the stage, the bots and what the page draws. The other files in `core/` are copies from `../wild-server/core`, changed for 64 seats, ground that can be missing (`SF_VOID`) and island sides (`side()` in phys.c).
- `page.html`: the picture, controls and sound. `./build.sh` puts the core into it: `build/index.html`.
- `./try.sh`: bot matches with 8, 16, 32 and 60 players: length, how they go out, time per step.

Not there yet: playing over the network. The server in `../wild-server` still runs the old game.
