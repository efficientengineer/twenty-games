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
| First-time players land in the game, no title screen, no walls of text | Title menu with written help |
| Easy, safe start; actions revealed one by one | All at once |
| Desktop, phone, tablet; touch controls forced on tablets; portrait advised | Portrait and landscape work, tablets not checked |
| Playable within 10 s everywhere; load the rest later | Not measured on slow lines |
| No outside requests, fonts and sounds in the build | Claude calls (saved rides, full screen) must go in this build |
| Works in incognito and with an ad blocker | Not checked |
| Space, arrows and wheel don't scroll the page around the game | To do |
| Esc or space pauses | No pause |
| Saves progress | Best score only |
| No debug code | Speed log must go |
| Thumbnail 628 x 628+, no text, no border, moving pose, not close to #83FFE7; animated one too | Stills in `store/` (tools/thumb.mjs), animated one (short video) only at soft release |

## SDK calls
`init` → `gameLoadingFinished` → `gameplayStart` on the first input. End of run or pause: `gameplayStop`. Going back into play: `commercialBreak`, then `gameplayStart`. Reward chosen: `rewardedBreak`, pay only on success. Sound and keys off during ads. Never the same call twice in a row. `measure` for the first minute, runs in a row and offers. `shareableURL` can carry a score to beat.

## Ads
- One chance between runs; Poki decides whether an ad shows. Nothing during a run or in the first one.
- Videos only by choice, normal button first and at least as big, video icon, reward shown at once.

## Still to decide from the research
Reasons to play a third run, what the videos give, first minute, cheap phones.
