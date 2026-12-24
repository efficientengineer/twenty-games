# Whole Loaf
**Hook:** Get the bread home. Every gull in town wants it.
**Experience sentence:** You stagger across a beach under a loaf ten times your size, let the gulls pile on, then tear off one crumb and leave the whole flock behind.
**Silent clip:** a ring of gulls eating a giant loaf, one tap, "×27", all of them drop onto one crumb.
**Play:** https://claude.ai/artifact/1FzPUiN4SfT6Mc7tC4Teyc (private), or open `index.html`.

## Controls
- Touch: drag anywhere to steer, lift and tap to toss a crumb (you keep gliding), or tap with a second finger. The toss always lands just behind you.
- Mouse: fly to the pointer, click to toss. Keys: arrows/WASD, space. P pause, M mute.

## Rules
- The loaf is score, health and lure. Bigger is slower and noticed from further away.
- Gulls land, peck and slow you down. A toss costs 10% of the starting loaf and lures every gull in the dashed ring, including the ones perched on you.
- Gulls can't fly under parasols: passing under one scrapes them off, and a crumb dropped there holds the flock longer.
- Buns add 20% and another appears each time. A new gull arrives every second, so every bun costs time.
- Seven loaves, dawn to dusk. The run ends when a loaf is eaten.

## Kill test: PASSED, NARROWLY, after two rule changes
Concept test: hoarding or constant throwing must not score as well as mixing. Passed easily.
One-line-rule test: a simple rule must stay under 85% of the best bot. Passed at 81%, with the caveats below.

| Bot | Runs | Score | All 7 home |
|---|---|---|---|
| Planner (tries routes and toss timings by simulation) | 30 | 280.0 | 100% |
| Best simple rule: take 2 buns, toss at 3 perched gulls | 1,000 | 218.1 | 99% |
| Same rule on the planner's 30 seeds | 30 | 226.2 | 100% |
| Toss every second | 1,000 | 110.2 | 98% |
| Never toss | 1,000 | 18.2 | 0% |
| Random | 1,000 | 7.8 | 0% |
| Always toss | 1,000 | 7.5 | 19% |

- The simple rule was the best of 25 fixed pairs (0 to 4 buns, toss at 2 to 6 gulls), so it is really two numbers.
- An earlier planner that searched fewer toss timings scored 261.6 over 30 runs. Against that one the simple rule reaches 85%, on the fail line. I widened the search and re-ran. The pass depends on that stronger planner.
- Planner ran 30 times, not 1,000: one run takes most of a minute.
- No single bun count is right over 80% of the time: the planner took 1 to 11 per loaf, most often 3 (about 27%). Its tosses came with anywhere from 0 to 27 gulls perched.
- History. First grey box failed: never tossing was as good as any timing (210 against 210). Change 1: gulls perch and keep pecking until lured or scraped off. Hoarding then died, but one fixed rule beat the planner. Change 2: buns reappear and gulls keep arriving. The best fixed rule fell to about 90% of the planner. The rest was number tuning (peck rate, gull speed, bite size), tried in several settings.
- After these runs only Toast and Sticky numbers changed, so the table (Plain loaf) still holds.

`node tools/bots.js [runs] [plannerRuns] [loaf]` replays it from the code inside `index.html`. `B=regex` picks bots, `START=n` offsets seeds.

## Closest games
Pages read, nothing played.
- *Just a Stroll*: bread briefly stops pigeons, but you have three portions, and stones score.
- *Get Away From My Bread*: you blast pigeons to protect a loaf; nothing is thrown as a lure.
- *Breadcrumbs*: you feed pigeons.
- *King of the Crumbs*: a shoot 'em up with nothing uploaded.
- *Seagulls vs Bread Man*: the page has no description, so it is still unchecked.

None described the bread as score, health and lure together. No twist change made.

## Passes
1. **Grey box.** Hoarding won. Deleted "a bite sends the gull away".
2. **Risk.** Deleted the two fixed buns, which were always worth taking. Buns now reappear, gulls arrive every second.
3. **Art, sound, unlocks, daily.** Unlocks nearly all opened in one run, so the goals went up. Deleted death by your own toss: only gulls can end a run. The shelf overflowed at 390 px: fixed.
4. **Readability.** Perched gulls stacked in one spot, now they spread round the crust. The death zoom showed blank space past the beach: fixed. Red removed from the tap hint, it means danger only.
5. **Threat.** Sloppy play always finished. Bite up 50%. A loaf down to its last crumb can't be tossed (a half-price toss let spam finish the day with nothing).
6. **Balance and sharing.** Toast dash and Sticky delay cut. Share falls back to copying when the phone's share sheet is blocked.

Checked in headless Chromium with touch, mouse and keyboard events at 390x844, 360x640, 844x390 and 1440x900: no page errors. The 200x112 still shows the loaf being eaten and the nest to reach.

## Loaves (7 unlocks)
Toast: toss dashes you forward. Seeded: three small lures. Garlic: crumbs scare gulls. Bagel: fast, slides, bounces. Sticky: gulls stick before they peck. Sourdough: grows when no gull is near. Stale: gulls notice late.

Best simple rule by loaf, 60 runs: Garlic 199, Seeded 221, Bagel 231, Sourdough 242, Stale 267. Toast (290) and Sticky (318) were nerfed afterwards and not re-measured. Scores share one "best", so stronger loaves will hold it.

## Known weaknesses
- The choice is only just deep enough: a fixed habit gets about 80% of the best bot. This is the main thing to watch.
- Bots that react within 0.2 s nearly always finish the day, so for a good player the run is about score more than survival.
- The daily uses the same seed for everyone, but beach shape follows the screen, so phone and desktop layouts differ. New gulls and buns also depend on how you play.
- Phone frame rate is unmeasured. Headless: median 16.7 ms, 95th percentile 33 ms with software rendering and bots running beside it; draw code about 0.5 ms.
- Late on, a crowd of gulls can hide a small loaf, which is the only meter.

## For a human to judge
- Is flying around pleasant for a minute with nothing at stake?
- Does lift-and-tap to toss feel quick enough on a real phone?
- Do you ever let gulls pile up on purpose, or use a parasol on purpose?
- Is the end of the day frantic or just messy?
- Sound: nobody has listened to it. Check gull cries and music for annoyance.
- Do people notice that parasols scrape gulls off without being told?
