# Round shooter prototype: Unclaimed

**Play:** https://claude.ai/artifact/DMWyPjUjB9dHXJs9WqmWZH (private to the owner), or open `index.html`.

**The question:** in rounds 8 to 15, do you keep changing your mind about where to run and what to buy, and then start another run without being asked? If not, stop before any art.

## Controls
WASD move, mouse aim, left click fire, right click sights, Shift sprint, Space jump, R reload, E buy (hold to board a window), V hit with the gun, 1 / 2 / wheel swap, F torch, Esc pause, `~` tuning panel, L lamp twist on or off. If the browser won't hold the mouse, drag to aim or use the arrow keys.

## Try first
1. Play plain. Shoot the first coats at the windows, open the red door (750) behind you, buy the SMG in the concourse.
2. Get a crowd to follow you round the kiosk, then turn and fire into the line.
3. Reach the platform, call the express with a crowd on the track, and stay behind the yellow line.
4. To reach round 8 quickly: `~`, then "Skip a round" and "+5,000 points".
5. Five plain runs, then five with L. The death screen lists every run of the session, with cause, purchases and unspent points.

## What is in
Five areas, four doors, 11 windows, six guns with three upgrades each, three perks, random hatch with printed odds, upgrade bench, ammunition crate, express and steam traps, overcoats, mackintoshes that aim ahead, loose swarm in rounds 6, 12 and on, eight lamps for the twist. Rules (`<script id="sim">`) have no drawing in them. `node bot.js 20` or `node bot.js 20 lamps` plays whole games in Node.

## Numbers changed from the spec
| Number | Spec | Now | Why |
|---|---|---|---|
| Coat health | 100 + 60 a round to 640 in round 10, then x1.08 | 100 + 45 a round to 505, then x1.1 | 23 of 40 bot runs died in round 5 |
| Coats in round r | 5 + 2.6r + 0.03r² | 5 + 2.2r + 0.05r² | Same wall. About the same by round 20 |
| Runners | 20% in round 5, all by round 10 | 14% in round 5, 85% in round 10, all by round 11 | Same wall |
| Pistol reserve | 80 | 110 | Dry in round 3 with body shots |
| Ammunition | Wall guns only | Also a crate at the kiosk: pistol 300, others 1,000, more per upgrade | Hatch guns had no refill |
| Board pulled every | 1.2 s | 1.8 s in rounds 1 and 2 | Both windows were open 16 s into the game |
| Time between hits on you | None given | 0.5 s | Two lunges at once felt like one death |
| Swarm | 30 at 40 damage | 30 at 15 damage, 12 alive in round 6, some aim ahead | It killed most bots |
| Running without shooting | No rule | After 20 s the crowd speeds up, to 35% more after 34 s; resets on any hit | A bot circled the yard for 45 minutes untouched |
| Fall time | Under 150 ms | 260 ms, with the burst and hat in the first frame | The coat collapsing was hard to see |
| Recoil return | 70% in 150 ms | Same after firing, slower while firing | Automatic guns hardly climbed |
| Lamps | Pull without limit | A coat alone at a lamp leaves after 12 s | Rounds could not end |

After the change, 60 plain bot runs ended mostly in rounds 7 (30) and 8 (14), best 11. Bots are clumsy; this shows only that the wall moved.

## Play rounds
1. Coats were pure white and the gun filled the screen. Fixed colours, gun distance, arms.
2. Coats stood inside the camera when crowding. More space, less forward lean near you.
3. The raised-arm warning was hidden by white glare. Smaller glow, moths fade near your eyes.
4. Pressing E twice at the hatch bought a second pull. Short lock after taking a gun.
5. Recoil too flat, steam blocked the view, returning from Esc could fail. Fixed.
6. Round 5 wall flattened, see above.

These were played by a script using real key and mouse events at 1440x900, slowed to about a third speed because the workspace draws slowly, plus staged scenes. No person has judged the feel yet.

## Speed
**This workspace has no graphics chip.** Software drawing gave 6 to 20 frames a second at 1440x900. With 40 coats alive: 29 draw calls, 50,000 triangles, 2.6 ms of script a frame (median). That should run smoothly on an ordinary laptop, but nobody has measured it on one. The page lowers its resolution by itself if frames are slow.

## Research (12 web calls)
- [Basic flow fields](https://howtorts.github.io/2014/01/04/basic-flow-fields.html): one distance grid from the player that every coat reads.
- [Group pathfinding with flow fields](https://therealcaleb116.github.io/GroupPathfindingWithFlowFields): next to walls, step to the lowest neighbour instead of following the slope, or agents stick.
- [Flow field pathfinding](https://epheria.github.io/en/posts/FlowFieldPathfinding.en): bucket queue, 10 and 14 step costs. Extra cost beside walls is mine.
- [Your shooter deserves better feedback](https://kotaku.com/your-shooter-deserves-better-feedback-1786202370): enemies must visibly change when hit. Hats fly off, coats stagger.
- [The role of animations in hit effects](https://gamedeveloper.com/programming/the-role-of-animations-in-hit-effects): start hit moves at once from the hurt pose, end slowly, react by direction.
- [Recoil recovery thread](https://devforum.roblox.com/t/recoil-recovery-centerspeed-logic/1775243): states the problem, no answer. Pulling down using up the recoil first is my own solution.
- Nothing readable on gunshot sound: one page was a paywall preview and one had gone. The shot layers follow the spec and my judgement.

## Known problems
- Gun sound and feel were never heard or felt by a person. Judge these first.
- Reloads dip the gun out of sight; there is no hand animation.
- Coats overlap in a tight crush.
- The tuning panel covers the ammunition count.

## Cut
Height differences (the back stair is flat), the one-way drop, power, the other five perks, captions, gamepad, rebinding, echo changes beyond two room sizes.
