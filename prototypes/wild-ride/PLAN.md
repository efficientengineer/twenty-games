# The seven-hour build: plan and state

Started 26 Dec 2026 06:00 UTC, ends about 13:00 UTC. Coordinator: the session on `claude/funny-darwin-s34iqf`. Nine cloud agents, each on its own machine and branch.

What was asked: three or more new vehicles, four or more new weapons, own augments for every vehicle and weapon, combination augments for vehicle + first weapon + second weapon augments, balance measured in matches (first vehicles and weapons plain until win rates are even, then with augments and combinations), each through research, build, test, review. And a full performance pass for phones: speed and battery, biggest bottleneck first.

1. Foundation: mods, hooks, arena (done, see MODS.md)
2. Agents 1-3: one new vehicle each. Agents 4-7: one new weapon each. Agent 8: how well bots use the old vehicles and weapons, and their plain balance. Agent 9: performance.
3. Merge, plain balance over all vehicles and weapons until even.
4. Augments: six for each weapon, five or six for each vehicle, researched. Review.
5. Combinations. Balance with augments. Review by strict reviewers, fix, repeat.
6. Docs, final checks, artifact.

## State
End of the seven hours. Built: hovercraft, ball, mech; saw disc, sticky bombs, missile pod, arc gun; 35 vehicle and 54 weapon augments, 15 combinations. Order of the balance: plain (G1 142, G2 210, G3 120, G4 40 full matches) until win rates were within chance, then augments (H2 120, G5). Two rounds of a strict reviewer: 14 findings, then 8 big and 17 small ones; all worked through, what's left is in HANDOFF.md, Known gaps. Speed in six passes: PERF.md, table at the top. The briefs below are kept as they were given.


## Brief for the nine agents, round 1
Read MODS.md, HANDOFF.md (skim) and the parts of index.html you need. Branch from `origin/claude/funny-darwin-s34iqf`; push to your own branch.

The game: 8 players, each for themselves, on a wrapped map. You drive, shoot, level up by picking cards, take objectives for gold, silver and bronze augments, and send units and darts at the other seven bases. Physics and feel come first. Played on a computer and on a phone.

Loop, at least twice around:
1. Research: how the best games do your vehicle or weapon (makers' talks, patch notes, wikis, physics write-ups). Note the finding, link, closest existing thing, and what is different here. Many game sites block direct reading: search works. Say so when a source was only seen as a search summary.
2. Build the simplest version that works and feels good.
3. Test: node tests of the behaviour, bots using it in matches, screenshots you look at, touch controls, two players online.
4. Review it as a strict player would: is it fun, readable, different from the rest, fair? Fix what you find.

Plain only in round 1: no augments yet, but keep the numbers they will need in the VEH/WP entry or in `s`. Plain balance target: your thing at 12.5% wins and place 4.5 across all partners. 40+ matches before you call it balanced, with your own seed range (agent number × 10000).

Performance matters on phones: no per-frame allocation of big things, one shared mesh or InstancedMesh for many objects, few draw calls, no new lights, no shadows for small things.

Time: report within about 60 minutes. Commit often. Report in under 250 words: branch and commit, what it is and how it plays, sources, changes to the core, the balance table for your thing, what is unfinished or untested.

## Brief, round 2: augments
Fetch and merge `origin/claude/funny-darwin-s34iqf` first; your round 1 is in it. Now make the augments of your own vehicle or weapon, in your own mod file, kinds `va` or `wa`: five for a vehicle, six for a weapon.
- Look at `mods/old.js` (38 augments) and the sniper and scattergun cards in index.html: don't repeat one, and keep the names in the same tone.
- Research first: what alternate modes, exotics, overclocks, hammers, augments of the same kind of weapon or vehicle do in the best games. Each augment: the finding, source link, closest existing thing, what differs.
- Each must change how you play. Two of a weapon's six close its gap (`mt:1`), the rest go another way. At least one works well with the air, one with speed, one with staying still or holding ground, one with explosions or fire, so combinations with vehicle augments exist.
- Bots must use them; `nb:1` only when there's no way.
- Combinations live in `mods/zcombo.js`. Don't edit it: send in your report two or three combination ideas (parts, effect), and which existing groups your augments belong to.
- Balance: `tools/dps.mjs yourweapon`, then `arena.mjs aug=1 fixwa=<all of yours>` (or `fixva=`) with at least 40 matches: every augment within noise of the others, none under 8% or over 18% wins without a reason.

- 06:50: all seven new things merged with the better bots and the first speed-ups. Weapons rifle, sniper, scatter, flame, launcher, swarm, arc, disc, sticky; vehicles bike, car, truck, heli, hover, ball, mech. Augments for all but sticky and mech (being made). 11 combinations over the old augments.

## Brief, round 3: the plain balance of everything together
From the merged branch. Every machine plays the same build with its own seeds: `node tools/arena.mjs run 60 out.jsonl seed=<yours>`, sends the file on its branch as `balance/<round>-<name>.jsonl` (use `git add -f`), and reports only the fit table. The coordinator adds the files up, changes numbers, and starts the next round. Target: every vehicle and weapon within |z| < 2 of 12.5% over all matches, and no pair under 6% or over 20%.

## Brief, the farm: every augment and combination, one frozen build
About 85 augments, each in roughly one seat of every three matches: telling 9% from 16% needs over 500 matches. So all machines play the same build at once.
1. Commit or push your own work first. `git fetch && git checkout <commit given in the message>` in a second folder (`git worktree add ../farm <commit>`), so your own work stays as it is.
2. `node tools/arena.mjs run 70 <name>.jsonl seed=<your seed base + 5000> aug=1` there (about 30 minutes with 4 cores; nothing else heavy next to it). Note every `LOST match`, find its cause.
3. `git add -f` the file as `prototypes/wild-ride/balance/F1-<name>.jsonl` on your own branch, push, and report one line: matches, lost ones, causes of crashes.
4. Change no numbers in this round. The numbers are changed once, for all, from all files together.
