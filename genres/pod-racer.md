# Pod racer

## Verdict: change, then prototype

**Don't make "a modern podracer". Make the long, permanent career that the new one lacks, on natural tracks, around keeping two damaged engines alive.** Build the grey-box prototype first. Drop the game if one race isn't fun with no art, parts or career.

**Strongest evidence for**
- The solo-made Aero GPX has [97% positive from 757 reviews at $19.99][aero], still in Early Access. One person can satisfy this audience when the controls are right.
- Star Wars: Galactic Racer proves current demand: [86.8% of 8,544 reviews, peak 18,052 players][gal-stats]. Its most common complaint is [too little content, 32% of complaints][gal-faults], and critics split over a campaign where [a failed run sends you back to the start][gal-roundup].
- We found no low-price game that combines separate engine damage, repair while racing, natural tracks and a parts economy. This is a search result, not proof that none exists.

**Strongest evidence against**
- Galactic Racer already does podracers well, with [about 75 staff at the studio and about 150 people involved][gal-wiki]. It was [on sale at $41.99][gal-stats] in December 2026.
- The original still sells for [$9.99 with 84% positive][ep1-steam], and has damage, repair and parts.
- Redout's chief executive says a niche genre means ["low sales numbers"][filmstories]. Pacer's studio [closed after weak sales][filmstories].
- We found no 3D three.js racer sold on Steam. The packaging guide we read [names web-tech games, but no three.js one][threejs-steam].

**How to read this file.** Linked statements come from a page read in December 2026. *[J]* marks our judgment or memory, unverified. *[M]* marks our own arithmetic or simulation. Every number in the base plan, prototype and build plan is *[J]* unless marked.

**Research gaps.** The 80-call limit was used in full.
- Only three clear small-team hits were found (Aero GPX, BallisticNG, Distance), not five. Redout 2 is a partial fourth.
- We read just 10 individual player reviews in full. Other counts come from review-analysis sites, some of them AI-generated.
- No published field-of-view, camera-distance or anti-gravity track-width numbers turned up.
- F-Zero GX's internal handling values and wipEout's ship source were not read. The wider wipEout series got only light coverage.

## What the genre is

**By the minute.** Hold a line at a speed where corners must be read early. Spend something dangerous (heat or health) for boost. Recover from the last mistake while setting up the next corner.

**By the session.** Three to six races of 2–5 minutes, a purchase, and one track learned better *[J]*.

**Across the game.** Better machines, faster classes, harder tracks, then time trials against yourself *[J]*.

**What the well-liked games share**
1. Boost is always available and always risky. Episode I Racer gave ["constant access to speed-boosts at the risk of blowing up"][ep1-gr]. Redout 2's boost [overheats the ship, which drains health][r2-wccf].
2. Controls that are easy to start and hard to master. One Aero GPX player calls it ["incredibly easy to get into, but really hard to master"][aero-reviews].
3. Tracks worth learning. Episode I Racer's levels ["feel much more vast"][ep1-kotaku].
4. Losses the player understands. The genre's worst reviews describe unclear landings and rivals who appear to cheat ([Redout 2][r2-wccf]).

## Must-haves at launch

| Expected | Evidence |
|---|---|
| Rebindable keyboard and gamepad | Missing keyboard rebinding was [the top PC complaint][gal-roundup] about Galactic Racer. "Can't change keybinds" [made it unplayable for one reviewer][gal-faults] |
| About 20 or more tracks | [25 in Aero GPX][aero], [over 21 in Episode I Racer][ep1-steam], [36 in Redout 2][r2-steam] |
| Single player that stands alone | [54% of Galactic Racer players who said how they play][gal-faults] play solo. "Dead multiplayer" is a [recurring Redout 2 complaint][r2-vapor] |
| Readable corners and landings | Blind corners, narrow track and poor colours are [the heaviest Redout 2 complaint][r2-vapor] |
| A fair difficulty curve from day one | Redout 2 needed [an easier setting patched in][r2-tech] |
| Choice of parts, not a fixed unlock order | Redout 2's [linear unlocks][r2-tech] and [90% cosmetic parts][r2-wccf] were criticised |
| Stable frame rate and no crashes | [29 of 100 recent negative reviews][gal-roundup] of Galactic Racer mentioned crashes |
| Time trial with ghosts, split-times, instant restart | *[J]* |
| Settings: field of view, shake, blur, speed lines, colour-blind markers, hold/toggle, steering curve | *[J]* |
| Local split-screen | Its absence was noted in [reviews of Galactic Racer][gal-roundup]. Offer after launch because it doubles render cost *[J]* |

## Numbers

Sales estimates multiply reviews by 20–50, the range covered by [this synthesis][multiplier] (20–40 generally, 30–50 in its genre section). Some counts cover English reviews only. **Treat them as order-of-magnitude guesses.** *[M]*

| Game | Release | Price | Content | Reviews | Estimated Steam sales | Team |
|---|---|---|---|---|---|---|
| [Aero GPX][aero] | Early Access, Aug 2024; 1.0 planned April 2027 | $19.99 | 25 tracks, 20 of 30 machines | 97% of 757 | 15k–38k | 1 |
| [BallisticNG][bng] | Dec 2018 | $14.99 | 5 speed classes, 11 modes, up to 16 racers | 94% of 2,035 | 41k–102k | Small; size not confirmed |
| [Distance][distance] | Sep 2018 | $24.99 | Over 2,500 shared levels | 93% of 4,248 | 85k–212k | Small; size not confirmed |
| [Redout 2][r2-steam] | Jun 2022 | $19.99 now, [$29.99 at launch][r2-tech] | 36 tracks, 12 chassis | 83% of 1,213 | 24k–61k | Studio |
| [Dart Racer][dart] | Early Access, Jun 2026 | $9.99 | No career yet | 93% of 47 | 1k–2k | Small; size not confirmed |
| [Galactic Racer][gal-stats] | Oct 2026 | $59.99 | [8–12 hour story][gal-length] (one author's estimate) | 86.8% of 8,544 | 171k–427k | [About 75][gal-wiki] |
| [Episode I Racer][ep1-steam] | 1999, [re-released 2018][ep1-wiki] | $9.99 | Over 21 tracks, 8 worlds | 84% of 1,490 | 30k–75k | [25–30 at peak][ep1-gr] |
| [Pacer][pacer] | 2017; relaunched 2020 | Not found | Not found | PC critics 58, then 70 | Not found | Studio [closed][filmstories] |
| [Antigraviator][antigrav] | Jun 2018 | Not found | 8-player online | PC critics 65 | Not found | Small; ex-student project |

Other figures
- Episode I Racer sold [3.12 million copies][ep1-wiki] by 2011 across formats, with a reported $10 million marketing budget and a film behind it.
- Median time to beat for Aero GPX is about [6.3 hours][aero-notes]. Redout 2's campaign is [about 45 hours][r2-vapor], and "boring, repetitive" is one of its recurring complaints. More hours are not automatically better.
- Pacer raised [over £79,000][pacer] on Kickstarter. It was announced in 2014 and relaunched in 2020.
- Time between rewards: no published figure found. Target a payout every 4 minutes and a real part choice every 10–12 *[J]*.

## Praise and complaints

**Sample:** 10 Aero GPX reviews read directly; [2,198 Galactic Racer reviews][gal-faults] and [323 Redout 2 reviews][r2-vapor] sorted by analysis sites. Redout figures are model-assigned weights from 0 to 1, not counts.

| # | Praise | Evidence |
|---|---|---|
| 1 | Fun to drive | 61% of Galactic Racer praise; Redout 0.27 |
| 2 | Sense of speed | Redout 0.39, its top theme |
| 3 | Feels like a loved older game | 8 of 10 Aero GPX reviews |
| 4 | Responsive controls | 6 of 10 Aero GPX; Redout 0.17 |
| 5 | High skill ceiling | 4 of 10 Aero GPX |
| 6 | Music | 4 of 10 Aero GPX; Redout 0.16 |
| 7 | Solo maker's steady progress | At least 4 of 10 Aero GPX |
| 8 | Looks | Redout 0.23; 2% of Galactic Racer praise |
| 9 | Machine customisation | Redout 0.18 |
| 10 | Track design | Redout 0.16; [about 3% in Aero GPX][aero-notes] |

| # | Complaint | Evidence |
|---|---|---|
| 1 | Not enough content | 32% of Galactic Racer complaints; [top complaint for Aero GPX, about 3%][aero-notes] |
| 2 | Tracks that can't be read | Redout 0.25, its top complaint |
| 3 | Controls and menus | 17% of Galactic Racer complaints |
| 4 | Crashes, bugs and stutter | 10% of Galactic Racer; race-start stutter 0.16 in Redout |
| 5 | Dead or broken online play | Redout 0.15 |
| 6 | Overcomplicated controls and boost | Redout 0.15 |
| 7 | Repetitive campaign | Redout 0.14 |
| 8 | Wrong difficulty | Redout 0.12, too hard; [about 3% of Aero GPX, too easy][aero-notes] |
| 9 | Awkward flying sections | Redout 0.12; [about 2% of Aero GPX][aero-notes] |
| 10 | Price | 7% of Galactic Racer complaints |

Rubber-banding is not in the Redout list above, but it is [the headline of one critic's review][r2-wccf] and [noted by another][r2-tech].

## Why the disappointments disappointed, and who escaped

| Disappointment | What went wrong | Compare with |
|---|---|---|
| **Pacer** | Unfinished first release scored 58, and the relaunch needed three more years. Critics cited [accessibility, online population, controls and clumsy menus][pacer]. [Sales couldn't fund a sequel][filmstories] | BallisticNG: cheaper, with a long life through modes and add-ons |
| **Antigraviator** | [Failed its Kickstarter][antigrav], then shipped on a ["very small budget"][filmstories]. One review scored 4/10 for unwieldy handling and a broken trap system | Aero GPX: fewer ideas, better controls |
| **Redout 2** (mixed, not a flop) | [Broken online, missing features][r2-tech], [harsh rivals][r2-wccf] and a wall of difficulty at launch | Its present 83% shows the driving survived the launch |

**The pattern, our reading *[J]*:**
1. **The audience is small but loyal.** Studio-sized costs don't fit it.
2. **The skill wall comes before the fun.** Speed plus unreadable tracks loses new players in the first hour.
3. **Abstract speed isn't a goal.** Floating ribbons in the sky all look alike, and "beat the next cup" is a weak reason to continue.
4. **Money went to online modes** that emptied.

**Who escaped:** Aero GPX and BallisticNG kept costs low and served one group exactly. Distance added [thousands of shared levels][distance]. Episode I Racer added places, machinery and shopping to pure speed, plus the licence. Galactic Racer had the licence, budget and staff. **We have no licence, so only the first and fourth routes are open to us.**

## What the hits changed

| Game | Kept | Changed | When added |
|---|---|---|---|
| Episode I Racer | Laps, 12 racers, boost | Mid-race repair and a [3D shop for parts][ep1-gr]; natural tracks with [big jumps cut into them][ep1-gr] | The 3D shop came ["pretty far into development"][ep1-gr]. Repair was also added in development |
| Aero GPX | [30 racers][aero], classic arcade cups *[J]* | [Flying and drill dives][aero-notes] | Unknown |
| BallisticNG | The classic floating-ship race | Stunt, survival and drift modes, plus [virtual reality][bng] | Unknown |
| Distance | Neon arcade driving | Survival tracks, jumping and flying *[J]* | Began with the student game [Nitronic Rush][distance] |
| Redout 2 | Classic speed | [Second stick for strafe and pitch][r2-wccf]; [weapons removed][filmstories] | Weapons dropped after the first game |
| Galactic Racer | Boost and shortcuts | [Two-stage boost: normal, then a hot ramjet][gal-ops]; four vehicle classes; run-based campaign | They first [prototyped a wheeled model and dropped it][gal-feel] |

**What fans say Episode I Racer still does best:** raw speed and noise, a sense of vast places, and [the fantasy of being a pilot fiddling with "weird masses of metal and wires"][ep1-kotaku]. Critics of its day called it [too simple or limited in scope][ep1-gr]. The 2018 sources praise it despite [short draw distance][ep1-kotaku].

## Already out there

| Game | How close | What it leaves open |
|---|---|---|
| **[Star Wars: Galactic Racer][gal-wiki]** (Oct 2026) | **Very close, and good.** Podracers, heat, parts, branching natural tracks | Runs reset; $59.99. A pre-release article said [no damage model was present][gal-ops]. We did not confirm that for the final game |
| **[Episode I Racer][ep1-steam]** | **Closest of all.** Engine damage, repair, parts | From 1999. Fans know its best upgrades by heart *[J]* |
| **[Twin Jet Racer][twinjet]** (planned 2026, not out when read) | Two jets on two triggers, 12 tracks, 16 vehicles, natural settings | Page lists no damage, repair, parts or career |
| **[Dart Racer][dart]** (Jun 2026) | Fast craft, swappable parts, total destruction | No career yet, no repair listed |
| **[Aero GPX][aero]** | Best small-team feel | Different fantasy: clean arcade cups |

Yes, someone already does the broad idea well. Our reason to exist has to be the career and the engine-room tension.

## Setting and look

- **Worn out:** neon cities, white floating ribbons, corporate leagues, desert canyons with rusty podracers *[J]*.
- **More open:** wet, heavy, biological or geological places at ground level *[J]*.
- **Capsules and clips:** craft large in the lower third, vanishing point visible, exhaust as the brightest colour *[J from memory; store art was not sampled]*.

**Our setting: a drained sea.** A failed dam project emptied an ocean basin. Salvage crews race through trenches, brine falls, whale-bone reefs, salt chimneys and stranded ships. Their sport began as a race to claim wrecks before the sea was let back in.

**Our craft must not be a cockpit towed on cables behind two engines.** That is the best-known podracer design. Ours is a **pusher**: the pilot sits in a small hull at the front, and two engines ride behind on hinged side booms. The booms swing outward in turns and shudder when damaged. The silhouette is wide at the back, with a visible gap between the engines.

## How the best ones feel

### What makes speed feel fast

| Finding | Use it like this |
|---|---|
| A wider field of view [significantly raises perceived speed][fov-study] | 72° at rest to 96° at full boost, eased over 0.35 s, with a slider *[J numbers]* |
| Blur is weak. One study found [no effect on perceived speed or enjoyment][blur-study]; another found [strong blur lowers perceived speed][fov-study] | Default to little or none. Blur also hides corners |
| A higher camera at high speed [raised perceived speed][fov-study] | Rise from 3.2 m to 4.6 m, which also shows more track *[J numbers]* |
| Formula Fusion's camera [pulls back while zooming in][ff-fast], so the craft keeps its size while the background warps | Dolly back as the view widens |
| It used [quick stripe patterns, plus poles and fences in the middle distance][ff-fast] | Cross-track rock strata, ribs and marker posts. These are the main speed cue |
| Things must [rush past you][critpoints] | Place scenery within 5–20 m of the edge, never only on the horizon *[J]* |
| Galactic Racer builds tracks for [300 to 1,000 km/h at true scale][gal-feel] | Keep real scale. Don't fake the speedometer |

Our strata stripes should pass at 6–12 per second. Above that they flicker, so the spacing must stretch with the track's expected speed *[J, test first]*.

### What players can still read

- No source gave a sight distance or reaction time for these games. We budget **2.5 seconds of visible track before every required action**. That is 375 m at 150 m/s and 575 m at 230 m/s *[M]*.
- Limited sight lines [make players anxious][trackdesign]. Use that rarely and always after a warning.
- Give each corner a landmark at its entry and exit. These act as [punctuation][trackdesign] for memorising a track.
- Prefer [banked corners][trackdesign] that support the turn.
- Spend art on hard corners. Players [barely see assets on long straights][ff-fast].
- Track width: one conventional rule is [1.6 car widths per lane][trackdesign], so three cars fit in two lanes. **Our craft is 8 m wide. Normal track is 40 m (5 craft), technical track 26 m, and danger shortcuts 16 m** *[J]*.
- Scale scenery and road [about 33% larger][trackdesign] than realistic to suit a chase camera.

### Controls and handling, from the original

Players reverse-engineered these rules. They are worth learning from:
- **Speed curve:** [`v = Vmax × (1 − a / (1.5t + a))`][ep1-speed]. The last few units take minutes, so [any braking or crash is costly][ep1-speed].
- **Turning costs no speed.** [Neither do slides, tilts or light wall contact][ep1-speed]. Slopes and terrain do.
- **Boost needs a wind-up.** Hold the nose down [for 1 second, then release and press throttle again][ep1-tas]. Nose-down also turns less, so charging is a commitment.
- **Heat runs from 0 to 100.** At maximum, the engine catches fire and [forces a repair with a large speed loss][ep1-heat].
- **Damage is per engine and visible.** Colours move from green to red, and [the craft pulls toward the worse engine][ep1-heat].
- **Repair is a held button** that [slows the craft and pulls it toward the engine being fixed][ep1-heat].
- **Slide [halves traction][ep1-tas]** and helps keep momentum.
- **The model lies on purpose.** Accurate controls ["would be way too sensitive"][ep1-te]. The team's motto was to make ["an excellent toy"][ep1-te].

F-Zero GX's lesson is depth through momentum. Expert tricks include [shift boosts and momentum turbo slides][gx]. Keep one or two discoverable tricks, and design against any that must be repeated constantly on straights.

## Systems and algorithms

### 1. Drive in track space

**Approach to copy:** a spline for truth, a mesh for looks. Racer's rivals [followed a hand-made spline][ep1-te], and off-screen ones ignored walls. Forum developers report that ray-only hover [clips through loops and fails on sharp twists][hover-thread]. One proposes treating distance along the spline as the main axis, though [that poster had not tested it][hover-thread].

State for each craft: `s` (distance), `d` (sideways offset), `h` (height), `ψ` (heading relative to track), `v`, `vd`, `vh`, plus heat and two engine-health values.

```
c      = track curvature at s
ds/dt  = (v·cosψ − vd·sinψ) / (1 − d·c)
dd/dt  = v·sinψ + vd·cosψ
dψ/dt  = steer·Y(v) + damagePull − c·ds/dt
dvd/dt = −grip(slide, surface)·vd
dvh/dt = k·(hoverHeight − h) − 2·√k·vh − gravityNormal     when h < 2×hoverHeight
dv/dt  = 1.5·(Vmax − v)² / (a·Vmax)                        when v < Vmax
```
Left is positive for `c`, `d`, `ψ` and `steer`. The last line is the original's speed curve rewritten so it works after a crash. In our check, both forms gave 474.8 after 30 s for a craft with `Vmax` 517 and `a` 4.0 *[M]*. Add centripetal slip on tight corners by feeding part of `v²·c` into `vd`.

Run at a **fixed 120 Hz** and interpolate drawing. wipEout's rewrite showed the trap: the original physics [assumed a 30 fps step][wipeout] and had to be converted. At 230 m/s, a 120 Hz step covers 1.9 m *[M]*, so test walls by the edge offset `|d| > width/2`, not by mesh collision. Hazards are capsules in `(s, d, h)`, with swept tests.

Jumps leave track space: fly in world space, then project onto the nearest landing segment. Allow only marked landing zones.

### 2. Boost, heat and repair

We simulated 28 km with fixed-interval hits under simple driving policies. **These results test our made-up tuning, not a real game** *[M]*:

| Finding | Consequence |
|---|---|
| If boost ends at every corner, stopping at heat 60, 79 or 95 gave the same 163.6 s | Boost must continue through corners, with less steering. Otherwise heat is decoration |
| With early repair, stopping at 79 won in all four tunings, by 1.4–8 s over running at 90. With late repair the gap was smaller, and once reversed | The danger zone needs its own reward, or few will use it |
| Repairing at the first scratch beat waiting for 50% damage by 8–9 s when boost stopped at 79. Never repairing cost 24–25 s | Repair is an automatic habit, not a decision |

**Fixes to test in the prototype**
- Above heat 80, thrust rises another 8% while engines take 4 damage per second.
- Repair needs 0.8 s to spool up and drops top speed by 25%. Several small repairs then cost more than one planned repair.
- Mending removes current damage but leaves **wear**, which is fixed between races for money.
- The best time must change with position and track. Fail the design if one fixed rule wins on every track.

**Twin engines.** Each delivers `thrust = 1 − 0.35 × damage`. The difference pulls the craft sideways, capped so 25% of steering always cancels it. Default steering is one stick. An optional expert mode gives each engine a trigger.

### 3. Rivals without obvious rubber-banding

Redout 2 shows what to avoid: rivals ["rubberband like a slingshot"][r2-wccf], and the system seemed to [favour a single rival][r2-tech].

**Approach to copy:** the design from *Pure*, with tighter limits.
1. Each rival has 0–1 skills for cornering, boost, risk and repair. Skill changes [behaviour, not just speed][pure].
2. Each aims for a [point ahead of or behind the player][pure], and that target drifts during the race. *Pure* used groups that moved from +500 m to 0, from +250 to −250, and from 0 to −500.
3. The adjustment [starts to fade in the last 20%][pure] and reaches zero at the line.
4. Normal driving varies slowly, for example on a [100-second cycle][gameai]. Keep the skill spread narrow: about [98–99% of available grip][gameai].

**Our rules**
- Rivals never exceed the top speed of their listed parts.
- Pace assistance is limited to 2.5%, changes over at least 8 s, and can be switched off.
- Rivals use the player's integrator everywhere, on-screen or not. Eleven rivals in track space are cheap.
- They have real heat, damage and repairs. You pass one because its engine is smoking, and can see why.
- At a crash, they lose the same time as the player.
- Every race logs time gained from assistance. Release fails if any rival gains more than 1.5 s in a three-minute race.

Line choice: sample 9 sideways offsets over the next 3 s, then score speed, hazards, traffic and personal habit. Use [small switching thresholds][gameai] to stop dithering, and block an immediate retry after a failed overtake.

### 4. Long, varied tracks, quickly

The original's makers built a movie course at scale and found a lap took [nearly 15 minutes][ep1-gr]. They shrank and widened it. **Set lap time first, then length.** Another team starts with a [grey-box "red route"][ff-fast] and adds pickups about two weeks in.

**Pipeline**
1. **Sketch** control points in a browser editor. Each holds position, bank, left and right width, cross-section, surface, expected speed and region.
2. **Frame** the curve with evenly spaced samples and rotation-minimising frames, so the track doesn't twist unexpectedly.
3. **Check** automatically: sight time, corner radius, landing speed, width, self-crossing, and loop closure.
4. **Carve** terrain by distance from the curve: floor, wall, shelf, overhang. Use a heightfield for open land and swept cross-sections for canyons and caves. Don't start with voxels.
5. **Dress** by rule: strata, rubble, ribs, wrecks, landmarks and hazards, each with a random seed and a hand-override layer.
6. **Drive** it with bots overnight. Report lap time, crash points, passing spots and how often each branch is chosen.
7. **Bake** 250 m chunks.

Target: a drivable grey track in 2 hours, and a finished one in 3–4 days *[J]*. Reuse each region's terrain for four layouts, with different routes and direction.

### 5. Streaming at speed

At 230 m/s, 250 m chunks arrive at 0.92 per second *[M]*.
- Keep one chunk behind and eight ahead (2 km, about 8.7 s at full boost).
- Load whole tracks into memory as compressed geometry. "Streaming" then means upload and activation, not network loading.
- Generate or decompress in a worker. Upload at most 1 MB per frame, from a fixed pool of reused buffers.
- Compile every material during the countdown, which avoids race-start stutter.
- Hide the far edge with haze and bends. A shipped-tech example [removes geometry only where fog fully hides it][euro300].

## three.js pipeline

| Area | Choice | Why |
|---|---|---|
| Renderer | **WebGLRenderer first**; revisit at beta | A test of 4,000 meshes on r183 took [4.5 ms CPU in WebGL and 9.7 ms in WebGPU; first frame 32 against 167 ms][webgpu-slow]. One user's benchmark on one laptop |
| Physics | Custom track-space code | A general engine adds nothing to the race itself. mrdoob's racing kit uses the [crashcat rigid-body engine at 60 Hz][mrdoob]; use one only for debris |
| Pathfinding | Offsets along a spline with branch links | No navigation mesh needed |
| Animation | Code-driven booms, flaps and flames; a rigged pilot only in the garage | Avoids most character work |
| Level building | Our editor and baker | See above |
| Audio | Web Audio with layered engine loops | Two engines need separate pitch, damage and stereo position |
| Saving | IndexedDB in the browser, a file in the desktop build; versioned JSON | *[J]* |
| Steam | [Electron with steamworks.js][threejs-steam], Windows first, then test on Steam Deck | Test the overlay early. Turn off background throttling. The guide is a vendor's page |

**Evidence of 3D racing in a browser**
- A recent three.js racer targets [30 fps at 1080p on an Intel HD 520 laptop][euro300], has three quality grades and tests each speed change. The copy we read is a mirror and gives no triangle counts.
- [mrdoob's Starter Kit Racing][mrdoob] includes a track editor and shares tracks through the web address.
- Neither is proof of a paid three.js racer. **That remains our weakest technical evidence.**

**Frame budget *[J, measure in stage 1]***

| Item | Steam, mid-range PC at 60 fps | Browser demo, low setting |
|---|---|---|
| Draw calls | 350 | 150 |
| Triangles | 1.2 million | 350,000 |
| Racers | 12, full detail for the nearest 4 | 8 |
| Track chunks | 9 at 60,000 triangles | 6 at 25,000 |
| Lights and shadows | 1 sun, one craft shadow map | Blob shadows |
| Post-processing | Tone mapping, light bloom, haze | Haze only |
| CPU per frame | 6 ms, including 1 ms simulation | 10 ms |

Merge each chunk by material, instance rocks and ribs, and share one rock material across a region.

## Tools we must build

1. **Track editor:** curves, widths, branches, surfaces, live sight-time warnings.
2. **Terrain and scenery generator** with seeds and overrides.
3. **Tuning panel:** every handling, camera, heat and damage number live, with saved A/B sets.
4. **Bot runner:** fixed policies (never boost, stop at 79, always red, repair early, repair late), without rendering.
5. **Rival audit:** plots actual speed against the parts limit, plus assistance used.
6. **Replay and ghost recorder:** inputs plus position checks. It also supplies trailer shots.
7. **Economy simulator:** 1,000 careers to find dead ends and one best build.
8. **Engine sound bench:** two engines, all damage states, no race needed.
9. **Frame-spike recorder** tied to chunk number.

## Art and sound sources

| Need | Source | Licence |
|---|---|---|
| Rock, mud, salt, skies | [Poly Haven][polyhaven], such as [cliff side][ph-cliff] and [rock face 03][ph-rock] (found by search, asset pages not opened) | CC0: commercial use, no credit needed ([terms][polyhaven]) |
| Prototype track and vehicle parts | [Starter Kit Racing][mrdoob], based on Kenney's kit | The page doesn't state it. **Check the repository first** |
| Jets, impacts, wind, water | [Sonniss GDC bundles][sonniss] | Royalty-free according to search results only. We opened neither the page nor the licence: **check both first** |
| Craft | Our own modular generator plus hand modelling | Ours |
| Music | Commission 6–8 tracks | Contract needed |

**Look: "cutaway earth".** Tall cliffs show thick bands of real rock texture, in colours that belong to each region: ochre and oxide green, sulphur and black, white salt and pink algae. Light is low, hazy and slightly overcast. The bands run along walls for beauty, while narrow cross-track layers on the floor give the speed cue. Craft have worn enamel, stencilled numbers and patched metal. **Only flames, heat and danger signs use saturated orange or cyan**, so they can be read at speed. One tri-planar rock shader does most of this.

Code will not make good landmark wrecks, hero craft, pilot portraits or music on its own. Budget for them.

## Base game plan

**Working title:** *Drained Sea* (placeholder; name not checked).

**Pitch:** Race a patched-up twin-engine hull through the bed of a vanished ocean. Boost until it burns, fix it while steering, and spend the winnings on parts for a machine you keep for the whole game.

**Goal.** You inherit a wrecked hull and a debt. Win the Long Fall, an annual crossing of the entire basin, before the dam reopens.

**Core loops**
- **Seconds:** read the corner, choose a line, charge or hold boost, keep both engines alive.
- **Race (3–5 min):** risk engines for places. Prize money is reduced by the wear you bring home.
- **Garage (1–3 min):** repair, replace, inspect used parts, tune for the next track.
- **Season (4–5 hours):** choose events, qualify, face the regional champion.

**Systems**
- **Seven part slots:** thrusters, intakes, cooling, booms, steering flaps, hover plates, repair rig. The original had [seven upgrade types][ep1-tas], but ours are choices with a cost, not only better tiers.
- **Used parts:** visible condition and one known quirk. The original's junkyard sold parts at [40–90% condition][ep1-tas].
- **Wear:** hard racing shortens a part's life. Every part shows expected races left.
- **Money safety:** a free basic repair and a repeatable paid haul mean no save can become unwinnable.
- **Difficulty:** four levels, changeable at any time. Assists cover steering, boost cut-off and automatic repair.

**Content at launch**

| Item | Count |
|---|---|
| Regions | 6 |
| Layouts | 24 (four per region), 60–120 s laps or 4–6 min point-to-point |
| Hulls | 8, all able to finish the game |
| Parts | 56 (8 per slot) |
| Rivals | 16 with fixed styles; 11 appear in a race |
| Events | About 70: 40 needed for the ending, 30 optional |
| Event types | Race, point-to-point, duel, time trial, salvage haul, endurance |
| Length | 12–15 hours for the story, 25 or more for everything |

### A career that lasts

A list of tracks becomes repetitive, and resetting runs divides players. Use a **permanent career with changing demands**:
1. **Choose two of four events each week.** Each lists track, weather, prize, likely wear and rivals. Choosing one closes another.
2. **Same place, new problem.** Return at night, in fog, backwards, or with a collapsed branch open.
3. **Rivals have seasons too.** They earn, break down, change parts and remember duels.
4. **Long events use one machine state** for three stages, with a short service between them.
5. **Mastery stays optional.** Medals ask for a fast time, a clean hull, no repair, or a cheap build.
6. **After the ending:** weekly seeded contracts and downloadable ghosts. No live matchmaking.

**First 10 minutes**

| Time | What happens |
|---|---|
| 0:00 | Already moving down a wide trench. Steer and throttle only |
| 0:30 | Boost prompt on a long, safe straight |
| 1:00 | An engine clips a rib. The craft pulls left. Hold repair |
| 1:30 | Finish the crossing beside a rival; the wreck gives out just past the line |
| 2:00 | Garage: choose one of two used thrusters |
| 3:00 | First full race, 8 racers, two laps |
| 6:30 | Payout, wear shown, second choice: cooling or repair rig |
| 7:30 | Same region, new branch, with a named rival |
| 10:00 | The basin map opens with four events |

**Ending.** The Long Fall is a 20–25 minute race in four stages with one short service between each. The sea returns during the last stage and closes low roads behind the field. The final result and the state of your hull decide the closing scene. Finishing last still ends the story.

**Free browser demo:** the first region's opening 25–30 minutes, two layouts, six parts and time trials. The save carries into the paid game through an export code.

**Price:** $19.99, matching Aero GPX and Redout 2's present base price.

### Keyboard, gamepad and mobile

- **Keyboard and gamepad must both work at launch**, with full rebinding. Tune the game so a keyboard can win on the default difficulty.
- Keyboard steering ramps over about 120 ms and centres over 80 ms.
- **Mobile is not a launch target.** Speed, two-engine control and frame cost all fight a phone *[J]*. The demo page should say so and offer a trailer and wishlist link.
- Check Steam Deck at every stage. Redout 2 players report [30–40 fps there][r2-vapor].

## Twists

Compare each with the plain version using the same track, rivals and time. Swap the order between testers.

### 1. Second-hand field (best)
- **Changes:** parts belong to someone. Sell a boom and a rival may race with it. Force a mistake and their damaged cooler may appear at the breaker's yard, with its history and quirk. You learn a rival's machine by racing it, then buy or beat its parts.
- **Leaves alone:** driving, tracks, repair and prize structure.
- **From:** thin content and disliked resets in [Galactic Racer][gal-roundup], and the popular idea of random-condition [junkyard parts][ep1-tas].
- **Closest:** Episode I Racer's junkyard, whose stock has no owner. Nemesis-style rival systems are related *[J]*.
- **Compare:** six-race mini-career with ordinary shops against owned parts. Keep it if testers name rivals and parts unprompted, and choose events because of them.

### 2. Every mend leaves a scar
- **Changes:** a race repair restores power but creates a permanent quirk, such as stronger boost with a left pull. Remove the scar for money or build around it.
- **Leaves alone:** controls, tracks and rivals.
- **From:** our simulation showing that early repair is automatic, plus the original's [repair pull][ep1-heat].
- **Closest:** Racer's part damage, which is only worse numbers.
- **Compare:** normal wear against scars. Fail if players restart races to avoid them.

### 3. The sea comes back
- **Changes:** water rises each lap. The low fast line closes, new surface routes open, and spray cools hot engines.
- **Leaves alone:** parts, repair and career.
- **From:** the `outrun-tide` idea in `CONCEPTS.md` that a visible warning should predict danger. It is only a loose fit, so this isn't a direct use of that mechanic. Galactic Racer also uses [lava and cold water to change engine heat][gal-ops].
- **Closest:** tracks that change between laps, common in arcade racers *[J]*.
- **Compare:** three laps with fixed or rising water. Keep if players change route for a reason they can state.

### 4. Split throttle
- **Changes:** each trigger controls one engine all the time. Cutting one turns the craft and cools that engine.
- **Leaves alone:** tracks, career and rivals.
- **From:** the original's arcade cabinet used [two large levers][ep1-kotaku].
- **Closest:** **[Twin Jet Racer][twinjet] already uses two triggers.** Weak on novelty.
- **Compare:** the same 10 laps with each scheme. Default stays single-stick unless new players prefer the split.

## Scope

**Three months: a strong demo, not the game.** One region, four layouts, eight racers, three hulls, 21 parts, one mini-season, the editor, bots and a Steam build.

**Full game: 10–14 months** with parallel sessions *[J]*. Aero GPX is a warning: a solo maker launched Early Access in August 2024 and [plans 1.0 for April 2027][aero].

**Cut first, in order:** endurance events, two regions, two hulls, weather variants, salvage hauls, portraits, twist. **Never cut:** rebinding, readable tracks, repair, rival audit, frame stability.

**Needs people or paid assets:** hero craft, landmark wrecks, music, engine recordings, capsule art, and at least 8 outside testers per stage.

## Risks

| Risk | Size | Response |
|---|---|---|
| Seen as an off-brand podracer | High | Pusher craft, drained sea, career-first trailer |
| Galactic Racer adds a permanent career | High | It already [added rebinding and larger parties][gal-stats]. Recheck before the full build |
| Small audience | High | Low cost; stop at the demo if interest is weak |
| Unreadable at speed | High | 2.5-second rule, bots, new players each stage |
| three.js stutter | Medium to high | Prove streaming before art |
| 24 generated tracks feel alike | High | Four authored moments per layout; players must be able to name them |
| Heat and repair have one right answer | Medium, already seen in our simulation | Bot policies on every track |
| Motion discomfort | Medium | Field-of-view, shake and horizon settings |

**Chance of failure.** The median paid Steam game is estimated to sell [200–400 copies, and 68% earn under $10,000][multiplier]. Those figures cover all genres and come from a synthesis, with some data from 2019. A reasonable good result here is 15,000–40,000 copies, in line with Aero GPX *[J]*.

**AI-made content.** Valve asks for disclosure of AI content that [ships with the game and is consumed by players][valve]. It says [efficiency gains from tools are "not the focus"][valve]. Content made by AI while the game runs needs its [guardrails explained][valve]. For us:
- AI help with code alone appears outside that focus *[J]*.
- Shipped AI-made art, sound, text, or store content should be disclosed. Check the form again before submission.
- Our terrain generator is ordinary procedural code, not generative AI *[J]*.
- We found no measured sales effect for racing games. Avoid AI portraits, music and capsule art, where fans are likeliest to object *[J]*.

## Would a fan choose it over three games they own?

| Against | Honest answer |
|---|---|
| **Galactic Racer** | Not for spectacle, polish or licence. Yes for a lasting machine, consequences and a third of the full price |
| **Episode I Racer** | Not for nostalgia. Yes for modern controls, rivals with real damage and parts with trade-offs |
| **Aero GPX** | Not for pure arcade speed. Yes for natural places, repair and a career |

**As first pitched ("podracer with damage and parts"), the answer was no.** Two changes were made:
1. The career became the selling point: a permanent machine with weekly choices and rivals who have their own seasons.
2. Repair became a planned cost, because our simulation showed the simple version solves itself.

The answer is now **conditional**. It depends on handling, which no document can prove.

## First prototype

**The one question:** *After a mistake at full speed, is keeping the damaged craft alive more exciting than restarting?*

One HTML page. Grey track, box craft, coloured engines, synthesised sound. No menu, parts, money, terrain or story.

**Controls**

| Action | Keyboard | Gamepad |
|---|---|---|
| Steer | A / D or arrows | Left stick |
| Throttle | W | Right trigger |
| Brake flaps | S | Left trigger |
| Boost: hold 0.6 s to charge, keep holding to burn | Space | A |
| Slide | Shift | Right bumper |
| Repair the worse engine (hold) | E | X |
| Restart | R | Menu |

**Starting numbers**

| Setting | Value |
|---|---|
| Top speed / with boost | 150 / 230 m/s (540 / 828 km/h) |
| Acceleration constant `a` | 1.2 normal, 0.5 boosting |
| Craft width / hover height | 8 m / 1.8 m |
| Peak yaw rate | 48°/s at 100 m/s, falling to 26°/s at 230 m/s |
| Sideways grip | 6 per second, 2.5 while sliding |
| Boost steering | 70% of normal |
| Heat | +16/s boosting, −12/s otherwise |
| Danger zone | Above 80: +8% thrust, 4 damage/s to both engines |
| Heat 100 | Engine fire: 40 damage to the hotter side, boost locked for 4 s |
| Damage effect | Up to 35% thrust loss per engine, plus sideways pull |
| Wall graze / hard hit | 4–8 damage and 3% speed / 18–30 damage and 20% speed |
| Repair | 0.8 s delay, then 20 per second; top speed −25%; no boost |
| Both engines at 100 damage | Wreck, back on track after 2.5 s at 60 m/s |
| Camera | 72–96° view; 11–15 m behind; 3.2–4.6 m high; looks 0.6 s ahead |
| Simulation | 120 Hz fixed |

**Track: about 10 km, 3 laps, about 3 minutes** *[M]*

| # | Section | Length | Width |
|---|---|---|---|
| 1 | Start straight | 900 m | 50 m |
| 2 | Right, 600 m radius, 90° | 942 m | 40 m |
| 3 | Narrowing straight between ribs | 500 m | 40 to 26 m |
| 4 | Left, 380 m radius, 60° | 398 m | 30 m |
| 5 | Right, 380 m radius, 60° | 398 m | 30 m |
| 6 | Crest, then 60 m drop | 700 m | 36 m |
| 7 | Boost straight with 6 rock spires | 1,000 m | 44 m |
| 8 | Right, 250 m radius, 150°: slide corner | 654 m | 44 m |
| 9 | Fork: low route 16 m wide with steam vents; high route 36 m wide and 120 m longer | 900 m | 16 / 36 m |
| 10 | Left, 800 m radius, 70°, climbing 60 m | 977 m | 40 m |
| 11 | Jump over a 160 m gap, wide landing | 500 m | 50 m |
| 12 | Right, 450 m radius, 90° | 707 m | 34 m |
| 13 | Straight with side gusts | 600 m | 36 m |
| 14 | Right, 500 m radius, 100° | 873 m | 40 m |

The turns add up to 360°, but the ends won't meet exactly. Let the curve builder adjust sections 1, 3, 7 and 13 to close the loop. Vents fire for 1 s every 3 s and glow for 1 s beforehand.

**Rivals:** 7 boxes on the same physics: 2 cautious, 3 steady, 2 reckless. Show their heat and damage as colour. Pace assistance off by default, with a debug key.

**On screen:** speed, position, lap, one heat bar, two engine lights. Debug panel for every number above.

**Pass:** at least 6 of 8 testers start another race unprompted, and at least 5 describe a recovery as their best moment. Each of three bot repair policies must win at least one of three layouts or race situations. **Fail:** most testers restart after damage, or crash because they "couldn't see it". Allow two rounds of tuning, then drop it.

## Full build plan

| Stage | Adds | Time *[J]* | Parallel sessions |
|---|---|---|---|
| 0. Prototype | The page above | 1–2 weeks | None. One person owns feel |
| 1. Speed proof | 20 km of streamed rock, 12 craft, the look, Electron build with overlay, Deck test | 3 weeks | Renderer / terrain / desktop build |
| 2. Tools | Track editor, checks, bots, rival audit | 4 weeks | Editor / bots / rivals |
| 3. Demo | 4 layouts, 3 hulls, 21 parts, mini-season, sound, menus and rebinding | 5 weeks | Tracks / garage / sound / menus |
| **Gate** | Release the demo. Compare plain shops with twist 1. Continue only if testers replay it and wishlists support the cost | 2–4 weeks | None |
| 4. Content | Regions 2–6, all rivals and parts, the season system | 5–6 months | One session per region; one for economy |
| 5. Finish | The Long Fall, balance, translation, performance, accessibility | 2–3 months | Testing / fixes / store |
| Later | Split-screen, shared tracks, more ghosts | After launch | Separate |

Handling numbers are frozen after stage 1. Changing them later would invalidate every track.

[aero]: https://store.steampowered.com/app/2160360/Aero_GPX/
[aero-notes]: https://niklasnotes.com/dashboard/game/53687/aero_gpx
[aero-reviews]: https://steamcommunity.com/app/2160360/reviews/?browsefilter=toprated
[antigrav]: https://en.wikipedia.org/wiki/Antigraviator
[blur-study]: https://people.csail.mit.edu/lavanya/motionblur.html
[bng]: https://store.steampowered.com/app/473770/BallisticNG/
[critpoints]: https://critpoints.net/2016/11/24/feeling-of-speed/
[dart]: https://store.steampowered.com/app/2401910/Dart_Racer/
[distance]: https://store.steampowered.com/app/233610
[ep1-gr]: https://www.gamesradar.com/the-making-of-star-wars-episode-1-racer
[ep1-heat]: https://www.speedrun.com/swe1r/guides/9sebr
[ep1-kotaku]: https://kotaku.com/why-star-wars-episode-1-racer-is-still-one-of-the-best-1825776221
[ep1-speed]: https://www.speedrun.com/swe1r/guide/z7c03
[ep1-steam]: https://store.steampowered.com/app/808910/STAR_WARS_Episode_I_Racer/
[ep1-tas]: https://tasvideos.org/7026S
[ep1-te]: https://www.timeextension.com/features/the-making-of-star-wars-episode-1-racer-maybe-we-cant-make-a-great-racing-game-but-we-can-make-an-excellent-toy
[ep1-wiki]: https://en.wikipedia.org/wiki/Star_Wars_Episode_I:_Racer
[euro300]: https://wpnews.pro/news/we-built-a-3d-racing-game-in-the-browser-and-it-has-to-run-on-a-300-euro-pc
[ff-fast]: https://www.unrealengine.com/developer-interviews/how-formula-fusion-nailed-the-feeling-of-fast
[filmstories]: https://filmstories.co.uk/features/wipeout-modern-racers-continuing-its-anti-grav-legacy/
[fov-study]: https://eudl.eu/doi/10.1007/978-3-319-55834-9_14
[gal-faults]: https://onestar.sh/r/orm3x-star-wars-galactic-racer-what-players-fault-well
[gal-feel]: https://starwarsgalacticracer.com/?p=2798
[gal-length]: https://showgamer.com/en/guides/6420-vremya-prohozhdeniya-star-wars-galactic-racer-skolko-chasov-zanimaet-igra
[gal-ops]: https://www.operationsports.com/star-wars-galactic-racer-is-already-leaning-towards-simulation-heres-how-far-it-should-go/
[gal-roundup]: https://gamedaily.com/games/star-wars-galactic-racer-review-roundup
[gal-stats]: https://steamstatistics.com/games/star-wars-galactic-racer
[gal-wiki]: https://en.wikipedia.org/wiki/Star_Wars:_Galactic_Racer
[gameai]: https://www.gameaipro.com/GameAIPro/GameAIPro_Chapter38_An_Architecture_Overview_for_AI_in_Racing_Games.pdf
[gx]: https://tasvideos.org/GameResources/GC/FZeroGX
[hover-thread]: https://discussions.unity.com/t/how-in-the-world-were-the-physics-in-f-zero-x-done/517187
[mrdoob]: https://webgpu.com/showcase/starter-kit-racing-mrdoob-threejs-track-editor/
[multiplier]: https://www.steampageanalyzer.com/blog/indie-game-sales-statistics
[pacer]: https://en.wikipedia.org/wiki/Pacer_(video_game)
[ph-cliff]: https://polyhaven.com/a/cliff_side
[ph-rock]: https://polyhaven.com/a/rock_face_03
[polyhaven]: https://polyhaven.com/license
[pure]: https://gamedeveloper.com/design/the-pure-advantage-advanced-racing-game-ai
[r2-steam]: https://store.steampowered.com/app/1799930
[r2-tech]: https://tech-gaming.com/redout-2
[r2-vapor]: https://vaporlens.app/app/1799930/redout_2.md
[r2-wccf]: https://wccftech.com/review/redout-2-difficulty-or-rubberband-ai-at-its-worst/
[sonniss]: https://gamefromscratch.com/sonniss-27-5gb-sound-effect-giveaway-at-gdc-2024/
[threejs-steam]: https://www.summerengine.com/make-great-games/threejs-game-on-steam
[trackdesign]: https://gamedeveloper.com/design/a-rational-approach-to-racing-game-track-design
[twinjet]: https://store.steampowered.com/app/1998220
[valve]: https://partner.steamgames.com/doc/gettingstarted/contentsurvey
[webgpu-slow]: https://discourse.threejs.org/t/webgpurenderer-2x-slower-cpu-and-5-10x-slower-first-frame-than-webglrenderer-on-many-mesh-scenes-r183-same-on-both-backends/91904
[wipeout]: https://phoboslab.org/log/2023/08/rewriting-wipeout
