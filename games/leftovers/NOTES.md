# Leftovers
Every hole you leave is a piece you must place next.

## Kill test: PASSED (grey box, 1,000 seeded runs per bot)
| Bot | Mean score | Trays | % of planner |
|---|---|---|---|
| never-press | 0 | 0 | 0 |
| random | 68 | 3.9 | 10 |
| always-press (first legal spot) | 134 | 4.8 | 19 |
| tidy, one move at a time (fewest gaps) | 98 | 5.3 | 14 |
| tidy, whole tray searched | 100 | 5.5 | 14 |
| greedy, whole tray searched for points | 131 | 5.8 | 19 |
| one big hole, whole tray searched | 55 | 5.0 | 8 |
| whole tray searched, holes must fit next tray | 428 | 8.9 | 62 |
| hole-planner (also plays out the next tray) | 690 | 12.6 | 100 |

Planner's tray endings: 1 hole 63%, 2 holes 31%, 3+ 5%. It takes a fewest-slots ending 70% of the time and a most-points ending 78%.
