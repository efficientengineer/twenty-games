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
