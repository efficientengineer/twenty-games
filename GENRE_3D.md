# 3D genre studies: extra rules

Read with `GENRE_RESEARCH.md`. Where they differ, this file wins.

## Decided by the owner
- 3D and ambitious: a full game people would pay for, not a one-mechanic toy.
- Engine: three.js, in the browser, packaged for Steam. Don't compare engines. Do find its limits for this genre and how to work within them.
- Genre first. The base game must be good with no twist.
- Must work fully with one player. No live matchmaking: small online games die for lack of players. Co-op or fights against other players' saved builds may be listed for later.
- No existing characters, names, maps or lookalikes from the games we study.

## Add these sections to `genres/GENRE.md`
- **Already out there**: the closest games to the base plan, including ones out in the last 12 months or announced. Say plainly if someone already does it well.
- **How the best ones feel**: camera, controls, speed, timings and feedback, with real numbers where makers or modders published them.
- **Systems and algorithms**: how shipped games do the hard parts of this genre, from talks, postmortems and source code. Name the approach to copy for each.
- **three.js pipeline**: renderer (WebGPU or WebGL), physics, pathfinding, animation, level building, audio, saving, Steam packaging. Real shipped three.js or browser 3D games as evidence. A frame budget: draw calls, triangles, characters on screen.
- **Tools we must build**: editors, generators, tuning panels, bots for balance.
- **Art and sound sources**: exact packs or generators, each with its licence and a link. Propose one distinct look for this game that code and licensed assets can reach. Not flat pastel shapes on navy.
- **First prototype**: grey boxes, no final art, playable in one HTML page. List exact controls, numbers, map layout, enemies or rivals, and content, so a build session could start from it. State the one question it must answer when the owner plays it.
- **Full build plan**: stages after the prototype, what each adds, and what can run in parallel sessions.
- **Verdict**: go, change or drop, with the strongest evidence for and against. Put it at the top of the file.

Link a source next to each claim. Mark judgment and memory as unverified.
