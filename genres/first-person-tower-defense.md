# First-person tower defense

You walk the map, build and shape a maze by hand, and fight beside what you built. Researched 24 December 2026, using the full budget of 80 web calls.

## Verdict: go to a prototype, not yet to a full build

**For**
- **Players have asked for this game for 13 years and mostly got something else.** Sanctum 2 cut the mazing and tower count. One launch-week thread says "towers need to be the star of the show" ([thread](https://steamcommunity.com/app/210770/discussions/0/828939163657078858/)). Orcs Must Die! Deathtrap capped barricades and got the same anger in 2025 ([reviews](https://steamcommunity.com/app/2273980/reviews/?browsefilter=toprated)).
- **The genre sells.** Sanctum sold 180,000 copies in about four months ([Wikipedia](https://en.wikipedia.org/wiki/Sanctum_(2011_video_game))). Dungeon Defenders passed one million in about four months ([Wikipedia](https://en.wikipedia.org/wiki/Dungeon_Defenders)).
- **It suits this team.** Machines and walking stone need no character artist, and the simulation is cheap enough for a browser (measured below).

**Against**
- **Small first-person attempts did badly.** DOTFI (first or third person, in a vehicle) has 58% of 46 reviews ([Steam](https://store.steampowered.com/app/694480/DOTFI/)), Blood And Zombies 58% of 294 ([Steam](https://store.steampowered.com/app/1739880/Blood_And_Zombies/)). I found no recent small-team hit in first person.
- **Fans play this with friends.** One review says "a lot of the magic from co-op" is lost without a group ([MonsterVine](https://monstervine.com/2025/08/orcs-must-die-deathtrap-review/)). We ship solo.
- **A direct rival is close.** MALMORT, a first-person tower defense with a demo out now, is planned for Q1 2027 ([Steam](https://store.steampowered.com/app/5392430)).

**Stop if** the owner, playing the grey-box prototype, doesn't choose to rebuild part of his maze between waves.

Labels: **[calc]** my arithmetic or script. **[judgement]** my opinion. **[memory]** not checked. **[est]** estimate. Every number in the game plan and prototype is a [judgement] starting value.

**Limits of the evidence**
- Most Steam pages were stored copies, days to weeks old. Counts and prices may have moved.
- The complaint sample leans negative: I read Sanctum 2's *negative* reviews and Deathtrap's *most helpful* ones, plus launch-week forum threads.
- No review text was available for the two small flops or for Rogue Tower, so their causes are inferred.
- **Recent releases fall short of the brief.** I wanted three from the last 12 months. Wartide is confirmed out; MALMORT has only a demo, and Jarred Defense's release is unconfirmed.
- Three pages failed or were blocked: the three.js WebGPU manual, an asset-pack comparison, and a search for Valve's AI rules. Those parts rest on secondary sources or memory and say so.

## Answers to the owner's questions

### 1. How much should the player's own damage matter?

| Game | What it chose | What players said |
|---|---|---|
| Sanctum | Three guns. You "become actively involved in dealing out a large amount of damage yourself" ([Destructoid](https://www.destructoid.com/reviews/review-sanctum/)) | Remembered as the better balance: "Sanctum 1 was tower defense with some FPS. Now we have a FPS with some TD" ([thread](https://steamcommunity.com/app/210770/discussions/0/828939163727023860/?ctp=6)) |
| Sanctum 2 | Loadouts and perks, 10 towers at launch | Forum users put the player at 60–90% of damage ([QT3](https://forum.quartertothree.com/t/sanctum-2-more-hilbert-curves/72548?page=2)). A 101-hour player: one build "can do more damage than all your towers combined" ([reviews](https://steamcommunity.com/app/210770/negativereviews/?l=english&browsefilter=toprated&snr=1_5_9_&p=1)). One dissenter: "My towers actually did MORE damage than I did" ([thread](https://steamcommunity.com/app/210770/discussions/0/828939163657078858/)) |
| Orcs Must Die! Deathtrap | "Traps deal a ton of damage"; abilities support traps better than the basic attack does ([Vice](https://www.vice.com/en/article/orcs-must-die-deathtrap-combines-tower-defense-with-roguelikes-so-we-combined-a-review-with-an-interview/)) | The other failure: the main weapon "does terrible damage" and spike traps do 350 against a 30,000-health ogre ([reviews](https://steamcommunity.com/app/2273980/reviews/?browsefilter=toprated)) |
| Thronefall | Hero attacks automatically; positioning and one active ability are the skill | Added because watching the night phase in Kingdom felt idle ([Game Developer](https://gamedeveloper.com/design/mastering-minimalism-and-layering-complexity-with-strategy-game-thronefall)) |
| Bloons TD 6, Element TD 2 | You mostly place and upgrade [memory] | 97% of 235,339 and 90% of 1,661 ([BTD6](https://store.steampowered.com/app/960090/), [ETD2](https://store.steampowered.com/app/1018830/Element_TD_2__Tower_Defense/)) |

**Decision: towers do 70–80% of damage on Normal, the player 20–30%.** No game published a target share, so this is [judgement]. Players hated both extremes: a gun that makes towers pointless, and a gun that feels useless.
- Hand tools never get flat damage upgrades. They get stronger through towers: they crack armour, mark targets and set up tower combos.
- The gun must feel strong on *one* target. Towers own crowds.
- Show the split after each wave: damage by tower, by maze section, by you.
- Two bots enforce it. A shooter with no towers must lose by wave 5 of 10. A good maze with no player must get about two thirds of the way through a Normal map.

### 2. Planning a whole map from the ground

- Sanctum's Tab key opened an overhead map and let you teleport to special lift blocks ([preview](https://www.destructoid.com/preview-sanctum/)). The complaint: "you can't build in this view; a feature that beta players request often" ([review](https://www.destructoid.com/reviews/review-sanctum/)).
- Sanctum 2 players asked for more warning. One missed seeing "up to 5 waves ahead" ([thread](https://steamcommunity.com/app/210770/discussions/0/828939163657078858/)).
- Build timers hurt. "It hardly gives you enough time to walk across the map" ([review](https://steamcommunity.com/app/210770/negativereviews/?l=english&browsefilter=toprated&snr=1_5_9_&p=1)). Deathtrap removed its 30-second timer to allow more planning ([Vice](https://www.vice.com/en/article/orcs-must-die-deathtrap-combines-tower-defense-with-roguelikes-so-we-combined-a-review-with-an-interview/)).

**Decision**
- **Tab lifts the camera to an overview where you can do everything**: place, move, sell, upgrade. Never make the player walk to plan.
- **Walking has its own reward.** From the ground you build at arm's length, check firing lines and ride the hoist cable between towers. No stat bonus for hand building, or it becomes a chore.
- **Ghosts show consequences**: footprint, range cut by real walls, and the enemy path before and after with the change in seconds ("+6 s").
- **An illegal block is refused before you pay**, with the sealed route drawn in red.
- **The path is drawn on the ground as chalk arrows**, one colour per gate, at all times.
- **Next five waves visible.** No build timer. The player starts the wave.

### 3. Mazes against fixed paths

- **Free mazing was tried and dropped.** Coffee Stain let players choose wall start and end points, then scrapped it half a year in and went back to the first game's grid ([postmortem](https://www.gamedeveloper.com/business/postmortem-sanctum-2)). **Use the grid.**
- **Hard caps are the most hated answer.** Both caps in this study drew the largest pile of complaints. They have defenders: one player says Deathtrap's stops maps collapsing into one killbox ([thread](https://steamcommunity.com/app/2273980/discussions/0/599643064665934828/)).
- **Caps don't even fix it.** Players still found "1 optimal way to place barriers in each map" ([reviews](https://steamcommunity.com/app/2273980/reviews/?browsefilter=toprated)).
- **Players proposed the better lever**: no cap, but a rising price per barricade ([thread](https://steamcommunity.com/app/2273980/discussions/0/599643064665913845/)).
- **Moving the goal helps.** Because the crystal can sit in several places, a level "doesn't have a definitive best maze" ([MonsterVine](https://monstervine.com/2025/08/orcs-must-die-deathtrap-review/)).
- **The opposite works too.** Thronefall took away *what* and *where* and left only *when* ([Game Developer](https://gamedeveloper.com/design/mastering-minimalism-and-layering-complexity-with-strategy-game-thronefall)). That is a different game; ours sells the maze.

**Numbers test [calc].** I had a search program shape 30 walls on a 20×14 grid for one goal, then scored that maze with the best spots for five towers of each kind. Six runs each, 100% is the best score found for that tower.

| Maze shaped for | Path (open floor 25) | Stamping press | Mortar | Long-line lance |
|---|---|---|---|---|
| Longest path | 56 | 82% | 42% | 35% |
| Press | 37 | 98% | 32% | 43% |
| Mortar | 51 | 91% | 74% | 49% |
| Lance | 27 | 61% | 22% | 97% |

- **Tower shapes that want different mazes work, on paper.** The longest maze is not the best for the mortar or the lance.
- **A press-only game has one answer**: long and coiled. At least a third of towers must want something else.
- **Moving the gate matters.** A maze shaped for one gate kept 10–53% of its value at another.
- **But two gates known in advance change little.** For press and lance, one compromise maze kept 94–98% at both. So gates must open mid-map, when steel is limited.
- Limits: the search was weak for the mortar (its own mazes averaged 74% of the best found), a fourth tower gave unstable results and is left out, and nobody shoots back in this model.

**Decision, five levers together**: open grid; rising wall price with full refund between waves; three tower families that want coils, clusters and straights; gates that open mid-map; enemies that read the maze differently (climbers, breakers).

### 4. Counts at launch, and how they combine

| Game | Towers or traps | Enemies | Maps | Other |
|---|---|---|---|---|
| [Orcs Must Die!](https://store.steampowered.com/app/102600/Orcs_Must_Die/) | 19 traps | 11 | 24 | 6 weapons and spells |
| [Sanctum](https://www.destructoid.com/reviews/review-sanctum/) | 8 chosen per level | [10](https://en.wikipedia.org/wiki/Sanctum_(2011_video_game)) | 3, about 4–5 h | 3 weapons |
| [Element TD 2](https://store.steampowered.com/app/1018830/Element_TD_2__Tower_Defense/) | 59 from 6 elements | not stated | 26 | 55 waves, 28 missions, 10 modifiers |
| [Rogue Tower](https://store.steampowered.com/app/1843760/Rogue_Tower) | not stated | not stated | growing path | 400+ cards and upgrades |
| [Bloons TD 6](https://store.steampowered.com/app/960090/) (today) | 25, with 3 upgrade paths each | not stated | 70+ | 17 heroes |
| [MALMORT](https://www.gamingonlinux.com/2026/12/fps-tower-defense-game-with-a-psx-horror-look-malmort-should-be-on-your-radar/) (planned) | about 20 | not stated | not stated | 4 heroes |

I couldn't find launch counts for Bloons TD 6, only today's.

**How they combine**
- **By recipe**: Element TD 2 makes 59 towers from 6 elements. Few parts, many results.
- **By branch**: Bloons allows five steps in one path and two in another ([Wikipedia](https://en.wikipedia.org/wiki/Bloons_TD_6)).
- **By effects on one enemy**: MALMORT pays more for zombies hit by several effects. Orcs Must Die! scores trap combos [memory].
- **What fails**: "Here's 10% extra wall trap damage" ([Deathtrap review](https://steamcommunity.com/app/2273980/reviews/?browsefilter=toprated)).

**Decision**: 14 towers with two exclusive branches each, and four conditions (wet, hot, cracked, bound) that towers apply and others use. Every upgrade changes behaviour, not just a number.

### 5. Hundreds of enemies and shots in three.js

- **One flow field per goal, not one path per enemy.** Tower defense is "all sources, one destination", so a single flood fill from the goal serves everyone ([Red Blob Games](https://www.redblobgames.com/pathfinding/tower-defense/index.html)).
- **Measured [calc]**, in Node on this cloud machine: a flood fill of a 96×96 grid takes **0.12 ms**. One simplified step for 1,500 enemies plus 2,000 shots takes **0.40 ms**. Every ghost block can therefore be tested live. Real game logic will cost several times more.
- **Rendering is the limit, not the simulation.** Details under *three.js pipeline*.
- **Budget 600 enemies on screen.** Orcs Must Die! 3 advertised 400–600 units in a wave as its big feature ([Gamersyde](https://www.gamersyde.com/news_interview_orcs_must_die_3-21725_en.html)).

### 6. What makes players replay maps

- Orcs Must Die! 3 has Endless, Weekly Challenges and Scramble ([Steam](https://store.steampowered.com/app/1522820/Orcs_Must_Die_3/)). Deathtrap dropped endless for its card system and was criticised for it ([reviews](https://steamcommunity.com/app/2273980/reviews/?browsefilter=toprated)).
- Bloons has endless freeplay, a mode with strict limits, bosses and player-made challenges ([Steam](https://store.steampowered.com/app/960090/), [Wikipedia](https://en.wikipedia.org/wiki/Bloons_TD_6)).
- Deathtrap's director wanted replay "outside of perfecting levels and chasing leaderboard scores" ([Vice](https://www.vice.com/en/article/orcs-must-die-deathtrap-combines-tower-defense-with-roguelikes-so-we-combined-a-review-with-an-interview/)). Random upgrades drew complaints: "you can lose games just because you don't get the double barricade card".
- Sanctum 2 players resented getting paid add-ons and no map editor ([thread](https://steamcommunity.com/app/210770/discussions/0/828939163776181025/)).

**Decision**: four difficulties, 12 modifiers you choose yourself, endless on every map, a weekly fixed map, and a map editor. The editor is our own level tool, cleaned up. Random cards stay out of the base game.

### 7. A setting that makes building feel physical

**A mountain hydroelectric works.** Towers are heavy cast-iron machines bolted onto concrete blocks. The enemy is the mountain: stones that get up and walk downhill to smash the turbines. Reasons under *Setting and look*.

## What the genre is

- **By the minute**: read the next wave, place or move something, start the wave, run to the weak spot, watch the maze work.
- **By the session**: one map of 5–25 waves. Sanctum ran 25 waves in just over an hour on Normal ([preview](https://www.destructoid.com/preview-sanctum/)). Dungeon Defenders ran about five ([Wikipedia](https://en.wikipedia.org/wiki/Dungeon_Defenders)).
- **Across the game**: new towers, maps and enemies, then harder rules on known maps.
- **What the hits share [judgement]**: a plan you made, tested in public; damage you can trace to a decision; quick rebuilding after a leak.

## Must-haves

| Must-have | Evidence |
|---|---|
| Towers decide the win | About 12 of 55 Sanctum 2 posts and reviews complain that guns outweigh towers |
| Freedom to build | About 12 of the same 55 complain about tower, slot or block limits |
| Untimed planning | About 5 complaints; Deathtrap removed its timer |
| Build from the overview | Requested "often" by Sanctum's testers |
| Automatic income | About 10 complaints about collecting dropped resources |
| Wave preview and an enemy and tower guide | Missed by several Sanctum 2 players |
| Fair solo scaling | "Just running around like a headless chicken" ([Deathtrap](https://steamcommunity.com/app/2273980/reviews/?browsefilter=toprated)) |
| Variety in what towers *do* | Most traps "just do damage" (same) |
| Endless mode | Missed when removed (same) |
| Mouse options, field of view, pause | A "god awful mouse acceleration" cost Taur a recommendation ([reviews](https://steamcommunity.com/app/1227780/reviews/?browsefilter=toprated)); Sanctum 2's view made one player sick |
| Enough content for the price | Taur's 5–7 hour campaign at $25 was called poor value (same) |

**Settings at launch [judgement]**: field of view 70–110, camera shake off, remapping, colour-blind path colours, 1×/2×/4× wave speed from the overview, save between waves, controller and Steam Deck support.

## Numbers

| Game | Price | Released | Reviews | Sales and team |
|---|---|---|---|---|
| Sanctum | [$14.99](https://www.destructoid.com/reviews/review-sanctum/) | Apr 2011 | [Metacritic 70](https://en.wikipedia.org/wiki/Sanctum_(2011_video_game)) | [180,000 by Aug 2011](https://en.wikipedia.org/wiki/Sanctum_(2011_video_game)) |
| Sanctum 2 | $14.99 | May 2013 | [92% of 4,348](https://store.steampowered.com/app/210770/Sanctum_2/) | [16 developers, 18 months, about 95% of revenue from PC](https://www.gamedeveloper.com/business/postmortem-sanctum-2) |
| Orcs Must Die! | $9.99 | Oct 2011 | [96% of 3,657](https://store.steampowered.com/app/102600/Orcs_Must_Die/) | not found |
| Orcs Must Die! 3 | $29.99 | Jul 2021 | [85% of 4,969](https://store.steampowered.com/app/1522820/Orcs_Must_Die_3/) | not found |
| OMD! Deathtrap | $29.99 | Jan 2025 | [73% of 2,412](https://store.steampowered.com/app/2273980/Orcs_Must_Die_Deathtrap/) | not found |
| Dungeon Defenders | not checked | 2011 | [Metacritic 81](https://en.wikipedia.org/wiki/Dungeon_Defenders) | [over 1M by Feb 2012](https://en.wikipedia.org/wiki/Dungeon_Defenders) |
| Thronefall | [$7](https://newsletter.gamediscover.co/p/deep-dive-how-thronefall-went-minimal) | Aug 2023 (early access) | not checked | [2 named developers; 315,000 in two months](https://newsletter.gamediscover.co/p/deep-dive-how-thronefall-went-minimal); [headline: over 1M later](https://www.berlin.de/gamescapital/news/indie-success-thronefall-crosses-million-copy-mark-1595051.en.php) |
| Gnomes | not checked | Apr 2025 | "Overwhelmingly Positive" | [2 people, 10 months, $367,484 gross](https://www.gamesradar.com/games/strategy/2-devs-spent-10-months-making-a-roguelike-tower-defense-game-and-its-soaked-up-over-usd360-000-on-steam-as-players-construct-impossibly-dense-labyrinths-for-the-gnome-gods) |
| Rogue Tower | $14.99 | Jan 2022 | [80% of 4,400](https://store.steampowered.com/app/1843760/Rogue_Tower) | not found |
| Element TD 2 | $14.99 | Apr 2021 | [90% of 1,661](https://store.steampowered.com/app/1018830/Element_TD_2__Tower_Defense/) | [5 listed](https://www.eletd.com/press) |
| The Riftbreaker | not checked | Oct 2021 | [91% in week one](https://www.gamepressure.com/newsroom/the-riftbreaker-with-impressive-sales-results-and-roadmap/ze3b54) | [over 200,000 in about a week](https://www.gamepressure.com/newsroom/the-riftbreaker-with-impressive-sales-results-and-roadmap/ze3b54) |
| Mindustry | free source, GPL-3.0 | – | – | [29.5k GitHub stars](https://github.com/anuken/mindustry) |

Review counts are English-only on most of these pages. I give no sales estimate from review counts, because the usual multipliers vary too much.

**Our target [judgement]**: $14.99, 12–15 hours for the campaign on Normal, 40+ hours for people who like it. Something new every 10–15 minutes in the first three hours.

## Praise and complaints

**Sample, about 105 posts**: 45 forum posts and 10 negative reviews of Sanctum 2, 10 top reviews and about 30 forum posts of Deathtrap, 10 top reviews of Taur. Counts are rough and overlap.

| # | Complaint | Count | Game |
|---|---|---|---|
| 1 | Tower, slot or wall limits | ~22 | both |
| 2 | Guns outweigh towers | ~12 | Sanctum 2 |
| 3 | Collecting or sharing resources | ~10 | Sanctum 2 |
| 4 | Too little content, or too dear | ~10 | all three |
| 5 | Upgrades that are only percentages, or slow to earn | ~6 | Deathtrap |
| 6 | Luck decides upgrades | ~5 | Deathtrap |
| 7 | Solo play poorly scaled | ~5 | Deathtrap |
| 8 | Build timer | ~5 | Sanctum 2 |
| 9 | Weak planning view, wave warning or guide | ~5 | Sanctum 2 |
| 10 | Weak weapon or melee feel | ~5 | both |

| # | Praise | Count | Game |
|---|---|---|---|
| 1 | My maze and tower choices decided it | ~4 | Sanctum 2 |
| 2 | Each tower matters more when there are fewer | ~3 | Sanctum 2 |
| 3 | Movement and gun feel | ~3 | Sanctum 2 |
| 4 | The mix of genres itself | ~3 | Taur, Sanctum 2 |
| 5 | A strong gun you aim yourself | ~2 | Taur |
| 6 | Developers listened | ~2 | Deathtrap, Taur |
| 7 | Easy-going, forgiving play | ~2 | Taur |
| 8 | Enemies that attack you | 1 | Sanctum 2 |
| 9 | Funny enemy deaths | 1 | Deathtrap |
| 10 | Goal can move, so no fixed best maze | 1 | Deathtrap (press) |

The praise table is weak evidence. I never got a positive-review sample for Sanctum 2 or the first Orcs Must Die!.

## Why the flops flopped

- **Sanctum 2 at launch, then recovery.** User score 3.3 in launch week ([QT3](https://forum.quartertothree.com/t/sanctum-2-more-hilbert-curves/72548?page=2)), 92% on Steam today. Within days the cap went from 10 to 15 and towers got stronger. The studio says console limits forced the caps, and that it fixed bugs while ignoring complaints about play ([postmortem](https://www.gamedeveloper.com/business/postmortem-sanctum-2)). **Lesson: the mix can win people over, but a sequel that takes away building gets punished.** Test the economy with outsiders early.
- **Deathtrap, 73% against 96% for the first game.** More systems, fewer walls, upgrades by luck, maps tuned for four. The first game had 24 maps; one reviewer counted about five at the start here.
- **DOTFI (58%) and Blood And Zombies (58%)** against Sanctum. Both are shooters that also have turrets, with 7 turret types in one and "over fifty" zombie types in the other. I couldn't read their reviews. My guess [judgement]: building didn't decide anything.
- **Full Manual Tower Defense**: first person, free, hands-on towers with power limits, 82% but only 17 reviews ([Steam](https://store.steampowered.com/app/3224320/Full_Manual_Tower_Defense/)). First person alone doesn't bring people in.
- **This Isn't Just Tower Defense** (59% of 126, [Steam](https://store.steampowered.com/app/3653600/This_Isnt_Just_Tower_Defense/)) added power and production chains. A warning for twist 3.

## What the hits changed

| Game | Kept | Changed | When |
|---|---|---|---|
| Sanctum | Waves, grid maze, upgrades | You stand inside it with a gun | From the start, as far as I found |
| Orcs Must Die! | Waves, choke points | Traps on floors, walls and ceilings; physical comedy [memory] | not found |
| Dungeon Defenders | Waves, tower limits | Hero classes, loot, co-op | not found |
| Thronefall | Day and night, waves | Fixed building spots; you choose only when | During development: build freedom was taken out |
| Rogue Tower | Classic towers | The path grows and you steer it | not found |
| Element TD 2 | Mazes and waves | Towers from combined elements | Carried over from older mods |
| Bloons TD 6 | Fixed paths | Depth per tower, then years of updates | 57 major updates by Oct 2026 |
| The Riftbreaker | Base and waves | A mech you drive, and huge swarms | not found |

## Already out there

- **Sanctum 1 and 2** are still the closest. The first is short (three maps at launch). The second has less mazing. Neither is recent.
- **Eternal Rift Defense** ([Steam](https://store.steampowered.com/app/4404570)), missed by the study and added in review: out 27 October 2026 at $9.99. You build mazes and fight beside towers in 3D, solo or 4-player, but in third person. It has about one review, so open mazing alone doesn't sell the game.
- **MALMORT** ([Steam](https://store.steampowered.com/app/5392430)): first person, about 20 traps and turrets with upgrade trees, two-player co-op. You build **wooden walkways on stilts**, so it touches path-building too. Its demo had no reviews on 24 December. Play it before building.
- **Encave** ([article, secondhand](https://gameishard.gg/encave-trailer-shows-tower-defense-layouts-being-destroyed-in-real-time)): announced, no date. A shooter where enemies break walls and find new routes.
- **Jarred Defense** ([press release](https://www.gamespress.com/Old-school-tower-defense-modern-problems-and-a-cat-who-is-absolutely-j)): solo-made maze builder, planned for Q3 2026, not in first person. I didn't confirm its release.
- **Wartide** ([Steam](https://store.steampowered.com/app/4303660/Wartide/)): October 2026, $4.99, 83% of 36. Isometric.

**Is someone already doing it well?** Not that I found: no current game offers open, uncapped mazing in first person with towers as the star. Sanctum 1 came nearest, 15 years ago.

**Against `round-shooter`**: that study had no file in the repo yet. The line to hold: here you can pause and plan without limit, the map is yours to reshape, and a player who never fires should still get far.

## How the best ones feel

I found almost no published movement, camera or timing values. What I did find:
- **Pace**: Sanctum, 25 waves in just over an hour. Sanctum 2, 6–10 waves with about four wall pieces each ([QT3](https://forum.quartertothree.com/t/sanctum-2-more-hilbert-curves/72548?page=2)).
- **Scale**: 22 solo barricades in Deathtrap after launch-week changes, up from 16; 400–600 units per wave in Orcs Must Die! 3.
- **3D matters**: in Sanctum, towers cannot shoot through blocks ([preview](https://www.destructoid.com/preview-sanctum/)). Height and sight lines become part of the maze.
- **Danger**: Sanctum's enemies only push you around. A Sanctum 2 player praised enemies that attack you.
- **Feedback can fool everyone**: Sanctum 2 shipped a tower whose ability changed only the visuals. Staff and testers missed it while players argued about it ([postmortem](https://www.gamedeveloper.com/business/postmortem-sanctum-2)). Automated checks must prove every upgrade does something.

**Our starting values [judgement]**: walk 6 m/s, sprint 9, jump 1.6 m, hoist cable 18 m/s, eye height 1.7 m, field of view 90. Placement: ghost snaps in under 50 ms, the part drops for 0.25 s, one hammer blow seats it, with 0.1 s of camera kick, dust, and a pitch that rises with each block in a row.

## Setting and look

- **Worn out [judgement]**: fantasy castles with orcs, clean sci-fi arenas, zombies, plain low-poly pastel. MALMORT already has horror in a swamp.
- **Open [judgement]**: civil engineering. I didn't search widely for a rival in this setting.
- **Capsules and clips**: I didn't do a proper capsule comparison. Encave's and MALMORT's coverage both lead with structures and a crowd in one frame. Ours should too: a maze seen from inside, a giant press coming down, stone bursting.

**The look: "wet concrete, red primer, hard sun".** Board-marked concrete, red-oxide steel, zinc and brass, chalk marks on every surface, cold mountain light with long shadows, real mist in the valley. Enemies are pale limestone with glowing ore seams, so they stand out from red machines and grey walls.

**Why it fits us**
- Machines are boxes, cylinders, gears and pistons. Code can model and animate them.
- Stones walk as separate rigid pieces. No skinned characters, no faces, no voices.
- Death is satisfying and cheap: they fall apart into their own pieces.
- Up close, every machine shows how it works: belts run, springs load, shells feed.

## Base game plan

Working title: **Headrace** (the channel that feeds a turbine). Name not checked for conflicts.

**Setting.** A half-built power scheme in a high valley. Blasting has woken the mountain, and after each storm the stones come down. You're the last fitter on site.

**Goal.** Keep five stations running until the line to the valley is live.

**One map, 25–35 minutes**
1. Survey: see the terrain, gates, turbine and next five waves.
2. Build, untimed. Lay concrete blocks to shape the route, set machines on top.
3. Wave, 60–120 seconds. Fight, repair, overdrive. You can still build, but the crane takes 4 seconds.
4. Report: damage by machine, by maze section, by you, and where leaks came from.
5. After waves 4 and 7 something changes: a gate opens, a wall falls, or a turbine starts elsewhere.
6. Wave 10 is a boss that walks your whole maze.

**Money.** Steel arrives by itself, from waves and kills. Each block costs a little more than the last. Full refund between waves, 70% during one.

**Your part in a fight**
- **Rivet gun**: cracks armour and marks targets for machines.
- **Hammer**: knocks a stone back or off a ledge, and seats machines.
- **Overdrive**: hold a machine's lever for up to 4 seconds to double its speed. It overheats if you're greedy.
- **Hoist cable**: ride between any two machines.
- Stones can knock you down. You come back in 5 seconds; the maze goes on without you.

**14 machines, two exclusive branches each**

| Family | Wants | Machines |
|---|---|---|
| Coil | Path wrapped around it | Press, steam vent, flywheel saw, magnet |
| Cluster | Bends and crowds at a distance | Mortar, tar thrower, blasting charge, hailer |
| Straight | Long clear lines | Lance, water cannon, rail cart |
| Support | A good neighbour | Belt drive, survey lamp, crane arm |

**Four conditions**: *wet* (slower, carries current), *hot* (armour softens), *cracked* (next heavy hit doubles), *bound* (held together). Hot plus wet shatters armour. Each machine applies or uses at least one.

**16 enemies**: pebble swarm, boulder, slab (shield in front), roller (fast on straights), climber (goes over single blocks), breaker (smashes the block that delays it most), splitter, ore-bearer (heals), mud (puts out heat), geode (reflects lances), flint (explodes), drift (flies a fixed line), burrower, pillar, carrier, thief of steel. Plus **5 bosses**, one per station.

**15 maps**: five stations with three each — quarry, dam wall, tunnel, pylon ridge, turbine hall.

**Progression.** Each map unlocks a machine, branch or tool within minutes. No percentage upgrades. Bring 7 of 14 machines to a map.

**After the campaign**: four difficulties, 12 modifiers, endless, weekly map, editor with shared codes.

**First 10 minutes**
- 0:00 You stand by a turbine. One stone walks down an empty floor. You shoot it.
- 1:00 Twenty come. You can't stop them all. Drop your first block; the chalk path bends.
- 2:30 First press. The path runs past it, the stones burst.
- 4:00 Tab: the whole yard from above. Make a coil, watch the seconds rise.
- 6:00 Mortar unlocks. It can't hit close, so the coil isn't enough.
- 8:00 The second gate opens. Your maze is half wrong. Rebuild it at full refund.
- 10:00 First win and the damage report.

**Ending.** In the turbine hall the mountain itself comes, a boss as tall as the dam. It walks a maze built across all three final areas. The line goes live, the valley lights up, endless unlocks.

## Twists

All four sit on the finished base.

| Twist | What it changes | Leaves alone | Finding behind it | Closest game | Compare with plain |
|---|---|---|---|---|---|
| **1. Spoil** (best) | Dead stones stay as rubble and slow or bend the path. Crush it for steel, push it into a wall, or let it pile up. | Machines, waves, tools | Players settle on one barricade layout per map. Fits the `spoils` and `leftovers` concepts. | Encave, where enemies *remove* walls; here kills *add* them | Same map and waves, rubble on or off. Count layout changes per map and whether players aim their kills. |
| **2. Sluice** | Once per wave you flood the maze. Water runs down your own channel, pushing and wetting stones. | Building, economy | Physics that fits the setting; a long maze drains slowly, a straight one hits hard | None checked | On or off; see if maze shape changes |
| **3. Line shaft** | Machines draw power from a waterwheel through shafts laid on the same blocks | Combat | Full Manual Tower Defense uses power limits; This Isn't Just Tower Defense's 59% is a warning | Those two, Mindustry | Same steel; does planning feel richer or fussier? |
| **4. Moving turbine** | The generator is on rails. After waves 4 and 7 you choose where it stops. | Everything else | Praise for a movable crystal in Deathtrap | Deathtrap | Fixed or moving goal; count distinct winning mazes |

**Why Spoil**: it attacks the genre's best-documented design problem and makes *where* things die matter. It also shows well in a clip.
**Its danger**: piles could seal the maze or reward one kill spot. Rule: rubble only adds walking cost, and a full heap becomes a ramp that stones climb.

## Systems and algorithms

| Hard part | How it's done elsewhere | Copy for us |
|---|---|---|
| Routes | One flood fill from the goal, enemies follow the slope, blended between cells ([Red Blob](https://www.redblobgames.com/pathfinding/tower-defense/index.html)) | One weighted field per goal and per enemy type (walker, climber, breaker) |
| Legal placement | Not covered by that source | Test fill with the ghost included; refuse if any gate or living enemy is cut off [judgement] |
| Crowds | The Riftbreaker dropped 3 ray tests per creature for separation and cohesion forces ([Game Developer](https://www.gamedeveloper.com/design/the-puppet-master---the-development-of-the-ai-system-for-the-riftbreaker)) | Spatial hash and separation; hard limit against walls |
| Target choice | Riftbreaker's groups get orders: player, power, defences, or other buildings | Each enemy type has one stated target |
| Slow frames | Riftbreaker gives game state 33 ms and slows the game rather than skipping ([EXOR](https://www.exorstudios.com/blog/rb-optimization)) | Fixed 30 steps a second, drawn smoothly in between |
| Shots | not found | Slow shots live in flat arrays and test against the spatial hash; fast ones are instant line checks through grid cells [judgement] |
| Machine aiming | not found | Re-target 5 times a second, spread across frames; pick by first, strongest or most-crowded [judgement] |
| Range preview | not found | Test sight to each grid cell once per placement and store it. Combat reuses the result. [judgement] |

Mindustry is open source and worth reading for enemy routing, but it is GPL-3.0. **Learn from it, don't copy code.** I didn't read its pathfinding file.

## three.js pipeline

- **Evidence it can ship**: Savanna Sam is a 3D three.js action game packaged for Steam with Electron; its maker says it runs on Steam Deck ([forum](https://discourse.threejs.org/t/3d-action-browser-game-made-with-three-js-savanna-sam/81902)). It is the only one I confirmed. I found no three.js game with crowds this size on Steam, which is a real gap.
- **Renderer**: start with WebGL 2. Nothing in the budget needs GPU compute. WebGPU stays a later option; I couldn't open its manual page to check its state.
- **Enemies**: one merged mesh per type, each vertex tagged with its rigid piece. The vertex shader works out the walk from a phase value, so each type is one draw call. If we ever need skinned characters, [three-vat](https://github.com/MikeFernandez-Pro/three-vat) (MIT) bakes animation to textures: a 500-robot demo runs in 3 draw calls. It is young (5 stars) and publishes no frame rates.
- **Machines**: instanced parts moved by shader; only the one you're touching gets full detail.
- **Shadows**: one sun. Static shadows are redrawn only when you build. Far enemies get blob shadows.
- **Physics**: none for enemies. A capsule against grid boxes for the player. Rubble is faked in the shader.
- **Levels**: grid data plus terrain, from our editor, saved as JSON.
- **Sound**: Web Audio, at most 32 voices, crowds merged into loops.
- **Saving**: local file on desktop, IndexedDB in the browser, between waves.
- **Steam**: Electron with steamworks.js. One vendor guide warns that the overlay needs steady frames and early testing, and that the usual setup loosens Electron's security, so load only packaged files ([Summer Engine](https://www.summerengine.com/make-great-games/threejs-game-on-steam)).

**Frame budget [judgement]**, 60 frames a second on a mid-range laptop at 1080p. Must be measured in the prototype:

| | Budget |
|---|---|
| Enemies on screen | 600 (stress test 1,500) |
| Shots | 500 simulated, 2,000 sparks |
| Draw calls | 300, shadows included |
| Triangles | 1.5 million, shadows included; 400 per enemy, 80 when far |
| Simulation | 3 ms average |
| Machines | 60 |

## Tools we must build

1. **Map editor**: terrain, gates, goals, wave list. It ships as a feature.
2. **Tuning panel**: every number live, saved to a file.
3. **Maze bot**: grows out of this study's script. Finds the best layout per map and machine set. **Fails a map if one layout wins with every set.**
4. **Player bots**: shooter only, builder only, both.
5. **Upgrade checker**: runs each branch with and without its effect, so nothing ships that only looks different.
6. **Machine and stone generator**: parts from parameters, with a turntable view.
7. **Stress scene**: 1,500 stones, 60 machines, frame graph.

## Art and sound sources

| Need | Source | Licence |
|---|---|---|
| Machines, stones, blocks | Our generator | Ours |
| Grey-box stand-ins | [Kenney Tower Defense Kit](https://kenney.nl/assets/tower-defense-kit), 160 assets | CC0, checked |
| Concrete, rock, metal surfaces; sky | [Poly Haven](https://polyhaven.com), [ambientCG](https://ambientcg.com) | CC0 [memory], check before use |
| Impacts, machines, rockfall | Sonniss GDC audio bundles | Royalty-free [memory], check, including its terms on AI |
| Music | A commissioned composer, or licensed tracks | Budget needed |

**Code can't do these well**: metal and stone impact sounds, music, the store capsule. Spend money there first.

## First prototype

**The one question: after wave 4, does the owner *want* to go back and rebuild his maze, or does he just shoot?**

One HTML page, three.js from a CDN, grey boxes, no menus, no saving, no sound beyond four synthesised noises.

**Controls**

| Input | Action |
|---|---|
| WASD, Shift, Space | Move 6 m/s, sprint 9, jump 1.6 m |
| Mouse 1 | Rivet gun, or place when building |
| Mouse 2 | Sell (full refund between waves) |
| 1, 2, 3, 4 | Block, press, mortar, lance |
| Q | Back to gun |
| E, held | Overdrive the machine you look at: double speed, 4 s, then 8 s rest |
| F | Hoist to the machine you look at, 18 m/s |
| Tab | Overview, with full building |
| Enter | Start wave |

**Map**: 24×16 cells of 2 m, flat. Column 0 is west, row 0 is north.
- Turbine at (23, 8), 20 health. Pebble costs 1, boulder and slab 3, boss 20.
- Gate A at (0, 2) from wave 1. Gate B at (0, 13) from wave 5, shown from the start as "opens at wave 5".
- Fixed rock at (8, 6)–(9, 9) and (16, 3)–(17, 5). Can't build on it; blocks sight.
- Blocks are 2.5 m high. Machines go only on blocks. You can walk on top.
- Movement is 4-way on the flow field, smoothed between cells.

**Building**: start with 550 steel, plus 100 per wave cleared. A block costs 10, and each one standing adds 1.

| Machine | Cost | Range | Hit | Every |
|---|---|---|---|---|
| Press | 100 | 3 m around | 25 to all | 1.5 s |
| Mortar | 140 | 6–14 m, over walls | 40, 3 m splash | 2.5 s |
| Lance | 120 | 20 m line, blocked by blocks and rock | 60 to all in line | 3 s |

The mortar fires over walls; the lance aims down the most crowded line. No upgrades yet. **Rivet gun**: 8 damage, 5 a second, 30 shots, 1.4 s reload. A boulder hit by 5 rivets is cracked: the next machine hit doubles.

| Enemy | Health | Speed | Steel | Rule |
|---|---|---|---|---|
| Pebble | 40 | 2.5 m/s | 2 | – |
| Boulder | 200 | 1.8 m/s | 10 | Can be cracked |
| Slab | 120 | 2.2 m/s | 8 | Takes 80% less from the front |
| Boss | 2,500 | 1.2 m/s | 0 | Can be cracked |

| Wave | Pebble | Boulder | Slab | Gate | Total health |
|---|---|---|---|---|---|
| 1 | 12 | – | – | A | 480 |
| 2 | 20 | – | – | A | 800 |
| 3 | 16 | 3 | – | A | 1,240 |
| 4 | 30 | 4 | – | A | 2,000 |
| 5 | 30 | 6 | 6 | **B only** | 3,120 |
| 6 | 50 | 8 | – | A | 3,600 |
| 7 | 60 | 10 | 10 | A and B | 5,600 |
| 8 | 80 | 12 | 12 | A and B, plus boss | 9,540 |

Spawn one every 0.4 s, alternating gates.

**Sanity check [calc]**: the gun does about 32 damage a second counting reloads, so roughly 1,950 in a 60-second wave with perfect aim. That is about all of wave 4 and 20% of wave 8, so shooting alone should fail by wave 5. The starting steel buys 20 blocks and one press. I didn't simulate the whole economy; expect to tune it.

**Must be in**
- Live path preview with the change in seconds. Refuse blocks that seal a gate or trap an enemy.
- Chalk path on the ground, next five waves on screen, damage split after each wave.
- A key that spawns 1,500 stones and shows frame time.

**Read the result**

| What happens | Then |
|---|---|
| Rebuilds by choice around wave 5 or 7, and describes a plan | Go on |
| Adds machines but never moves blocks | Strengthen gate changes, or try *Spoil*, and test once more |
| Stays in the overview all game | First person adds nothing. Stop. |
| Shoots all game and ignores machines | Cut the gun by a third and test once more |

Watch also for a player damage share above 40%, or under 30 frames a second with 600 stones.

## Full build plan

Weeks are [judgement], for one developer with AI sessions.

| Stage | Adds | Weeks | In parallel |
|---|---|---|---|
| 0. Prototype | The page above | 1 | – |
| 1. Feel | Placement, hammer, hoist, stone break-up, sound test | 2 | Maze bot |
| 2. Twist test | *Spoil* on one map, against plain | 1 | Machine generator |
| 3. Foundation | Data format, fixed steps, crowd shader, editor, saving | 3 | Editor / renderer / simulation |
| 4. First station | 3 maps, 6 machines, 6 enemies, 1 boss, final look | 4 | Machines / enemies / maps |
| 5. Demo | First 10 minutes plus one full map, Steam page, outside testers | 2 | Store / polish |
| 6. Content | To 14 machines, 16 enemies, 15 maps, 5 bosses | 10–12 | One session per family or station |
| 7. Replay | Modifiers, endless, weekly map, shared codes | 3 | Yes |
| 8. Release | Balance, controller, Deck, languages, performance | 4 | Yes |

About 30 weeks. Each stage ends with the owner playing, and can end the project.

## Scope

- **In 3 months**: stages 0–5. One station, demo, store page. Not a full game.
- **Cut first**: weekly map, two stations (15 maps to 9), then 14 machines to 10, then shared codes. Nine maps at a lower price beats fifteen thin ones.
- **Never cut**: building in the overview, live path preview, no timer, endless mode.
- **Needs people or money**: impact sounds, music, capsule art, outside testers.
- **Later, not planned**: two-player co-op. Keep the simulation separate from input so it stays possible.

## Risks

1. **First person may add nothing.** If the overview is better for planning, why walk? This is the main risk, and the prototype tests it.
2. **No co-op in a co-op genre.** Expect it to be a common complaint. Don't show friends in any marketing.
3. **One best maze.** Partly answered on paper. Needs the maze bot on every map.
4. **MALMORT or Encave lands first.** Our difference is open mazing and the look. Check both again before stage 3.
5. **Too little content.** Taur's lesson. Price to match.
6. **Crowds in a browser.** The simulation is measured, drawing isn't.
7. **Motion sickness.** Overview swings and hoist rides need a cut-to option.
8. **AI-made content.** According to [a December 2026 guide](https://egmatic.com/blog/steam-ai-disclosure-guide) quoting Valve, art, sound, story and store assets made with AI must be declared, while tools that only make development quicker aren't the focus. It says the form changed in January 2026. **I couldn't open [Valve's own page](https://partner.steamgames.com/doc/gettingstarted/contentsurvey)**; read it before filling in the form. Wartide discloses AI art and has 83% of only 36 reviews, too few to show any effect on sales. Safest: code-made geometry, CC0 surfaces, human sound and capsule art.

## Attack on the plan

**Would a fan pick this over Orcs Must Die! 2, Sanctum 2 and Bloons TD 6, already owned?**
- **On content: no.** Bloons has 70+ maps and eight years of updates. We won't match any of them.
- **On co-op: no.**
- **On open mazing seen from inside: maybe.** None of the three offers it without caps or fixed paths, and it's what the angriest fans asked for.
- **On feel: unknown.** "Building feels physical" is a promise until someone plays it.

**What I changed after this attack**
- Dropped random upgrade cards, a second currency and percentage upgrades.
- Let the overview build everything, although it weakens the case for walking. Players asked for it, and forcing them to walk would only hide the problem.
- Cut the machine list to 14 with real branches.

**Still unsolved**: the strongest reason to be on the ground is the fight, and this design makes the fight secondary. Overdrive, cracking and the hoist are my answer. If they don't make walking worth it, this should be a normal tower defense seen from above, and that market is far more crowded.
