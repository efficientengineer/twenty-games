# Open Book Duel (hero strategy, 3D prototype)

**Play:** https://claude.ai/artifact/4cuagSX7Mm1kUyg3S8Ru9s (private to the owner), or open `index.html`.

**Question for the owner:** did you change your build because of what the rival was doing, and was the change a real choice or an obvious lookup?

## Controls
| Action | Keys |
|---|---|
| Move | WASD, or right-click the ground. Attacks are automatic |
| Pick a target | Left click it |
| Abilities | Q, E, R, aimed at the mouse |
| Give orders | Hold Space (time slows, whole board shows), click a guard, click a place. Or press 1 or 2, then click a place or the small map |
| Call both guards | F |
| Giant pawn lane, after a shrine | Z north, X south |
| Tuning panel | ~ |

## What to try first
1. Ram, page Shown, rival's hands Even. If you die a lot, set the hands to Slow: only aim and reactions change, never money or health.
2. Read the rival's page top right. At the next bell, answer it.
3. In another match, buy Horn or Maul when your build is losing fights, avoid its hero and trade towers.
4. Six matches Shown and six Hidden, mixed. Every purchase asks "because of the rival" or "my own plan". The end screen keeps the tally until the page is reloaded; copy the log before closing.

## How the rival thinks
- **Commander, every second.** It scores every way to place its three pieces, using strength near each place, travel time, tower health and the shrine. The best plan is named on screen with a reason: Trade, Group, Defend, Retreat, Shrine, Overload, Split, Hold. Its targets are circled on the small map.
- **Buyer.** It compares every item in an estimated duel plus map value, and shows the next one with a reason ("because you own Plate: it goes through blocking").
- **Bluff.** At most once a match it buys something other than the page showed, only if you bought at that bell and the switch clearly beats your new build. The page says whether the bluff is still unspent.
- **Your guards** only go where you send them. They run home when hurt or outnumbered, say why, then return.

## Bot matches, movement on
Run with `node bots.js 100`. Both sides use the same commander and hands, so these measure buying only. They don't show how hard the rival is for a person.

| Check | Result |
|---|---|
| Bot that answers the shown item | wins 54 to 60% |
| Bot that answers only what the rival owns | about 50 to 57% (60 matches, noisy) |
| Bot with a fixed build, ignoring the rival | wins 34% of 400 |
| Bot that buys at random | wins 23% of 60 |
| Win rate by item, both sides random, 700 matches | 44% (Cloak) to 55% (Ember, Maul) |
| Ram against Reed, same matches | 48 to 52 |
| Best fixed builds, four retested at 100 matches | 30 to 47%, none reaches half. All 120 were screened at 12 matches each on slightly earlier numbers |
| Behind in the duel at the end (under 40%) | wins 52% holding a map item, 45% without. Small gap |
| Bluff used | about 7 in 10 matches against the answering bot |
| Length | about 8.5 to 10 minutes; 8 to 28% go to the 12:00 limit |
| Rival plans per match | Split 14, Overload 14, Defend 8, Retreat 7, Group 5, Trade 4, Hold 4, Shrine 4 |
| Guard deaths | about 2.7 per guard per match |

The shown page is worth less here than in the paper test (54 to 60% against 92 to 98%), so it is no longer an automatic win.

## Changed from the spec
- **Two map items added:** Horn (pawns hit towers 50% harder, 12% more health) and Maul (you and your guards move 18% faster and hit towers 6x harder). They do almost nothing in a duel.
- **Items:** Blade +38, Grip +52%, Ember +115%, Cup 35%, Plate 36, Cloak 60% and +240 health, Salt 90% and +22 damage, Pike 3.6% and ignores 80%.
- **Ram:** 1,230 health, speed 6.2, 65 damage at 1.1 a second, range 2.8, Q 130 every 5 s, E 110 every 8 s, R 260. His hits slow.
- **Reed:** 700 health, speed 5.7, 50 damage at 1.35 a second, range 7.5, Q 120, E 90, R 260.
- **Money:** 350 at the start and 250 a bell, so everyone can buy at 0:00 and 2:00. One purchase a bell.
- **Buildings:** tower 3,000, core 3,000. The core now shoots (80 damage), and can't be hurt before 4:00.
- **Pawns** grow 28% a minute after 4:00, to stop stalemates. Giant pawns do less to buildings.
- **Respawn:** 12 s plus 3 s a bell. Hurt guards run 25% faster.
- **Bell order:** the rival's page is a promise, you buy, then it buys. That is what lets it bluff.

## Research
11 web calls used of 15.
- [Core mechanics of influence mapping](https://www.gamedev.net/articles/programming/artificial-intelligence/the-core-mechanics-of-influence-mapping-r2799): strength fades exponentially with distance; plans need refreshing about once a second, not every frame.
- [Enemy attacks and telegraphing](https://gamedeveloper.com/design/enemy-attacks-and-telegraphing): every big attack gets a pose, a ground shape and a sound before damage.
- [What makes hits feel heavy](https://exputer.com/features/what-makes-combat-hits-feel-heavy-action-games/): short freeze on strong hits, layered sound on the same frame.
- [Basic attack, League wiki](https://wiki.leagueoflegends.com/en-us/Attack_Move), read in part: nearest-target choice and short wind-ups.
- Two pages failed to load (input buffering, utility AI patterns). Those parts, and every timing number, are my own judgement.

## Tested
Four long scripted matches with real keys and mouse at 1440x900, two played to the end, plus a staged fight and a check of every control and screen. **No person has played it.** The script loses to the rival, mostly because it never dodges. No console errors; three.js 0.159 logs one deprecation warning. About 25 frames a second at reduced quality; the workspace has no graphics chip, so expect far more on a real one.

## Known problems
- **Fight feel and sound are unproven.** I checked stills and state, not motion or audio.
- **Rival favours Plate** (almost every match) and rarely buys Salt, Grip or Blade.
- **Shop shows a lot of numbers** for a first purchase.
- **Reed bots** barely play around Hop.
- Spare gold piles up late, since only one purchase a bell is allowed.

## Cut
Rival styles, memory between matches, difficulty levels for buying and commanding, saves, art, controller support.

## Files
`src/` holds the parts, `./mk.sh` joins them into `index.html`. The rules are in `src/sim.js` and never touch the page.
