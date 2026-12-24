# Auto battler: "After Closing"

**Play:** https://claude.ai/artifact/Wg6tkAYTN1ciknCYGbvgNb (private to the owner), or open `index.html`. It needs a connection for three.js 0.170.0 from jsdelivr.

**The question: after five matches, can you describe at least three rivals by how they play, and did you change a purchase because of one?**

## Controls

| Action | Input |
|---|---|
| Buy | Click a crate, drag it to a place in the row, or 1 to 5 |
| Reorder | Drag along the row. The left end strikes first |
| Sell | Drag to the red door, or hover and press X |
| Reroll, freeze, upgrade | D, F, E |
| Curator power | Q, then click a target |
| Undo, until a reroll or triple | Z |
| Fight, then change speed | Space. S skips |
| Read a unit or rival | Hover |
| Tuning panel, mute | ~, M |

## Try first
1. One normal match. Buy pairs, aim for four of a tribe, and watch "Wanted by" on the crates.
2. After a loss, read the reasons, then click a square on the strip to see that break again.
3. A match with **Salvage** on.
4. Matches with **Blind test** on. Half the time all seven rivals are the Steady under different names. You guess at the end.

## What is in it
- 24 units, 4 tribes, 4 tiers, one shared pool, triples, set bonuses, 4 curators, ghosts for odd seats.
- Rivals shop while you do, one purchase every 1 to 3 seconds. Units fly to their shelves, banners show the tribe they want, and they walk over to comment.
- They say so when they change plan, take a unit you need, or lose one to you. Their diaries open at the end.
- "Why you lost" is computed: the fight is re-run without each enemy unit and with 14 other orders of your row.
- `node sim.js 3000` prints the balance report from the rules inside `index.html`. Add `salvage` for that mode.

## Balance, measured with bots

3,000 mixed lobbies for the rivals, 3,000 lobbies with two seats forced on each tribe. Average is 4.5; the unit search ran for about 23 minutes, then I adjusted by hand.

| Rival | Average place | Wins | What the bots really do |
|---|---|---|---|
| Steady | 4.05 | 16% | |
| Climber | 4.45 | 15% | Tier 3 by round 4. Wins about 41% of fights in rounds 3 to 7, 63% after round 10 |
| Brawler | 4.77 | 9% | Still tier 1 at round 4. Wins 62% early, 50% late. Most triples |
| Loyalist | 4.26 | 20% | Six of one tribe at round 10. Others have about four |
| Magpie | 4.30 | 9% | Largest tribe is three |
| Watcher | 4.08 | 13% | Changes plan 0.8 times a match, others up to 0.4 |
| Beginner | 5.63 | 4% | Meant to be weak |

The "really do" column comes from 600 lobbies, run just before the last small change to the Watcher and Black Knight.

| Tribe | Place, spec's numbers | Place now | Share of wins now |
|---|---|---|---|
| Fossils | 5.08 | 4.39 | 20% |
| Armour | 4.32 | 4.27 | 30% |
| Taxidermy | 4.07 | 4.56 | 22% |
| Clockwork | 4.53 | 4.78 | 28% |

- With my drafters the outlier was weak Fossils (6% of wins), not strong Armour. Black Knight was still on 62% of winning boards; now 49%.
- Committed boards average 4.09, mixed ones 4.91.
- Salvage does not upset the rivals: all but the Beginner stay between 4.0 and 4.5. The leader after round 8 wins 32%, against 33% without it. Measured just before that same last change.
- Matches last 16 rounds. Fights from round 5 on take about 11 to 13 seconds at 1x, 19 at most in 95% of cases.

## Numbers I changed

| What | Spec | Now | Why |
|---|---|---|---|
| Copies per unit by tier | 10, 8, 7, 5 | 6, 5, 4, 3 | Crowding a rival did nothing (0.13 places with three others on her tribe). Now 0.45 |
| Trilobite | 2/1 | 3/1 | Fossils too weak |
| Raptor's break | +1 attack | +2 | Same |
| Dire Wolf | 3/2 | 4/2 | Same |
| Stegosaur | 3/4, +2/+3, keeps +2/+2 | 5/4, +3/+3, keeps +2/+2 | Same |
| Squire, Halberd | 1/2, 2/3 | 1/3, 2/4 | Paid for by the Black Knight |
| Armourer | 2/4, gives +1/+1 | 3/4, gives +2/+2 | Same |
| Black Knight | 5/6, returns 2 shields | 4/4, returns 1 | On too many winning boards |
| Fox | 2/1, gives +1/+1 | 1/1, gives +2/+2 | Weaker body, clearer effect |
| Wolf | 3/3 | 3/1 | Taxidermy too strong |
| Stag | 4/4, gives +2/+2 | 2/3, gives +3/+3 | Same |
| Bear | 7/7 | 4/8 | Same |
| Tin Soldier | 2/2 | 2/3 | Clockwork slightly weak |
| Automaton, Orrery, Great Clock | 2/4, 3/5, 4/8 | 1/5, 4/5, 4/7 | Search result |
| Bust | 1/3 | 3/3 | Nobody bought neutrals |
| Plinth | 2/3, gives +1/+1 | 2/2, gives +3/+3 | Same |
| Repair Cart | 3/4, gives +2/+2 | 3/5, gives +3/+3 | Same |
| Mirror | 4/4 | 5/3 | Same |
| Buying | Drag or double-click | One click | Quicker, and Z undoes it |
| Great Clock and the set bonus | Open | Set bonus is not doubled | Easier to explain |

Rival weights moved too: see `RIVALS` in `index.html`.

## Research
- [Battlegrounds combat rules](https://hearthstone.wiki.gg/wiki/Battlegrounds/Combat): larger board first, left to right, Guards first, damage from tier plus survivors.
- [The making of Battlegrounds](https://pcgamer.com/the-making-of-hearthstone-battlegrounds-we-wanted-a-mode-that-didnt-feel-as-pulverising): a hand of cards was slow, so units go straight to the row. Page 1 only.
- [Why they made an auto battler](https://www.gamedeveloper.com/design/why-the-i-hearthstone-i-devs-wanted-to-make-an-auto-battler): losing early must be cheap, hence a rematch on one key.
- [Open combat simulator](https://github.com/twanvl/hearthstone-battlegrounds-simulator): run a fight many times for win chances and to try other orders. I read the README only and took no code.
- [A player's complaint about slow chains](https://eu.forums.blizzard.com/en/blizzard/t/hearthstone-battleground-slow-animations-demon-combo-enchanter-tricksters-felbat-misses-end-turn-triggers/16293): each effect in a chain is 15% shorter than the last.
- [The AI in Hex](https://develop.vice.com/en/article/hex-tcg-ai/?nb=1): templates plus quirks, never fully predictable, and aim "to lose convincingly".

## Known problems
- **No person has played it.** I checked it with scripts using real keys and mouse in headless Chromium at 1440x900, over seven matches or part-matches, plus single-feature tests.
- **Frame rate is unproven.** The workspace has no graphics chip: software drawing gave 4 fps. With drawing switched off the game loop held 60. A round 1 scene is 87 draw calls and 16,000 triangles.
- I could not open the private link from here. The same file runs locally, and the CDN copy of three.js matches the one I tested.
- Sound has never been heard, only run without errors.
- Denying a rival works, but gently. One player on her tribe costs the Loyalist about 0.2 places.
- Clockwork is still a little weak and Armour a little strong.
- In late rounds, card text can cover the heads of big units in your row.
- Mouse and keyboard only. Touch is untested.

## Cut
- Physics library: wreckage uses a few lines of code.
- Freeze for rivals, curators for rivals, saves, music, and rivals remembering more than your last match.
