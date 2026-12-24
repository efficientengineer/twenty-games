# rattle

Trap a ball between two walls, squeeze until it screams, then let it rip.

**Experience:** holding your nerve while the thing that gives you power breaks the thing that keeps you alive.

## Kill test: passed by bots, 2 rule changes
1,000 seeded runs per bot, with aim noise, 25% chance of one rattle too many and 6% missed catches. `node tools/bots.js 1000 '{}' 0`.

| Bot | Score | Of best |
|---|---|---|
| Thoughtful (repair need, low rows, score, wall cost) | 262 | 100% |
| Greedy (most blocks this shot) | 210 | 80% |
| Squeeze half your walls, best aim | 196 | 75% |
| Best fixed squeeze (8 or 10), best aim | 189 | 72% |
| Random | 90 | 34% |
| Fixed squeeze, straight up | 30 | 11% |
| Never (one rattle, straight up) | 10 | 4% |
| Always (never let go) | 0 | 0% |

Most common squeeze length in thoughtful play: 1 rattle, 23% of shots. Fixed-squeeze and greedy bots search every angle exactly, so they are far better than a person using the same rule.

What failed first, and the rule that changed:
1. A block reaching the bottom ended the run. Every bot died near shot 15 and greedy scored 93 to 100% of the best. Now a landed block cracks the wall below it, so there is one health bar and one way to lose.
2. Repair was one chip per catch. Greedy still scored about 90%. Now a catch repairs 1, plus 1 per 2 blocks broken, plus 6 per green block, so where you aim competes with how many you hit.

**For a human (cannot be run here):** does anyone stop squeezing within 60 seconds? Do people let go at different times, and can they say why?
