# Outpost defense: first-person shooter, towers and vehicles

## In the owner's words

The idea, 24 December 2026: a first-person shooter "where you can upgrade your own gun to shoot things, or construct towers of different types to repel different things, and you have a vehicle to drive around the map to get to spots to defend". Later: "multiple vehicles, and we can mount turrets on them as well. Maybe a helicopter, controlled like gta sa, a motorbike, an armored truck, and a sporty car. We can spend money to unlock them, and position them as turrets. We can buy vehicles at anytime, so sometimes maybe you'd get a cheap bike just to get yourself to another area. The driving should be fun, physics based".

After his first drive (reported, not quoted): more grip and a crime-sandbox arcade feel over full physics; a mouse-driven menu instead of many shortcuts; Esc is not a game key; softer, better sound; solid genre basics before any unusual idea.

## Verdict: go to the next stage, not yet to a full build

**For**
- **I found nobody who ships this mix well.** The literal match, DOTFI, is a $1.99 game with [58% of 46 reviews][dotfi]. The biggest relative, Outpost: Infinity Siege, has [71% of 2,616 reviews at $24.99][outpost]. Its review summary praises the [mix, the base building and the defence, and blames grind, bugs and weak AI][outpost-vapor]. Those are failures of execution.
- **The prototype already has the hard part**: four vehicles that drive, rules kept apart from drawing, and bots.
- **The worst problem in it is measured and looks fixable** (next section).

**The strongest reason not to make it:** the central promise, being needed in two places, is something players of the nearest comparable game mostly asked *not* to get. When The Riftbreaker's makers floated attacks on outposts while you are away, about 6 of 11 people in one thread were against it and 2 more had conditions. One warned of "[more of a chore than a fun and dynamic mechanic][rb-against]". A maker had to promise it wouldn't become a [nagging-phone-call joke][rb-against]. On top of that, it needs good shooting, good building and four good vehicles from one developer. A weak one drags down the others.

**Stop if**, after stage 1 below, the owner still calls a double attack stressful rather than exciting, or doesn't drive for fun in free drive.

**Is it already made?** Not in this form, as far as 80 web calls can show. Search misses games. See *Already out there*.

### How to read this file
- Links are pages read on 24 December 2026, many as stored copies up to two months old. Links in *Reused from our earlier studies* were read by those sessions, not reopened.
- **[sim]** I ran the prototype's own rules without graphics. **[calc]** arithmetic. **[J]** my judgment. **[memory]** not checked. Every number in the plan is [J] unless marked.

### Gaps in the evidence
- **DOTFI's individual reviews could not be read.** Its store page showed none. I got nine excerpts and a summary from [an aggregator][dotfi-brain].
- **Criterion's vehicle feel talk is behind a paywall**; I read [the abstract][criterion]. No source gave real camera, jump or air-control numbers.
- The Very Very Valet car talk was read as [an AI-written summary][valet], not at the source.
- Deep Rock Galactic, Far Cry and Iron Brigade pages said little about the questions here. Just Cause has one short article. Double Fine's own page had no design notes.
- **Sonniss's licence itself wasn't opened**, only articles about it. OpenGameArt's sound pages block automated reading.
- **Not collected**: team sizes, build times and sales for most games here, and a comparison of store images.
- Player samples are small: three Riftbreaker threads, 32 Gas Guzzlers reviews, one short Battlefield thread.
- No outside person has played the prototype.

## What the prototype does today [sim]

Read and run from branch `proto/outpost-defense` at `ba6a850`. One outpost attacked with the game's own wave mix, no player there, 3 to 5 runs each, medians. No hunters or boss.

| Standing defence | Cost | Wave 3, mixed | Wave 8, mixed |
|---|---|---|---|
| Nothing | 0 | falls 41 s after the wave starts | falls at 36 s |
| 2 repeaters | 200 | holds with 12% left | falls at 94 s |
| Repeater and cannon | 320 | holds, untouched | holds, 81% left |
| 2 repeaters, cannon, tar | 540 | untouched | untouched |

**1. Defence is a cliff.** An outpost is either dead in seconds or safe for the whole match. In a swarm or armor attack, nothing touches the core for 34 s, then it is gone 13 to 22 s later. Neither case asks you to come back.

**2. From about wave 4 nobody needs you.** The strong set at all four outposts costs 2,160. A player who holds everything has earned about 2,126 before wave 4 and 7,700 before wave 10, spending ignored [calc]. The dilemma the game is about is gone by the middle of the match.

**3. Bigger numbers don't fix it.** I tried a core three times as strong and two or three times the enemies. The cliff only moved: with triple enemies at wave 8, an outpost worth 540 went from first hit to lost in 18 s.

**4. An overrun clock fixes the bottom of the cliff, not the top.** I replaced core health with the clock described below, and sent each attack in three pulses.

| Spent | Normal enemies, wave 8 | Triple enemies, wave 8 |
|---|---|---|
| 0 | lost at 94 s | lost at 93 s |
| 200 | lost at 172 s | lost at 95 s |
| 320 | holds | lost at 95 s |
| 540 | untouched | holds, clock reaches 43 of 60 s |

From the first attacker at the core, you now always have at least 60 s, whatever the crowd size. A light defence often adds one or two minutes. But a 540 set still solves an outpost unless late waves are about three times bigger. So the clock needs two partners: bigger late waves, and an attacker that towers can't reach.

**5. The map is too small for vehicles to matter.** Neighbours are 307 to 418 m apart by road. A sprint takes about 36 s and the car about 14 s [calc]. With 25 s of warning and 34 s of approach, you can jog.

**6. The vehicles travel too alike.** On the 1.4 km loop the car takes 57 s, the bike 65 s and the truck 67 s (prototype notes). The truck carries three turrets and loses two seconds to the bike.

**7. A parked vehicle already works as a defence.** One bike with a repeater (160) held a wave 3 swarm alone. A truck with two repeaters and a cannon (770) held every attack tried up to wave 8, once with 28% left. The helicopter with two repeaters (900) lost to armor at waves 3 and 8. That is a good result: it can't replace the truck.

**8. The sound is all synthesised.** Every engine is three oscillators, every shot is filtered noise, and one filter cuts everything above 2.6 kHz. Turning it down won't make it good. It needs recordings.

## What changed from the old design, and why

| Old, untested | New | Finding |
|---|---|---|
| Core with 1,000 health; attackers add up their damage | **Overrun clock**: 60 s for any size of attack, stopped while you stand there | Cliff, and the clock test [sim] |
| A lost core stays lost | **Goes dark**, can be retaken in the next wave | Riftbreaker players' fear of chores; Far Cry 3's cleared areas [became "too safe"][fc4], so the next game made them come under attack again |
| A good mix holds alone for 40 s | Undefended about 94 s, light 2 to 3 minutes until late waves, sound defence survives with damage | [sim] |
| Towers can solve an outpost for good | One attacker per double attack outranges towers and needs a person; late waves about three times bigger | Nobody needed after wave 4 [sim] |
| Both attacks start together | Second starts 30 s later; both come in pulses with gaps | Riftbreaker: distant attacks can feel like [a chore][rb-against] |
| 25 s warning | 40 s, plus dust columns you can see from anywhere | An "attack imminent" warning was [the condition a supporter gave][rb-for] |
| 700 m map, outposts 300 to 400 m apart | 1,200 m map, about 600 m apart | Jogging is fast enough today [calc] |
| Truck almost as fast as the bike | Clear travel gaps, below | Prototype notes |
| Helicopter limited by price and fragility | Must land to save an outpost; can't carry anti-armor turrets | [Battlefield players][bf]: flying low and refilling countermeasures beat anti-air |
| "Physics based" as real simulation | Real suspension, with steering and grip helped on top | [Criterion's abstract][criterion], [Griesemer][halo], the owner's first drive |
| Many shortcuts | Drive, shoot, `F`, `Tab` menu | The owner |
| Synthesised sound | Recorded, layered sound | The owner; code; [Mad Max audio lead][mm-audio] |
| One match | 20 contracts on 5 maps, plus endless | Price comparison below |
| No setting | Rally support crew in a high desert | *Setting and look* |

Kept: four outposts, one pot, four vehicles, four tower roles, five enemy roles, you start each wave, free drive.

## Settled questions

### 1. Being in two places

**What others do**
- **They Are Billions** makes every mistake final: "[you only have one opportunity][tab]". It sold over 750,000. A single leak [starts a chain reaction][tab-essay]. That suits a game you can pause and see whole. It is wrong for one person on the ground.
- **The Riftbreaker** did not fight in two places as of January 2024 (not checked since): a second attack ["will wait forever until you visit"][rb-against]. In another thread, players complained that this makes [outposts too safe][rb-for]: about 4 of 10 wanted attacks, 3 were against or cautious. One who disliked it "[wouldn't want to have to criss cross all over][rb-for]".
- When players do keep several bases, they lean on **light defences that buy travel time**: small bases "[give enough time to portal to help defend][rb-expand]". One player without that lost both: "[I can't be everywhere at once][rb-expand]" (spelling fixed).
- **Sanctum 2** has a map with two cores. One player [gave up on it for months; another finished it alone on the first try][s2-lab] with nearly even health at both cores, by jumping between them. Fast travel and a plan made the difference.
- **Orcs Must Die! 3 and Sanctum 2** solo complaints about lanes were found in our first quick check, not reread.

**Rules for us [J]**
1. **Warn early and in the world.** The next wave is always known. Attack columns raise dust you can see across the map.
2. **Every attack has a readable clock.** The compass shows seconds until overrun for each outpost, not a health bar.
3. **Stagger.** Attack B starts 30 s after A, and each attack comes in two or three pulses about 20 s apart. A gap is your moment to leave.
4. **You can always make it if you leave in time.** Undefended: 40 s warning, 34 s approach, 60 s clock, so 134 s. The car needs about 25 s for a leg [calc].
5. **Defences buy time or save repairs. They don't make you unnecessary.** From wave 4, one side of each double attack brings a siege gun that fires from beyond tower range.
6. **Losing hurts, but isn't final.** A dark outpost pays nothing and its towers switch off. Clear it in the next wave to restart it. All four dark ends the match.
7. **Never a third job.** Three-way attacks only in the last two waves, with one of the three light.

The overrun clock in detail: it runs when attackers are at the core and you aren't within 35 m on the ground. One attacker runs it at half speed, five or more at full speed, never faster. Standing there stops it. Clearing the area winds it back at double speed. Flyers go for towers and don't run it. This cuts the link between crowd size and time to lose, which is what makes the cliff.

### 2. Arcade driving

**What makers say**
- "[Great handling comes from a solid physical simulation with a whole lot of goodness on top][criterion]", meaning camera and handling assists (Matthew Harris, Criterion).
- Halo's Warthog became easier and *felt faster* when its [turning was tied to its speed][halo] (Jaime Griesemer).
- Three Fields runs a full simulation, then cheats: a real drift is like "[an instantaneous full pitstop][3f]", so they swap engine and tyre values to keep speed. Boost is "[a rocket to the back of the vehicle][3f]", with gearing adjusted so it still feels like a car. Traffic is something to avoid; wrecks stay on the road.
- Mad Max sold weight: "[Not pretend weight][mm]". Time slows for aimed shots from the car.
- Just Cause 3 has [a racing-style engine underneath][jc3], but wants a car to be "an awesome bullet".
- Helldivers 2 went for comedy, tracking "[laughter-per-minute][hd2]". The wiki calls its car's handling [poor][frv]. Good for four friends, wrong for a solo driver in a hurry [J].
- Open source: [ArcadeCarPhysics][acp] (MIT) lists a speed curve instead of engine settings, stabiliser bars, downforce, Ackermann steering and stabilising in the air. It gives no numbers.

**What we keep.** The prototype already has raycast suspension, its own tyre curve, speed-limited steering, turn help, handbrake drift, air levelling and self-recovery. That matches the makers' accounts. Don't rewrite it.

**What to improve next [J]**

| Part | Now | Next |
|---|---|---|
| Drift | Slides 38°, straight in about 0.7 s | Lose at most 10% speed in a one-second slide |
| Camera | View widens from 62° to about 83° at top speed, more on boost | Keep. Add slider, look into the turn, lag under 0.15 s, no roll option |
| Speed cues | Grass, posts, dust | Verge objects within 5 to 20 m, wind and tyre sound rising with speed |
| Crashes | Damage and shake | Glance off below 30° impact, keep 80% of speed. Only head-on hits hurt |
| Jumps | 13 ramps, levels itself | Landings never spin the car; a landing thump you feel; every jump is also a shortcut |
| Mistakes | Self-recovers when flipped | Recovery in under 1.5 s, facing the road |
| First person in the car | None | Skip. Narrow windscreens made it [impractical in Mad Max][mm] |

Our pod racer study found evidence that [a wider view raises perceived speed][fov-study], while blur does little.

**What each vehicle must be best at**

| Vehicle | Best at | Target for a 600 m leg | Pays with |
|---|---|---|---|
| **Bike** (60) | Cheapest way across; trails and jumps nobody else can take | 28 s by road, 22 s by trail | Hard crash throws you; one light turret |
| **Car** (200) | Fastest on asphalt; chasing hunters | 24 s by road, 34 s off it | Weak off road; one light turret |
| **Truck** (350) | Holding a place; ramming; the only one with heavy turrets | 36 s, road or not | Slow; late if you guess wrong |
| **Helicopter** (700) | Seeing the whole field; killing flyers; reaching a place with no road | 19 s | See below |

**Keeping the helicopter honest.** Battlefield players say pilots escape by [diving low while countermeasures recharge][bf]. So, by rule and not only by numbers:
- It can't stop an overrun clock. **You must land and stand there.**
- Light mounts only, so siege guns and brutes survive it. The test above already shows this working.
- Flyers and one flak-carrying enemy prefer it. No countermeasures, ever.
- Landing takes 3 s of being a target. Defended outposts are easy to land at, attacked ones aren't.
- Check with a helicopter-only bot. It must lose more often than a mixed one.

### 3. Vehicles as defences

- **Closest precedent: Section 8 (2009) and Section 8: Prejudice (2011).** You call [vehicles and turrets down anywhere][s8-int]. In the second game they are paid for with [one currency, Requisition Points][s8p], and include a tank, a bike, a mech and three kinds of turret. It was a multiplayer shooter without racing-grade driving, and I found no vehicle that carries your bought turrets.
- **Helldivers 2's armed car** is called in every [480 s, takes 10.5 s to arrive][frv], and is described as "transport first rather than an assault platform". According to a summary of that page, enemies [stopped attacking empty ones][frv] after a patch. Lesson: a parked vehicle that is shot to pieces while you're away feels unfair.
- **In our own rules it works** [sim]: parked vehicles hold early waves, and the truck holds late ones.

**Decisions [J]**
- A parked armed vehicle counts as a defence and can leave at any time. That is what its extra price buys: a truck with three turrets costs 770, against 420 for the same turrets on the ground.
- Enemies attack it only when it blocks them or shoots them. At zero health it becomes a **wreck you can tow or repair for half price**, not an instant explosion.
- Bikes are throwaway: 60, arrive in 2 s, sell for half. Abandoned empty bikes sell themselves after two waves, so the map doesn't fill up.
- Limit: 8 owned vehicles in a match. The prototype allows 14.
- Real choice to test: *truck here now, or two towers here for good?*

### 4. One pot of money

Evidence is thin: Section 8 shares one currency, and Iron Brigade's scrap pays to [repair, upgrade and call in more turrets][ib]. GameSpot still disliked "[the chore of collecting scrap][ib]". So money must arrive by itself, as it does now.

Our tower defense study found the main danger: in Sanctum 2, players put themselves at 60 to 90% of all damage and the towers felt pointless. The prototype has the opposite fault. Fully upgraded rapid fire costs 760 and gives about 175 damage a second. For 700, seven repeaters give about 336 and work while you are away [calc].

**How each path stays alive: give each a job, not a share of damage**

| Path | Only it can | It can't |
|---|---|---|
| **Gun** | Kill siege guns quickly; break armor so towers hurt it; follows you everywhere | Be in two places |
| **Towers** | Work while you're away, cheapest damage per coin | Move; reach siege guns |
| **Vehicles** | Bring you in time; move a defence; kill hunters | Match towers on price |

- The three gun tracks become choices of behaviour. Piercing *cracks* armor for everyone.
- Each repeat of the same tower at one outpost costs 15% more. Our earlier study found players themselves proposing rising prices instead of caps.
- Income 60% from kills, 40% from lit outposts, so losing one hurts without a spiral.
- A bot per path, plus a mixed one. Pass: every path wins 40 to 70% on Normal, and mixed wins most.
- The current bots teleport and never lose, so they can't judge this yet.

### 5. The whole game

**What buyers compare it with**

| Game | Price | Content | Reviews |
|---|---|---|---|
| [Artificial Extinction 2][ae2] (June 2026) | $19.99 | 8 turret types, first person plus command view | 78% of 123 |
| [Outpost: Infinity Siege][outpost] (2024) | $24.99 | Mobile base, loot, co-op | 71% of 2,616, but 45% of the latest 33 |
| [The Riftbreaker][rb] (2021) | $29.99 | Bases across a planet, co-op up to 4 | 90% of 9,623 |
| [Earth Defense Force 6][edf] | $59.99 | 147 missions, about 35 h, 4 classes, vehicles | PC Gamer 82 |
| [Gas Guzzlers Extreme][gg-cb] (2013) | $24.99 | Career, arenas, many weapons | [8.6 out of 10 from 158 player ratings][gg-user] |
| [DOTFI][dotfi] (2020) | $1.99 | 7 turrets, 7 enemies, 7 vehicle skills | 58% of 46 |

**Too little:** Taur's 5 to 7 hours at $25 was called poor value, and Orcs Must Die! Deathtrap was criticised for few maps and no endless mode (both in our tower defense study). **Too much padding:** grind is the heaviest complaint about [Outpost: Infinity Siege][outpost-vapor]. EDF 6 was marked for "[egregious recycling of assets][edf]" and still scored 82. So: reuse maps openly, never sell hours through farming.

**Target: $19.99, 10 to 12 hours for the campaign, endless after.** Full contents under *Base game plan*.

**Co-op.** It would sell. VG Insights estimates that a typical co-op game sells [about 40,000 copies against 5,000][vgi] for a single-player one. These are one firm's estimates from 2024, and the page's own numbers don't quite agree. The cost is real: vehicles, crowds and towers must match on every machine, all balance is done twice, and public play needs a server. The separate `proto/four-bases` branch already passes state between browser pages 15 to 20 times a second, but its notes say real people never tested it. **Decision: solo for 1.0. Keep it possible (see *Foundations*). After the demo, decide on two-player co-op by invitation, no matchmaking. Allow 3 to 4 extra months [J].**

### 6. Setting and look

| Setting | Evidence for | Against |
|---|---|---|
| **A. Rally support crew in a high desert** (chosen) | Long desert rallies bring exactly our set: bikes, cars, support trucks and a helicopter [memory]. Outposts become fuel and radio stations, and a reason to race exists. No game in this study uses it | Needs strong terrain. Avoid real race names and sponsors |
| **B. 1950s pulp field defence** | Iron Brigade's look came from [1940s and 50s men's magazines][ib-df], and it scored [82][ib] | That game owns the idea. Needs character art |
| **C. Fuel wasteland** | Mad Max and Gas Guzzlers show car combat fits | Worn out, and we'd be the cheap version |

Avoid clean sci-fi arenas: DOTFI, Outpost and Artificial Extinction 2 are all there. Fantasy, zombies and plain pastel were already marked worn out in our tower defense study.

**The story in two lines.** A thousand-kilometre rally crosses an old mining plateau. The automatic mining machines wake up and head for its fuel stations. You run the support crew.

**Enemies are machines**: loaders, drills, haulers, survey drones. Rigid parts moved by code, no skinned characters, no voices, and they burst into pieces.

**The look: "roadbook".**
- Ground in broad printed bands: ochre, bone, rust, with faint contour lines like a map.
- Vehicles in bold enamel racing paint with big numbers and stripes, collecting dust as you drive.
- Low sun, long shadows, **dust as the main effect**. A plume shows where each attack is, which also solves the warning.
- Enemies in one colour that nothing else uses: hazard magenta on black.
- The menu is a paper route book with stamps.

It comes from a terrain shader, decals and particles, so code can reach it.

### 7. Sound

**How the good ones do it**
- **Engines are crossfaded recordings.** Audiokinetic advises recordings [1,000 to 1,500 rpm apart, at least four seconds long, separate for gas on and gas off, stretched by no more than about 3 semitones][ak]. Two or three over the whole range is too few.
- **Mad Max** used [acceleration and deceleration sweeps][mm-audio] instead of loops, with layers for skids, rolling per surface, rattles, wind, intake and backfire.
- **Against tiredness**, and most useful for us: Mad Max [turned the engine down over time][mm-audio] and raised tyres, wind and ambience. Lifting off the gas brought the engine back.
- **A gun is four layers**: [body, mechanics, tail, and punch with sub][splice]. Several variants of each, random pitch and volume, tiny delays so peaks don't stack. Other people's guns use only a near and a far version.

**What to use**

| Need | Source | Licence |
|---|---|---|
| Car and truck | [Car Engines Sound Pack Vol. 1][cars-snd], $25: 294 sounds, 14 vehicles including a diesel and an off-roader, 70 seamless loops from idle to very high | Royalty-free, unlimited commercial projects. No resale as sounds. No AI training; AI-assisted projects are allowed |
| More engines | [Realistic Vehicle Engines Bundle][cars-snd], $39, five further packs. **Check it has a bike and a helicopter** | Check each pack |
| Bike, brakes, weapons, impacts, desert | [Sonniss GDC 2026][sonniss], free, 347+ files. Includes [Kawasaki and Honda motorbikes][sonniss-bpb]. Earlier years are larger | "[No attribution is required][sonniss]", unlimited projects, as quoted by a news site. **Read the licence in the download first**, especially on AI |
| Helicopter | Not found with a checked licence. Look in earlier Sonniss years | Open |
| Music | Commissioned or licensed | Budget |

**Our mix, in order of volume [J]:** your gun, impacts near you, tyres and wind, the engine, distant fights, menu. Sound on by default at half volume. Never repeat the same shot sample twice in a row. Alarms are a radio chirp, not a siren.

**Build a sound test page first**: one rev slider, a gas switch, four vehicles, three guns, old against new. The owner picks by ear before anything goes into the game.

## What the genre is

- **By the minute**: read the clock, drive, clear, fix or buy one thing, look at the horizon.
- **By the match**: 10 waves, 25 to 30 minutes. Untimed planning between waves.
- **Across the game**: new contracts, tools and maps, then harder rules on maps you know.
- **What the liked ones share [J]**: a plan of yours tested in public, trouble you saw coming, and quick recovery.

### Must-haves

| Must-have | Evidence |
|---|---|
| Fair solo play | A co-op map played alone is "[tricky. It's a coop game][s2-lab]"; same complaint in our tower defense study |
| Warnings and a full map view | Iron Brigade was marked down for a [wonky enemy indicator and no full map][ib] |
| Automatic money | [Collecting scrap was a chore][ib] |
| Reliable enemies and turrets | [Flawed AI and pathfinding][outpost-vapor] is the second heaviest complaint about Outpost |
| No farming | [Tedious grind][outpost-vapor] is the first |
| Good frame rate, no crashes | [DOTFI excerpts][dotfi-brain] and [Outpost][outpost-vapor] |
| Readable menus | DOTFI's "[bad UI][dotfi-brain]"; the owner's first test |
| Car guns that hit hard | Gas Guzzlers' combat called "[simplistic and feeble][gg-user]" by one unhappy player |
| Endless mode | Missed when removed from Orcs Must Die! (earlier study) |
| Rebindable keys, gamepad, view and shake sliders | Top complaint in our racing study when missing |

### Praise and complaints

About 100 posts and reviews read or excerpted here, across games. Too few and too mixed for ten honest rows each.

| Praise | Rough count |
|---|---|
| Weapon and car variety (Gas Guzzlers) | 8 of 32 |
| Driving feel (Gas Guzzlers) | 8 of 32 |
| Amount to do (Gas Guzzlers) | 6 of 32 |
| Light outposts that hold on their own (Riftbreaker) | 5 of 11 |
| The mix itself (Outpost, DOTFI) | Top item in a review summary |

| Complaint | Rough count |
|---|---|
| Remote attacks would be a chore (Riftbreaker) | 6 of 11 |
| Outposts are too safe (Riftbreaker, another thread) | 4 of 10 |
| Heavy or simple handling (Gas Guzzlers) | 3 to 4 of 32 |
| Weak guns (Gas Guzzlers) | 3 of 32 |
| Grind, AI, performance (Outpost) | Heaviest items in a review summary |

The first two complaints look opposite, and both are right. Danger is wanted. Errands aren't.

### Why the weak ones were weak, and what hits changed

- **DOTFI**: excerpts name bugs, a bad interface, frame drops and being sent back to a boss after dying. The mix itself was liked.
- **Outpost: Infinity Siege**: critics averaged [55][outpost-mc]. One wrote that a good concept is "[drowned in a flood of poor game design choices][outpost-mc]", another blamed loot-run and random-run elements. It added three genres to the mix. We add none.
- **Iron Brigade** kept waves and turrets and [put you inside a walking gun platform][ib]. **The Riftbreaker** kept base building and gave you a mech. **Section 8** kept team shooting and let you buy the battlefield. Each changed one thing. We already change two (vehicles, several bases), so everything else stays conventional.

## Already out there

| Game | Shooting | Building | Vehicles | Several places | Verdict |
|---|---|---|---|---|---|
| [Outpost: Infinity Siege][outpost] | First person | Yes | One moving base | None listed | **Closest rival with an audience** |
| [DOTFI][dotfi] | First and third | 7 turrets | One per player, armed | Not stated | **Closest formula**, poorly made |
| [Section 8: Prejudice][s8p] | First person | Bought turrets | Tank, bike, mech | Points | Closest economy; 2011 |
| [Artificial Extinction 2][ae2] | First person | 8 turrets | None listed | One base | Out in the last 12 months |
| [Defend With Guns][dwg] | First person, 1 to 8 players | Towers, traps, fort | A gunship only | One fort | Out 21 December 2026, $2.99, 3 reviews |
| [The Riftbreaker][rb] | Top-down | Deep | Mech | Yes, one at a time | Best at building |
| [Tank Tower Defense][ttd] | Seems top-down | Turrets | None listed | Not stated | July 2026, $0.99, no reviews |
| MALMORT | First person | Traps and turrets | None known | No | Demo out, due early 2027 (earlier study) |

Deep Rock Galactic, Helldivers 2 and EDF own the friends-against-swarms market. We don't fight there alone.

## Base game plan

**No twist. Working title: Service Park** (name not checked).

**Goal.** Keep the rally's stations alive across five regions so the race reaches the coast.

**A match**
1. The route book shows the map, next three waves and your money. No timer.
2. Buy, place, park. Press Start.
3. 40 s of warning. Dust on the horizon.
4. Fight, drive, choose. Buying a vehicle works at any moment.
5. Report: what each path did, seconds left on every clock, best jump.
6. Wave 10: a boss as tall as a crane walks between outposts, visible from everywhere.

**Content**

| | Next test build | Demo | Full game |
|---|---|---|---|
| Maps | 1, enlarged | 1 | 5 |
| Contracts | 1 | 3 | 20: same map, other stations, routes, weather or rules |
| Vehicles | 4 | 4 | 8: two of each kind, different in handling |
| Towers | 4 | 5 | 10, two exclusive upgrades each |
| Guns | 1 | 2 | 5: rifle, shotgun, marksman, launcher, welder for repairs |
| Enemies | 5 and siege gun | 8 | 14 |
| Bosses | 1 | 1 | 5 |
| Modes | Match, free drive | Same | Campaign, endless, free drive, time trials, weekly map |

- **Between contracts**: each one unlocks a new vehicle, tower, gun or upgrade branch. No stat farming, no second currency. Take 6 towers, 2 guns and 4 vehicles to a contract. Paint and stripes for medals.
- **Rewards**: something to buy every 1 to 2 minutes, a new tool every contract.
- **Time trials** cost little, because maps and vehicles exist, and give good driving its own home.
- **Ending**: all five regions' machines arrive at the last station on one long night. The rally passes through and out. Endless opens.

**First 10 minutes**
- 0:00 Already on a bike on a dirt road. A radio asks for help at a station. One jump on the way.
- 1:00 Six loaders. Shoot them. First coins.
- 2:30 First repeater. It handles the next group without you.
- 4:00 Dust in the distance: a second station. Your first bought vehicle, a car.
- 6:00 Two attacks, 30 s apart. You reach both.
- 8:00 A siege gun hits a station your towers can't defend. Drive.
- 10:00 First win. The truck unlocks.

**Would a fan choose it over three games they own?** Over The Riftbreaker for building: no. Over Deep Rock Galactic with friends: no. Over Mad Max for driving and fighting: no. **For one evening of racing between fights you planned yourself: maybe, and none of the three offers that.** The answer depends on driving and on the clock feeling fair, and only playing can show it.

## Systems and algorithms

| Hard part | Approach |
|---|---|
| Cars | Keep our own tyres and suspension on Rapier bodies, fixed 60 steps with 2 substeps, drawn smoothly in between |
| Drift that keeps speed | Swap tyre and engine values while sliding, as [Three Fields][3f] does |
| Many attackers | One flow field per outpost on a 2.5 m grid, plus keep-apart forces. Replaces fixed waypoints, so machines go round walls, wrecks and closed gates ([Red Blob][redblob], earlier study) |
| Wave and warning | A plan as data: outpost, route, pulse times, mix. The forecast, dust and simulator all read it |
| Distant fights | Same rules everywhere, never faked. The clock is only fair if the fight is real. Draw far ones cheaply |
| Towers | Check line of sight five times a second in turns. Today they shoot through hills |
| Vehicle parked as defence | Freeze its body, as now. Wake it when hit or touched |

## three.js pipeline

- **Renderer**: WebGL, as now. Our racing study found a test where WebGPU was slower with many meshes.
- **Evidence**: that study found no paid 3D three.js racer. The tower defense study confirmed one three.js action game packaged for Steam. This stays the main technical doubt.
- **Terrain**: 1,200 m at 2.5 m cells is 231,000 points [calc]. Split it into 100 m chunks with three detail levels.
- **Budget at 60 frames a second on a mid-range laptop, to be measured**: 250 draw calls, 1 million triangles, 250 enemies, 12 vehicles, 4 ms for rules. The prototype used 71 draw calls, 205,000 triangles and 0.2 ms with 60 enemies.
- **Measure on the owner's machine first.** Nobody has a frame rate from a real graphics chip.
- **Audio**: Web Audio, decoded buffers, 32 voices. Engine layers follow revs and gas.
- **Saving**: browser storage in the demo, a file on desktop, between waves.
- **Steam**: Electron with steamworks.js. Test the overlay and the Esc key early: on desktop Esc can open a pause menu, but nothing may depend on it.

## Foundations: keep, change, throw away

**Keep**: vehicle physics; rules without drawing; event list from rules to screen and sound; tables for vehicles, towers and enemies; the seeded random numbers; tuning panel; mouse menu; free drive.

**Change before it grows**
1. **Split the single 1,036-line file** into modules. Several sessions can't edit one file.
2. **Map as a data file.** Today the map is code. Four outposts, their routes and the boss's walk are fixed inside the rules.
3. **`players` as a list, inputs passed in.** Today there is one global player. Cheap now, painful later, and it keeps co-op possible.
4. **Overrun clock** in place of core health.
5. **Flow fields** in place of waypoints.
6. **Wave plans as data.**
7. **Bots that travel** along the road graph at each vehicle's measured speed. They teleport today.
8. **One shared vehicle module** for this and `four-bases`, which copied it and will drift apart. Ask the owner first.

**Throw away**: all synthesised engine and gun sounds; the 2.6 kHz filter; instant explosions of parked vehicles.

## Tools to build

| Tool | Does | When |
|---|---|---|
| **Sound bench** | Compare sounds by ear, outside the game | Now |
| **Match simulator** | Runs hundreds of matches per setting. Reports hold times, which path wins, money by wave, how often a double attack could be saved. **Fails the build if any defence is a cliff**: under 60 s from first attacker at the core to lost | Now, grown from this study's script |
| **Vehicle bench** | Fixed drives: acceleration, turn radius, slide, jump, wall hit, road loop. Table against targets, live sliders | Stage 2 |
| **Map editor** | Paint height, draw roads, place outposts, ramps and routes; drive at once; travel times shown live | Stage 3 |
| **Asset import** | One command: size, scale, colours to our palette, licence line into `CREDITS`. Refuses files with no licence | Stage 3 |
| **Stress scene** | 250 enemies, 12 vehicles, frame graph | Stage 3 |

## Art sources

| Need | Source | Licence |
|---|---|---|
| Stand-in vehicles | [Kenney Car Kit][kenney], 40+ models in glTF | CC0, checked |
| Stand-in helicopter, trucks | [3D Vehicles Under CC0][oga], a collection of 54 | Named CC0, but **check each item** |
| Turrets | [Kenney Tower Defense Kit][kenney-td], 160 assets (earlier study) | CC0 |
| Rock, sand, metal, sky | [Poly Haven][ph] (earlier study) | CC0 |
| Final four hero vehicles | Our own models or a paid artist | Ours |
| Machines, stations, props | Our generator | Ours |

Kenney's rounded toys don't fit the final look. Use them for size and shape only. **Pay for**: hero vehicles, store image, music.

## Next test build

**The question: when two outposts are attacked, does he choose, drive and arrive, and want to do it again?**

Changes to the current prototype, in this order. The session working with the owner decides when.

| Change | Value |
|---|---|
| Overrun clock | 60 s, rules in section 1 |
| Core health | Removed. Brutes and siege guns still wreck towers |
| Dark outposts | No income, towers off, retake next wave |
| Warning | 40 s |
| Second attack | 30 s after the first |
| Pulses | 3 per attack, 20 s apart |
| Siege gun | From wave 4, one side only. 600 health, stops 75 m from the core, hits towers for 40 every 4 s. Rifle and vehicle turrets do full damage |
| Tower placement | Within 25 m of the core, was 40. Longest ground range is 42 m, so siege guns stay out of reach |
| Crowd size | Grows to about 3 times today's by wave 8 |
| Outpost spacing | About 600 m. Scale the map 1.7 times, keep road width |
| Truck top speed | 24 to 18 m/s |
| Bike | Top speed 34 to 38 m/s on trails. Trails must save at least 6 s a leg |
| Same tower again at one outpost | +15% each |
| Vehicle limit | 8 |

**Keys**: WASD, mouse, left fire, right aim, Shift, Space, `F`, `Tab`. Nothing else.

**Simulator targets before he plays**: undefended falls 90 to 110 s after the wave starts; 200 spent buys at least another minute up to wave 5; no defence under 1,000 survives wave 8 untouched; a bot that drives between both sites saves both at least 60% of the time in waves 3 to 7.

The clock's hold times are measured. The siege gun, the larger map and the travelling bot are not, so the rest are targets. The clock test had no player, hunters or boss, and flyers didn't count toward the clock.

**Read the result**

| He says or does | Then |
|---|---|
| Leaves one fight on purpose to save another | Go on |
| Stays at one outpost and lets the other go | Clock too short, or reward too small. One more try |
| Never needs to move | Siege gun or pulses too weak |
| "Stressful" twice in a row | Drop to one attack at a time with roaming enemies on the road. If that is dull, stop |
| Drives well but skips the fights | Consider a driving game instead |

## Build plan

Weeks are [J], one developer with AI sessions. **The owner plays after every stage, and any stage can end the project.**

| Stage | Adds | Weeks | Owner's play test |
|---|---|---|---|
| **1. Tension** | Table above, on the current file | 1 | Three matches. Exciting or stressful? |
| **1b. Sound bench** (parallel) | Separate page, real recordings | 1 | Pick engines and guns with headphones |
| **2. Driving** | Drift, crashes, camera, vehicle gaps, chosen sounds in | 2 | 10 minutes of free drive. Did he carry on after the timer? |
| **3. Foundations** | Module split, map file, player list, flow fields, simulator, editor | 3 | Same match as stage 2. It must feel no different |
| **4. One finished corner** | The look on one outpost and one road, final sound, one hero vehicle | 3 | Would he show it to a friend? |
| **5. Demo** | 3 contracts, 5 towers, 8 enemies, boss, first 10 minutes, Steam page | 5 | Then 8 outsiders. At least 5 start a second match unasked |
| **Gate** | Wishlists, demo reviews. Decide on co-op, on a twist, or to stop | 2 | – |
| **6. Content** | To 5 maps, 20 contracts, 8 vehicles, 10 towers, 14 enemies, 5 bosses | 16 | One region at a time |
| **7. Finish** | Endless, trials, gamepad, balance, languages, Steam Deck | 6 | Whole campaign |

About 9 months. Co-op would add 3 to 4.

### Who edits what in parallel

Before stage 3 only one session may touch the game file. After the split, folders and owners:

| Session | Only edits | Can start |
|---|---|---|
| Game feel, with the owner | `prototypes/outpost-defense/` | Now |
| Sound | `tools/sound-bench/`, later `src/audio/` | Now |
| Simulator | `tools/sim/`, reads the rules | Now |
| Vehicles | `src/vehicles/`, `tools/vehicle-bench/` | Stage 3 |
| Enemies and waves | `src/enemies/`, `data/waves/` | Stage 3 |
| Towers, guns, money | `src/defence/`, `data/economy.json` | Stage 3 |
| Maps | `tools/map-editor/`, `data/maps/` | Stage 3 |
| Look | `src/render/`, `assets/` | Stage 3 |
| Menus | `src/ui/` | Stage 4 |

Shared shapes for data and events live in `src/shared/`, changed only by the foundations session.

### If time runs short
- **Three months** buys stages 1 to 4 and most of the demo, not a game.
- **Cut first**: weekly map, time trials, second vehicle of each kind, two regions, three guns.
- **Never cut**: the clock, free drive, untimed planning, endless, real sound.

## Four twists, for later

**Not part of the base game.** Try one, on the finished demo, against the plain version on the same map.

| Twist | Changes | Leaves alone | Comes from | Closest | Keep it if |
|---|---|---|---|---|---|
| **1. Relief drivers** (best) | Your last good run between two outposts is recorded. Pay a driver to repeat it with a truck, so your driving becomes your supply line | Fights, towers, clock | "Can't be everywhere"; loosely from `old-selves` in `CONCEPTS.md` | Racing ghosts; no defence use found, not searched | He redrives a route to make it better |
| **2. Dust front** | A storm crosses the map. Inside it, turrets see 15 m and helicopters land | Economy, vehicles | Dust as the warning | Storms in Mad Max [memory] | He plans around where it will be |
| **3. Bait the column** | Enemies chase noise. Loud engines pull an attack off its road | Towers, money | Mad Max convoys; the cheap bike | They Are Billions, where noise attracts [memory] | He buys a bike just to lure |
| **4. Wrecks are walls** | Dead machines and vehicles stay. Ram them into the gate as cover | Everything else | Three Fields' [wrecks that stay on the road][3f]; `spoils` in `CONCEPTS.md` | Encave removes walls; here you add them | Rubble gets moved on purpose |

## Risks

| Risk | Size | Answer |
|---|---|---|
| Two places is a chore | High | Stage 1 tests exactly this, first |
| Too much game for one person | High | Gates. One map until the demo is liked |
| Guns feel weaker than in pure shooters | High | One excellent rifle before a second gun |
| Solo in a co-op market | High | Low cost, decision at the gate |
| Frame rate with 1,200 m of terrain | Medium | Stress scene in stage 3, owner's machine now |
| Helicopter or truck wins everything | Medium | Rule-based limits, single-vehicle bots |
| Reused maps feel thin | Medium | New stations, routes and weather each time; count complaints in the demo |
| Mad Max or rally lookalike | Low | No borrowed names, logos, liveries |
| AI content | Medium | Valve wants AI-made content [that players see or hear][valve] declared; tools that only speed up work aren't the focus (read by our racing study, recheck before submission). Use human sound, music and store art. No AI training on the paid sound pack |

I found no measured effect of AI disclosure on sales in this genre.

## Reused from our earlier studies

`first-person-tower-defense.md`: gun against towers, tower limits, endless mode, Taur, Orcs Must Die!, Sanctum, MALMORT, flow fields, Steam packaging. `pod-racer.md`: speed and camera, renderer choice, asset licences, Valve's rules. Their links and limits are in those files.

[3f]: https://www.unrealengine.com/developer-interviews/three-fields-entertainment-explains-how-they-evolved-burnout-arcade-racing-formula-dangerous-driving
[acp]: https://github.com/sergeymakeev/arcadecarphysics
[ae2]: https://store.steampowered.com/app/1570450/Artificial_Extinction_2/
[ak]: https://audiokinetic.com/loop-based-car-engine-design-with-wwise-part-1
[bf]: https://forums.ea.com/discussions/battlefield-6-general-discussion-en/are-helicopters-too-strong-right-now/13662800
[cars-snd]: https://magicsoundeffects.itch.io/car-engines
[criterion]: https://gdcvault.com/play/1025383/Vehicle-Feel-Masterclass-Balancing-Arcade
[dotfi]: https://store.steampowered.com/app/694480/DOTFI/
[dotfi-brain]: https://gamebrain.co/game/dotfi
[dwg]: https://store.steampowered.com/app/5572000/Defend_With_Guns/
[edf]: https://pcgamer.com/games/third-person-shooter/earth-defense-force-6-review
[fc4]: https://gameranx.com/updates/id/24454/article/far-cry-4-dev-discusses-outpost-changes-and-why-they-picked-the-himalayas/
[fov-study]: https://eudl.eu/doi/10.1007/978-3-319-55834-9_14
[frv]: https://helldivers.wiki.gg/wiki/M-102_Gunner_FRV
[gg-cb]: https://cinemablend.com/games/Gas-Guzzlers-Extreme-Pros-Cons-60821.html
[gg-user]: https://legacy.prod.metacritic.com/game/pc/gas-guzzlers-extreme/user-reviews
[halo]: https://www.engadget.com/2011-07-14-half-minute-halo-an-interview-with-jaime-griesemer.html
[hd2]: https://www.gamesradar.com/games/third-person-shooter/beware-of-helldivers-2s-new-vehicles-arrowhead-were-trying-to-maximize-laughter-per-minute-with-high-commands-cars
[ib]: https://en.wikipedia.org/wiki/Iron_Brigade_(video_game)
[ib-df]: https://www.doublefine.com/games/iron-brigade/making
[jc3]: https://news.softpedia.com/news/Just-Cause-3-Has-Racing-Game-Handling-for-Cars-to-Make-Them-Bullets-482503.shtml
[kenney]: https://kenney-assets.itch.io/car-kit
[kenney-td]: https://kenney.nl/assets/tower-defense-kit
[mm]: https://www.gameinformer.com/b/features/archive/2015/03/13/behind-the-wheel-of-mad-maxs-open-world-vehicular-combat.aspx
[mm-audio]: https://www.asoundeffect.com/game-audio-vehicle-sounds-mad-max
[oga]: https://opengameart.org/content/3d-vehicles-under-cc0
[outpost]: https://store.steampowered.com/app/1566690/Outpost_Infinity_Siege/
[outpost-mc]: https://legacy.prod.metacritic.com/game/pc/outpost-infinity-siege/user-reviews
[outpost-vapor]: https://vaporlens.app/app/1566690/outpost_infinity_siege
[ph]: https://polyhaven.com/license
[rb]: https://store.steampowered.com/app/780310
[rb-against]: https://steamcommunity.com/app/780310/discussions/0/4137186326783481146
[rb-expand]: https://steamcommunity.com/app/780310/discussions/0/5073860311962967108
[rb-for]: https://steamcommunity.com/app/780310/discussions/0/3467226415502267288
[redblob]: https://www.redblobgames.com/pathfinding/tower-defense/index.html
[s2-lab]: https://steamcommunity.com/app/210770/discussions/0/627456486534549679
[s8-int]: https://www.gamedeveloper.com/game-platforms/interview-i-section-8-i-producer-siwiak-on-reinventing-the-multiplayer-fps
[s8p]: https://en.wikipedia.org/wiki/Section_8:_Prejudice
[sonniss]: https://rekkerd.org/sonniss-releases-gdc-2026-game-audio-bundle/
[sonniss-bpb]: https://bedroomproducersblog.com/2026/03/16/sonniss-gdc-2026-bundle/
[splice]: https://splice.com/blog/design-weapon-sound-video-games/
[tab]: https://gamesbeat.com/the-making-of-early-access-hit-they-are-billions/
[tab-essay]: https://pausemenu.substack.com/p/they-are-billions-you-only-need-to
[ttd]: https://store.steampowered.com/app/4847750
[valet]: https://opentools.ai/youtube-summary/making-custom-car-physics-in-unity-for-very-very-valet
[valve]: https://partner.steamgames.com/doc/gettingstarted/contentsurvey
[vgi]: https://gamedevreports.substack.com/p/vg-insights-cooperative-games-on
