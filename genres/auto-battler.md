# Auto battler (eight-seat, single-player, 3D)

One human and seven AI collectors draft from one shared shop, then watch their collections fight. Researched 24 December 2026, using the full budget of 80 web calls.

## Verdict: change, then prototype

**Don't build "Battlegrounds with bots". Build a three-week prototype of seven rivals who behave like people, and drop it if the owner can't tell them apart.**

- **For: players accept fights nobody else attends.** Saved-board games are the genre's recent hits: [Backpack Battles sold 640,000 in a month](https://newsletter.gamediscover.co/p/how-backpack-battles-sold-650k-copies) from two developers, and [Batomon Showdown](https://datahumble.com/batomon-showdown-4557380) reached about 2,300 reviews at 92% since September.
- **For: the machine side is cheap.** My throwaway simulator plays a full eight-seat match in 1 to 6 ms, so thousands of balance matches take seconds.
- **Against: a free one exists.** [Dota Underlords](https://store.steampowered.com/app/1046930) offers "multiple ways to play online or offline", has eight 3D seats **[seats and 3D from memory]**, and holds 33,553 English reviews at 84%. Its bots are also the warning: players [learned each bot's one scripted build](https://steamcommunity.com/app/1046930/discussions/0/1644292549026470864/).
- **Against: solo auto battlers sell modestly.** The best-known ones I checked have 800 to 1,900 reviews. I found no paid hit built on one human against seven AI drafters.
- **The nearest threat is [Guildrun](https://store.steampowered.com/app/3669200/Guildrun/):** solo, "no timer, no queue, no PvP", 25 heroes and 300+ relics in its demo, no release date yet.
- **What has to be different:** rivals with habits you can read, and Salvage, where you bolt broken pieces of the loser's exhibits onto yours (twist 1). The base game alone won't win a buyer who owns three of these.

Labels: **[calc]** my arithmetic or simulator. **[judgement]** my opinion. **[from memory]** not checked. **[est]** third-party or rule-of-thumb estimate.

**How the evidence was gathered**
- Store pages, makers' interviews, Riot's design articles, the Hearthstone wiki, an AI paper and forum threads.
- **Thin on reviews.** I read 11 player reviews (7 Hadean Tactics, 4 Tales & Tactics) and four forum threads. Bigger counts come from two automated review summaries, named where used.
- **Failed or unread:** the paper's code repository (outside this session's access), Quaternius's dinosaur page, the All Army Attack announcement, Riot's Set 1 article. I studied no trailers or capsules. Teamfight Tactics' shop odds are not sourced here.

## Do players accept this?

| Question | Evidence for | Evidence against | Answer |
|---|---|---|---|
| **One human against seven AI** | Underlords shipped it, and one player says ["all I usually play is hardcore bots"](https://steamcommunity.com/app/1046930/discussions/0/1644292549026470864/). Riot built [Tocker's Trials](https://teamfighttactics.leagueoflegends.com/en-au/news/game-updates/new-tft-workshop-mode-tockers-trials/): solo queue, no timers. [Ringfort](https://fervogame.com/blog/best-async-auto-battlers-2026/) fights pre-simulated line-ups "with made-up names" | The same thread suspects cheating and calls the bots repetitive. An automated summary of [Mechabellum reviews](https://vaporlens.app/app/669330/mechabellum.md) lists its AI as "broken and too easy". Ringfort's sales: not found | **Yes as a format. Unproven as a paid product.** It depends on the AI |
| **Fights against saved boards** | [Super Auto Pets](https://store.steampowered.com/app/1714040/Super_Auto_Pets/) 91% of 25,139; [The Bazaar](https://store.steampowered.com/app/1617400/The_Bazaar/) 80% of 7,019; Backpack Battles. A Bazaar player: ["the pvp really feels like pve"](https://steamcommunity.com/app/1617400/discussions/0/592905417807423450/), meant as praise | A [Backpack Battles thread](https://steamcommunity.com/app/2427700/discussions/0/4290314417253992556/) calls it "no pvp", and several posters believe the boards are generated to beat them | **Yes, clearly.** Show whose board it is and when it was saved |

**What follows**
1. Call them rivals, never players. No fake usernames.
2. Print the rule "same coins, same shop, same odds as you", and let the player open any rival's purchase history after a match.
3. Each rival has tendencies, never a fixed build.
4. Saved boards come later, as a separate mode with name and date.

## Already out there

| Game | What overlaps | State |
|---|---|---|
| **[Dota Underlords](https://store.steampowered.com/app/1046930)** | 3D, eight seats, offline bots, a campaign | Free, 2019. 76% of 75 reviews in the last 30 days are positive. Seems no longer developed **[from memory]** |
| **[Guildrun](https://store.steampowered.com/app/3669200/Guildrun/)** | Solo auto battler roguelike, hex grid, 8 difficulties, endless mode | Demo out, date to be announced. No rival drafters mentioned |
| **[Tales & Tactics](https://store.steampowered.com/app/1652250/Tales__Tactics/)** | Solo, 3D, rival characters, 100+ units, 200+ items | $17.99, now 90% off. 79% of 1,779 |
| **[Ringfort](https://fervogame.com/blog/best-async-auto-battlers-2026/)** | Six forts fight at once, recorded rivals, both neighbours visible while you shop | Out 15 Nov 2026 |
| **[Hadean Tactics](https://steampulse.io/games/1260590/hadean-tactics-1260590)** | Solo auto battler with cards | About 55,000 owners **[est]** |
| **All Army Attack** (Devolver) | Roguelike auto battler | [Demo out, full game 2027](https://dev.to/fervogame/async-auto-battlers-you-can-buy-now-picks-from-steams-auto-battler-rpg-fest-2026-30p0) |

**Plainly:** Underlords already does the eight-seat bot lobby, free. Nobody I found does it with rivals worth remembering. Steam ran a whole [Auto Battler RPG Fest in November 2026](https://dev.to/fervogame/async-auto-battlers-you-can-buy-now-picks-from-steams-auto-battler-rpg-fest-2026-30p0), with at least four auto battlers released on its first day, so expect a crowd.

**Not the same as [`hero-strategy`](https://github.com/efficientengineer/twenty-games/blob/genre/hero-strategy/genres/hero-strategy.md).** There you steer a hero on a map. Here you never touch the fight, there is no map, and you compete with seven people for one shop.

## What the genre is

- **By the minute:** income, buy, sell, reroll or upgrade, set the order, watch a 10-second fight, see why it ended.
- **By the session:** 12 to 16 rounds. A weak start, a plan by round 5, a finished engine by round 10, elimination down to one.
- **Across the game:** learn tribes, heroes and pivots. Online games add rank. Solo games add difficulty levels and unlocks.

**What every hit shares**
1. All decisions come before the fight.
2. Three of a kind makes something better. Batomon copies this too: [three copies merge, level up and pay a trinket](https://www.engadget.com/2276267/batomon-showdown-is-the-hottest-new-auto-battler-on-the-block).
3. Units belong to groups that reward each other.
4. No waiting. None of the recent small-team hits needs a live lobby.
5. The build can break the game. Batomon's store page invites it, and Hadean's fans want "that extra round after your ultimate combo".

## The real numbers behind Battlegrounds

From the [Hearthstone wiki](https://hearthstone.wiki.gg/wiki/Battlegrounds/Recruit), read 24 December 2026, unless linked otherwise.

| Rule | Value |
|---|---|
| Coins | 3 in round 1, +1 a round, up to 10. No saving |
| Prices | Buy 3, sell 1, reroll 1, freeze free |
| Upgrade cost to tiers 2 to 6 | 5, 7, 8, 11, 11. Falls by 1 each round you wait |
| Shop size | 3 offers, +1 at tiers 2, 4 and 6 |
| Shop time | 60 s in round 1, +15 s a round, up to 120 s. The clock runs during the fight |
| Board | 7 units |
| Copies of each unit, tiers 1 to 7 | 15, 15, 13, 11, 9, 7, 5, shared by all players |
| Different units, tiers 1 to 6 | 21, 34, 43, 59, 53, 30: 240 in all |
| Units per tribe | 22 for almost every one of the ten tribes |
| Triple | Doubled base stats, and a pick from the next tier up |
| Loser's damage | Winner's tier plus the tiers of the survivors. 20 or more late on |
| Health | [30 to 40](https://arxiv.org/pdf/2610.33845) |
| Match | [About 15 rounds and 450 small actions per player](https://arxiv.org/pdf/2610.33845) |
| Heroes | 125 now, two offered (four with the paid pass) |
| Repeat opponents | Not twice within three rounds |

- **Odds:** each offer is a random draw from every copy left at or below your tier **[wiki, calc]**. So upgrading thins out low tiers and never locks them.
- **Tribes per match:** some sit out each game, usually leaving five **[from memory]**. The designers floated ["these are the minion types in your game this time"](https://www.pcgamer.com/the-making-of-hearthstone-battlegrounds-we-wanted-a-mode-that-didnt-feel-as-pulverising/) in 2019.
- **Power curve:** the paper's chart of human boards is on a log scale, running from tens to thousands of total stats over 15 rounds. Growth multiplies, it doesn't add.

**Why it reads well and excites [judgement, from the above]**
- One price for every unit. Tier is the only cost.
- The upgrade gets cheaper every round, so waiting always has a value.
- A triple is a second jackpot: it pays with a choice from a tier you haven't reached.
- One attack at a time. You can name what killed you.
- The next opponent is shown before you shop.

**How the designers got there**
- It began in February 2019 as a [1v1 Tavern Brawl where every action was a card](https://www.pcgamer.com/the-making-of-hearthstone-battlegrounds-we-wanted-a-mode-that-didnt-feel-as-pulverising/), even "move one minion left". Too slow. They cut it to dragging.
- Playtests raised four tribes to five: "actually better than four".
- A slightly weak build works "because nobody else is playing it". That is the job of a shared pool.
- They wanted [enough tier 1 units for variety, not so many that better ones are hard to find](https://outof.games/news/4981-hearthstone-battlegrounds-developer-qa-recap-seasonal-heroes-squelch-buddies-silverback-patriarch-more/).
- They now prefer fast-clicking builds to come from hero choice, so players can opt out.

## Must-haves

| Players expect | Evidence |
|---|---|
| **Many builds that win** | Balance is the top complaint in [SteamPulse's summary of 895 Hadean reviews](https://steampulse.io/games/1260590/hadean-tactics-1260590): 112 mentions |
| **To see why they lost** | Same source: 38 mentions of visual chaos in big fights, which players then blame on luck |
| **Exact words** | 46 mentions of unexplained rules. A [Tales & Tactics player](https://www.metacritic.com/game/tales-and-tactics/user-reviews/) asks what "permanent health-regeneration" means and gets no number |
| **Control over luck** | The same player rerolled 15 times without seeing one needed unit |
| **Opponents who look fair** | He also resents early enemies with finished bonuses he couldn't have reached |
| **No timer, leave any time** | Stated on the pages of Guildrun, Tales & Tactics, The Bazaar and Super Auto Pets |
| **Undo and speed control** | Mechabellum players say these ["took years to be added"](https://vaporlens.app/app/669330/mechabellum.md) |
| **Unlocks that don't hide the best mode** | 32 Hadean mentions of a grind before its custom-hero mode |
| **A difficulty ladder** | Hadean 20 levels, [Astronarch 20](https://store.steampowered.com/app/1234940), Tales & Tactics 15, Guildrun 8 |

**Settings at launch [judgement]:** fight speed 1x, 2x, 4x and skip; step through a fight; undo until you reroll; text size; reduced flashes and shake; colour plus shape for tribes; controller and Steam Deck; save at any moment.

## Numbers

| Game | Release | Price | Reviews | Team | Sales |
|---|---|---|---|---|---|
| **Backpack Battles** | [EA Mar 2024, 1.0 Jun 2025](https://fervogame.com/blog/best-async-auto-battlers-2026/) | [$13](https://newsletter.gamediscover.co/p/how-backpack-battles-sold-650k-copies) | [91%](https://roguelikeradar.com/library/auto-battlers/) | Two | 640,000 in month one, 48% in China |
| **Super Auto Pets** | [Sep 2021](https://store.steampowered.com/app/1714040/Super_Auto_Pets/) | Free, $40 of packs | 25,139 English, 91% | Not found | Not found |
| **Batomon Showdown** | [15 Sep 2026](https://datahumble.com/batomon-showdown-4557380) | $14.99, $6 on Android | 2,300, 92% | Not found | 46,000 to 92,000 **[est, calc]**. Datahumble says 21,500 |
| **Turnbound** | [EA Jan, 1.0 May 2026](https://store.steampowered.com/app/3802470/Turnbound/) | $14.99 | 475, 76% | Not found | 9,500 to 19,000 **[est, calc]** |
| **The Bazaar** | [Steam Aug 2025](https://store.steampowered.com/app/1617400/The_Bazaar/) | Free, $30 upgrade | 7,019 English, 80% | A studio | Not found |
| **Mechabellum** | [1.0 Sep 2024](https://vaporlens.app/app/669330/mechabellum.md) | $14.99, from [`hero-strategy`](https://github.com/efficientengineer/twenty-games/blob/genre/hero-strategy/genres/hero-strategy.md) | 10,235 English, 85%, same | Not found | 375,000 to 750,000 **[est]**, same |
| **9 Kings** | 1.0 Nov 2026 | $19.99 | 11,842 English, 92% | Five | 400,000 in month one. All from [`deckbuilder.md`](deckbuilder.md) |
| **Astronarch** | [Jan 2021](https://store.steampowered.com/app/1234940) | $14.99 | 826, 90% | One listed name | 17,000 to 33,000 **[est, calc]** |
| **Hadean Tactics** | 1.0 date not checked | [$8.99 to $11.69 on the page](https://steampulse.io/games/1260590/hadean-tactics-1260590) | 1,870 | Not found | 55,000 owners, $1.1M gross **[est]** |
| **Tales & Tactics** | [Aug 2024](https://store.steampowered.com/app/1652250/Tales__Tactics/) | $17.99 | 1,779, 79% | Studio | 36,000 to 71,000 **[est, calc]** |
| **Legendary Creatures 2** | [Oct 2023](https://store.steampowered.com/app/2233790/Legendary_Creatures_2/) | $5.99 | 888, 70% | One listed name | 18,000 to 36,000 **[est, calc]** |
| **Flop: Rogue Battler** | [May 2026](https://store.steampowered.com/app/4527990/Rogue_Battler/) | $1.99 | 18, 94% | One listed name | 360 to 720 **[est, calc]** |
| **Flop: Auto Statue Battle** | [EA Mar 2026](https://store.steampowered.com/app/4182290/Auto_Statue_Battle/) | Not read | 3 | Small studio | 60 to 120 **[est, calc]** |
| **Closed: Storybook Brawl** | [2021 to May 2023](https://www.pcgamer.com/ftx-collapse-has-done-lethal-damage-to-an-up-and-coming-card-game) | Free | 3,506, "mixed" | Ex-Magic pros | Not found |

- My estimates are reviews x 20 to 40, as in the other studies. Poor below 100 reviews.
- **Solo ceiling:** no purely solo game in this table passes about 71,000 **[est]** except 9 Kings, which is as much a deckbuilder.
- **Average play time:** Batomon [22 hours](https://datahumble.com/batomon-showdown-4557380) **[est]**. Hadean players tire at [15 to 25 hours](https://steampulse.io/games/1260590/hadean-tactics-1260590).
- **Session:** a Hadean run is [60 to 90 minutes](https://steamcommunity.com/app/1260590/reviews/?browsefilter=toprated), a Mechabellum match [about 20](https://vaporlens.app/app/669330/mechabellum.md).
- **Time between rewards [calc]:** one purchase about every 10 seconds of shopping, a fight every minute, about two triples per match.

**How much content the hits had**

| Game | Units | Groups | Heroes |
|---|---|---|---|
| Teamfight Tactics at launch | [50, growing to about 60](https://teamfighttactics.leagueoflegends.com/en-au/news/dev/dev-design-pillars-of-tft/) | Not found | Avatars only |
| Battlegrounds now | [240](https://hearthstone.wiki.gg/wiki/Battlegrounds/Recruit) | 10 | 125 |
| Battlegrounds at launch | Not found | [4, heading for 5](https://www.pcgamer.com/the-making-of-hearthstone-battlegrounds-we-wanted-a-mode-that-didnt-feel-as-pulverising/) | About 24 **[from memory]** |
| Hadean Tactics | [34](https://steampulse.io/games/1260590/hadean-tactics-1260590) | 45+ | 3 |
| Mechabellum | [About 30](https://vaporlens.app/app/669330/mechabellum.md) | None | n/a |
| Astronarch | [21 heroes, 130+ items](https://store.steampowered.com/app/1234940) | None | n/a |
| Tales & Tactics | [100+, 200+ items](https://store.steampowered.com/app/1652250/Tales__Tactics/) | Yes | Several |

**For us:** 50 to 60 units launched the most successful one. Aim for 64.

## Praise and complaints

"Read" is a rough count from the 11 reviews I read (7 Hadean Tactics, all recommended; 4 Tales & Tactics). "Summaries" are automated: mentions in 895 Hadean reviews, or Mechabellum's share of mentions. They don't compare across columns.

| # | Praise | Read | Summaries | Complaint | Read | Summaries |
|---|---|---|---|---|---|---|
| 1 | Combos that explode | 5 | Hadean strength | A few builds dominate | 2 | 112 (Hadean); 0.11 |
| 2 | Lots of possible builds | 4 | 0.16 (Mech.) | Luck decides | 3 | Session-ending (Hadean); 0.05 |
| 3 | Fun, "one more run" | 2 | 0.28 | Unclear rules or text | 2 | 46 |
| 4 | Clean interface | 2 | | Gets samey | 3 | 62 want more or stop; 0.11 |
| 5 | Difficulty ladder | 2 | Hadean strength | Can't read a big fight | 1 | 38 |
| 6 | Easy to learn, deep | 1 | 0.13 | Fights feel passive | 1 | 48 |
| 7 | Fair price, no pay-to-win | 1 | 0.10 | Sudden or odd difficulty | 3 | |
| 8 | Active developers | 1 | 0.19 | Unlock or achievement grind | 1 | 32 |
| 9 | Looks and sound | 1 | 0.07 | Performance | 0 | 0.14 |
| 10 | Short fights | 1 | 0.07 | Tiny, distant units | 1 | |

- The sharpest line for a 3D game: you are ["less emotionally invested in the fate of your monster team 'cause you can barely even see 'em"](https://steamcommunity.com/app/1260590/reviews/?browsefilter=toprated).
- Another reviewer says the characters "belong to any generic fantasy game".
- Tales & Tactics is criticised from both sides: [too little depth](https://www.metacritic.com/game/tales-and-tactics/user-reviews/), and a [cautious cap on power that "can suppress the extravagant payoff"](https://roguelikeradar.com/library/auto-battlers/).

## Why the flops flopped

Causes are my reading unless a source is linked.

- **Storybook Brawl against Battlegrounds.** Same eight-seat live format. PC Gamer's preview found it ["unfocused" and without a clear identity](https://www.pcgamer.com/ftx-collapse-has-done-lethal-damage-to-an-up-and-coming-card-game). FTX bought it, reviews were bombed, and the servers closed with FTX. A live game dies with its owner; an offline one can't.
- **Tales & Tactics against Backpack Battles.** Not a disaster, but 90% off after two years. It moved the lobby game to solo and kept the lobby game's caution. Backpack Battles changed what you do with your hands.
- **Rogue Battler against Batomon.** One character with stats and rooms, nothing to picture. 94% of 18 people liked it. Being good was not enough.
- **Auto Statue Battle against anything.** Statues, armour and souls in hand-drawn 2D, three reviews. Its subject is close to ours. That is a warning about the theme as well as proof that the ground is clear.
- **The Bazaar's stumble.** [Monetisation at launch "managed to alienate almost its entire community"](https://www.pcgamer.com/uk/games/card-games/after-its-disastrous-launch-last-year-im-here-to-tell-you-that-2025s-most-promising-auto-battler-finally-lives-up-to-its-potential/), and it recovered after changing it. Sell once.

## What the hits changed

| Game | Kept | Changed | When |
|---|---|---|---|
| Battlegrounds | Shop, triples, eight seats | A line instead of a grid, no items or interest, one fixed price | [Eight months from 1v1 brawl to reveal](https://www.pcgamer.com/the-making-of-hearthstone-battlegrounds-we-wanted-a-mode-that-didnt-feel-as-pulverising/) |
| Teamfight Tactics | Grid, traits, interest | [Shared draft, travel to rivals' arenas](https://teamfighttactics.leagueoflegends.com/en-au/news/dev/dev-design-pillars-of-tft/), a new set every few months | At launch |
| Super Auto Pets | Shop, merging | [No timers, ten wins before losing all hearts](https://store.steampowered.com/app/1714040/Super_Auto_Pets/) | Not found |
| Backpack Battles | Saved opponents, shop | Items packed in a bag. Its makers name [Super Auto Pets as the main inspiration](https://newsletter.gamediscover.co/p/how-backpack-battles-sold-650k-copies) | In the demo, then 38 weekly patches |
| The Bazaar | Saved opponents | Items on cooldowns, encounters between fights | Not found |
| Mechabellum | Rounds, unit answers | Large mech armies, visible enemy units | Not found |
| Batomon | Triples, saved opponents | Creature collecting, [permanent growth in odd places](https://www.engadget.com/2276267/batomon-showdown-is-the-hottest-new-auto-battler-on-the-block) | Not found |
| Turnbound | Inventory grid | [Fixed left-to-right firing, playback tools, build codes](https://store.steampowered.com/app/3802470/Turnbound/) | Not found |

**Pattern:** keep the shop and the triple, change what you arrange.

## Units and combos so that many builds win

**What designers say**
- **Build a web.** Lead designer John McIntyre calls minions intersections and interactions strands. One connector (Baron, which doubles death effects) makes beasts, pirates and mechs playable, so ["many paths open to you. This creates options which leads to decisions"](https://outof.games/news/4981-hearthstone-battlegrounds-developer-qa-recap-seasonal-heroes-squelch-buddies-silverback-patriarch-more/).
- **Add units that fit anywhere.** Riot calls its flexible "Threats" [one of the set's biggest successes](https://teamfighttactics.leagueoflegends.com/en-us/news/dev/dev-teamfight-tactics-monsters-attack-learnings/), and warns against making them automatic picks.
- **Don't hard-lock slots.** Two-slot dragons "limited team-building combinations significantly". Same article.
- **Big cash-outs beat small drips**, and instant kills on the back row are hated. Same article.
- **Keep one simple road.** Large single-group builds needn't be strongest, but must be [viable, because they are the accessible way to play](https://teamfighttactics.leagueoflegends.com/en-us/news/dev/talking-tactics-the-game-dev-s-dilemma).

**Six patterns to build from [judgement]**

| Pattern | Example here | Combos with |
|---|---|---|
| Doubler | Tyrant: your break effects happen twice | Every break effect |
| Payoff | Stegosaur grows when a fossil breaks | Tokens, fragile units |
| Fuel | Dire Wolf leaves two bones | Payoffs, wide boards |
| Slow engine | Automaton feeds its left neighbour each round | Position, any big unit |
| Shop engine | Orrery grows a clockwork when you reroll | Economy, curator powers |
| Bridge | Restorer's Cart: +2/+2 to one of each tribe | Mixed boards |

Rule: every tribe gets at least one doubler or payoff that another tribe can also use.

### I tested a first version
A throwaway simulator, not kept in the repo; the prototype tables below hold its rules and numbers. 24 units, 4 tribes, 4 tiers, eight seats, one shared pool, scripted drafters, no curator powers. **[calc]**

| Question | Result |
|---|---|
| **Are first guesses balanced?** | No. In lobbies with two seats on each tribe, suits of armour won 67%. Average places ran from 3.47 to 5.32 |
| **Can a search fix it?** | Mostly. 220 automatic one-step changes took 75 seconds. Average places became 4.45 to 4.56, but first places still ran from 11% to 37% |
| **Do tribes matter?** | **They didn't.** Drafters who ignored tribes averaged 4.05, committed ones 4.95. Strong top-tier units were simply better |
| **What fixes that?** | A set bonus: at 4 of a tribe each member gains +1/+1 every round, and again at 6. Committed drafters then averaged 4.19, mixed ones 4.81. It upset tribe balance again |
| **Does the shared pool bite?** | Barely. With 15 to 9 copies, four seats on one tribe did about as well as one. With 10, 8, 7 and 5 copies plus the set bonus, three of four tribes got worse when crowded |
| **How long is it?** | 16 rounds on average (11 to 40). About two triples each |
| **Does the leader run away?** | The leader after round 8 won 33% of matches |

**Lesson:** synergy has to be paid for on purpose. Test "mixed pile against committed tribe" every night, and aim for committed boards winning slightly more, with mixed boards alive.

**Targets for the full game [judgement]:** no tribe outside 4.2 to 4.8 average place, or outside 18 to 32% of wins when four share a lobby evenly. No unit on over 45% of winning boards. Mixed boards take 15 to 30% of wins. Zero units unused by winners.

## Rivals that feel like people

**What the research says**
- A 2026 system, [AutoTavern](https://arxiv.org/pdf/2610.33845), copied all 978 game objects of Battlegrounds and trained a bot that averaged 1.60 place over its last 20 ladder games. It took 20 days and about 10,000 experiments, for a game whose content changes with every patch.
- **Superhuman is the wrong target.** We need seven believable opponents, some of them bad.
- **What decisions are worth**, from the same paper, in places lost when the bot loses that choice: never taking the season's big bonus 1.94, picks from a small offer (discover) 1.64, targets 1.45, hero power 0.26, seeing opponents' boards **0.14**.
- So scouting barely helps, even for the best. **Rivals should scout because it looks alive, not because it wins.** In my simulator, avoiding crowded tribes also moved results by 0.13 places at most.
- The paper first built opponents from human statistics (tribe shares, upgrade timing, board strength by round), then matched them to the opponents really met. Do the same from owner and demo playtests.

**Approach to copy:** scored choices with personality weights, not learning. For each offer:

`score = stats + effect value + tier + same tribe x loyalty + pair or triple bonus - crowding x caution + noise`

| Rival | Weights | What you notice |
|---|---|---|
| The Steady | Balanced | Usually top four |
| The Climber | Upgrades early | Weak at round 5, frightening at 10 |
| The Brawler | Upgrades late, chases triples | Hurts you early |
| The Loyalist | One tribe, whatever comes | You can starve them |
| The Magpie | Ignores tribes | Strange boards, good units |
| The Watcher | Avoids what others buy | Changes plan and says so |
| The Beginner | Heavy noise | Your first win |

**Tested [calc]:** alone against seven Steadies, these seats averaged 4.3, 5.7, 6.1, 5.2, 4.2, 4.2 and 6.3. A random buyer averaged 7.8 and never came first. So styles differ in strength, and must be levelled until a style is not a difficulty.

**Difficulty without cheating.** Same coins and odds for everyone.
- **Lower:** more noise, late upgrades, poor order, forgotten rerolls.
- **Higher:** searched weights. A minute of automatic search gave a drafter averaging 3.8 against seven Steadies. In the other direction, one Steady among seven of them fell to 5.1.
- Trying every purchase in six quick mock fights did **not** help (4.4 against 4.3). Spend the time on better scoring.

**Looking human [judgement]**
1. They act during your shop phase, one visible purchase at a time, with pauses before hard choices.
2. They walk over and look at your collection. One line: "Fossils again?"
3. They change plan in public and are sometimes wrong.
4. They remember last night's match, in words only.
5. After a match, open their diary: "Round 6: I needed one more Knight. You had it."

**Never:** boards built to beat yours, extra coins, or perfect answers. Backpack Battles players [suspect rigging even where there is none](https://steamcommunity.com/app/2427700/discussions/0/4290314417253992556/).

**Testing balance**
1. The rules live in one file with no graphics and one seeded random source, so any match can be replayed exactly. AutoTavern does this too and runs [190 to 280 lobbies a second per core](https://arxiv.org/pdf/2610.33845). Mine ran 180 to 900 in plain JavaScript.
2. Each night: 20,000 mixed lobbies, 5,000 forced-tribe, 5,000 per curator, 1,000 with each unit removed.
3. Search for changes on one set of seeds, judge on another. The paper warns that the best of many versions always looks better than it is.
4. Bots can't tell you whether a build is fun or a loss feels fair. The owner can.

## What 3D has to add

**The danger:** Hadean's fights become unreadable when big, and its units are too small to love. Mechabellum loses frames [with many units on screen](https://vaporlens.app/app/669330/mechabellum.md).

**Decision: few, large, one clash at a time.** Two facing rows of seven at most, not a grid with thirty.

| 3D job | How |
|---|---|
| **Stats you can see** | An exhibit grows with its stats, up to 1.8 times. Triples turn gold. The number is still printed on its base |
| **Weight** | A mammoth hit slides its target back and shakes the case next to it |
| **Things break** | Fossils scatter, armour drops plate by plate, clocks spill gears. The wreckage stays until the round ends |
| **Camera as referee** | Wide shot by default. It pushes in only for a kill, a triple's first strike and the last clash |
| **Building is physical** | Crates open, exhibits step onto plinths, order is where they stand |
| **Rivals exist** | They stand at the edge of your hall and react |

**Keeping it readable**
- One attacker, one target, one line between them before the hit.
- Every effect fires in order with its name shown for 0.4 s. Chains speed up, never overlap.
- **Tape:** scrub the last fight, tap any death to see what caused it. [Turnbound sells its playback tools](https://store.steampowered.com/app/3802470/Turnbound/) on its store page.
- Before the fight: win, draw and loss chances from 1,000 quick simulations, optional. Hearthstone players already use [add-ons that show this](https://arxiv.org/pdf/2610.33845).

**The clip:** a gold Tyrant skeleton wearing a grandfather clock takes one step, and seven knights go down like dominoes. It needs no knowledge of the rules.

## How the best ones feel

I found no published timing tables, so these are targets, not measurements. **[judgement]**

| Moment | Time |
|---|---|
| Buy: click to plinth | 0.18 s, input never blocked |
| Reroll: crates drop in turn | 0.35 s in all |
| Upgrade: new wing lights up | 0.8 s, skippable |
| Triple: three merge, gilding runs up the body | 1.4 s, then the choice |
| First clash | 0.9 s: wind-up 0.35, hit-stop 0.06, reaction 0.3, gap 0.19 |
| Later clashes | Each 4% shorter |
| Whole fight | About 9 s for 13 clashes, 12 s for 18 **[calc]** |

My simulated late fights had a median of 12 to 13 clashes and 18 at the 95th percentile. Music follows the board: Teamfight Tactics' newest set uses [planning and combat contrast, and layers that respond to your team](https://www.invenglobal.com/articles/28608/unreal-engine-switch-gave-tft-creative-freedom-set-19-prismatic-tour).

## Keeping solo players for dozens of hours

**Why they stop:** Hadean players leave around [15 to 25 hours, when builds "converge on the same optimal patterns"](https://steampulse.io/games/1260590/hadean-tactics-1260590), and when the best mode is locked too long.

| Tool | Evidence | Here |
|---|---|---|
| **Different pieces each match** | Super Auto Pets' [random weekly pack](https://store.steampowered.com/app/1714040/Super_Auto_Pets/); Battlegrounds' rotating tribes | 5 of 8 tribes: 56 line-ups **[calc]** |
| **Heroes that change the plan** | 125 in Battlegrounds | 12 curators |
| **Difficulty ladder** | 8 to 20 levels in every solo game here | 12 "opening nights", each adding a rule and not just health |
| **Room to break it** | Custom mode is Hadean's [best-rated feature](https://steampulse.io/games/1260590/hadean-tactics-1260590) | Endless match after a win. Custom rules open from hour 2 |
| **Goals inside a match** | Riot splits unlocks into [flexible ones and hard "chase" ones made for highlights](https://www.invenglobal.com/articles/28608/unreal-engine-switch-gave-tft-creative-freedom-set-19-prismatic-tour) | A hidden legendary per tribe with a hard recipe |
| **New content** | Backpack Battles patched its demo [38 times](https://newsletter.gamediscover.co/p/how-backpack-battles-sold-650k-copies) | Two free tribes in year one |

## Setting and look

**Proposal: museums after closing time.** Exhibits wake at night. Eight curators bid for the same crates, and their collections fight for one touring crown.

**Evidence, strongest first**
1. **Readable groups.** Fossils, armour, stuffed beasts and clockwork need no explaining, and nobody confuses their outlines. Super Auto Pets and Batomon also use things everyone knows. **[judgement]**
2. **Fantasy is the default.** Tales & Tactics, Legendary Creatures, Astronarch, Warpack and [Warcamp Rivals](https://store.steampowered.com/app/5454460) all use it. One Hadean reviewer calls its cast generic.
3. **The fiction explains the rules.** A shared auction is the pool, crates are the shop, plinths are board slots, restoration is the triple, new wings are tiers.
4. **Little competition.** One search for museum auto battlers found only [Auto Statue Battle](https://store.steampowered.com/app/4182290/Auto_Statue_Battle/), 2D with three reviews.
5. **People buy museum games:** Two Point Museum reached [95% positive and twice its predecessor's players](https://mein-mmo.de/en/new-strategy-game-for-e30-excites-steam-95-positive-reviews-twice-as-many-players-as-its-predecessor,1235993) (headline only, and it doesn't name the game; the search tied it to Two Point Museum). That is a management game, so it is weak support.

**This is the least proven part.** Before month 2, show five strangers three silent clips: museum, scrapyard robots, back-garden insects. Keep the museum only if it wins. Avoid anything close to the film series about a museum guard, including its characters.

**The look: lamplight on real materials.** Dark green walls, oxblood carpet, brass rails, warm picture lamps, and moonlight through a glass roof. Bone, bronze, marble, fur, glass and gold leaf do the work, because materials and light are easier for code than characters. Not flat, pastel or navy. Each tribe has its own material, so colour is never the only signal.

**Worn out:** taverns, elves, orcs, demons, haunted board games.

## Base game plan

Conventional on purpose, with no twist.

**Working title:** *After Closing*. Not checked for existing use.

**Pitch:** build a museum by day, watch it fight by night. Seven rival curators want the same dinosaur.

**Goal:** win the Crown Exhibition across six cities, then beat the curator who has held it for 40 years.

### Loops
- **Round (about 1 min):** shop, arrange, fight, see the reason.
- **Match (14 to 20 min):** about 16 rounds. If you're knocked out you see your place, the diaries, and the finish at 4x. **[calc]**
- **Evening:** two or three matches. A top-four finish moves you on; a win opens something.
- **Campaign (12 to 15 h):** six cities of four matches, each with house rules and two resident rivals. Then opening nights 1 to 12, a daily match with unlimited tries, and endless.

### Systems
- **Economy, tiers, triples, pool:** Battlegrounds' shape with our own numbers. Six tiers in the full game.
- **Board:** up to seven in a row. Order decides who strikes first and who stands beside whom.
- **Set bonus** at 4 and 6 of a tribe.
- **Curators:** one power each, usually with a price.
- **Fittings:** at rounds 4 and 8, choose one of three rule changes for the match. The paper puts the most value in this kind of choice.
- **Rivals:** sixteen people, seven per match, with habits and memory for words only.

### Content

| | Demo | 3-month build | Full |
|---|---|---|---|
| Tribes (in a match) | 4 (4) | 5 (4) | 8 (5) |
| Units | 24 | 36 | 64: seven per tribe, eight neutral |
| Tiers | 4 | 5 | 6 |
| Curators | 4 | 6 | 12 |
| Rivals | 7 | 8 | 16 |
| Fittings | 0 | 12 | 40 |
| Halls | 1 | 2 | 6 |
| Opening nights | 0 | 4 | 12 |

Tribes: Fossils (break and return), Armour (shields), Taxidermy (go wide, strike first), Clockwork (grow over time), then Marble (huge and slow), Mummies (curses), Insects (swarms), Deep Sea (hide, then ambush).

**Price:** $14.99, as Batomon, Turnbound and Astronarch. One purchase, no packs.

### First 10 minutes
1. **0:00** A dark hall. One crate. Click, and a fossil raptor steps out and shakes off dust.
2. **0:20** Two more crates, coins for one. Then lights out: your raptor against a rival's knight.
3. **1:00** The reroll lever unlocks. **2:00** A second raptor appears; its base glows "one more".
4. **4:00** Third raptor. The gilding runs up its bones and you choose a piece from the next wing.
5. **5:30** The Loyalist walks over: "I was collecting those."
6. **7:00** Your Dire Wolf breaks, two bones appear, the Stegosaur grows twice. The tape shows why.
7. **10:00** The Climber, last until now, opens her third wing. You see trouble coming two rounds early.

This guided match uses 15 health, so it ends at about 12 minutes with a win or a near miss.

### Ending
The last champion fights with the board from your best win, gilded. Beat it and you hang the crown on any exhibit you ever fielded. It stays in the entrance hall with its match record.

## Twists

### 1. Salvage (recommended)
- **Rule:** after each fight from round 3, both sides pick one piece from what they broke and bolt it onto an exhibit: a knight's shield on a raptor, a clock in a bear. Two mounts per exhibit.
- **Changes:** who you fight matters. Beating the Armour player gives you shields. Your team looks like nobody else's.
- **Leaves alone:** shop, tiers, triples, rivals.
- **Finding:** players can't get attached to units they barely see. This makes growth visible and gives clips a subject. It borrows from `spoils` and `leftovers` in [`CONCEPTS.md`](../CONCEPTS.md).
- **Closest game:** Battlegrounds' magnetic mechs, which attach units you buy, not pieces of rivals. No separate clone search made.
- **Tested [calc]:** in a crude version, both sides added the best broken unit's tier in stats. The round 8 leader won 32% against 34% without it, so it doesn't seem to snowball. It didn't rescue losers either: the lowest living seat reached the top four in 20%, against 26%.
- **Compare:** same seeds with and without. Count clips the owner saves, and whether he can describe his final board from memory.
- **Fails if:** one keyword is always taken, or mixed silhouettes hide the tribe.

### 2. The open auction
- **Rule:** every fourth round, all eight curators bid coins for eight lots on one stage.
- **Changes:** you see rivals want things. Bluffing and spite become possible.
- **Leaves alone:** fights, tiers, triples.
- **Finding:** Riot's shared draft is a ["nexus of tough choices, player interaction, competition"](https://teamfighttactics.leagueoflegends.com/en-au/news/dev/dev-design-pillars-of-tft/).
- **Closest game:** Teamfight Tactics' carousel, where you grab instead of bidding.
- **Compare:** can the owner name more rivals' habits after five matches?
- **Fails if:** bidding is solved by "never overpay". A bot with that one rule should not win more than its share.

### 3. Your old collections
- **Rule:** one rival seat is filled by a board from one of your past wins, replayed round by round.
- **Changes:** a favourite build turns into something you must beat.
- **Leaves alone:** everything else. It is also the technical first step to other players' saved boards.
- **Finding:** acceptance of saved boards, and `old-selves` in `CONCEPTS.md`.
- **Closest game:** Backpack Battles and Turnbound, with strangers' boards.
- **Compare:** does it change what he builds?
- **Fails if:** he doesn't recognise himself.

### 4. One season, seven people
- **Rule:** the same seven rivals for a six-match season. Each keeps one trademark exhibit throughout, and so do you.
- **Changes:** you plan for known people, and can take a tribe to spoil a leader's season.
- **Leaves alone:** the match itself.
- **Finding:** Underlords players came to know bots by name ("Ricardo will always go for 6 knights"). Fondness and boredom came from the same habit.
- **Closest game:** none found; not searched.
- **Compare:** six linked matches against six separate ones.
- **Fails if:** a bad first match makes people restart the season.

## Systems and algorithms

| Hard part | How shipped games or research do it | Copy |
|---|---|---|
| **Fight** | Battlegrounds resolves the fight at once, then [the client plays it back](https://hearthstone.wiki.gg/wiki/Battlegrounds/Recruit): the wiki says combat "does not actually last any time" | Compute an event list first. Graphics only read it |
| **Effects** | [One table of event hooks per unit](https://arxiv.org/pdf/2610.33845), used by shop and fight | Same: arrive, sell, round end, fight start, strike, shield lost, break |
| **Shop** | Weighted draw from the remaining shared copies | Same |
| **Rivals** | Fixed builds in Underlords, by players' accounts; learned policy in AutoTavern | Scored choices plus personality |
| **Pairing** | No repeat within three rounds; a [ghost of the last player out](https://hearthstone.wiki.gg/wiki/Battlegrounds/Recruit) fills odd numbers | Same |
| **Saved boards** | Backpack Battles [uploads yours and downloads a pool that also works offline](https://steamcommunity.com/app/2427700/discussions/0/4290314417253992556/), by a player's account | Seed plus action list, a few KB per match |

## three.js pipeline

**Shipped evidence**
- [Puzzle Simulator](https://store.steampowered.com/app/5221180/Puzzle_Simulator/), on Steam since November 2026: "made with three.js and Electron", real 3D pieces, up to 40,000 per puzzle, online co-op. It has three reviews, so it proves the route and not the market.
- [Desktop Heroes](https://phaser.io/news/2026/04/desktop-heroes-phaser-electron-steam), Phaser and Electron, 2D: no official JavaScript library for Steam exists, and the third-party ones are "outdated and poorly maintained". Budget time for that.

| Part | Choice | Why |
|---|---|---|
| Renderer | `WebGPURenderer` with its automatic WebGL 2 fallback | [Ready since r171, about 87% browser support](https://www.utsubo.com/blog/threejs-best-practices-100-tips). Write shaders in TSL: older custom shaders don't carry over. Test the fallback weekly |
| Animation | Ordinary skinned models, 14 to 20 at once | Too few to need crowd tricks. Baked-animation instancing for insect swarms later |
| Physics | Rapier **[from memory, Apache-2.0]**, wreckage only | Results come from the event list, so physics can never change who wins |
| Pathfinding | None | Units step from plinth to target and back |
| Level building | One hall kit, instanced, baked light | Plus two moving shadow lights |
| Audio | Web Audio, layered stems per tribe | Hit sounds by material pair |
| Saving | JSON: seed plus actions, in IndexedDB or a file on Steam | Replays for free |
| Steam | Electron, tested in week 4 | Overlay, achievements, Deck |

**Frame budget: 60 fps on Steam Deck, 1280x800 [judgement, not measured]**

| Item | Draw calls | Triangles |
|---|---|---|
| Hall, merged and instanced | 25 | 80,000 |
| 14 to 20 exhibits, one shared material per tribe | 40 | 160,000 |
| Eight curators | 8 | 40,000 |
| Up to 400 broken pieces, instanced | 10 | 40,000 |
| Shadows | 40 | 120,000 |
| Effects and labels | 20 | 10,000 |
| **Total** | **143** | **450,000** |

The usual advice is [about 100 draw calls on phones, several hundred or more on desktop](https://www.utsubo.com/blog/threejs-best-practices-100-tips). Phones get one shadow light and 100 pieces. The browser demo should stay under 40 MB.

## Tools we must build

1. **Match engine** with no graphics: the simulator above, rewritten properly.
2. **Unit table editor:** stats, hooks, tribe. Every save runs 1,000 lobbies and shows what moved.
3. **Balance report:** win share by tribe, unit, curator and rival; mixed against committed; units nobody wins with.
4. **Rival lab:** seven weights on sliders, a purchase diary, and a blind test: "which rival is this?"
5. **Fight player:** load any seed, scrub, change timings live.
6. **Breaker:** cuts a model into 8 to 20 pieces ahead of time and marks mounting points for Salvage.
7. **Exhibit importer:** scales, re-materials and lights any model the same way, and prints a contact sheet at 64 px for outline checks.

## Art and sound sources

| Need | Source | Licence |
|---|---|---|
| Dinosaurs | [Quaternius, animated low-poly dinosaurs](https://quaternius.itch.io/animated-lowpoly-dinosaurs) | Page refused to load. OpenGameArt lists him as an ["all CC0 uploader"](https://opengameart.org/content/all-cc0-uploader-quaternius) (title only). **Check** |
| Knights, props | [KayKit Adventurers](https://kaylousberg.itch.io/kaykit-adventurers) | CC0, checked in the `hero-strategy` study |
| Animations | [KayKit character animations](https://opengameart.org/content/kaykit-character-animations) | Found in search, not opened |
| Skeletons | [KayKit Skeletons](https://www.godotengine.org/asset-library/asset/2566) | Found in search, not opened |
| **Real museum scans** | Smithsonian Open Access has CC0 3D scans **[from memory]** | Unchecked, and the best possible fit: real fossils and statues. Check each item |
| Stone, brass, wood, cloth | Poly Haven and ambientCG, CC0 **[from memory]** | Check |
| Interface sounds | [Kenney Interface Sounds](https://kenney.nl/assets/interface-sounds) | CC0, checked in `hero-strategy` |
| Clockwork, wreckage, hall, effects | Code | Ours |
| Music | A composer, one theme with a layer per tribe | By contract |

**Hard part:** low-poly packs and detailed scans don't match. The fix is one treatment for all: reduce to 4,000 to 8,000 triangles, drop original textures, apply our six materials. Try it on one dinosaur, one knight and one scan in week 1.

## First prototype

**The question: after five matches, can the owner describe at least three rivals by how they play, and does he change a purchase because of one?** Grey boxes, one HTML page, three weeks.

### Screen
- One room, camera fixed at 35 degrees, no orbiting. Your row of seven plinths in front; the shop's crates behind it. During fights the rival's row slides in where the shop was.
- Units are boxes: height shows health, width shows attack, colour plus a letter shows tribe. Numbers on the base.
- Left edge: eight portraits with health, tier and main tribe. Next opponent outlined.
- Rivals are capsules at the room's edge. When one buys, a small copy of the unit flies to it.

### Controls

| Action | Mouse | Key |
|---|---|---|
| Buy | Drag a crate to a plinth, or double-click it | 1 to 5 |
| Sell | Drag to the door | |
| Reorder | Drag along the row | |
| Reroll / freeze / upgrade | Buttons | D / F / E |
| Curator power | Button | Q |
| Look at a rival's last board | Hover a portrait | |
| Fight, then speed 1x, 2x, 4x | Button | Space |
| Undo, until the next reroll | Button | Z |

### Rules
- **Seats:** you and the seven rivals above. 30 health. No timer.
- **Coins:** 3, then +1 a round to 10, never saved. Buy 3, sell 1, reroll 1. Freezing is free.
- **Tiers:** 4. Upgrades cost 5, 7 and 9, each 1 less per round waited. Shop shows 3, 4, 4, 5.
- **Pool:** 10, 8, 7 and 5 copies of each unit by tier. Sold and eliminated units go back.
- **Triple:** three plain copies merge. Doubled base stats and doubled effect, bonuses kept, pick 1 of 3 from the next tier.
- **Set bonus:** at round end, with 4 or more of a tribe, its members gain +1/+1. With 6 or more, +2/+2.
- **Order in a fight:** the larger board strikes first, otherwise a coin flip. Then sides alternate, left to right. Targets are random, but Guards must be hit first. Both units deal damage. A Shield cancels one hit.
- **Damage to the loser:** winner's tier plus survivors' tiers. At most 5 in rounds 1 to 3, 10 in rounds 4 to 7, then 15.
- **Bonuses:** gained in the shop stay. Gained in a fight are lost, except the Stegosaur's.
- **Bones** left by Trilobite and Dire Wolf count as Fossils. A row never exceeds seven.
- **Odd seats:** fight the last eliminated board.

### Units
Attack/health are the tuned numbers from my simulator. **Armour came out too strong once the set bonus was added (3.4 average place), so retune before the owner plays.**

| Tier | Fossils | Armour | Taxidermy | Clockwork | Neutral |
|---|---|---|---|---|---|
| 1 | **Trilobite** 2/1. Break: leave a 1/1 bone | **Squire** 1/2 Shield | **Fox** 2/1. Arrive: +1/+1 to your best Taxidermy | **Music Box** 1/3. Round end: +1 health | **Bust** 1/3 Guard |
| 1 | **Raptor** 3/2. Break: Fossils +1 attack | **Halberd** 2/3 Guard | **Badger** 3/2 | **Tin Soldier** 2/2. Sells for 2 | |
| 2 | **Dire Wolf** 3/2. Break: two 1/1 bones | **Jouster** 3/2 Shield. Shield lost: neighbours +2 attack | **Wolf** 3/3. Fight start: Taxidermy +2 attack | **Automaton** 2/4. Round end: unit on its left +2/+2 | **Plinth** 2/3. Arrive: Shield and +1/+1 to your best unit |
| 3 | **Stegosaur** 3/4 Guard. When a Fossil breaks: +2/+3, and +2/+2 of it stays | **Armourer** 2/4. Round end: another Armour +1/+1 | **Stag** 4/4. Arrive: your Taxidermy +2/+2 | **Orrery** 3/5. Your first 3 rerolls each round: a random Clockwork +1/+1 | **Restorer's Cart** 3/4. Arrive: +2/+2 to one of each tribe |
| 4 | **Tyrant** 6/7. Your break effects happen twice | **Black Knight** 5/6 Shield, Guard. The first 2 Armour shields lost each fight return | **Bear** 7/7. Also hits the target's neighbours | **Great Clock** 4/8. Your round-end effects happen twice | **Mirror** 4/4. Your arrive effects happen twice |

**In the simulator but not to copy blindly:** doublers don't stack, and the set bonus was applied twice with Great Clock. Decide that by feel.

### Curators (not simulated)

| Curator | Power |
|---|---|
| **The Auctioneer** | 1 coin, once a round: swap one crate for another of the same tier |
| **The Restorer** | 2 coins, once a round: give a unit +1/+2 |
| **The Smuggler** | Every third round, your first purchase is free |
| **The Night Guard** | Your leftmost unit starts each fight with a Shield |

You choose from two. Rivals get none in the prototype, so their habits stay readable.

### Rivals
Weights to start from. "Upgrades" is the first round they will pay for tiers 2, 3 and 4. They also upgrade whenever it costs 2 or less (Climber 4, Brawler 0).

| Rival | Loyalty per matching unit | Favourite tribe bonus | Triple | Noise | Upgrades | Crowding |
|---|---|---|---|---|---|---|
| Steady | 0.6 | 1.2 | 2 | 1 | 2, 5, 8 | 0 |
| Climber | 0.6 | 1.2 | 2 | 1 | 2, 4, 6 | 0 |
| Brawler | 0.6 | 1.2 | 3 | 1 | 4, 7, 10 | 0 |
| Loyalist | 1.6 | 4 | 2 | 1 | 2, 5, 8 | 0 |
| Magpie | 0 | 0 | 2 | 1 | 2, 5, 8 | 0 |
| Watcher | 0.6 | 1.2 | 2 | 1 | 2, 5, 8 | 0.12 per unit held in the lobby |
| Beginner | 0.6 | 1.2 | 2 | 7 | 3, 7, 11 | 0 |

- `unit score = (attack + health) / 2 + 0.8 x effect value + 0.7 x tier + the terms above`. Effect values run from 0 (Badger) to 6 (Black Knight).
- They name a favourite tribe at round 3 and may change it at round 7.
- They buy the best offer if it beats 1.6 times their tier, reroll otherwise, and replace their weakest unit when full.
- Show purchases 1 to 3 s apart while you shop.
- **Level them first:** adjust until all but the Beginner average 4.0 to 5.0 in mixed lobbies.

### Build order
1. Engine and bots in Node. Reach the balance targets for tribes and rivals.
2. Shop, row, fights with boxes and the timings above.
3. Rivals at the room's edge, portraits, diaries.
4. Tape and win chances.
5. Salvage behind a switch: a Shield, a Guard, or half the broken unit's base attack. Boxes stick to boxes.

### How to judge it
Five matches with the rivals' names and habits, five with the same seats playing as identical Steadies. The owner isn't told which is which.

- **Go:** he describes three rivals correctly, changes at least one purchase per match because of someone, uses three different tribes, and plays an extra match.
- **Fix once:** he enjoys the shop but ignores rivals. Add the auction (twist 2) and retest.
- **Stop:** he can't tell the two sets apart, or skips fights by match three. Then the eight-seat idea has nothing over Underlords, and Salvage should move to a normal solo run or be dropped.

## Full build plan

| Stage | Weeks | Adds | In parallel |
|---|---|---|---|
| 1. Prototype | 1 to 3 | Everything above | Three-model look test |
| 2. Decide | 4 | Clip test with three themes; Electron, Steam and Deck test | |
| 3. Core | 5 to 8 | 5 tribes, 36 units, 5 tiers, Salvage, fittings, saves | Engine and units; rival lab; breaker and importer |
| 4. Looks | 7 to 11 | Hall, materials, breaking, curators, sound | One session per tribe; hall; audio |
| 5. Demo | 12 to 13 | 24 units in the browser, guided match, store page | Translation, trailer |
| 6. Early access | Months 4 to 8 | 8 tribes, 64 units, 12 curators, 16 rivals, six cities | Content by tribe; nightly balance |
| 7. After launch | Month 9 on | Saved boards of other players, two free tribes | Server; content |

## Scope

- **In 3 months:** the middle content column, one hall finished and one plain, Windows and a browser demo. That is **early access or a strong demo, not the full game**.
- **Cut first, in order:** second hall, fittings, curators 5 and 6, tier 5, rival 8.
- **Never cut:** the tape, rival habits, nightly balance, save anywhere.
- **Code can't do these well:** the capsule, curators' faces and gestures, animal movement, sculpting, music. Budget for an artist for the capsule and curators at least.

## Risks

1. **Crowding.** The November fest alone had dozens of entrants **[judgement]**. Guildrun may arrive first with more content.
2. **The rivals fail.** Players spot scripts quickly. This is the bet, so it is tested first.
3. **Solo players are fewer.** The estimates above put a decent solo auto battler at 17,000 to 71,000 copies. At $14.99 that is roughly $0.25M to $1M before discounts, refunds and Steam's cut **[calc, est]**. More likely than not we land below the middle **[judgement]**.
4. **Balance never ends.** It is the genre's top complaint, and my tests broke again with one new rule.
5. **Asset mismatch.** One treatment for scans and packs is untested.
6. **Steam packaging** depends on ageing third-party libraries.
7. **AI-made content.**
   - **Rule:** Valve wants disclosure of [any content that "ships with your game and is consumed by players" and was made with the help of AI tools](https://partner.steamgames.com/doc/gettingstarted/contentsurvey). In January 2026 it [said efficiency tools are not the focus](https://futigo.io/insights/steam-generative-ai-disclosure-statistics-2026).
   - **For us:** scripted rivals are not generative AI. Models, text, sound or translations made with AI tools must be declared. Code alone probably needn't be, but the form doesn't name it. That is my reading, not Valve's ruling.
   - **Sales:** disclosing games are recommended in [68.4% of English reviews, against 86.3% for games tagged procedural generation](https://www.invenglobal.com/articles/28608/unreal-engine-switch-gave-tft-creative-freedom-set-19-prismatic-tour) (a news teaser; I didn't read the study, and it doesn't prove cause).
   - **In this genre:** Turnbound's page advertises ["NO GEN AI"](https://store.steampowered.com/app/3802470/Turnbound/), and says even its bot boards were made by designers. Warcamp Rivals discloses AI images. So the word "AI" is loaded here: call them **rivals**, and use licensed or human-made art.

## Would a fan pick it over their top three?

Assume Battlegrounds or Teamfight Tactics, Backpack Battles, and Batomon.

- **As the plain base game: no.** Battlegrounds is free, with 240 units and real people. Batomon has the same price and more builds.
- **With rivals and Salvage: perhaps, for one group.** People who like eight-seat drafting but not timers, ladders or strangers. Underlords still gets 75 reviews a month, which hints that they exist but not how many.
- **What I changed after asking:** fights became one clash at a time; the set bonus came in because tribes didn't matter; scouting became character and not strength; Salvage moved from "maybe later" into the prototype; saved boards moved to after launch.
- **What stays weak:** the theme, the size of the audience, and whether scripted habits can carry 30 hours.
