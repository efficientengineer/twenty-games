# Floor Show

**Hook:** the tile under your feet is your weapon. Keep dancing or burn it out.

**Experience:** you feel like a dancer turning a mob into choreography, always one hop from the right spot.

**Play:** https://claude.ai/artifact/6f9N3zqLuM5UqQSYt2iH6q (private)

**5-second clip:** three hecklers line up, one hop, one beam, "x3", dead tiles light up again. For the loss: a stage hook drags the dancer off.

## Controls
Swipe or drag anywhere, tap or click a neighbouring tile, or arrows/WASD. P pause, M mute, Space again.

## Rules
- Every hop fires the tile you land on. Stay, and it fires again on the beat. Each shot burns a panel; a tile with none left is dead and can't be entered. Ring and double beam burn two.
- Hitting two or more at once relights one panel per hit on your emptiest tiles. Single hits pay nothing.
- The next tile is shown all wave. Between waves it lands on whichever tile you stand on, and recharges its neighbours.
- Matching neighbours are wired together and fire together.
- Round hecklers step straight, triangles step diagonally, squares take two hits and move every other beat. Small arrows show each next step. A red frame means you will be hit if you stay.
- Three hits ends the run. A hit relights the floor, so a mistake gives room to recover.

## Closest games
Morphblade is nearer than Imbroglio: hexes are weapons and the board is built between waves. Both are turn-based as far as the pages read show (inferred for Morphblade, whose rules were read on a wiki and its maker's blog, not played). Different here: real time, tiles that fire by themselves and burn out, relighting only by multi-hits, and a new tile that crushes the one you stand on. Hexstride has a crumbling floor and automatic attacks, but weapons come from a class.
- https://giantbomb.com/wiki/Games/Morphblade
- https://www.pentadact.com/tag/morphblade/
- https://yawp-games.itch.io/hexstride
- https://gamedeveloper.com/design/freedom-through-constraints-the-design-of-michael-brough-s-i-imbroglio-i-

## Kill test: PASSED
`node bots.js 1000` reads the rules out of `index.html`. One hop or stay per beat, 1,000 seeded runs each, starting tiles, final rules.

| Bot | Mean score | Beats survived |
|---|---|---|
| Never move | 2 | 17 |
| Random | 13 | 34 |
| Always hop | 20 | 44 |
| **Fixed loop round the floor** | **16** | **38** |
| Loop that reverses at dead tiles | 21 | 45 |
| Hop to fullest tile | 18 | 40 |
| Leave only when threatened | 7 | 26 |
| Camp on ring tiles | 17 | 40 |
| Most kills now | 29 | 59 |
| Dodge, then kills, then fuel | 67 | 106 |
| Same, with 12 to 50% random mistakes | 67 | 101 |
| Look 1 beat ahead | 179 | 165 |
| Look 3 beats ahead | 3883 | 753 |

- Best one-line rule (most kills now) gets under 1% of the best bot. The limit was 85%.
- No option is right over 80% of the time: the best bot stays 38% of beats and hops 62%.
- Burnout matters: with endless panels, ring camping survives 149 beats instead of 40.
- Passed first in grey boxes (loop 21, best 6317), before art.
- Bots have perfect input and runs are capped at 900 beats. They show that the choice is real, not that it is fun.

## Passes
1. **Wrong:** title clipped, glyph under the dancer unreadable, killer missing from the death frame, beams hidden. **Changed:** fitted title, bigger warnings, killer and its route shown. **Deleted:** the glyph under the dancer.
2. **Wrong:** ring-heavy floors lasted twice as long as others; Freeze and Charger were weak. **Changed:** ring burns two panels, Charger gives three, Freeze lasts three beats. **Deleted:** the cheap ring.
3. **Wrong:** the end panel covered the kill, wide HUD touched the arena. **Changed:** stage slides up. **Deleted:** score, hearts and wave HUD on the end screen, which repeated the panel.
4. **Wrong:** ring reach invisible on tiles, pause menu could throw a run away, dashes merged on big screens. **Changed:** blast outlines on tiles, side panel on landscape phones. **Deleted:** Daily and Share from pause, step arrows for blocked hecklers.
5. **Wrong:** the floor was nearly full by wave 5, so burnout did nothing. **Changed:** softer ramp, landing tile recharges neighbours. **Deleted:** the relight from single hits.
6. **Wrong:** nobody is told why the floor goes dark. **Changed:** a run with no double hit ends with "Hit two at once to relight dead tiles", shake starts off under reduced motion.

## Checks
- Headless Chromium with real mouse, keyboard and touch events: no console errors, no network requests. 390x844, 360x640, 844x390, 820x1180 and 1440x900 looked at.
- Median frame 16.7 ms, 95th percentile 18 ms. With 4x CPU throttle: 17 and 23 ms. Not measured on a real phone.
- 200x112 still: the dancer on a tile floor and the red faces closing in are readable. The individual weapon icons are only just readable.

## Known weaknesses
- The single-hit rule is the least obvious one and is only explained after a run.
- Ten icons to learn. Copycat and Charger may need several looks.
- Late waves get faster but bring no new kind of heckler after wave 4.
- An average run is probably about a minute; the bot with mistakes lasts 101 beats.
- Sound was written blind: nobody has heard it.

## A human must judge
- Is hopping on the empty floor pleasant for 60 seconds, muted?
- After three runs, can the player say why tiles go dark and how to relight them?
- Do players plan where the next tile lands, or just stand anywhere?
- Is a beat of 0.65 s at wave 1 too slow, and 0.36 s at wave 13 too fast?
- Do swipes ever go the wrong way on a real phone? Is the music good?

Art and sound are all made in code. No libraries.
