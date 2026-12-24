# Kickback

**Hook:** You have one cannonball. Firing it throws you the other way. Go and catch it.

**Experience:** one drag aims two bodies at once, and the shot that sinks a rival is rarely the shot that comes back.

**Play:** https://claude.ai/artifact/M9GsP3u86ifxr19ki9dTK2 (private to the owner), or open `index.html`.

**Silent clip:** graze a rival, the ball turns gold, bounces off the rope and back into the barrel while the cannon slides to the edge. Then a square hit sends a rival into the water.

## Controls
- Touch or mouse: drag back anywhere and let go. You slide the way you dragged, the ball goes the other way. Longer drag, harder shot. Time runs at 30% while aiming a loaded cannon.
- Keyboard: left/right turn, up/down power, space fires, P pauses, M mutes.

## Rules
- Square hit: the rival flies, the ball dies and rolls home cold. Halves your heat.
- Graze: the ball stays fast and turns hot (gold, spiked). Catch it hot for +1 heat and 4 units of ice back. Heat multiplies knockouts and strengthens shot and kick.
- The ice melts all the time. The rope stops the ball, not you.
- Rivals: plain (pushes), horned (red arrow, then a dash you can dodge into the water), large (ball bounces back off it).
- Unlocks: Hook (ball curves), Tow (you follow the ball), Boulder (ploughs through, big kick), Twins (splits on the rope), Posts, Hole. The daily picks its own ball and rink.

## Kill test: PASSED after one rule change
Bots: `node bots.js [runs] [names]`. The planner sees the physics ahead and does not see future spawns.

First version, ball bounced back off every hit: "lead the nearest rival at a safe power" averaged 1222 against the planner's 1373, 89%. Failed the 85% limit. Changed one rule: a square hit now kills the ball and only a graze keeps it hot.

Final build, 1,000 runs each (planners 100, they are slow):

| Bot | Avg score | Seconds |
|---|---|---|
| never press | 0 | 6 |
| random | 3 | 7 |
| always press, one direction | 10 | 2 |
| greedy, full power | 10 | 4 |
| always graze | 77 | 25 |
| best one-line rule (nearest rival, soft shot) | 422 | 63 |
| planner | 2566 | 73 |
| best one-line rule, 3 degree aim error, 0.3 s reaction | 322 | 57 |
| planner, same error and reaction | 679 | 58 |

- Best simple rule: 16% of the planner, 47% with human-like error. Limit is 85%.
- Planner fires at the nearest rival 13% of the time and at full power 53%. Limit is 80%.
- Empty rink, catch before the ball goes cold: planned shot with 10 degree error 100%, through the centre 65%, random 44%. The limit was 1 in 3. Random already clears it, so this mostly shows the catch is generous. The two minutes with a person has not been done.

## Closest games
Opened as store and itch pages, not played.
- [Fire at me](https://store.steampowered.com/app/4064390): recoil is the only movement; no single ball mentioned.
- [One Bullet Biscuit](https://moderategrade.itch.io/one-bullet-biscuit): one bullet you pick back up; you walk with WASD.
- [One Bullet](https://rawg.io/games/one-bullet-aeerenthian): catching is the only reload; two-player platform duel, no recoil mentioned.
- [Rebound](https://tjbearse.itch.io/rebound): recoil movement in a local ball sport.
- [Recoil](https://arnwaz.itch.io/recoil), [Recoil Rumble](https://www.crazygames.com/game/recoil-rumble-knp): recoil, no catch.

None of these pages describes both recoil movement and one ball to catch, so the twist stayed.

## Passes
1. Grey box. Wrong: aiming at the nearest rival did everything. Changed: square hits kill the ball. Deleted: the free rebound.
2. Art, sound, unlocks, daily, share. Wrong: the end panel covered the place you died, the score sat on floating rivals. Changed: rink slides clear of the panel. A missed catch halves heat; the full reset is deleted.
3. Wrong: hot balls slid just past the barrel. Changed: a hot ball within 60 units bends slightly towards you.
4. Wrong: scars piled up and new unlocks looked selected. Changed: old scars fade, new ones say New.
5. Wrong: pause buttons white on white, landscape phone panel hid the rink, wrong death reason when the ice melts under you. Fixed. Deleted: the large drag circle.

Checked in headless Chromium: mouse at 1440x900, 844x390, 390x844 and 360x640, touch at 390x844, keyboard firing and pause, restart, share, repeat of the daily seed, no page errors. 60 fps, 30 fps in places with the CPU slowed six times. No real phone was used. Sound was never listened to.

Still at 200x112: the cannon, gold ball, rivals and round ice read. That you lose by sliding off is a guess helped by the floating rivals; the word-free cause is not certain.

## Known weaknesses
- The graze is the whole depth and nothing says so except the gold line in the aim preview.
- With human-like error the gap between playing well and playing simply shrinks a lot.
- Runs last about a minute; even the planner averages 73 s.
- The daily can use a ball you have not unlocked.

## A human must judge
- Kill test: two minutes on the rink. Is catching on purpose satisfying?
- Do you find the graze by yourself, and by which run?
- Is slow time while aiming comfortable or sluggish?
- Does the drag feel right under a thumb, and does the first death feel like your fault?
- Sound and music on a phone speaker.

No libraries, no outside assets.
