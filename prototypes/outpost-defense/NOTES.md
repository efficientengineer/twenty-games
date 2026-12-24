# Outpost defense: rough 3D prototype

**Play:** https://claude.ai/artifact/HArsKYSxHL1AscRNXUpQjH (private)

## Controls
- WASD and mouse to move, drive and shoot. `F` gets in, gets out, or uses what you look at
- `Tab` opens the menu, and the game waits. Buying, turrets, upgrades, selling, gates, starting waves, sound and help are all buttons there
- Driving keys show at the bottom of the screen when you get in. Flipped or sunk vehicles recover by themselves
- `~` tuning

## Try first
1. Free drive, in the car: the straight between Mill and Farm, then flick the handbrake into a corner and hold the gas.
2. The bike over the river at an orange jump. Then the helicopter.
3. Play. Buy a truck by wave 3, add turrets under Vehicles in the menu, and park it at the outpost you are leaving.

## The question for the owner
When two outposts are attacked at once, is choosing where to go, and how to get there, exciting or just stressful? And first: did you keep driving for fun with no enemies?

## How the driving works
Rapier does the bodies and collisions. Suspension, tyres, balance and flight are written here, because Rapier's own vehicle controller cuts grip off at a hard limit with no peak and slide, so a drift can't build or hold.
- After the owner's first drive: closer to a crime-sandbox arcade feel, not full physics. High grip, and the body turns directly with the wheel (`turnHelp`). Only the handbrake breaks the back loose, and it grips again in under a second. Grass costs about 14% grip and almost no speed.
- Steering lock shrinks with speed to just past peak grip, so holding a key never washes out.
- In the air the vehicle levels itself. Keys held since take-off don't tilt it.
- The bike is held at the lean its turn needs. A hard crash throws you off.
- The helicopter holds height with hands off, tilts to move, carries momentum and turns when banked. W and S tilt forward and back, A and D roll, Q up, E down, mouse turns.

### Scripted drives (rules only, no graphics)
| | Bike | Car | Truck | Helicopter |
|---|---|---|---|---|
| 0 to 72 km/h | 1.7 s | 2.1 s | 3.7 s | |
| Top speed, no boost | 121 km/h | 147 km/h | 85 km/h | about 128 km/h |
| Turn radius at 72 km/h, road | 18 m | 17 m | 24 m | |
| Same, on grass | 23 m | 20 m | 26 m | |
| Whole 1.4 km road loop | 63 s | 57 s | 67 s | |

- The car slides about 1 to 2 degrees in fast corners without the handbrake. With it: 38 degrees, straight again about 0.7 s later.
- River jump: every vehicle cleared it and landed upright. A wall at 72 km/h throws the rider and damages the others.
- Upside down, then recovery: upright and still for all three.
- 40 s of random keys from 12 places, per vehicle: no flips, nothing sank through the ground. The bike threw its rider 11 times in 8 minutes, from crashes.
- Vehicle movement on screen at 144 steps a second: no visible jitter in the car, bike or truck.

Bugs these drives found and fixed: bike tyres that never turned the bike, front flips from holding W in the air, a truck that spun on the hill road, hard landings that threw the rider, a helicopter that overshot its height by 9 m.

## Numbers changed from the spec
- Gravity 13, so jumps don't float. Boost is a meter that drifts and jumps refill.
- Hunters from wave 4 as planned, up to 4 by wave 10. Enemies grow 36% of the wave 1 amount each wave, and get tougher from wave 4.
- Losing an outpost moves its attackers to the others. Without this, losing was impossible because all the money ended up in one place.
- Cannon does 35% damage to unarmored enemies. Before, two cannons alone beat a swarm.
- Living cores heal 250 between waves. Boss has 14,000 health.
- The gate is free to use. Brutes smash it, and a repair costs 60.
- A free bike waits at the start. No reload.

## Balance check
Three simple bots with rough travel times: gun-heavy, tower-heavy, vehicle-heavy. They teleport, so they don't test driving. After the last change each won every match it played (gun 6, vehicle 6, tower 1), in about 16 to 17 minutes. Gun and vehicle bots finished with about 1 outpost of 4, the tower bot with 3. In an earlier set of 8 each the tower bot also kept slightly more. Doing nothing loses in wave 3.

## Known problems
- Esc is not a game key: the browser uses it to free the mouse, and the app around the game may close the page on it.
- Nobody has felt this with real hands. Feel was judged from numbers and still pictures.
- The workspace has no graphics chip: 2 to 3 frames a second at 1440x900. A real one is untested. One view was 71 draw calls and 205,000 triangles, and the rules took 0.2 ms a step with 60 enemies. Shadows and resolution drop by themselves when it runs slow.
- The bots never lost, so it may be too easy for a good player and is probably tight for a new one.
- The dirt shortcuts take the bike, car and truck nearly the same time, so "different best routes" is weak.
- Whether the helicopter is best at everything is not tested.
- Enemies walk through walls and trees when they chase you. Towers shoot through hills.
- The gun bot still did more damage with towers than with its gun.
- Sound was never listened to. The owner found it too loud and bad, so it is now off until turned up, and softer.

## Cut
Walls as something you build, gun reload, enemies that lead or flank, flyers that dodge. All five enemy types, all four towers and all four vehicles are in.

## Research
Read:
- [Rapier vehicle controller source](https://git.nea.moe/github/rapier.git/plain/src/control/ray_cast_vehicle_controller.rs?h=v0.18.0) and [docs](https://rapier.rs/javascript3d/classes/DynamicRayCastVehicleController.html): hard grip limit, no slip curve. The reason for writing my own tyres.
- [Need for Speed Heat handling](https://ea.com/games/need-for-speed/need-for-speed-heat/news/under-the-hood-the-handling-model): handbrake as a drift entry, gas controls the angle.
- [Arcade car physics thread](https://gamedev.net/forums/topic/699625-arcade-car-physics/5395125/): sideways grip separate from forward grip, collision box above the wheels, extra damping near full squash.
- [ArcadeCarPhysics](https://github.com/sergeymakeev/arcadecarphysics), feature list only: anti-roll bars, downforce, stabilising in the air.
- [Racing game approaches](https://gamedeveloper.com/design/implementing-racing-games-an-intro-to-different-approaches-and-their-game-design-trade-offs): less steering at speed, stronger pull at launch, low centre of gravity.
- [Unreal motorcycle system](https://80.lv/articles/creating-a-custom-motorcycle-system-for-unreal-engine-5) and [bike balance thread](https://forums.unrealengine.com/t/how-to-balance-motorcycle-chaos-vehicle-2-wheels/690806): unstable when slow, falls with no rider.
- [Unity helicopter thread](https://discussions.unity.com/t/helicopter-physics-c/69836): height hold, limited tilt that returns to level.

Not from a source: no page I could read gave real slip, camera or air control numbers. Every such number here is my own guess, tuned with the drives above. Research went over the 15-call limit, at about 6 searches and 17 page reads.
