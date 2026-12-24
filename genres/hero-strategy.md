# Hero strategy (single-player 3D MOBA)

You play one hero and direct AI teammates against an AI rival. Researched 24 December 2026, using the full budget of 80 web calls.

**Short answer: a bad bet as pitched, a fair bet as a two-week prototype.**
- **It already exists.** [FastMoBa](https://store.steampowered.com/app/3638980/FastMoBa/) is a $2.50 "fast offline solo MOBA": 8-minute matches, 4 AI teammates "you command", 55 items. Released May 2025, it has **3 reviews**. "Nobody has tried it" is false, and the one full attempt I found barely registered. I can't tell whether the idea or the execution failed.
- **A free 3D rival is due in weeks.** [Alderun II](https://store.steampowered.com/app/5606770/Alderun_II/) calls itself "a hero MOBA in 3D", is free, playable against AI, and is planned for 19 January 2027.
- **The neighbours that sold each kept one half.** Thronefall and Shape of Dreams let you play the hero. Mechabellum, Backpack Battles and Teamfight Manager 2 make you out-plan someone. I found no hit that does both on a MOBA map.
- **What might be worth buying:** not "a MOBA with bots" but **a duel of builds where you see the rival's next purchase and answer it**. In my numbers test, answering the shown purchase won 92 to 98% of simulated three-item duels, against 59 to 79% for the best fixed build. That shows the choice matters on paper, not that it is fun.
- **Do next:** build the grey-box prototype at the end of this file. If the owner doesn't change his build because of the rival, stop.

Labels: **[calc]** my arithmetic or script. **[judgement]** my opinion. **[from memory]** not checked. **[est]** third-party or rule-of-thumb estimate.

**How the evidence was gathered**
- Store pages, makers' interviews, Riot articles, AI papers and engine documentation, read through a page-reading tool. Several were stored copies days or weeks old.
- I read only **40 player reviews**: the 10 shown on one page each for Teamfight Manager 2 and Shape of Dreams (top rated), and Mechabellum and Thronefall (negative only). Treat the review counts as hints.
- Failed pages: the Shot Caller devlog, Riot's depth article, a study of human and AI teammates. Not studied: trailers and capsules.

## Does anyone ship "you fight and you command"?

| Game | You control a hero | You order AI allies | MOBA map | Solo | State |
|---|---|---|---|---|---|
| [**FastMoBa**](https://store.steampowered.com/app/3638980/FastMoBa/) | Implied by the store text, not stated | **Yes**: "Team Call", behaviour settings | Lanes, jungle, minions | Yes | On sale, $2.50, 3 reviews |
| [Alderun](https://store.steampowered.com/app/5329780/Alderun/) | Yes | "Lead an army"; method not described | Three lanes, towers, 5v5 | Yes, also online | Free, planned 16 Nov 2026; my copy predates that |
| [Alderun II](https://store.steampowered.com/app/5606770/Alderun_II/) | Yes, in 3D | "The hero you choose decides how you lead it" | Three lanes, camps | Yes, also online | Free, planned 19 Jan 2027 |
| [The Scouring](https://store.steampowered.com/app/3338950/The_Scouring/) | Yes, in Hero mode | No: AI runs the army | No, base-building RTS | Yes | $24.99, 1,200 reviews, 87% |
| [RTS Hero](https://store.steampowered.com/app/2499940/RTS_Hero/) | Yes, third person | Yes: units can follow you | No, RTS | Yes | Coming soon |
| [Shot Caller](https://thomasng.itch.io/shot-caller) | No: "You never move a hero directly" | Coach: picks, builds, focus, two timeouts | Capture zones, towers, creeps | Yes | On itch.io, about 10-minute matches |
| [PUSH MID](https://store.steampowered.com/app/5097300/PUSH_MID/) | No: "your job is done" once battle begins | Before battle only | Three lanes | Yes | Planned Q4 2026 |
| [MOBA Tactics](https://kss1711.itch.io/moba-tactics/devlog/1795613/moba-tactics-browser-demo-is-here) | No | Draft and game plan | 5v5 | Yes | Browser demo, Nov 2026 |
| [Teamfight Manager 2](https://store.steampowered.com/app/3009300/Teamfight_Manager_2/) | No | Team and personal tactics | Full lanes and jungle | Yes, plus PvP | $19.99, early access |
| [Curse of the Dragonbeast](https://store.steampowered.com/app/4085730/Curse_of_the_Dragonbeast/) | Not stated; turn-based | Not stated | 5v5 on hexes | Yes, plus online | Coming soon, demo |

**Plainly: yes, FastMoBa does, and Alderun may.** Neither store page shows the rival's plan as the centre of the game. That gap is what is left. [Command Heroes](https://store.steampowered.com/app/1571700) also came up in search; I had no calls left to open it.

## What the genre is

There is no settled genre here. The plan borrows from three.

| | Hero action | Plan and watch | MOBA |
|---|---|---|---|
| Models | Thronefall, Shape of Dreams | Mechabellum, Backpack Battles, Teamfight Manager 2 | League, Wild Rift |
| By the minute | Move, use abilities, survive | Buy, place, watch the result | Trade, push, take an objective |
| By the session | A map or a run | Rounds against another plan | One 15 to 40 minute match **[partly from memory]** |
| Across the game | New characters and harder levels | Rank, or new unlocks | Rank |

Backpack Battles is the clearest model of a duel of builds: [first to 10 wins before 5 losses, fights of 10 to 20 seconds](https://en.wikipedia.org/wiki/Backpack_Battles), and a shop between fights.

**What the hits share**
1. **Fewer operations, not fewer decisions.** Thronefall's makers cut unit orders, extra resources and free building placement to ["reduce player operations and headaches"](https://int-magazine.com/interview/paul-schnepf-of-thronefall/). Mechabellum sells ["All strategy, no clickfest"](https://store.steampowered.com/app/669330/Mechabellum/).
2. **A regular moment to decide.** Backpack Battles alternates shop and fight. Mechabellum also works in rounds **[from memory]**.
3. **Builds that change how you play.** Shape of Dreams launched with [eight characters and over 150 skills](https://www.gamemeca.com/en/view.php?gid=1770323).
4. **No need for a full lobby.** Shape of Dreams and Thronefall work alone. Backpack Battles fights saved builds **[from memory]**.

## Must-haves

| Players expect | Evidence |
|---|---|
| **To see why they won or lost** | Three Teamfight Manager 2 reviewers can't tell what stats do, or feel the result was [decided before the fight](https://steamcommunity.com/app/3009300/reviews/?browsefilter=toprated) |
| **More than one good answer** | Five of ten [Thronefall negatives](https://steamcommunity.com/app/2239150/negativereviews/?l=english&browsefilter=toprated) say fixed sites and perks leave few solutions |
| **Allies who obey and don't feed** | In a [2016 Dota thread](https://steamcommunity.com/app/570/discussions/0/392183857618472791), players accept enemy bots but call allied bots the real problem and ask to command them |
| **Direct, modern controls** | Over half of early Shape of Dreams feedback asked for [WASD movement](https://www.gamemeca.com/en/view.php?gid=1770323). Reviewers also want attack-move, camera lock and cooldown sounds |
| **No grind for power** | Six of 40 reviews complain of it, four of them for [Shape of Dreams](https://steamcommunity.com/app/2444750/reviews/?browsefilter=toprated), which eased it after launch |
| **Smooth difficulty** | Thronefall and Shape of Dreams reviewers describe sudden jumps |
| **A solo mode made on purpose** | One [Mechabellum negative](https://steamcommunity.com/app/669330/negativereviews/?l=english&browsefilter=toprated) calls its solo play boring |
| **Low luck** | Four of ten Mechabellum negatives blame it |
| **Speed, undo, clear ranges, full map view** | Thronefall reviewers miss range display, respec, map zoom and command groups |

**Settings at launch [judgement]:** pause anywhere, order-time speed, WASD or click-to-move, controller and Steam Deck, rebinding, text size, reduced motion, colour plus shape for teams, save between matches, match replay timeline.

**Amount of content.** FastMoBa lists 55 items and 25 skills, Curse of the Dragonbeast 130 items and 20 professions, Shape of Dreams 8 characters and 150 skills. Quantity did not save FastMoBa.

## Numbers

| Game | Release | Price | Reviews | Team and time | Sales |
|---|---|---|---|---|---|
| **Thronefall** | EA Aug 2023, 1.0 Oct 2024 **[from memory]** | [$12.99](https://newsletter.pragmaticengineer.com/p/thronefall) | not checked | Two developers; same source | [1M in the first year](https://newsletter.pragmaticengineer.com/p/thronefall) |
| **Shape of Dreams** | Sep 2025 | not checked | not checked | [Four people, 2 years 9 months](https://www.gamemeca.com/en/view.php?gid=1770323) | 1M in 3.5 months; same source |
| **Backpack Battles** | [EA Mar 2024, 1.0 Jun 2025](https://en.wikipedia.org/wiki/Backpack_Battles) | not checked | IGN 6/10 | Two people **[from memory]** | [640K in month one](https://gameworldobserver.com/2024/04/25/backpack-battles-sales-640k-copies-china-top-country), about half in China |
| **Mechabellum** | [1.0 Sep 2024](https://store.steampowered.com/app/669330/Mechabellum/) | $14.99 | 10,235 English, 85% | Not found | [375K to 750K, about $5.6M to $11M gross](https://www.steampageanalyzer.com/games/669330) **[est]** |
| **Teamfight Manager 2** | [EA 25 May 2026](https://store.steampowered.com/app/3009300/Teamfight_Manager_2/) | $19.99 | 886 English, 74%; [2,558 in all, 63%](https://markan.games/games/3009300-teamfight-manager-2/) | [Two brothers](https://en.namu.wiki/w/Teamfight%20Manager%202) | [92K to 489K, middle 204K](https://markan.games/games/3009300-teamfight-manager-2/) **[est]** |
| **9 Kings** | 1.0 Nov 2026 | $19.99 | 11,842 English, 92% | Five people, two years | 400K in month one of EA. All from [`deckbuilder.md`](deckbuilder.md), not rechecked |
| **Bad North** | [2018](https://en.wikipedia.org/wiki/Bad_North) | not checked | Metacritic 65 to 74 | [Two, plus an audio designer](https://medium.com/subpixelfilms-com/a-minimal-brand-of-madness-oskar-st%C3%A5lberg-and-richard-meredith-on-the-development-of-bad-north-514d5cf1a7a1) | Not found |
| **The Scouring** | [EA Aug 2025](https://store.steampowered.com/app/3338950/The_Scouring/) | $24.99 | 1,200, 87% | Not found | 24K to 48K **[est, calc]** |
| **Shot Caller** | On itch.io by [Jul 2026](https://thomasng.itch.io/shot-caller) | Seems free | One rating | One listed author | None |
| **Flop: FastMoBa** | [May 2025](https://store.steampowered.com/app/3638980/FastMoBa/) | $2.50 | 3 | One listed name | 60 to 120 **[est, calc]** |
| **Flop: SUPERVIVE** | Closed [25 Feb 2026](https://theorycraft.helpshift.com/hc/en/3-theorycraft/faq/67-sunset-faq) | Free | not checked | Ex-Riot studio | [Shut about seven months after launch](https://www.pcgamer.com/games/moba/another-moba-gives-up-supervive-developed-by-former-riot-devs-is-closing-in-february-just-7-months-after-it-launched) (headline) |
| **Flop: MOBA Brawl** | [EA Mar 2025](https://store.steampowered.com/app/3357910/MOBA/) | $4.99 | 2 | Small studio | 40 to 80 **[est, calc]** |

- My estimates are reviews x 20 to 40, the multiplier [Steam Page Analyzer uses](https://www.steampageanalyzer.com/games/669330). It is unreliable below about 100 reviews.
- **Last 12 months:** Teamfight Manager 2, 9 Kings 1.0 and Shot Caller. Only the first is both close and commercial. That is thin.
- **Match length:** FastMoBa 8 minutes, Shot Caller about 10, Curse of the Dragonbeast 15 or 45, Wild Rift [15 to 20 at its 2019 reveal](https://dotesports.com/league-of-legends/news/the-differences-between-wild-rift-and-summoners-rift). Ten minutes is normal for a small game.
- **Time between rewards:** no measured figures found. Target: a visible result every 20 to 30 seconds and a purchase every 2 minutes. **[judgement]**

## Praise and complaints

Rough counts from paraphrases of the 40 reviews. Half came from negative-only pages, so compare within a column, not across.

| # | Praise | Count | Complaint | Count |
|---|---|---|---|---|
| 1 | Depth, strategy core | 7 | One best build, or preset choices | 11 |
| 2 | Art style | 7 | Can't see why; unclear numbers or effects | 7 |
| 3 | Co-op with friends | 4 | Grind | 6 |
| 4 | Clever concept | 3 | Poor controls, or can't command units | 6 |
| 5 | Heroes and power fantasy | 3 | Updates that add clutter (Mechabellum's buildings) | 5 |
| 6 | Hard but fair | 3 | AI does silly things (two are jokes) | 5 |
| 7 | Value for money | 3 | Samey levels or enemies | 5 |
| 8 | "One more go" | 2 | Luck decides | 4 |
| 9 | Makes its own stories | 2 | Difficulty jumps | 4 |
| 10 | Developers who respond | 2 | Shrinking player base | 4 |

Mechabellum's critics had played for hundreds of hours. They object to additions that shrank their choices, not to the core.

## Why the flops flopped

Causes are my reading except where a maker is quoted.

- **FastMoBa against Thronefall.** FastMoBa lists features: 55 items, 25 skills, 4 commandable allies. Thronefall offers one picture and one idea, a tiny king defending a tiny castle **[from memory]**. FastMoBa promises League without people, so buyers compare it with League, which is free and has bots.
- **SUPERVIVE against Shape of Dreams.** Both use MOBA controls. One needed lobbies and [could not hold "the attention and excitement of enough players"](https://theorycraft.helpshift.com/hc/en/3-theorycraft/faq/67-sunset-faq). The other works alone and sold a million. This supports the no-live-play decision.
- **MOBA Brawl against Teamfight Manager 2.** Both let you watch heroes fight. MOBA Brawl is Chinese-only and its page says it was last updated over 20 months ago. Teamfight Manager 2 has a career to care about, yet launched to mixed reviews because results looked arbitrary. Its recent reviews [rose to 82% after a patch gave managers more influence, though the overall score stayed near 62%](https://en.namu.wiki/w/Teamfight%20Manager%202).

**Lesson:** sell the duel, not the list, and make cause and effect visible.

## What the hits changed

| Game | Kept | Changed | When |
|---|---|---|---|
| Thronefall | Build, economy, waves | One resource, fixed building sites, few orders | It began as a [deck-building card game, dropped after about three months](https://int-magazine.com/interview/paul-schnepf-of-thronefall/) |
| Shape of Dreams | MOBA stats, kiting, abilities | A solo or co-op roguelike instead of a match | [Branching paths and WASD came from demo feedback](https://www.gamemeca.com/en/view.php?gid=1770323); the demo ran about two years |
| Backpack Battles | Auto-battler rounds | The build is a packed bag | A [demo in June 2023](https://en.wikipedia.org/wiki/Backpack_Battles) had two classes |
| Mechabellum | Unit counters, rounds | Large mech armies and no hand speed | Not found. Later buildings drew complaints |
| Teamfight Manager 2 | Drafting, team management | A full MOBA map | Sequel; match influence restored after launch |
| Bad North | Real-time squads | Tiny islands, [few units and actions](https://medium.com/subpixelfilms-com/a-minimal-brand-of-madness-oskar-st%C3%A5lberg-and-richard-meredith-on-the-development-of-bad-north-514d5cf1a7a1) | Not found |

**Pattern:** take a deep genre, remove most of the operations, keep the planning.

## What makes the decisions

Designers' reasoning first, then what we do with it.

| Source of choice | What designers say | Here | Why |
|---|---|---|---|
| **Counter-items** | Riot worries about ["locked slots"](https://www.leagueoflegends.com/en-gb/news/dev/dev-2024-item-changes/) such as Deathcap, which everyone buys whatever happens. It added an alternative to Void Staff | **Keep, make central** | It is the request: "builds vs builds". Every item must be a plan or an answer. No pure stat upgrades |
| **Power spikes** | The same article plans a "power spike towards the end of the laning phase" for supports, and warns that items had taken too large a share of total power | **Simplify** | Items arrive only at a bell every 2 minutes, so both sides know when a spike lands |
| **Lane trades** | I found no designer's article on this. Paragon's bots treat it as [assigning people to places](https://www.gameaipro.com/GameAIPro3/GameAIPro3_Chapter24_Being_Where_It_Counts_Telling_Paragon_Bots_Where_to_Go.pdf) | **Keep** | Three pieces and three places: to win one, you leave another short |
| **Objective timers** | Heroes of the Storm builds matches around map objectives **[from memory]** | **Keep one** | A shrine that wakes at known times. More would crowd a 10-minute match |
| **Vision** | Wild Rift's 2019 reveal swapped wards for [zones you capture](https://dotesports.com/league-of-legends/news/the-differences-between-wild-rift-and-summoners-rift) | **Cut** | Showing the rival's plan is the point. Fog also makes AI look as if it cheats |
| **Comebacks** | They must be ["earned"](https://www.leagueoflegends.com/en-us/news/dev/quick-gameplay-thoughts-2-25-comeback-mechanics/), an "achievable but difficult path". Too strong and early leads "don't matter" | **Simplify** | Everyone gets the same base income. Being behind means a later item, never none |
| **Snowballing** | Riot found gold had become [too valuable, mainly from kills and towers](https://www.leagueoflegends.com/en-gb/news/dev/dev-2024-item-changes/) | **Simplify** | Kills pay little. A tower pays once. The match ends by 12 minutes |
| **Levels** | Shared experience let Heroes of the Storm make [odd heroes such as Abathur](https://kotaku.com/why-blizzard-ditched-in-game-items-for-heroes-of-the-st-1713378237) | **Cut** | A second growth curve would hide the effect of items |
| **Item shop itself** | Blizzard's artist: "We struggled for a long time with our item shop"; they dropped it. Same article | **Keep** | The opposite call, on purpose. Items are our game; heroes were theirs |
| **Last-hitting** | No source gathered | **Cut** | It tests hands, not decisions **[judgement]** |

One Riot remark matters here: players ["over-prioritize gold leads"](https://www.leagueoflegends.com/en-us/news/dev/quick-gameplay-thoughts-2-25-comeback-mechanics/) and miss other advantages. So show the few advantages that exist, on one bar.

## Rival and teammate AI

**How others do it**

| Approach | Who | What to take |
|---|---|---|
| **Scored desires** | [Dota 2 bots](https://developer.valvesoftware.com/wiki/Dota_Bot_Scripting). Each mode (push, defend, farm, retreat and so on) returns 0 to 1, about every 300 ms, and the highest runs. Team, mode and action are separate layers | The three layers, and scores we can print on screen |
| **Behaviour trees** | [League's newer bots](https://leagueoflegends.com/en-us/news/dev/dev-leveling-up-bots/), with branches for fighting, escaping, moving, jungling and buying | A small tree per piece, for fights only |
| **Commander and influence graph** | [Paragon](https://www.gameaipro.com/GameAIPro3/GameAIPro3_Chapter24_Being_Where_It_Counts_Telling_Paragon_Bots_Where_to_Go.pdf). Places form a graph, heroes and minions spread influence over it, objectives get a priority, and the best agents are assigned to the top one first | Almost all of it. Our map has nine places: two cores, four towers, two lane centres and the shrine |
| **Learned bots** | Deep reinforcement learning has [played full MOBA matches](https://arxiv.org/pdf/2011.12692) (title and search result only) | Nothing now. It needs heavy training, retraining after each balance change, and is hard to explain to a player **[judgement]** |
| **Build planning** | Dota scripts get an [item purchase hook](https://developer.valvesoftware.com/wiki/Dota_Bot_Scripting). The README of a [popular community bot](https://github.com/forest0xia/dota2bot-OpenHyperAI) mentions per-hero builds and no counter-buying | A gap. Our rival should counter-buy, visibly |

**What players hate**
- **Allied bots that feed.** The [Dota thread](https://steamcommunity.com/app/570/discussions/0/392183857618472791) (15 of 26 comments read) blames allies more than enemies. One player says bots need pings and commands.
- **Being predictable.** In the same thread bots are called exploitable, and good in fights but hopeless at split pushing.
- **Results that don't match what they saw** (Teamfight Manager 2).
- **Cheating.** Dota's Unfair bots get [25% more gold and experience](https://developer.valvesoftware.com/wiki/Dota_Bot_Scripting). OpenHyperAI's harder mode gives bots ["unfair bonuses"](https://github.com/forest0xia/dota2bot-OpenHyperAI). Neither source records complaints about it; I assume a solo game would get them. **[judgement]**

**Cheapest approach likely to feel smart**
1. **One commander per side**, run every second. It scores nine places by structure health, nearby enemy strength, travel time and time to the next shrine, then fills the best first. About 200 lines. **[judgement]**
2. **Teammates never choose their own place.** You assign them. They choose only how to fight there.
3. **Teammates hold ground by default.** They retreat at 35% health if outnumbered and say why in three words: "Two on me".
4. **A buyer that looks at your items.** For each item it can afford, estimate the fight against what you own and pick the best. The numbers test below already does this.
5. **Say it out loud.** The rival's next item and its current target are always on screen. An ordinary plan you can read should look smarter than a clever one you can't. **[judgement]**

**Difficulty without cheating.** Same gold, health and rules at every level.

| Level | Buying | Commanding | Hands |
|---|---|---|---|
| 1 | Fixed plan, ignores you | One place at a time | 0.8 s reaction, misses often |
| 2 | Answers your last item | Defends properly | 0.5 s |
| 3 | Looks two items ahead | Trades places on purpose | 0.35 s |
| 4 | Buys bait to draw your answer | Hits where you just left | 0.25 s |

Valve also scales by delay: 0.5 to 1.0 s on Easy, 0.1 to 0.2 s on Hard ([wiki](https://developer.valvesoftware.com/wiki/Dota_Bot_Scripting), read partly as a summary). Buying and commanding should scale first, because hands are not the point.

## Balance by simulation

**How it is done.** ["Restricted play"](https://homes.cs.washington.edu/~zoran/jaffe2012ecg.pdf) asks a question by handicapping one side. Forbid an action: if that player still wins half the time, the action is not needed. Limit how far a player looks ahead: if greedy play wins, there is no long-term strategy. Its authors tuned a card game over about 20 versions this way before human testing.

**What it can't tell you.** The same paper says it can't capture psychology, look and feel, or how hard something is to perform. Real-time games need hand-written bots, so results are only as good as the bot. Bots also won't tell you a dominant build is boring, or that a fair one feels unfair. **[judgement]**

**I ran a small version** on the prototype's numbers: a throwaway stat duel with health, attacks, abilities and items, but no movement, map or teammates. All 56 three-item builds met all 56, in four hero match-ups (each hero against each). **[calc]**

| Question | Result |
|---|---|
| First guess at the numbers | Broken. Cloak plus Pike appeared in the top build of most match-ups, and one build could not be beaten |
| After about 840 automatic adjustments | No build wins more than 79% of its match-ups, and none is unbeatable |
| Win rate of builds containing each item | 38% to 61% depending on hero. Grip is weakest |
| Can changing one item flip a losing duel? | Yes, in 91 to 98% of cases |

Then I compared ways of buying, in three of those match-ups, against a rival following each of the 336 possible orders:

| How you buy | Wins with three items each |
|---|---|
| Random plan | 40 to 51% |
| Best fixed build, whatever the rival does | 59 to 79% |
| Answer only what the rival **already owns** (its purchase at this bell is hidden) | 69 to 79% |
| Answer its purchase **at this bell too** (shown in advance) | **92 to 98%** |

- **Showing the next purchase is what makes answering pay.** Reacting to owned items is barely better than a good fixed plan. This is the strongest support for the draft's open-build idea.
- **It may be too strong.** If answering always wins, it is a lookup table, not a decision. The rival must change its plan too, and an item must be able to lose its fight but win the map.
- **Still weak:** health or ability damage sometimes beats the intended answer by a little. The prototype's bots should repeat this with movement on.

**Stop rules for the real game [judgement]:** no item in more than 60% of winning builds, no hero outside 45 to 55%, and a bot that ignores the rival must lose at least two in three to one that answers.

## Technology

| | three.js | Godot 4 | Unity |
|---|---|---|---|
| **Paid Steam release** | Wrap in Electron: [100 to 150 MB base](https://pita.sh/blog/how-to-package-a-threejs-or-js-game-for-steam). The overlay needs a special switch. One three-person studio calls the Steam libraries ["outdated and poorly maintained"](https://phaser.io/news/2026/04/desktop-heroes-phaser-electron-steam) | Native. [Backpack Battles](https://en.wikipedia.org/wiki/Backpack_Battles) used Godot | Native. [Thronefall](https://newsletter.pragmaticengineer.com/p/thronefall) used it |
| **Free browser demo** | The same code, small download | Works, with limits: [WebGL 2 only, no C#, no audio effects by default, Safari problems](https://docs.godotengine.org/fr/4.5/_sources/tutorials/export/exporting_for_web.rst.txt) | Possible, heavier **[from memory]** |
| **Performance** | Six heroes and about 40 simple pawns is a small scene; instancing should cover it **[judgement]** | More headroom | Most headroom |
| **Pathfinding** | About nine places joined by waypoints, plus steering. [recast-navigation](https://www.npmjs.com/package/recast-navigation) exists if needed (not opened, licence unchecked) | Built in **[from memory]** | Built in; Thronefall still bought and altered an A* plugin |
| **AI sessions** | Best: plain text, no editor, match logic runs thousands of times in Node, browser tests from the shell | Good: text scenes, headless mode **[from memory]** | Weakest: work lives in an editor **[from memory]** |

**Recommend three.js**, in TypeScript, with match logic in its own module that never touches graphics. The same file then plays in the browser and runs balance matches. The owner's other prototypes are browser games too.

**Test the risk in week 3:** an Electron build with the Steam overlay, achievements, controller and Steam Deck at 60 fps. If that fails, move to Godot using GDScript; the logic is small enough to port. I measured no performance.

## Art and sound sources

| Need | Source | Licence |
|---|---|---|
| Hero bodies | [KayKit Adventurers](https://kaylousberg.itch.io/kaykit-adventurers): 5 free characters (8 paid), 25+ weapons, one shared texture, FBX and GLTF | CC0, stated on the page. No AI used |
| Animations | [KayKit Animations (legacy)](https://kaylousberg.itch.io/kaykit-animations): 29 moves for characters **without legs**. Close to a board piece already. No longer updated | CC0, stated on the page |
| Interface sounds | [Kenney Interface Sounds](https://kenney.nl/assets/interface-sounds), 100 files | CC0, stated on the page |
| Hits, wood, stone | Kenney's other audio packs; Sonniss's yearly free bundles | Read each licence before use; I didn't open them |
| Map | Built in code: board, slots, carved trees and towers | Ours |
| Effects | Shaders in code: rings, arcs, chips of wood, flat shadows | Ours |
| Music | Pay a composer for one theme in four layers | By contract |

**Does the board-piece look hold up?**
- **For:** Thronefall sold a million copies with simple low-poly art, and four of its ten negative reviewers still praised the look. Bad North built its identity on small, simple figures, to mixed reviews. Pieces also excuse sliding and hopping instead of walk cycles.
- **Against:** a still board can look like a slow, turn-based game. One Shape of Dreams reviewer found moves hard to read even with full animation. Stiff pieces give fewer warnings before an attack.
- **Not checked:** I studied no capsules or trailers. The claim that it sells is **unverified**.
- **Decision:** keep it, and exaggerate it. Pieces lean, wind up, slam and splinter. Before month 2, show five people a 5-second silent clip and ask what kind of game it is. If they say chess or turn-based, use the KayKit characters.

## Setting and look

- **Worn out:** elves, demons and runes on a jungle map; esports management, with at least four recent or coming games above. **[judgement]**
- **Open:** a physical game that comes alive on one table. I ran no search for tabletop MOBAs, so check before naming it.
- **Capsules and clips:** not studied, which is a gap. From store text: PUSH MID, Shot Caller and MOBA Tactics are all 2D, so a bright 3D board would stand out from them.

## Base game plan

Conventional on purpose, with no twist.

**Working title:** *Answer Back*. Not checked for existing use.

**Pitch:** a ten-minute duel of builds. See what your rival will buy next, answer it, and send your two companions where they will hurt most.

**Setting.** A travelling league of carved-wood battle games, played on tables in inns, barges and railway carriages. When a match starts, the pieces move. Each rival is a person across the table, shown as hands, a voice line in text and a carved crest.

**Goal.** Beat ten rivals on the circuit, then the champion.

### Loops
- **Moment (20 to 30 s).** Fight for a place, and see a tower crack or an ally call for help. Decide: stay, go or send.
- **Bell (2 min).** The match pauses. Earn gold, see the rival's next item, buy or replace one of your three.
- **Match (8 to 12 min).** Five bells, three shrine fights, one core.
- **Evening (30 to 40 min).** A best-of-three against one rival, with a new item set between matches.
- **Circuit (8 to 10 h).** Ten rivals, then harder versions. Fans get 20+ hours from heroes and difficulty levels. **[judgement]**

### Systems
- **Three places:** north lane, south lane, shrine. **Three pieces:** you and two companions.
- **Orders:** send a companion to a place, or call them to you. Time drops to 20% while you do.
- **Items:** four **plans** (ways to win) and four **answers** in the prototype, growing to 36. Three slots, no filler.
- **The open book:** the rival's next item is always shown, with the reason: "Pike, because you own Plate".
- **After the match:** a timeline of items, fights and towers, with the purchase that changed the odds most.

### Rival styles

| Rival | Habit | Lesson |
|---|---|---|
| Hoarder | Gives up a lane for a strong third item | Win early |
| Hunter | Sends everyone at you | Trade places |
| Mirror | Copies your last item | Buy what you can beat |
| Mason | Defends, wins at the end | Take shrines |
| Gambler | Never answers, one huge plan | Read the book |
| Fox | Attacks where you just left | Leave a guard |
| Four more, and the champion | Mixes of the above | |

### Progression
- Each win adds items or a hero to the pool, **never permanent strength**.
- Before a match you choose 12 items from those you own. The rival's 12 are visible.
- Difficulty is chosen per rival, using the four levels above.

### Content

| | Demo | 3-month build | Full plan |
|---|---|---|---|
| Heroes | 2 | 4 | 8 |
| Companions | 2 | 4 | 8 |
| Items | 12 | 24 | 36 |
| Rivals | 2 | 6 | 10, plus champion |
| Boards | 1 | 2 | 4 |
| Difficulty levels | 2 | 4 | 4 |

**Price:** $12.99 for the full plan, as Thronefall. Not $2.50: the low price didn't help FastMoBa.

### First 10 minutes
1. **0:00** You stand in a lane as a wooden ram. Move, and pawns scatter.
2. **0:20** An enemy piece arrives. You win: it is one item short.
3. **1:00** The other lane cracks. A prompt shows one key: send a companion. Time slows and the piece hops away.
4. **2:00** First bell. "Rival's next item: Grip, strikes 45% faster." Three items are offered; one is Plate, which blocks 32 from every hit.
5. **2:30** You meet again and its fast hits tick off your plate. This moment has to sell the game.
6. **4:00** The rival's page changes: "Pike, because you own Plate." Now you are being answered.
7. **5:00** The shrine wakes. You can't cover all three places.
8. **8:00 to 10:00** The core falls. The timeline marks the bell that decided it.

### Ending
The champion plays with your own most-used build, on the first inn's table. Win and you choose which of your pieces joins the wall of past champions. The credits show your timeline from each deciding match.

## Twists

### 1. The rival remembers (recommended)
- **Rule:** between matches the rival writes down three of your habits: first item, favourite lane, when you retreat. It prepares against them, and **you can read its notes first**.
- **Changes:** a winning build becomes a weakness. You can set a false habit in match one to win match three.
- **Leaves alone:** map, items, orders, bells.
- **Finding:** "one best build" is the most common complaint in the sample (11 of 40), and in my test a fixed build falls to 59 to 79% while answers win over 90%. It is `habit-keeper` from [`CONCEPTS.md`](../CONCEPTS.md), and fits because the opponent is a person you meet three times.
- **Closest game:** none found among those studied; no separate search made. The Nemesis system in Shadow of Mordor is a relative, and Warner Bros. holds a patent on it **[from memory]**. Get that checked before building.
- **Compare:** best-of-three with and without notes. Count builds changed between matches, and ask players what the rival "thinks of them".
- **Fails if:** players feel punished for a favourite build. Then pay a bonus for beating a prepared rival.

### 2. The fourth pushes out the first
- **Rule:** you never sell. A fourth item pushes out your oldest.
- **Changes:** buying order matters, and every plan has an end date both sides can see.
- **Leaves alone:** the map, orders, rivals.
- **Finding:** Riot's ["locked slots"](https://www.leagueoflegends.com/en-gb/news/dev/dev-2024-item-changes/) problem. It is `last-three` from `CONCEPTS.md`.
- **Closest game:** none found; not searched.
- **Compare:** how many different final builds win in each version, by simulation.
- **Fails if:** players stop buying to protect a finished build.

### 3. Change bodies
- **Rule:** jump into either companion at any time. The hero you leave follows its last order.
- **Changes:** "send" becomes "go". You are in the right place, but your best piece is on its own.
- **Leaves alone:** items, bells, rivals.
- **Finding:** players distrust allied bots. This lets you take over at the worst moment.
- **Closest game:** Kingdom Under Fire and squad action games **[from memory]**.
- **Compare:** share of time in each body, and whether complaints about allies fall.
- **Fails if:** jumping constantly beats giving orders. That turns it into a speed test.

### 4. Your build is your team's build
- **Rule:** each item goes to any of your three pieces, one slot each at first.
- **Changes:** a companion can carry the answer while you carry the plan. The rival sees who holds what and hunts them.
- **Leaves alone:** the map, bells, open book.
- **Finding:** Teamfight Manager 2 and Mechabellum players enjoy building a side, not one body. **[judgement]**
- **Closest game:** auto-battlers such as Teamfight Tactics **[from memory]**.
- **Compare:** how often items go to companions. If under a third, drop it.

## First prototype

**The question: does he change his build because of what the rival is doing?** Two weeks, grey boxes, no art, no menus, no saves. The owner plays it before any art is made.

**Simplest form:** each side is one hero and two identical guards. Only heroes buy items.

### Board
Units are metres. The board is 72 wide and 48 deep. You start on the left.

| Thing | Where (x, z) | Numbers |
|---|---|---|
| Cores | (-33, 0) and (33, 0) | 4,000 health. Can't be hurt until one of that side's towers falls |
| Towers | (-16, ±18) and (16, ±18) | 2,500 health, 120 damage every 1.2 s, range 9. Hits pawns first |
| Lanes | Core to (±28, ±18), then straight along z = 18 and z = -18 | 6 wide |
| Shrine | (0, 0) | Circle, radius 5 |
| Paths | Straight from the shrine to each lane at x = 0, and to each core | 4 wide, blocks between them |
| Pawns | 3 per side per lane every 20 s | 300 health, 20 damage a second, speed 4 |

No fog. Crossing between lanes takes about 6 seconds. Pawns do 2x damage to towers and cores, and heroes and guards do half, so you win with a wave and not alone.

### Heroes

| | **Ram** (close fighter) | **Reed** (archer) |
|---|---|---|
| Health, speed | 1,150, 6.0 | 900, 5.8 |
| Attack | 62 damage, 0.9 a second, range 2.5 | 52 damage, 1.15 a second, range 8 |
| Q | **Charge:** dash 7, 110 damage, pushes 3. 6 s | **Pierce:** line 12 long, 1.5 wide, 100 damage. 5 s |
| E | **Slam:** circle 4, 90 damage, slows 30% for 1.5 s. 9 s | **Hop:** leap 6 away, 70 damage where you left. 8 s |
| R | **Topple:** 0.6 s wind-up, cone 6, 220 damage, stuns 0.8 s. 30 s | **Volley:** circle 5 at range 12, 0.8 s warning, 240 damage. 30 s |

Attacks are automatic on the nearest enemy in range, or the one you click. Abilities snap to a target within 1.5 of the aim. Heroes and guards heal 8% a second within 6 of their core. A dead hero returns after 10 s, plus 2 s for each bell so far.

**Guards:** 900 health, 45 damage, 1 a second, range 3, speed 5.5, back after 12 s.

### Items
All cost 300. Three slots. Replacing one refunds 150. No duplicates.

| Plan | Effect | Answer | Effect | Meant to beat |
|---|---|---|---|---|
| **Blade** | +40 attack damage | **Plate** | Blocks 32 from each attack (at least a quarter gets through), +100 health | Grip |
| **Grip** | +45% attack speed | **Cloak** | Abilities hurt you 50% less | Ember |
| **Ember** | +70% ability damage | **Salt** | +25 damage, cuts healing by 80%, +50 health | Cup |
| **Cup** | Heal 30% of damage dealt, +150 health | **Pike** | Each hit adds 2.5% of the target's full health, ignores 70% of blocking | Plate, high health |

These are the tuned numbers from the test above. They are a starting point: movement, guards and towers will shift them.

### Time and money
- **0:00** Each side has 300 gold. The rival's first item is shown, then you buy.
- **Bells at 2:00, 4:00, 6:00 and 8:00.** The match pauses with no timer. Each side gets 200, plus what it earned.
- **Earned:** tower 150, shrine 100, hero defeated 50.
- **Result [calc]:** with nothing earned, your second item comes at 4:00 and third at 6:00. With 100 earned before each of the first two bells, they come at 2:00 and 4:00. Good play brings your build **one bell sooner**; bad play never leaves you without one.
- **Shrine** wakes at 3:00, 5:00 and 7:00. Stand in it alone for 6 s. It pays 100 and sends one large pawn (1,500 health, 80 damage a second) down the lane you choose.
- **10:00** Cores lose their protection and waves double. **12:00** The healthier core wins.

### Rival
- **Commander, every second.** For each place: `score = value + danger to me + chance to win - travel seconds / 10`. Value: own core 1.0, own tower 0.7, enemy tower 0.6, live shrine 0.8, each 0 to 1 before weighting. Danger and chance come from comparing total health times damage within 12. Fill the top place with the smallest group expected to win, then the next. A piece keeps its place for at least 4 s, so it doesn't dither.
- **Fight rules.** Use an ability when it would hit. Dodge a warned attack after 0.4 s. Retreat below 30% health unless it wins the trade.
- **Buyer.** At each bell it runs a simple duel, its items plus each choice against yours, and commits to the best. **The item it wants next is shown straight after each bell with a one-line reason.** It may change its mind once per match, and the change flashes on screen.
- **Same money, health and rules as you.**

**Order of play:** at a bell the rival buys what it had shown. You buy. Then it shows its next item, so you have two minutes to prepare. You always answer; it always gets the next word. This matches the "shown in advance" row of the numbers test.

### Controls

| Action | Mouse and keyboard |
|---|---|
| Move | WASD, or right-click |
| Aim and abilities | Mouse, Q, E, R |
| Order | Hold Space: time runs at 20%. Click a guard, or press 1 or 2, then click a place |
| Call both guards | F |
| Buy | Click an item. Compare shows your hits to defeat the rival before and after |

Camera fixed at about 55 degrees, following the hero. Screen shows both item rows, the rival's next item, time to the bell and shrine, and three bars for who is winning each place.

### Build order
1. Match logic with no graphics, two buyer bots, 1,000 matches in Node.
2. Boxes and cylinders, movement, attacks.
3. Bells, items, the rival's page.
4. Orders and slow time.
5. A log of each bell: rival's next item, what you bought, what you nearly bought.

### How to judge it
Play **six matches against the shown rival and six with its page hidden** (you learn what it bought only after you buy), in mixed order. After each purchase, press one key: "because of the rival" or "my own plan".

- **Go:** at least 40% of purchases with the page shown are because of the rival, clearly more than when hidden, he used four or more different builds, and he asks for another match.
- **Fix once:** he answers, but calls it obvious. Let the rival bluff, or hide which of two items comes next.
- **Stop:** he buys the same three items in most matches, or remembers the fights and not the purchases.

One player proves little to the market. It is enough to decide whether to continue.

## Changed from the draft

| Draft | Now | Why |
|---|---|---|
| Few or no games match | **Wrong** | [FastMoBa](https://store.steampowered.com/app/3638980/FastMoBa/) ships it; [Alderun II](https://store.steampowered.com/app/5606770/Alderun_II/) is close |
| 3v3, two lanes, contested middle | **Kept.** Prototype teammates are plain guards | Three pieces for three places forces trades. Building three bodies at once would hide the answer to the question |
| About 10 minutes | **Kept**, hard stop at 12 | FastMoBa 8, Shot Caller about 10 |
| Move, attack, three abilities | **Changed:** attacks are automatic, WASD added | Owner wants decisions over control. Thronefall cut operations; Shape of Dreams players demanded WASD |
| Orders slow time | **Kept, unproven** | I expected Bad North's makers to explain this; the interview I read doesn't mention it. Judgement |
| See what the rival is buying | **Strengthened:** see the **next** item, and why | Answering owned items won 69 to 79%, about the same as a fixed plan. Answering the next one won 92 to 98% **[calc]** |
| Continuous shopping (implied) | **Rejected:** bells every 2 minutes | Backpack Battles' shop-and-fight rhythm; makes power spikes visible |
| Every push leaves something open | **Kept**, enforced by the piece count | Paragon's model of [places competing for people](https://www.gameaipro.com/GameAIPro3/GameAIPro3_Chapter24_Being_Where_It_Counts_Telling_Paragon_Bots_Where_to_Go.pdf) |
| Teammates (unspecified) | **They never pick their own place** | Allied bots are the main complaint in the Dota thread |
| Ladder of rivals with styles | **Kept**, played as best-of-three | Gives memory something to work on, and is a career on a small scale |
| New heroes and items between matches | **Kept**, no permanent strength | Grind: 6 of 40 reviews |
| Carved pieces to avoid animation | **Kept for looks, not to save work** | CC0 animated characters exist, so animation is less of a barrier. Clip test required |
| Rival remembers habits | **Kept as twist 1, with its notes shown** | Hidden adaptation would feel like cheating **[judgement]**; possible patent issue |
| Vision (not mentioned) | **Left out** | Contradicts the open book |

## Scope

**In 3 months:** the 3-month column, with twist 1, in English, on Windows, plus the browser demo. That is **early access or a strong demo, not the full game**. Shape of Dreams took four people nearly three years.

| Weeks | Work | Stop if |
|---|---|---|
| 1 to 2 | Prototype above | The question gets a "no" |
| 3 to 4 | Twist 1 side by side; Steam overlay and Deck test; 5-second clip test | People say "chess", or can't describe the hook |
| 5 to 8 | 4 heroes, 24 items, 4 rivals, nightly bot matches | One item is in over 60% of winning builds |
| 9 to 11 | Art, sound, saves, settings, demo | |
| 12 to 13 | 6 rivals, second board, fixes, store page | |

**Cut first, in order:** second board, companions 3 and 4, rivals 5 and 6, hero 4, difficulty 4. **Never cut:** the open book, the after-match timeline, controller support.

**Needs a person or bought work**
- Capsule art and the logo.
- Music.
- Hero silhouettes that read from above. Code can turn simple wooden shapes; charm needs an artist.
- Animation for wind-ups. It is a gameplay signal, not decoration.
- Hit sounds: wood on wood, layered. Free packs will start it.

## Risks

1. **No proven demand.** The closest match has 3 reviews. No hit shows people want this exact mix. This is the biggest risk.
2. **Compared with free games.** League and Dota are free with bots, and Alderun II will be free. Never call it a MOBA in the first line of the store page. **[judgement]**
3. **It falls between two audiences.** Action players may find it slow; planners may resent having to dodge.
4. **AI carries everything.** One foolish teammate in a clip becomes the review. Teamfight Manager 2, a second attempt by the same two brothers, still launched to mixed reviews.
5. **Answering becomes a lookup table.** My own test hints at it: 92 to 98%.
6. **Chance of failure.** I have no base rate for this mix. My guess is that 100 to 300 reviews is a good result and fewer than 50 is likely without a strong demo. **[judgement]**
7. **AI-made content.**
   - **Valve's rule.** The copy of the [content survey](https://partner.steamgames.com/doc/gettingstarted/contentsurvey) I received asks about any art, code or sound made with AI tools during development. In January 2026 Valve [reworded the form](https://www.pcgamer.com/software/ai/steam-updates-ai-disclosure-form-to-specify-that-its-focused-on-ai-generated-content-that-is-consumed-by-players-not-efficiency-tools-used-behind-the-scenes/) to focus on content that ships and "is consumed by players", not efficiency tools. My copy may be older, so read the live form when filling it in.
   - **For us:** code help alone appears exempt. Disclose any shipped art, sound or text AI helped make. A rival's lines written by AI while the game runs would also need guardrails explained. Avoid that.
   - **In this genre:** FastMoBa, PUSH MID, MOBA Brawl and Shot Caller disclose or tag AI use. Teamfight Manager 2, The Scouring, Alderun and Curse of the Dragonbeast showed no disclosure in the text I read. The disclosing games are also tiny or unreleased, so this proves no effect on sales. [`deckbuilder.md`](deckbuilder.md) has the wider figures.
   - **Advice:** human-made capsule, music and rival lines.

## Attack on the plan

**Would a fan pick it over the three games they already own?** Assume League or Wild Rift, Mechabellum and Thronefall.

- **The plain base: no.** League has 160+ champions and real people. Mechabellum has deeper counters. Thronefall is prettier and simpler. The base is a competent middle.
- **With "The rival remembers": maybe, for one kind of buyer.** That is someone who loves drafts and builds, but no longer wants 30-minute matches with strangers. None of those three offers a ten-minute match, an opponent with a personality and no other people.
- **Is that buyer real?** The owner is one. Riot says bot players want a ["low-stakes, League-like experience"](https://leagueoflegends.com/en-us/news/dev/dev-leveling-up-bots/). FastMoBa's 3 reviews argue against it. Unproven.

**Changed because of this attack**
- The pitch leads with the duel of builds, not with "single-player MOBA".
- Twist 1 moved into the 3-month scope.
- The rival's reasons are shown, so a good AI gets credit and a bad one can be debugged.
- The prototype compares a shown page with a hidden one, because that is the only new thing here.

**If the prototype fails,** the cheaper game inside this one is worth a look: drop the hero, keep the open book, and play it as a round-based duel. That loses "you fight", and lands closer to Mechabellum.

## Gaps
- 40 reviews from single pages of four games is a small, skewed sample. I read none for FastMoBa, the most relevant game. **Buy it ($2.50) and play it before building.**
- Alderun's page copy predates its planned release, so I don't know whether it launched or how it was received.
- Designers' talks were thin: two Riot articles, one Blizzard interview, no GDC talks. Lane trades and objective timers rest partly on judgement.
- Dota's difficulty numbers and Godot's web limits came partly from summaries of long pages.
- No performance test, trailer study, capsule study or patent check.
- The numbers test has no movement or map, and its script was not kept in the repo.
