# Kingbait

**Hook:** Make them hit each other.
**Play (private):** https://claude.ai/artifact/X2qwYmuPFVAtZKNXFE16Gj
**Experience:** You are the smallest thing on the board, everyone is staring at you, and you walk off just as they all arrive.
**5-second moment:** Five thick lines converge on a tiny king, he steps aside, and five pieces explode on the square he left.

## Rules
- Step one square. Every piece that could see you charges the square you left. Two or more smash for n x n points. One alone lands and stays beside you.
- Red cross: a charge passes through it, so you can't step there. Red ring: legal, but you would be boxed in next turn. Number: how many pieces will see you on that square.
- Ghosts in dashed rings land after your step. If the square is taken they wait.
- Arrivals rise from 1 per turn by 0.04 a turn. You lose when no step is left. The deal is seeded and ignores your score.

## Controls
- Touch: tap a square or swipe anywhere. Press and hold a square to preview, tap a piece to see its reach.
- Mouse: hover to preview, click. Keys: arrows (two together for diagonals), QWEADZXC or numpad, 1 to 8 in Knight Boots. Esc pause, M mute, Space again.

## Kill test: passed
`node dev/bots.js classic 1000 2` runs bots on the engine inside index.html. Open Court, 1,000 runs each:

| Bot | Mean score | Median turns | Share of thoughtful |
|---|---|---|---|
| Random | 180 | 41 | 16% |
| Flee being seen (never-press) | 42 | 24 | 4% |
| Flee the nearest piece | 155 | 38 | 14% |
| Most lines (always-press) | 531 | 75 | 47% |
| Greedy, one step, avoids traps | 834 | 93 | 73% |
| Thoughtful, three steps ahead | 1139 | 98 | 100% |

- Concept test: fleeing the nearest piece lasts 38 turns, baiting 75 to 98.
- The most-lines rule agrees with the thoughtful move 62% of the time (limit 80%).
- Every other court (200 runs each): greedy gets 61 to 77%.
- Survival barely separates greedy from thoughtful (93 v 98 turns). The skill gap is in score.

## Closest games
Read 6 itch.io pages (store text only, none played): King Chesscape, Lonely Chess, Checkcross, Cheque-Mate, Kings Pawn, King's Gambit. None describes pieces striking the vacated square or destroying each other. This does not prove novelty. Shotgun King and Robots/Daleks are from the research file, not opened. No twist change needed.

## Passes
1. Grey box. The concept let you die by stepping into a lit path; that became a refused step, so losses come from position and not mis-taps. Pressure was far too low (careful bots never died), so arrivals now rise without a cap.
2. Full build. Wrong: score covered the title, bursts hid the next decision, one good run opened almost every court. Changed: shorter effects, one unlock per run. Stampede got fewer knights (greedy was at 87% against a shallower bot).
3. Deleted the Rook Rush court (blandest, greedy 83%) and the options row on the end panel. Daily took the free slot.
4. Pause panel ran off a 390 px phone, HUD wrapped at 320 px, a panic tap could skip the death. Fixed all three.
5. Goal line asked for a goal already met, ghosts covered the numbers, trap rings looked like arrival rings. Ghosts moved underneath, trap rings are solid red.

## Checked
Headless Chromium at 390x844 and 1440x900 with taps, clicks and keys; swipes and arrow diagonals 20 of 20 each; layouts at 320x568, 360x640, 768x1024, 844x390. No console errors. Frame time 16.7 ms median, 20 ms at the 99th percentile; with a 4x slower CPU 16.6 median, 19 at the 95th, one 47 ms spike. No real phone used.

## Unlocks
Stampede (knights), Small Hall (5x5), Twin Queens, Four Pillars (walls block lines), Knight Boots (you move like a knight), Gold Rush (gold doubles a smash).

## Weaknesses
- The numbers may do too much of the thinking. Without them, people who don't know chess may be lost.
- A good run hits a wall near turn 100, so expert runs have similar lengths.
- At 200x112 the converging lines read; how you lose reads less well.
- On end screens under about 660 px tall the panel covers the bottom row, after a second of full view.
- Knight Boots needs number keys, which only show after a key press.
- No library. Art and audio are all code.

## Only a human can judge
- Can a new player predict a smash by turn 5, without help?
- Do they stay near danger for a bigger smash, or just tap the largest number? Try it with the numbers hidden.
- Is the first loss understood and does it lead to another run?
- Sound and music: never heard, only checked for errors.
- Feel of the hit pause, and one-thumb reach, on a real phone.
