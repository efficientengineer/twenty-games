# KILL TEST FAILED

One rule, "wait for the most points you are 95% sure of, then stop", scores **97% of the best bot** (71.0 against 73.4, 1,000 runs each). The limit is 85%. Two rule changes did not fix it, so there is no art, sound, unlocks or daily seed. This is the grey-box version.

**Hook:** Musical chairs, but you run the music. Get Nan a seat.
**Play:** https://claude.ai/artifact/3fu5a9pqDE88QAd1UgjY6z (private), or open `index.html`.
**Controls:** tap, click or any key stops the music. The same input restarts after a loss.

## Reading the grey box
- Pink is Nan. She is slow. If she is left standing the run ends.
- Red ring: who is left standing if you stop now.
- White square: the chair Nan would get. Thin lines: guests she would beat to it. More beaten guests, more points (1, 2, 4, 7...).
- Brown to red dots: guests she has beaten before. They are faster and go for her chair.
- Top left: score, points if you stop now, seconds until the song ends by itself.
- Role picked from the two write-ups: the person at the stereo, with a friend in the ring (`rigged-chairs`). It gives you a rival to choose as well as a seat to win.

## Final numbers
`node bots.js 1000`. Every bot misses its aim by a random 55 ms (standard deviation). The aiming bots see the whole song ahead, which a person can't. "Sure" means the chance Nan is seated despite that wobble.

| Bot | Mean score | Stops | % of best |
|---|---|---|---|
| random | 2.0 | 2.5 | 3 |
| always press at once | 1.7 | 2.6 | 2 |
| never press | 1.4 | 1.9 | 2 |
| first safe moment | 10.7 | 9.4 | 15 |
| safest moment in the song | 49.8 | 33.8 | 68 |
| greedy (most expected points) | 43.3 | 8.7 | 59 |
| first moment 95% sure with 1+ beaten | 56.6 | 25.9 | 77 |
| first moment 95% sure with 2+ beaten | 62.3 | 20.8 | 85 |
| **most points while 95% sure** | **71.0** | 18.4 | **97** |
| thinker (also weighs who leaves and who gets angry) | 73.4 | 20.0 | 100 |

The concept's own test passes: stopping at the first safe moment gets 15%. The shared test fails.

A stronger planner that plays 8 candidate moments forward 9 stops, 5 times each, scored 59.5 over 60 runs, below the thinker's 72.9 on the same seeds. So I found no hidden depth, but a better bot could still exist.

## What was tried
1. **Baseline.** A party shrinks to one chair, then a new one starts. "First moment 95% sure with 1+ beaten" got 88% of the best bot (100 runs a bot). Fail.
2. **Change 1, grudges.** Beaten guests come back faster. 84, 89, 86 and 92% across four tunings (100 runs each). Fail: each party empties out, so the anger resets by itself.
3. **Change 2, the party never empties.** The loser is replaced by a stranger, Nan's chair breaks and a new one lands, and angry guests go for her chair. The chasing was added partway through this change; counted strictly it is a third. The best simple rule got 90 to 100% in the 60-run tunings and 97% in the final 1,000. Fail.

## Why it fails
- Who gets knocked out barely matters. A thinker told to ignore it scored 71.5 against 73.9 (200 runs each).
- Safety and points are both visible at the moment of the stop, so there is nothing to weigh beyond them. What is left is a timing game.

## Not checked
- Bots can't judge whether the timing alone is fun. An owner should play for 60 seconds, muted, and say: is stopping the ring pleasant, can you tell who will be left out, and do you ever care who leaves?
- Real people can't see the whole song ahead, so waiting may feel riskier than it does to the bots.
- Only checked in headless Chromium at 390x844 (touch) and 1440x900 (mouse and keyboard), with no console errors. No real phone, and frame time was not measured.

## Closest games
Nothing found where you choose when the music stops. Drop the Beat, Take a Seat!, Musical Chairs: DnB Edition, Last Musical Chair and Heroic Musical Chairs all put you in the ring reacting. In [Pass the Parcel](https://duckydebug.itch.io/pass-the-parcel) the app stops the music and you only restart it. musicalchairs.netlify.app could not be read. 9 web calls used.
