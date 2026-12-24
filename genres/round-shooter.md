# Round shooter (first-person, endless rounds, 3D)

You hold a building against endless rounds, earn points per kill, and spend them on doors, guns, perks, upgrades and traps. Researched 24 December 2026 with the full budget of 80 web calls. Working title: **Unclaimed** (name not searched).

## Verdict: go to a prototype, change the full plan

Build the grey-box prototype below. Plan the paid game as a **$9.99 solo-first shooter with one deep map and one small one**, not as a co-op zombies replacement. Decide on co-op before opening the store page.

**For**
- Small solo shooters do sell. [CULTIC](https://store.steampowered.com/app/1684930/CULTIC/), single-player with a wave mode, has 6,451 English reviews at 97% for $9.99. [Nightmare of Decay](https://store.steampowered.com/app/1848450/Nightmare_of_Decay/), single-player, has 2,943 at 95% for $4.99.
- The exact genre works for a small team. [Sker Ritual](https://store.steampowered.com/app/1492070/Sker_Ritual) has 4,028 English reviews at 84%, from a core team of ["just five people"](https://www.gamespress.com/Wales-Interactive-Celebrates-Sker-Ritual-Success), with folklore enemies instead of zombies.
- The crowd is technically within reach. A three.js game shows [about 1,100 baked-animation enemies at around 130 fps](https://discourse.threejs.org/t/cinderwake-a-survivors-style-arpg-in-the-browser-three-js-webgpu-tsl/96133.md) on unstated hardware. We need 40.

**Against**
- Co-op sells far better: about [40,000 copies for a typical co-op game against 5,000 for a single-player one](https://gamedevreports.substack.com/p/vg-insights-cooperative-games-on), VG Insights, 2024. These are averages across very different games, so they don't prove that adding co-op multiplies sales by eight.
- I found **no hit that is both solo-only and purely round-based with doors and a box**. The two solo hits above are campaigns.
- Tiny entries vanish. [Deadshift](https://store.steampowered.com/app/5347440/Deadshift/) (November 2026) has 4 reviews; [Deadline](https://store.steampowered.com/app/3988150) (December 2025) has 1.
- Nobody has shown us a paid three.js first-person shooter on Steam. I found none, and my search was short.

Labels: **[calc]** my arithmetic or script. **[judgement]** my opinion. **[from memory]** unchecked. **[est]** estimate.

**How the evidence was gathered**
- Pages were read through a page-reading tool, often as stored copies days or weeks old.
- I read **no raw player reviews** on Steam. Counts of praise and complaints come from VaporLens, an automatic summary whose counting method is not stated.
- Failed or empty: Epic's Sker Ritual design article, GameSpot's map ranking, the Boomerang X interview text, two articles on three.js shooters, the Krunker press release.
- No page gave zombie walking speeds, full box odds, map budgets or input delay in milliseconds. My numbers for those are proposals.

## Already out there

| Game | What it is | State |
|---|---|---|
| [Sker Ritual](https://store.steampowered.com/app/1492070/Sker_Ritual) | Closest at quality: rounds, quests, six maps, solo or 4-player online | $19.99, 84% of 4,028. Recent reviews 57% of only 28 |
| [Ray Ray Zombies](https://store.steampowered.com/app/5244680/Ray_Ray_Zombies/) | 5 maps, 40+ weapons, solo, splitscreen, online, level editor, Workshop | Released 14 Nov 2026, $19.99, 96% of 55. States that all audio and visuals were made with AI |
| [Deadshift](https://store.steampowered.com/app/5347440/Deadshift/) | "Spend your last cash on a gun, a perk or a way out"; 6 maps, boss at wave 30; tagged 2D and pixel | Released 25 Nov 2026, $7.49, 4 reviews |
| [Deadline](https://store.steampowered.com/app/3988150) | Solo-made in Unreal, 3 levels, scavenging against a timer. Not really round-based | $5.99, 1 review |
| [Codename CURE II](https://www.wasdland.com/games/zombies/) | Free co-op shooter for up to 5 | Released 24 July 2026 |
| Call of Duty itself | [Black Ops 7](https://gamesbeat.com/how-treyarch-designed-black-ops-7s-zombies-interview/) has a crew of four, survival maps and a guided mode | Full price |
| Call of Duty: Black Ops III custom maps | Endless free fan maps **[from memory]** | The strongest competitor for a fan's evening |

**Plainly: yes, this genre is already done well**, by its owner and by Sker Ritual. What I did not find is a strong solo one with its own world, playable from a link.

## What the genre is

- **By the minute:** lead the crowd in a loop, thin it, buy something in the gap, repeat.
- **By the session:** 20 to 60 minutes **[from memory]**. The first ten rounds build a kit, the next ten use it, then the numbers win.
- **Across the game:** learn a map until its set-up is a routine, then its secrets, then a new map.

**What the lasting ones share**
1. **Points tie shooting to exploring.** The first version already had ["a proper scoring system and 'wave counter'"](https://gamesradar.com/call-of-duty-zombies-the-accidental-creation-of-a-glorious-gaming-monster) (the writer's description).
2. **The map unlocks around you.** Even the upgrade machine is ["just a door, by the way"](https://gamesbeat.com/how-treyarch-designed-black-ops-7s-zombies-interview/): a goal that pulls you through the map.
3. **Risk you choose.** The random box was kept as an element of risk; the producer's aim is ["to make a game that is brutal for you"](https://gamesradar.com/call-of-duty-zombies-the-accidental-creation-of-a-glorious-gaming-monster).
4. **Constant pressure.** The latest designers still wanted ["a constant pressure"](https://gamesbeat.com/how-treyarch-designed-black-ops-7s-zombies-interview/) between places.
5. **Simple surface, deep secrets.** Infinity Ward hid ["the richer storytelling elements behind the traditional system"](https://gamesbeat.com/infinite-warfares-zombies-in-spaceland-interview/).

## Must-haves

| Players expect | Evidence |
|---|---|
| The classic horde loop, unbroken | Sker Ritual's top praise: ["Delivers on Classic Zombie Horde Formula", 79 counts](https://vaporlens.app/app/1492070/sker_ritual) |
| Variety round to round | Its second-largest complaint: ["Repetitive, Unengaging Gameplay", 94](https://vaporlens.app/app/1492070/sker_ritual) |
| Satisfying guns and gore | Killing Floor 3: ["Satisfying gunplay and gore", 56](https://vaporlens.app/app/1430190/killing_floor_3) |
| Many weapons | Same page: "Limited Weapon Variety", 23 |
| Stable, fast performance | Killing Floor 3: performance 40, crashes and bugs 21. Sker Ritual: technical problems 72 |
| Free, clean movement | Sker Ritual: "Clunky Movement and Collisions", 24 |
| Full progress when alone and offline | Back 4 Blood launched with [no solo progression and had to add an offline campaign with it](https://www.nme.com/news/back-4-blood-can-now-be-properly-played-as-a-single-player-campaign-3121289) two months later **[launch month from memory]** |
| Maps with quests | Sker Ritual praise: "Well-Designed Maps with Engaging Quests", 22 |
| Working co-op, if sold | Sker Ritual's **largest** complaint: "Multiplayer Broken and Dead", 99, against 31 for enjoyable co-op |

Settings at launch **[judgement]**: field of view 70 to 110, raw mouse, sensitivity per zoom, full rebinding, shake and head-bob sliders, separate volumes, captions for directional sounds, hold or toggle for sprint and aim, gamepad, pause, save between rounds, solo leaderboard.

## Numbers

| Game | Price | Released | English reviews | Copies [est] | Team |
|---|---|---|---|---|---|
| [Sker Ritual](https://store.steampowered.com/app/1492070/Sker_Ritual) | $19.99 | April 2024, early access October 2022 | 4,028, 84% | 120,000 | [5 core](https://www.gamespress.com/Wales-Interactive-Celebrates-Sker-Ritual-Success) |
| [DEVOUR](https://store.steampowered.com/app/1274570/DEVOUR/) | $9.99 | January 2021 | 20,835, 90% | 625,000 | Not stated |
| [CULTIC](https://store.steampowered.com/app/1684930/CULTIC/) | $9.99 | October 2022 | 6,451, 97% | 195,000 | Sole developer, per a review quoted there |
| [Nightmare of Decay](https://store.steampowered.com/app/1848450/Nightmare_of_Decay/) | $4.99 | May 2022 | 2,943, 95% | 90,000 | Not stated |
| [Ray Ray Zombies](https://store.steampowered.com/app/5244680/Ray_Ray_Zombies/) | $19.99 | November 2026 | 55, 96% | 1,700 | Not stated |
| [Deadshift](https://store.steampowered.com/app/5347440/Deadshift/) | $7.49 | November 2026 | 4 | 100 | Not stated |
| [Deadline](https://store.steampowered.com/app/3988150) | $5.99 | December 2025 | 1 | 30 | 1 |

Copies are reviews × 30, a rule of thumb **[from memory]** that can be wrong by two times either way. It counts only English reviews for the first four rows, so those may be low.

- **Content bar:** Sker Ritual 6 maps, Ray Ray Zombies 5 maps and 40+ weapons, CULTIC 10 campaign maps plus survival.
- **Build time:** Sker Ritual spent 18 months in early access **[calc]**. Its earlier development time is unknown. Infinity Ward's first zombies map came from a ["pretty small team"](https://gamesbeat.com/infinite-warfares-zombies-in-spaceland-interview/) inside a three-year cycle.
- **Time between rewards in my plan:** a purchase about every 45 to 90 seconds for ten rounds **[calc]**.

## Praise and complaints

Counts are VaporLens's for two games: [Sker Ritual](https://vaporlens.app/app/1492070/sker_ritual) (S) and [Killing Floor 3](https://vaporlens.app/app/1430190/killing_floor_3) (K, dated launch week).

| Praise | Count | Complaint | Count |
|---|---|---|---|
| Fun overall (K) | 100 | Multiplayer broken or dead (S) | 99 |
| Delivers the classic horde formula (S) | 79 | Repetitive (S) | 94 |
| Good value (S) | 69 | Generic, unfinished (K) | 82 |
| Gunplay and gore (K) | 56 | Technical problems (S) | 72 |
| Progression and customisation (K) | 54 | Poor performance (K) | 40 |
| Faithful sequel (K) | 41 | Worse than its predecessor (K) | 30 |
| Co-op fun (S) | 31 | Clunky movement (S) | 24 |
| Look and art direction (S) | 29 | Few weapons (K) | 23 |
| Maps with quests (S) | 22 | Crashes and bugs (K) | 21 |
| Graphics and maps (K) | 12 | No identity of its own (S) | 15 |

**Reading:** network code is the most expensive thing Sker Ritual's buyers complain about. Repetition is the one we must beat by design.

## Why the flops flopped

- **Killing Floor 3** fell from [30,000+ players to 600 to 1,000 on weekends within about two months, while Killing Floor 2 still passed 4,000](https://ixbt.games/en/news/2025/09/14/killing-floor-3-poteriala-97-igrokov-za-paru-mesiacev-vtoraia-cast-obxodit-ee-po-onlainu-v-steam.html). Reviews call it generic, unfinished and slow. A game sold on repeat play cannot launch thin.
- **Back 4 Blood** was not a sales flop on this evidence, but it treated lone players as second class and had to reverse it.
- **Deadline** and **Deadshift** did little wrong that I can see from outside. They had no visible audience at launch. Deadshift has nearly our feature list, so **the feature list is not a selling point**.
- **Comparable success:** Sker Ritual had an existing horror world, [TikTok clips with "millions of views" and a place in Steam's shooter festival](https://www.gamespress.com/Wales-Interactive-Celebrates-Sker-Ritual-Success).

## What the hits changed

| Game | Kept | Changed | When |
|---|---|---|---|
| Call of Duty: World at War's mode | Guns, movement, assets of the parent game | Endless rounds, points, a box | Made ["at lunchtime"](https://gamespot.com/articles/call-of-duty-zombies-an-oral-history-of-the-unlike/1100-6442252/) with "no budget"; the stumbling walk began as a burning animation |
| Its fourth map | Rounds and points | Weapon upgrading and a teleporter; ["people were shouting heresy at me"](https://gamespot.com/articles/call-of-duty-zombies-an-oral-history-of-the-unlike/1100-6442252/) | After release |
| Sker Ritual | The formula, almost whole | Folklore enemies in place of zombies; blind enemies and random rewards **[from memory]** | Not known |
| [Devil Daggers](https://en.wikipedia.org/wiki/Devil_Daggers) | Shooting and strafing | One arena, one weapon, global replays, a unique constant noise per enemy | Not known |
| Boomerang X | Arena waves | You [launch yourself after your weapon](https://gamerswithglasses.com/gwgpodcast/dang-interview) | Began as a student project and a game jam |
| CULTIC | 1990s shooter campaign | Modern movement; survival as a second mode | Not known |
| DEVOUR | Co-op horror | A flashlight as the main tool, a themed ritual per map | Not known |

Devil Daggers and Boomerang X are the best models for reading a crowd. Devil Daggers does it with sound.

## What fans say the best maps did

From [one ranked list of 18](https://www.destructoid.com/best-cod-zombies-maps-ranked/); a second failed to load. One writer's opinion, not a survey.
- **Top:** maps with a strong place, an intuitive set-up, many side goals, buildable special weapons and an optional main quest. One top-five map is praised for open space outside tight rooms, and an escape route.
- **Bottom:** the first map, for having "no means of escape", and a recent one for being sparse with a weak boss.
- **For us:** one memorable place, two or more loops, a set-up that takes several choices, and side goals that pay out even if you ignore the story.

## Exact round rules

### What shipped games use

| Rule | Figure | Source |
|---|---|---|
| Solo enemies | 6 in round 1, 24 in round 5, 29 in round 9; then 24 + floor(0.09 × round²) | [maths post](https://jackhanke.github.io/posts/zombies) |
| Alive at once | 24 | [forum post claiming the PC code](https://callofdutyzombies.com/topic/137395-zombie-charts), and [Project Lazarus](https://project-lazarus.fandom.com/wiki/Rounds) |
| Health | 150, +100 a round to 950 in round 9, then ×1.1 a round | same forum post |
| Spawn gap | 2 s, ×0.95 a round, floor 0.08 s | same forum post |
| Speed | Full speed by round 10 in Project Lazarus | [wiki](https://project-lazarus.fandom.com/wiki/Rounds) |
| Kill points | 50, plus 50 for a head kill or 80 for melee | same forum post |
| Gap between rounds | 10 to 15 s; a fan rebalance cut it from 15 to 10 | [wiki](https://project-lazarus.fandom.com/wiki/Rounds), [BO1 Reimagined](https://www.github.com/Jbleezy/BO1-Reimagined) |
| Box moving away | Never early on, then 15%, 30% and 50% as pulls add up | same forum post |

### Our starting rules

All **[judgement]**, tested only in the scripts below.

| Rule | Value |
|---|---|
| Enemies in round r | round(5 + 2.6r + 0.03r²), at most 110: 8, 19, 34, 69, 110 in rounds 1, 5, 10, 20, 30 |
| Alive at once | 12 + 2r, at most 40, reached in round 14 |
| Health | 100 + 60 a round to 640 in round 10, then ×1.08: 1,382 in round 20, 2,983 in round 30 |
| Spawn gap | 2 s × 0.94 a round, floor 0.25 s |
| Speed | Shuffle 1.6 m/s, walk 2.8, run 4.9. Runners: none to round 3, 20% in round 5, all by round 10. Each enemy varies by 12% |
| Player | Walk 4.6 m/s, sprint 6.2, no stamina bar, 100 health, 40 per hit, full recovery 4 s after the last hit |
| Points | 10 a hit for the first 4 hits on each enemy, 60 a kill, +30 head, +50 melee |
| Boarding a window | 10 a board, at most 60 a round |
| Gap | 8 s, and the last enemy always walks, so one can be kept alive to shop |
| Special round | Every 5th to 7th: fast swarm, pays a full ammunition refill |

| Price | Points |
|---|---|
| Doors | 750, 1,000, 1,250 |
| Wall guns | 600 to 1,800; ammunition for half |
| Random hatch | 900 |
| Perks | 2,000 to 3,000; four slots |
| Weapon upgrade | 4,500 (×2.4 damage), 9,000 (×4.5), 18,000 (×8) |
| Traps | 1,000, rising by 250 each use |

**Hatch odds, printed on the hatch:** pistol-class 10%, light 30%, rifle or shotgun 32%, heavy 20%, special 8%. No repeats of a gun you hold. After the fifth pull, each pull has a 20% chance of shutting the hatch; it reopens elsewhere and that pull is refunded. Shipped games don't publish their full odds, so showing them is a small difference.

**Perks**, original effects:
1. **Padded Lining:** a shield absorbs one hit, back after 10 s unhurt.
2. **Quick Change:** the gun you put away reloads itself in 2.5 s.
3. **Shoulder Charge:** sprinting into a light enemy floors it, once every 6 s.
4. **Punctual:** press reload again on the mark to finish at once; miss and it is normal.
5. **Through Ticket:** bullets pass through one more body.
6. **Sharp Eye:** weak points show within 12 m, and hits there return the bullet.
7. **Return Fare:** a lethal hit instead sends you to the start with 1 health, once every five rounds. Solo only; co-op uses revival.
8. **Loud Shoes:** slide to push enemies away; the crowd then hears you from farther off.

### What my numbers tests say

I wrote two throwaway scripts **[calc]**. They use assumed accuracy (65%) and uptime, and they are not play tests.

**Economy, 2,000 simulated games per buying order**
- **Money outran things to buy.** With two upgrade tiers and no traps, the player held 80,640 unspent points by round 24. Adding a third tier, a cap on points per hit and traps that rise in price cut that to 18,510 in round 30. Late rounds need a repeatable cost.
- **Perks before a gun lost in round 5** every time. Hoarding for upgrades before protection lost in round 14. Those are real mistakes, which is good.
- **Doors first or wall gun first made no difference.** Prices alone don't create that choice. The map must: each door has to add a loop, and also open new windows for enemies.
- **Hatch only lost by round 11.** Three pulls first reached the 30-round limit, and faster than the wall-gun route: 32 minutes against 45. The hatch may be too generous; watch it.
- A strong run to round 30 lasted 32 to 45 minutes.

**Training, circling in an empty square room at 6.2 m/s**, touches per minute, middle of 7 runs:

| Chasers | Room 11 m | 13 m | 15 m | 19 m | 23 m |
|---|---|---|---|---|---|
| 24 at 4.9 m/s | 139 | 2 | 0 | 0 | 0 |
| 40 at 4.9 m/s | 260 | 85 | 0 | 0 | 0 |
| 24 at 5.6 m/s | 366 | 188 | 78 | 92 | 56 |
| 40 at 4.9 m/s, aiming 2.5 m ahead | 861 | 646 | 391 | 74 | 0 |

- **Enemy speed at 79% of sprint lets a loop work; at 90% no room up to 27 m was fully safe.** Tune this ratio first.
- **Build loop rooms at 19 to 23 m** and link rooms at 11 m or less. That one difference makes a door worth buying.
- **Give a few enemies prediction.** It breaks the perfect loop without raising health. That is the cure for boredom in late rounds.

### Making the decisions good

- **Training:** always safer than standing still, never safe forever. One loop has a pinch, one a drop you can't climb back up, one passes the trap.
- **Doors:** each gives a named gain (loop, trap, perk) and a named cost (new windows). Show both on the door.
- **Hatch:** cheap, strong and slow. The 3 s wait at a dead end is the true price.
- **Traps:** they give half points, so they buy safety with income.
- **Upgrade bench:** at the far end of the map, for 5 s, with only one gun in hand.

## How the best ones feel

**What makers said**
- **Camera first.** Bungie's animator: ["it all comes down to the camera"](https://gamerant.com/destiny-smooth-fps-boxing/). One that never moves feels like floating; too much makes about 10% of players sick. Sway copies a boxer's head.
- **Aim point below centre.** Destiny [moved it much lower](https://gamerant.com/destiny-smooth-fps-boxing/), leaving more view above. That suits crowds.
- **Hide the hard animation.** Instead of 24 grenade throws, Destiny [lowers the gun out of view](https://gamerant.com/destiny-smooth-fps-boxing/). This is the key trick for a team without an animator.
- **First-person moves are their own craft.** EA's Ryan Duffin: camera shake can sell recoil, but ["camera movement interferes with aiming"](https://wolfire-blog.appspot.com/2013/04/GDC13-Summary-Animation-Bootcamp-Part-5-6). Guns differ mostly in timing: aim, reload, swap, move speed.
- **Clear recoil.** Infinity Ward wants recoil ["more understandable and more clear"](https://www.techradar.com/gaming/consoles-pc/modern-warfare-4-developer-breaks-down-the-most-advanced-weapon-simulation-in-call-of-duty-history-we-want-them-to-feel-like-real-weapons-but-they-shouldnt-feel-frustrating) and smoke that doesn't hide targets.
- **Hit pause, matching sound and camera control** separated the best-rated action games from the worst in [a study of 281,720 Steam comments](https://arxiv.org/pdf/2208.06155) (read by an earlier session of this project, not by me).

**No talk I read gave milliseconds.** These are my starting values, all **[judgement]**:

| Element | Value |
|---|---|
| Field of view | 90° horizontal at 16:9, slider 70 to 110; aiming multiplies it by 0.8; hands drawn at a fixed 60° |
| Aim point | 6% of screen height below centre |
| Aim in, aim out | 180 ms, 140 ms; heavy guns 280 ms |
| Recoil | Split in two. **True:** 0.25 to 0.9° up a shot, fixed pattern, 70% recovers in 150 ms. **Visual only:** gun kicks 3 to 6 cm and 4 to 9° on a spring, peak in 30 ms |
| Camera roll per shot | 0.4° at most; slider to zero |
| Muzzle flash | 35 ms, never brighter in the middle of the screen |
| Hit | Same frame: 40 ms tick, burst of stuffing, 60 ms flinch, coat pushed back 0.15 m. Head hits have a different pitch |
| Kill | Lower thump, body drops in under 150 ms, 40 ms slow-down on multi-kills of 4 or more only |
| Trigger to shot | Fires the frame the click arrives; clicks kept for 120 ms during swap or reload |
| Movement | Full speed in 90 ms, stop in 70 ms, jump 1.0 m, step up 0.4 m |

**Aim and input delay in the browser**
- Ask for [`requestPointerLock({ unadjustedMovement: true })`](https://web.dev/articles/disable-mouse-acceleration) and fall back to plain pointer lock. The article, last updated in 2020, says only Chromium browsers support it. The Steam build is Chromium anyway.
- Read the mouse just before drawing, apply it to the camera in that frame, and never smooth it. Run the simulation at 60 steps a second and blend positions between steps.
- Target under 50 ms from click to flash at 60 Hz **[judgement]**. Measure with a 240 fps phone camera in the first week. I found no published figure to compare with.

**Sound**
- Devil Daggers gives each enemy [a unique continuous noise](https://en.wikipedia.org/wiki/Devil_Daggers), so players hear what is behind them. Copy that: at most 12 voices, nearest first, with a louder cue for anything within 4 m behind you.
- Each shot has four layers: click, body, low thump, room tail. The tail changes with room size.

## Systems and algorithms

| Hard part | Approach to copy | Basis |
|---|---|---|
| Crowd drawing | Bake each clip's bone matrices into a texture; draw every enemy of a type in one instanced call, each with its own clip and time | [Cinderwake](https://discourse.threejs.org/t/cinderwake-a-survivors-style-arpg-in-the-browser-three-js-webgpu-tsl/96133.md): one draw call per type |
| Why not ordinary skinned meshes | Frames dropped below 60 above [about 200 on an older laptop](https://discourse.threejs.org/t/optimization-of-large-amounts-100-1000-of-skinned-meshes-cpu-bottlenecks/58196); the cost is the processor updating bones. Forty would run, but leaves less room for the rest | Forum measurements, 900 triangles and 25 bones each |
| Level of detail | Three meshes, plus fewer bones far off: [67 down to 14](https://discourse.threejs.org/t/animated-instanced-skinned-meshes-gltf/41958) in one example | Forum author's design |
| Pathfinding | One flow field from the player over a 0.5 m grid, refreshed 5 times a second. All 40 read the same field, then steer apart. One field per player in co-op | **[judgement]** |
| Fallback for complex floors | [recast-navigation](https://www.npmjs.com/package/recast-navigation): WebAssembly navmesh, crowd simulation, three.js helpers | Its licence was not on the page I read; check first |
| Spawning | Windows score by distance (12 to 30 m), out of sight, not used in the last 3 s; stuck or distant enemies are moved back to a window | **[judgement]** |
| Hits | Ray against three capsules per enemy (head, chest, legs), using the same baked pose; walls through a triangle tree | **[judgement]** |
| Death | Ten baked falls chosen by hit direction, then loose cloth pieces as particles; no ragdolls | **[judgement]** |
| Secrets | Data, not code: see next section | [Rebellion's method](https://www.gamedeveloper.com/design/designing-the-many-easter-eggs-of-i-zombie-army-4-dead-war-i-) |

Steering 40 chasers took **0.007 ms a step** in my script, in Node on this server and without walls **[calc]**. Enemy logic is not the bottleneck.

### How secrets and quests are built, and what they cost

**How shipped teams did it**
- Rebellion collected ideas from the whole team, then designers [mocked them up with ready-made or grey-box parts](https://www.gamedeveloper.com/design/designing-the-many-easter-eggs-of-i-zombie-army-4-dead-war-i-). Many were cut for time or complexity, often because they needed new animation.
- Secrets sit near main paths so players can ["quickly find their way back to a fight"](https://www.gamedeveloper.com/design/designing-the-many-easter-eggs-of-i-zombie-army-4-dead-war-i-).
- Testers missed the link between special rats and a locked safe. The fix showed progress in the world: rats wore tiny gas masks, and each kill hung one on a rack.
- Treyarch sorted secrets into [easy, medium, hard and impossible](https://gamesradar.com/call-of-duty-zombies-the-accidental-creation-of-a-glorious-gaming-monster). Fans found obscure ones ["within 48 hours"](https://gamespot.com/articles/call-of-duty-zombies-an-oral-history-of-the-unlike/1100-6442252/).
- **Fewer than 2% of players were completing them**, so Treyarch [made the main quests easier](https://kotaku.com/call-of-dutys-zombie-easter-eggs-were-too-hard-so-cold-1846430593) and left some side ones obscure.

**So:** the main quest is on a notice board and most players should finish it. Hard secrets are cheap extras, not the budget.

**No source gave a cost.** My estimates **[judgement]**, for one developer with AI sessions and the quest tool already built:

| Piece | Work | Count for launch |
|---|---|---|
| Side secret from existing parts (shoot 5 clocks, get a reward) | Half a day | 12 |
| Buildable special weapon: 3 parts, bench, one new effect | 4 days | 2 |
| Main quest step (find, carry, defend, solve) | 2 days | 7 |
| Boss with its own moves and room | 2 to 3 weeks | 1 |
| Quest tool | 1 to 2 weeks | 1 |
| Finding the ways to break it | As long as building it | |

**Quest tool:** each step is a line of data: trigger, condition, what changes, clue, reward, and what happens if the player leaves. Eight step types cover the list: shoot, collect, carry, stand in place, survive, kill with, enter code, use at the right time. A bot runs every quest from start to end on each build.

## Setting and look

**Worn out [judgement]:** zombies, wartime labs, asylums, military bases, demons. **Evidence that other enemies sell:** Sker Ritual's folklore "Quiet Ones", DEVOUR's demons and cultists, CULTIC's cultists. That shows buyers accept non-zombies. **It does not show that they want mine.**

**Proposal: moths wearing coats.** A snowed-in railway terminus, some time in the 1930s. For decades the lost property office took in what nobody claimed. Now thousands of pale moths have filled the empty overcoats, and at night the coats get up and look for their owners. You are the night porter.

Why it fits this team **[judgement]**:
- **No faces, skin or gore.** A coat, hat and gloves is a shape code can build. A kill is a burst of moths and an empty coat falling, which is a clear, clean hit signal.
- **Readable at 20 m.** Hat, collar and lapel shapes tell types apart.
- **The place explains the systems.** Tickets are points, gates are doors, the lost property hatch is the random weapon, a passing express is the trap.
- **Loose cloth hides stiff animation.**

**Clone check:** one search. It returned railway horror and [Moth](https://store.steampowered.com/app/3625420/Moth/), a one-hour walking horror game in a parking hall with 6 reviews. No match for the enemy, but one search proves little.

**Risk:** it may look charming rather than threatening. Test one still and one 5-second silent clip on ten people before month 2. **Fallback:** hollow crash-test dummies in a closed car-safety plant. Don't use a bomb-test town with mannequins; Call of Duty has one **[from memory]**.

**Look: railway poster at night.** Three hard bands of light with a paper grain, large flat areas and thick darkness between lamps. Colours: bottle-green tile, cream enamel, brass, oxblood leather, lamp yellow. **White is only ever moths, so white means danger.** No navy, no pastel.

**Capsules and clips:** I studied none, which is a gap. The clip to build towards: forty coats fill a platform, the player pays, the express goes through.

## Base game plan

**Unclaimed.** Hold a snowed-in station overnight against a crowd of empty coats. Earn tickets, open the station, arm yourself, find out who left it all behind. Endless rounds, or finish the night.

**Goal:** short term, survive the round; per run, complete a kit and the quest; long term, both maps, all secrets, leaderboard.

**Loops**
- *Minute:* loop the crowd, shoot, spend in the gap.
- *Run:* 30 to 45 minutes. Kit by round 10, quest between 10 and 20, boss at your choosing, then leave or stay.
- *Whole game:* 10 to 15 hours **[judgement]**: new weapons in the hatch pool, starting tools, harder modes. **No permanent damage or health bonuses**, so a round number always means the same thing.

**Content for launch**

| Item | Count |
|---|---|
| Maps | 2: the Terminus (9 areas, 3 loops, 2 floors) and a small one, the Sleeper Train |
| Weapons | 14, plus 2 buildable specials; 3 upgrade tiers each |
| Enemies | 6 and 1 boss |
| Perks | 8, four at a time |
| Traps | 3: the express, steam vents, the luggage turntable |
| Quests | 2 main (7 steps and 4 steps), 12 side secrets |
| Modes | Endless, Story night (guided, gentler), Daily seed, Hard |

**Enemies**
1. **Overcoat:** the crowd.
2. **Mackintosh:** thin and quick, aims ahead of you.
3. **Fur:** wide and slow, sheds small coats when hurt.
4. **Uniform:** blows a whistle that speeds up those nearby; kill it first.
5. **Trunk:** crawls, blocks a loop, opens to shoot out moths.
6. **Loose swarm:** the special round; no coat, weak to wide shots.
7. **Boss, the Wardrobe:** a rail of coats that changes what it wears, and its attacks with it.

**First 10 minutes**
- 0:00 Ticket hall, pistol, 500 tickets, coats at two windows. No menu lesson.
- 0:45 First door in reach, or save for the gun chalked on the wall.
- 2:00 Concourse opens: the first loop big enough to run.
- 3:30 The hatch is lit. First pull.
- 5:00 The first runners; loops start to matter.
- 6:30 Special round. Then power, and the station lamps come on one row at a time.
- 8:00 First perk; the express trap is announced on the board.
- 10:00 The first train goes through forty coats. **The free demo ends after round 10**, with the notice board showing the next step.

**Ending:** seven steps bring the night mail in. Beat the Wardrobe on the platform, then choose: board and end the run with a score, or stay for endless rounds. A coat with your own name on it is in the office.

**Solo rules:** pausing works, nothing needs two people, Return Fare can save you, all unlocks count offline.

## Twists

All sit on the plain version. Each must beat it in a blind A/B by the owner: same map, same round, "which would you restart?"

### 1. They follow the light (recommended)
- **Changes:** every lamp pulls coats, and so does your torch. Shoot lamps out, switch rows on, or throw a flare to move the crowd. Power is now a purchase with a cost: it lights perks and traps, and everything hunts better.
- **Leaves alone:** rounds, points, doors, hatch, guns.
- **From:** the loop was solved in my test once the room was large enough, so late rounds need a second way to steer the crowd. Repetition was Sker Ritual's second-largest complaint. Side effect: moths and light explain themselves.
- **Closest:** thrown decoys in this genre **[from memory]**; DEVOUR's UV flashlight, which drives enemies off **[from memory]**. Here it is the whole station.
- **Compare:** lamps as decoration against lamps that pull. Keep it if players touch lamps at least once a round without being told.

### 2. The coat you wear
- **Changes:** perks are one worn coat with pockets. A heavy hit knocks it off, and a coat puts it on and gains your perks until you kill it.
- **Leaves alone:** prices, guns, map.
- **From:** perks were bought once and forgotten in my economy; success should make you exposed (the project's daily-and-social study).
- **Closest:** games where you recover dropped gear from enemies. Not searched.
- **Compare:** lose perks on going down (plain) against losing them this way.

### 3. The timetable
- **Changes:** a board shows the next four trains by round: supplies, a fast crowd, a trader, the express. You spend to delay, divert or cancel one.
- **Leaves alone:** all combat.
- **From:** designers want constant pressure, and players want variety between rounds.
- **Closest:** run-based shooters with chosen rooms, spread over one place. Not searched.
- **Compare:** fixed special rounds against the board.

### 4. The fourth pushes out the first
- **Changes:** three perk slots; a new perk throws out the oldest, and the thrown one fires a burst. Based on `last-three` in `CONCEPTS.md`.
- **Leaves alone:** everything else.
- **From:** in my economy players end with every perk they want, so nothing is given up.
- **Closest:** loadout shooters with limited slots.
- **Compare:** four free slots against three in order. Cheapest to try, smallest change.

## three.js pipeline

| Part | Choice |
|---|---|
| Renderer | WebGPU renderer with its WebGL 2 fallback, as [Cinderwake](https://discourse.threejs.org/t/cinderwake-a-survivors-style-arpg-in-the-browser-three-js-webgpu-tsl/96133.md) does. The Steam build fixes one Chromium version |
| Lighting | Baked light for the station, one shadow light near the player, glowing materials with bloom for lamps. Cinderwake uses no point lights at all. Twist 1 needs lamps to switch: bake one light layer per lamp row, six rows |
| Physics | None. A capsule against a triangle tree for the player, the flow grid for enemies |
| Animation | Baked bone textures for the crowd; normal skinning plus springs for the hands |
| Levels | Blocks and pieces placed in our own editor, saved as JSON. Grid, windows, sound zones and light bake are computed from it |
| Audio | Web Audio: 32 voices, a reverb per room size, low-pass through walls |
| Saving | IndexedDB in the browser, files with Steam Cloud in the app |
| Steam | Electron with [steamworks-ffi-node](https://sourceforge.net/p/steamworks-ffi-node/code): MIT wrapper, version 0.9.5, lobbies and peer connections. Its Electron **overlay is marked experimental**. Test this in month 1 |

**Evidence from other browser 3D games:** Cinderwake (three.js, live in the browser) and [a crowd demo reporting 100,000 figures in one draw call](https://discourse.threejs.org/t/one-draw-call-massive-crowd-performance-engineering-in-three-js/89928) on an unnamed machine. A free [three.js wave shooter](https://dev.to/guangzhoueven/i-built-a-browser-wave-survival-fps-with-threejs-no-download-just-open-and-play-8-weapons-7-3e9g) claims 8 weapons and 7 enemy types; I could read only its title. Krunker is the famous browser shooter; I couldn't get its figures. **None is a paid Steam first-person shooter.**

**Frame budget**, 60 fps on a Steam Deck class machine, 16.6 ms. Targets **[judgement]**, not measurements:

| | Budget |
|---|---|
| Draw calls | 250: station 120, crowd 20, hands 10, effects 40, shadows 60 |
| Triangles | 700,000: station 400,000, crowd 140,000 (40 × 3,500), hands 25,000, rest effects and shadows |
| Characters | 40 alive, 60 fallen coats as still pieces, 6 near ones at full detail |
| Script | 4 ms: enemies 1, player and bullets 1, sound 0.5, three.js 1.5 |
| Graphics chip | 11 ms, resolution scaling between 70% and 100% |
| Crowd texture | About 0.15 MB a type: 14 bones × 3 texels × 432 frames × 8 bytes **[calc]** |
| Download | 40 MB for the demo, playable after 10 |

**Test first:** 40 coats on screen from the hands' view in a real browser on a real laptop. This server has no graphics chip, so I measured nothing.

## Tools we must build

1. **Tuning panel:** every number above, live, with saved presets. First thing built.
2. **Map editor:** place blocks, doors, windows, buys. It draws loop widths and flags rooms under 13 m that claim to be loops.
3. **Animation baker:** GLB in, bone texture out, with a crowd viewer.
4. **Coat generator:** length, collar, hat, material, wear, from a seed.
5. **Gun bench:** test range that records time to kill, recoil trace and sound layers.
6. **Quest tool** and quest-running bot.
7. **Balance bots:** trainer, camper, hatch gambler, hoarder and random. Whole games without graphics, thousands a night. My two scripts are the seed for this.
8. **Clip recorder:** silent 5-second captures.

## Art and sound sources

| Need | Source | Licence |
|---|---|---|
| Hands | [PSX First Person Arms](https://drillimpact.itch.io/psx-first-person-arms-free) by Drillimpact: bare and gloved, 17 clips with grab, push, jab, knife; FBX, GLB, Blend | **CC0**, on the page. Says no AI used |
| Hands, more gun moves | [PSX Animated FPS Hands](https://mcsteeg.itch.io/psx-animated-fps-hands): pistol aim, shoot, reload, gestures | $4.99; commercial use allowed, no redistribution as your own |
| Placeholder guns | [Low Poly FPS Starter Kit](https://rgsdev.itch.io/low-poly-fps-starter-kit): rifle, sniper, pistol, knife with full moves | From $1.30; allowed by the author **in comments only**, and users must not get the files separately. A browser demo exposes files, so **prototype only** |
| Crowd moves | [Universal Animation Library](https://quaternius.itch.io/universal-animation-library): 120+ moves, 45 free, deaths included, FBX and GLB | **CC0**, on the page. Says no AI used |
| Coats, hats, station, guns | Our generators | Ours |
| Interface sounds | [Kenney Interface Sounds](https://kenney.nl/assets/interface-sounds) | CC0 according to this project's hero-strategy study; I didn't open it |
| Guns, moths, trains | Buy one gun library; record cloth and paper for moths | Not researched |
| Music | One paid composer: a station waltz that breaks up as rounds rise | By contract |

**First-person guns without an artist**
- Hands from the CC0 rig, gloved, so skin never matters. A porter's gloves fit.
- Guns are code-built from machined shapes, 6 to 10 moving parts each: slide, bolt, magazine, lever. Invented models, no real makers' names.
- Fire, sway, landing and sprint are springs, not clips. That covers most of what the player sees.
- **Reload:** the gun dips below the screen for 60% of the time, sound carries it, and it comes back with a slap on the magazine. This is Destiny's lowering trick.
- Three hand poses (pistol, long gun, lever) serve all 14 weapons.
- Cost **[judgement]**: 2 weeks for the first gun, then 1 to 2 days each. **A good gun is still the hardest art task here.** Hire an animator for 5 to 10 days if the bench clip isn't convincing.

## Co-op for 2 to 4 friends, later

- **Does solo-first sell?** Good solo shooters do (CULTIC, Nightmare of Decay). In this exact genre there is no proof. DEVOUR and Sker Ritual both ship solo and online modes together. Expect lower sales without co-op.
- **No servers needed.** Steam's current networking [sends peer connections through Valve's own network when needed](https://partner.steamgames.com/doc/features/multiplayer/networking) and works best with Steam lobbies. The page doesn't state a price. [steamworks-ffi-node](https://sourceforge.net/p/steamworks-ffi-node/code) covers both, and needs two Steam accounts to test.
- **Method:** the host's machine runs everything. Friends control their own movement and claim hits; the host confirms them. Rounds end if the host leaves, unless saved between rounds.
- **Traffic:** 40 enemies × 10 bytes × 15 a second is about 6 KB/s per friend **[calc]**.
- **Rules to add:** revival, enemies choosing a target, shared doors, [per-player crowd growth](https://jackhanke.github.io/posts/zombies), quests that wait for everyone.
- **Cost [judgement]:** 6 to 10 weeks if prepared for, a rewrite if not. **Prepare from day one:** a simulation with no graphics in it, fixed steps, player lists rather than one player, seeded chance, and every action sent as a message.
- **Order:** solo demo; if players' most common request is co-op, build it before release. Broken co-op was Sker Ritual's largest complaint, so ship it well or leave it out. No matchmaking, friends only.

## First prototype

One HTML page, grey boxes, code-made sounds, two weeks. **Plain version first; twist 1 behind a key.**

**The one question:** *in rounds 8 to 15, do you keep changing your mind about where to run and what to buy, and then start another run without being asked?* If not, stop before any art.

**Controls:** WASD move, mouse aim, left fire, right aim, Shift sprint, Space jump, R reload, E buy or board, V melee, 1 and 2 or wheel swap, F torch, Esc pause, `~` tuning panel, L lamp twist.

**Map** (metres; walls 4 high)

```
        +--------- GOODS YARD 23 x 21 ---------+
        | loop B, upgrade bench, trap: steam   |
        +---D3 1250--------------------D4 1000-+
             |                           |
  +----------+---- CONCOURSE 21 x 19 ----+----+
  | loop A, kiosk in the middle 4 x 4, SMG    |
  | hatch spot 1, perk: Lining                |
  +----D1 750--------------------D2 1000------+
       |                           |
  TICKET HALL 11 x 10         PLATFORM 32 x 9
  start, rifle on wall        express trap, hatch spot 2,
  2 windows                   perk: Quick Change, 3 windows
```

- D1 opens from the ticket hall. D2 opens the platform; D3 and D4 both reach the yard, D4 by way of a 2.5 m wide stair from the platform. Concourse, platform and yard then form one large ring.
- Windows: ticket hall 2, concourse 3, platform 3, yard 3. A room's windows wake when its door opens.
- Each window has 5 boards; an enemy pulls one off every 1.2 s.

**Weapons**

| Gun | Damage | Shots/s | Magazine, reserve | Reload | Where |
|---|---|---|---|---|---|
| Pistol | 35 | 4.5 | 10, 80 | 1.6 s | Start |
| SMG | 42 | 11 | 30, 180 | 2.1 s | Wall, 1,200 |
| Rifle | 70 | 8.5 | 30, 180 | 2.3 s | Wall, 1,800 |
| Shotgun | 8 × 45 | 1.6 | 7, 42 | 0.45 s a shell | Hatch |
| Heavy | 75 | 11 | 80, 240 | 4.2 s | Hatch |
| Special: steam lance, passes through all | 900 | 1.4 | 12, 36 | 2.6 s | Hatch |

Head hits ×2. Melee 150, 0.7 s. Pistol falls out of the hatch pool once replaced; until the pool is larger, spread its 10% over the light guns.

**Enemies:** Overcoat; Mackintosh from round 6, 15% of the crowd, aims 2.5 m ahead; loose swarm in rounds 6 and 12, 30 fliers of 40 health at 5.2 m/s. Boxes with hats are enough, but the walk, lunge (0.45 s warning, 1.4 m reach) and fall must be there.

**Rounds, points, prices, hatch, upgrades:** the tables above. Perks: Padded Lining 2,500, Quick Change 2,000, Through Ticket 3,000 in the yard. Express: 1,000 rising by 250, 6 s warning bell, kills everything on the track, 45 s between uses.

**Twist key:** 8 lamps, shoot out or relight for 100. A lit lamp within 15 m of an enemy pulls it with 40% of the player's pull; standing in light yourself doubles yours.

**Record for each run:** round, minutes, purchases in order, points unspent, touches by room, cause of death, restarts.

**Judge it:** 5 plain runs and 5 with lamps. Then answer: did a door ever feel like a mistake? Did you know what hit you? Would you play the plain version tomorrow?

## Full build plan

| Stage | Adds | Parallel sessions |
|---|---|---|
| 0. Prototype, 2 weeks | Above. **Gate: the owner restarts by choice** | One session |
| 1. Risk tests, 2 weeks | Electron with overlay on a Deck; 40 baked coats on a laptop; one finished gun; click-to-flash filmed | 3: packaging, crowd, gun |
| 2. Look test, 2 weeks | One finished room, 5-second clip shown to ten people. **Gate: they want to know more** | 2: station pieces, coats |
| 3. Demo, 6 weeks | Terminus to round 10, 7 guns, 4 enemies, 5 perks, 2 traps, settings, sound | 4: map, guns, enemies, sound and interface |
| 4. Store page and demo out | Measure wishlists and co-op requests. **Gate: co-op yes or no** | |
| 5. Full Terminus, 8 weeks | Remaining guns and enemies, specials, quest, boss, secrets | 4: quest, boss, content, bots |
| 6. Second map and modes, 5 weeks | Sleeper Train, daily seed, story night | 3 |
| 7. Co-op, 6 to 10 weeks if chosen | See above | 1 on networking, 1 on rules |
| 8. Polish, 5 weeks | Performance, balance, gamepad, languages | 3 |

About 30 weeks without co-op **[calc]**, 36 to 40 with it.

## Scope

**In 3 months:** the prototype, the risk and look tests, and the demo of one map to round 10. **Not the full game.** Selling something by month 3 would mean early access with one map, and Killing Floor 3 shows what thin launches cost.

**Cut first, in order:** Sleeper Train, third trap, Trunk enemy, second buildable special, story night, weapons beyond 10.
**Never cut:** gun feel, loops, one finished main quest, settings, frame rate.

**Code can't make well:** hand animation for reloads, gunshots, music, a convincing voice for the station announcer. Use text and chimes unless a voice actor is hired.

## Risks

| Risk | Why | What to do |
|---|---|---|
| Fans want co-op | See the averages above | Gate at stage 4; code prepared from day one |
| Fans already have a giant free supply | The original series and its custom maps | Sell the world and the lamp twist, not "like zombies" |
| Repetition | 94 counts against Sker Ritual | Predicting enemies, lamps, timetable; bots to spot solved play |
| Guns feel weak | The largest unknown for code-made art | Gun bench before content; hire an animator |
| Coats look silly | Unproven setting | Clip test at stage 2, fallback ready |
| Electron on Steam | Overlay support is experimental | Test at stage 1 |
| Input delay in browser | No published figure found | Film it in week 1 |
| Too close to Call of Duty | Rounds, doors and boxes are genre rules, but looks and names are not | Own names, effects, hatch, map; no legal advice taken |

**Chance of failure:** most small games sell little. I'd guess 1 in 6 to pass 1,000 reviews if stages 0 to 2 pass, and far lower without those gates **[judgement]**.

**AI content and Valve's rules**
- Steam's [content survey](https://partner.steamgames.com/doc/gettingstarted/contentsurvey) asks about "any kind of content (art/code/sound/etc) created with the help of AI tools during development", and separately about content made while the game runs, which needs guardrails described.
- [PC Gamer reports](https://www.pcgamer.com/software/ai/steam-updates-ai-disclosure-form-to-specify-that-its-focused-on-ai-generated-content-that-is-consumed-by-players-not-efficiency-tools-used-behind-the-scenes/) that the form now focuses on what players consume, not behind-the-scenes tools; I saw only the headline. The page itself still lists code, so **disclose the AI-written code**. Check the live form before submitting.
- **Effect on sales in this genre:** unknown. Ray Ray Zombies says all its audio and visuals are AI-made and stands at 96%, but of 55 reviews. The packs above state that they use none, so "no AI images or sound" is a claim we could honestly make.

## Attack on the plan

**Would a fan pick it over the top three they own?**
- **For an evening with friends: no.** The original series, Killing Floor 2 and Sker Ritual all do that today.
- **Alone, for 40 minutes, from a link: possibly.** This is the only opening I can defend. Back 4 Blood's reversal and the solo hits show the audience exists; nothing shows its size.
- **The base plan alone is competent, not compelling.** Deadshift had most of the list and has 4 reviews. The setting, the express and the lamp twist must earn the click.
- **Two maps against Sker Ritual's six** means $9.99, not $19.99.

**Changed after the attack:** price halved from the genre's $19.99; second map made small and first to be cut; co-op moved from "later" to a decision before release; the main quest made visible; a sink added for spare points; loop rooms sized from the test.

## Weakest evidence

1. That anyone wants moths in coats: no test, one clone search.
2. That a solo-only version of this exact genre sells: no example found.
3. Feel numbers: talks gave principles, not figures.
4. Review themes come from an automatic summary; I read no raw Steam reviews.
5. Quest and map costs are my guesses.
6. Some round figures come from a forum post claiming to quote the game's code.
