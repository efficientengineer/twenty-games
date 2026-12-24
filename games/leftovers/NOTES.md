# Leftovers
**Every hole you leave is a piece you must place next.**

- **Experience:** "I left that mess, and now it has a face and I have to find it a home."
- **5-second clip:** a tray goes blue with grinning holes, the last piece lands, and the holes peel out as solid blocks and drop into your rack.
- **Play link (private artifact):** https://claude.ai/artifact/WfPtAwLFAcZrQQJKpp3E2W

## Rules
Drag pieces into the tray. When nothing you hold fits, the tray drops: each connected hole becomes a piece, and the new pieces shown in outline arrive. More than 5 in the rack ends the run. Dealt pieces score 1 a cell. Pieces you made score cells squared. A tray with no holes gives 50.

- Smiling hole: it will fit the next tray, shown top right. Frowning, hatched hole: it won't.
- The small sockets show the next rack before you commit. Red with +1 means it would overflow.

## Controls
- Touch: drag to place (piece floats clear of the thumb), tap a piece to rotate.
- Mouse: drag; click a piece, wheel, right-click or R to rotate.
- Keys: 1 to 6 pick, arrows move, R rotates, Enter places, C scissors, P pause, M mute.

## Kill test: PASSED
1,000 seeded runs per bot on the final rules (`node sim/bots.js base 1000`).

| Bot | Mean score | Trays | % of best |
|---|---|---|---|
| never-press | 0 (no clock, by definition) | 0 | 0 |
| random | 49 | 3.2 | 4 |
| always-press (first legal spot) | 232 | 4.7 | 20 |
| biggest piece first | 135 | 3.8 | 12 |
| greedy for points, one move | 133 | 3.7 | 12 |
| tidy, one move (fewest holes) | 350 | 7.3 | 30 |
| tidy, whole tray searched | 315 | 7.4 | 27 |
| greedy, whole tray searched | 390 | 8.4 | 34 |
| one big hole, whole tray searched | 104 | 5.4 | 9 |
| whole tray searched, holes must fit next tray | 713 | 11.4 | 62 |
| hole-planner (also plays out the next tray) | 1148 | 17.6 | 100 |

- Tidy does not win, and planning more than doubles survival. No rule reaches 85%.
- The planner's own choices: a fewest-slots ending 75% of the time, a most-points ending 72%, biggest piece first 16%.
- **Caution:** 76% of its trays end with exactly one hole, and 99% of its holes fit the next tray. The variety is in which hole, not how many.

## Closest games checked
[Puzzle Pave](https://puzzlepave.com/) (fill the grid, gaps just mean unfinished), [Reverse Tetris](https://pazoff.itch.io/reverse-tetris) (a key inverts the board, gaps turn into fixed blocks), [Puzzle-Ominos](https://bobthedeleter.itch.io/puzzle-ominos) (fit given pieces). None turns a gap into a piece you must place. Two searches and five pages can't prove originality.

## Passes
0. **Grey box.** Trays had enclosed missing cells that looked like holes the player left. Changed the generator to chunky outlines with nothing enclosed. Deleted one-cell-wide trays.
1. **Art, sound, forecast.** Holes couldn't be told apart as good or bad. Added faces and hatching from the fit with the next tray, and the socket strip.
2. **Loss and drop.** The losing tray slid away before you could read it, and the drop was too quick. Now it freezes with its holes open and the extra pieces bounce out red. Deleted the score behind the end panel and a mouse icon that resembled a famous one.
3. **Reading pieces.** Dealt pieces vanished against the tray once placed; gave them outlines. Drove all six unlocks at 360 px. Cork cost a slot and was useless, so it got its own.
4. **Clutter.** Deleted numbers on dealt pieces and their score popups. The tray rim turns red before an overflow. The first run ever uses a friendly fixed seed.
5. **Cost and scale.** Deleted the moving background stripes (now static CSS). End panel scales on desktop.
6. **Pace.** Trays 2 and 3 had about two placements each. The second dealt piece now starts at tray 2, which filled them and widened the gap between lazy and careful play.

## Unlocks (by trays finished, any run; one at a time; own best score each)
Planner bot, 100 runs: Mirror 1121, Glue 1015, Cork 634, Scissors 1193 (the bot never cuts), Crumbs 2138, Six pack 795. Dailies are always played without one.

## Checked
Headless Chromium with real touch, mouse and key input at 390x844, 360x640, 844x390 and 1440x900: no console errors, no network requests. Frame time p50 16.6 ms, p95 about 20 ms on a desktop-class container. Not measured on a phone. Sound was not listened to.
200x112 still: fitting blocks in a tray reads at once. The overflow reads only in a danger moment, from the red rim and full strip.

## Known weaknesses
- Looking ahead is mental work. A casual player may see giant pieces as bad luck, not as their own doing.
- Giant holes make short trays, sometimes one or two placements.
- Crumbs is clearly easier and gives long runs (11 of 100 bot runs reached the 60-tray cap).
- No undo once a piece is dropped.
- Teal and blue tell which tray a piece came from and nothing else.
- Art and sound are all code, no libraries. Six palette colours plus their darker shades.

## A human must judge
- Does a new player understand within two trays that the blocks are their own holes?
- Do they start shaping holes on purpose by run 5, or play tidy and shrug?
- Is dragging pleasant for 60 seconds, muted?
- Do the smile and frown help, or do they solve too much?
- Does the sound suit it, and is any phone below 60 fps?

`sim/engine.js` is the rules source; `node sim/sync.js` copies it into `index.html`.
