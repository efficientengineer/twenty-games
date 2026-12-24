# Overgrowth

**Hook:** Whatever you miss grows back.
**Play:** https://claude.ai/artifact/XMFMBjkUNHG8JEtG3U26Wm (private). Or open `index.html`.
**Experience:** You carve one clean tunnel through a garden that is climbing to get you, and the whole thing comes down behind your stone.
**5-second clip:** one stone uproots three mothers in a row and half the garden falls.

## Controls
- Touch: drag to aim, lift to shoot. The aim point sits above your finger. Lift above the wire to cancel.
- Mouse: point and click. Keys: left/right and space. P pauses, M mutes.

## Rules
- Uproot a yellow mother and her whole plant falls and scores. Stems cut earlier in the same shot count.
- Cutting a stem scores nothing. It only buys time.
- A stone can cut 3 times (the dots around it). A mother refills it to 5 and kicks it back up. Each extra mother in one shot multiplies the points.
- Dashed circles show exactly what grows next. A red triangle marks the stem that will reach the wire next turn.
- Thorns are slow, can't be cut and blunt the stone, but their mother pays double.

## Unlocks (lifetime points)
40 Vine, 110 Twin stone, 220 Puffball, 360 Plow stone, 550 Feather stone, 800 Rubber stone. The daily has every plant and the plain stone.

## Kill test: passed
Random aim survives 14.0 days. Bar: aiming at mothers must beat 1.5x that.

| Bot (1,000 runs) | Days | vs random | Score |
|---|---|---|---|
| Random | 14.0 | 1.0x | 17 |
| Always straight down | 12.8 | 0.9x | 59 |
| Mother of the tallest plant | 25.1 | **1.79x** | **151** |
| Nearest reachable mother | 22.1 | 1.58x | 148 |
| Mother of the biggest plant | 20.8 | 1.49x | 134 |
| Any mother, by coin flip | 16.0 | 1.14x | 115 |
| Tallest stem | 18.2 | 1.30x | 5 |
| Deepest first contact | 9.5 | 0.68x | 62 |
| Greedy: biggest first cut | 32.1 | 2.29x | 125 |
| Planner (400 runs) | 38.3 | 2.7x | **262** |

- Best one-line rule gets 58% of the planner's score (bar: under 85%). With every plant unlocked it is 60% (254 of 422; 300 and 100 runs).
- The planner hits a mother first on 45% of shots, so neither option is right over 80% of the time.
- Which mother matters. Picking one blindly fails the 1.5x bar.
- The planner looks 5 contacts ahead with a small aim error. A person sees one contact, so real players will land between it and the simple rules.
- Never pressing: no clock, so nothing happens and the score is 0.
- Re-run: `node bots.js 1000 mother_tall`. `KINDS=[3,1,2]` adds every plant, `KIT=1..4` picks a stone.

## Closest games opened
Peggle Garden, Regrowth, Overgrowth (itch, a top-down shooter), Wacky Weeds, Pull the Weeds, Overgrown. None has aimed shots at plants that grow from what you missed, so the twist stayed. The name is already used by other games.

## Passes
1. **Grey box.** Random aim did as well as good aim, because every shot hit everything. Added a limited bite that mothers refill. Deleted points for trimming.
2. **First art, played with real touch.** Shots missed the finger: the aim maths was inverted. Fixed. Deleted the clumpy hedges.
3. **Density.** Good aim emptied the garden for 15 days and paid +1 a shot. Now it starts with 8 plants and seeds keep coming. "Hit the tallest" then won outright, so thorns moved from an unlock into the base game.
4. **Species.** Late seeds were smothered, so special plants never appeared. One of each now starts in the garden. Vines killed by day 5, so they start bare. Diving through a plant into its mother paid +1; it now pays the full plant.
5. **Speed.** 26 ms a frame in a dense garden at 4x CPU slowdown. Plants moved to a cached layer: 0.4 ms. Deleted the idle sway.
6. **Opening.** The aim starts near a reachable mother. The share button falls back to copy.

## Checks
- Played with touch at 390x844 and mouse and keyboard at 1440x900. Layout seen at 320x568, 820x1180 and 844x390. No console errors, no network requests, 40 KB, no libraries.
- 200x112 still: the bird, the aim line and the climbing garden read. How you lose only reads once stems near the wire.

## Known weaknesses
- One shot in three or so chains. Between chains, trimming is quiet and pays nothing.
- A run can swing on one lucky chain.
- Stones aren't even: Rubber has the highest ceiling and Twin punishes loose aim.
- Phones in landscape shrink the garden a lot.
- While plants grow (a quarter second) the whole layer redraws. Not tried on a real phone.

## A human must judge
- Is aiming pleasant for 60 seconds, muted?
- Do new players see that mothers score and trimming doesn't, without being told?
- Do deaths feel earned?
- Is the thumb offset right on a real phone?
- Sound: it was written without being heard.
