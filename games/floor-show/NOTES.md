# Floor Show

The tile under your feet is your weapon.

## Kill test: PASSED (grey boxes, before art)
`node bots.js 1000`, one hop or stay per beat, seeded runs.

| Bot | Mean score | Beats survived |
|---|---|---|
| Never move | 1.7 | 16 |
| Random | 17.6 | 36 |
| Always hop | 29.5 | 48 |
| Fixed loop round the floor | 20.8 | 39 |
| Loop that reverses at holes | 28.7 | 48 |
| Camp on ring tiles | 29.8 | 49 |
| Hop to fullest tile | 23.1 | 41 |
| Greedy (most kills now) | 58.7 | 76 |
| Dodge first, then kills, then fuel | 426 | 221 |
| Same, with 12 to 50% random mistakes | 238 | 161 |
| Look 3 beats ahead (200 runs) | 6165 | 703 |
