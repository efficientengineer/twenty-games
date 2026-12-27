# Getting ready for Poki

Goal: pass Poki's player fit test, then earn from ads. Source: developers.poki.com/guide, read 27 Dec 2026.

## Their steps
1. Upload a build, prototypes welcome → content check → playtest recordings (watch at least 10).
2. Player fit test: 500 players, about 5 hours, free, twice a day. Pass: average over 3 min and 25 % of plays over 3 min. Successful games: 5+ min.
3. Web fit test: about 10,000 players, 3 to 5 days. Scores click rate, time on page and conversion to play against the category. Aim for 65 %+ conversion.
4. Final review, contract, QA, soft release, global release.
Ads earn nothing before release and are not needed for the tests. Exclusive deal: usually 5 years on the open web (Discord and YouTube Playables count as web); app stores, Steam and consoles stay free.

## What the build must do
| Rule | Today |
|---|---|
| First-time players land in the game, no title screen, no walls of text | Done: first touch starts the run |
| Easy, safe start; actions revealed one by one | Done: picture lessons, little ice at first |
| Desktop, phone, tablet; touch controls forced on tablets; portrait advised | Works in emulated sizes; no real phone or tablet tried |
| Playable within 10 s everywhere; load the rest later | 38 kB page + 113 kB script, music follows; not measured on a real slow line |
| No outside requests, fonts and sounds in the build | Done: only their SDK |
| Works in incognito and with an ad blocker | Works with the SDK blocked and with damaged saves; not tried in a real private window |
| Space, arrows and wheel don't scroll the page around the game | Done |
| Esc or space pauses | Esc and the pause button |
| Saves progress | Done |
| No debug code | Removed by tools/poki.py |
| Thumbnail 628 x 628+, no text, no border, moving pose, not close to #83FFE7; animated one too | Stills in `store/` (tools/thumb.mjs), animated one (short video) only at soft release |

## Play time
A run is 3:20 of clock, so one finished run passes 3 minutes without menus or pauses. Poki: loops "of around 3 minutes perform best" (guide/engagement), "3 minutes is the bar to advance, not the target" (guide/player-fit-test); how they count pauses and menus is not published. The 25 % line then needs a quarter of players to finish. The average still needs people to stay or ride again: 60 % finishing and 40 % leaving after a minute gives 144 s.
To keep the middle alive: noon, dusk, night and a sunrise in the last 30 s; a goal that is done is replaced at once; your line comes back every round.

## SDK calls
`init` → `gameLoadingFinished` → `gameplayStart` on the first input. End of run or pause: `gameplayStop`. Going back into play: `commercialBreak`, then `gameplayStart`. Reward chosen: `rewardedBreak`, pay only on success. Sound and keys off during ads. Never the same call twice in a row. `measure` for the first minute, runs in a row and offers. `shareableURL` can carry a score to beat.

## Ads
- One chance between runs; Poki decides whether an ad shows. Nothing during a run or in the first one.
- Videos only by choice, normal button first and at least as big, video icon, reward shown at once.

## Only a person can do
1. Poki developer account, then upload the zip from `python3 tools/poki.py`.
2. Their Inspector: real SDK and ads, place of the Pill, and the 8 s limit on an ad call that gives no sign (our own rule).
3. A real phone, an iPhone and a tablet; sound by ear.
4. Licences of the crowd samples (freesound) and how close the first song is to "Superman".
