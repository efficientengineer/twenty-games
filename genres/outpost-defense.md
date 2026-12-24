# Outpost defense: first-person shooter, towers and vehicles

The owner's idea, 24 December 2026. It replaces `first-person-tower-defense.md` and `pod-racer.md` as the next build; both stay for their research on towers, crowds, speed and tracks.

In his words: a first-person shooter "where you can upgrade your own gun to shoot things, or construct towers of different types to repel different things, and you have a vehicle to drive around the map to get to spots to defend". Later: "multiple vehicles, and we can mount turrets on them as well. Maybe a helicopter, controlled like gta sa, a motorbike, an armored truck, and a sporty car. We can spend money to unlock them, and position them as turrets. We can buy vehicles at anytime, so sometimes maybe you'd get a cheap bike just to get yourself to another area. The driving should be fun, physics based".

## What a quick check found
Search results only, not a full study.
- **Iron Brigade** mixes turrets with a walking mech in third person: 86% of 920 reviews ([Steam](https://store.steampowered.com/app/115120/Iron_Brigade/)).
- **DOTFI** is the closest: vehicle, 7 turret types, turrets mounted on it ([listing](https://www.play-asia.com/dotfi-tower-defense/13/70eoov)). 58% of 46 reviews. One player loved drifting the tank; another said turrets didn't fire and walls took forever ([reviews](https://www.gameloop.com/game/steam-game/dotfi-on-pc)).
- **Being stretched thin** is the known danger: a solo Sanctum 2 player ran desperately between two points ([thread](https://steamcommunity.com/app/210770/discussions/0/828939797086877797/)); an Orcs Must Die! 3 player says many maps have too many lanes for one person ([thread](https://steamcommunity.com/app/1522820/discussions/0/3432327323079608103/)).
- No hit found that joins first person, towers and vehicles. Search can miss games.

Everything below is design judgment, untested.

## First prototype

**The question: when two outposts are attacked at once, is choosing where to go, and how to get there, exciting or just stressful?** And a second one: is driving fun with no enemies on the map? Build driving first. If it isn't fun alone, keep working on it before adding waves.

### Shape
- One match, 12 to 18 minutes, 10 waves. Four outposts, each with a core. A lost core stays lost and its income stops. Lose all four and it ends.
- **One pot of money** for your gun, towers and vehicles. Gun-heavy, tower-heavy and vehicle-heavy play must each be able to win.
- No maze building and no laps. Each outpost has 2 entry routes and one gate you can close to push enemies onto the other.

### Map
About 700 x 700 m of rolling ground with hills, a river with two bridges, a ford, a quarry and open fields.
- Outposts about 300 to 400 m apart by road: 12 to 20 s by car, about a minute on foot.
- Asphalt loop joining all four, dirt shortcuts, narrow bike trails, at least 5 natural jumps, one long straight, one twisty hill road. Different vehicles should have different best routes.
- Smashable fences, crates and signs. Wide roads and few trees near them: crashing should be funny, not constant.

### Vehicles
Buy any time, from anywhere, on the `B` menu. It drops beside you in 2 s. Unlock a type once per match, then pay per copy.

| Vehicle | Unlock | Each | Character | Turret mounts |
|---|---|---|---|---|
| **Motorbike** | free | 60 | Quick, thin, jumps, takes trails, throws you off in a hard crash | 1 light |
| **Sporty car** | 150 | 200 | Fastest on asphalt, drifts on the handbrake, poor off road | 1 light |
| **Armored truck** | 250 | 350 | Heavy, slow to start, rams small enemies, crosses anything | 3, any kind |
| **Helicopter** | 600 | 700 | Ignores roads, fragile, some enemies shoot it | 2 light, underslung |

- **Physics based.** Rapier's `DynamicRayCastVehicleController` ([docs](https://rapier.rs/javascript3d/classes/DynamicRayCastVehicleController.html)) is a likely base for the wheeled ones: real suspension, weight shift, wheel slip, airtime, rollovers. Bias it toward fun: strong grip that breaks on the handbrake, some control in the air, quick self-righting on `R`. The bike needs balance help.
- **Third-person camera while driving**, first person on foot. The camera pulls back and widens with speed. Skid marks, dust, engine pitch and landing thumps matter more than detail.
- **Helicopter controls as in GTA San Andreas on PC**: W up, S down, Q and E turn, A and D roll, Up and Down arrows tilt forward and back ([controls](https://strategywiki.org/wiki/Grand_Theft_Auto%3A_San_Andreas/Controls)). Tilting moves you, momentum carries, and it drifts if you let go. Also let the mouse tilt it, and add an auto-level assist that can be switched off.
- `F` gets in or out, even while moving. Jumping off a moving bike should work.
- **Vehicles are turrets.** Mounted turrets fire by themselves, parked or moving, with less accuracy while moving. A parked vehicle is a defence you can move. Enemies attack it; at zero health it explodes and hurts what is near.
- **Cheap bikes are throwaway.** Buying one just to cross the map must be normal. Selling returns 50%.
- Watch for one vehicle being best at everything, the helicopter above all.

### Towers
Place within 40 m of an outpost, or on a vehicle mount. First-person placement with a ghost and range ring.

| Tower | Cost | Good against | Bad against |
|---|---|---|---|
| **Repeater** (light) | 100 | Swarms, flyers | Armor |
| **Cannon** (heavy) | 220 | Armor | Swarms, can't hit flyers |
| **Flak** (light) | 150 | Flyers | Can't hit ground |
| **Tar** (heavy) | 120 | Slows everything on the ground | No damage |

Two upgrades each, bought at the tower: +60% effect for the same price again.

### Your gun
One rifle, three upgrade tracks of 3 steps at 120, 240 and 400: **rapid** (swarms), **piercing** (armor), **launcher** (groups, limited shots). A fully upgraded gun should be worth about four towers in the place where you stand, and nothing where you don't.

### Enemies

| Enemy | Role |
|---|---|
| Runner | Many, weak, go for the core. You can run them over |
| Brute | Armored, slow, smashes towers |
| Flyer | Ignores routes, goes for towers and the helicopter |
| Hunter | Wave 4 on: chases you and your vehicle on the road |
| Boss | Wave 10, visible from across the map, walks from one outpost to the next |

### Waves
- A clear warning 25 s before: which outposts, which enemies, how many. A compass and minimap show health of every core.
- One outpost in waves 1 and 2, two at once from wave 3, three by wave 8. No timer between waves in build time: you start the next one.
- A sound mixed outpost holds alone for about 40 s. The wrong mix holds for 15.
- Start with 500. Kills pay 5 to 40, each living core pays 100 a wave.

### Controls
WASD, mouse, left fire, right aim, Shift sprint or boost, Space jump or handbrake, `F` in or out, `B` vehicles, `T` towers, `G` gun upgrades, `R` reload or flip the vehicle, `M` map, Enter start the wave.

### Build order
1. Map, on-foot movement, car. Stop and make the car fun.
2. Bike, truck, helicopter. Each must feel different within 10 seconds.
3. Gun and runners at one outpost.
4. Towers, then mounts on vehicles.
5. Four outposts, warnings, waves, money.
6. Three scripted bots without graphics, gun-heavy, tower-heavy and vehicle-heavy, using rough travel times. Tune until none wins far more than the others.

A **free drive** button on the start screen: every vehicle free, no enemies.

### What to tell the owner to judge
- Did he drive for a while just for fun?
- Did he abandon a vehicle, or buy a bike only to get across?
- Did he ever park an armed vehicle as a defence on purpose?
- When two outposts were hit, did he feel clever or helpless?
