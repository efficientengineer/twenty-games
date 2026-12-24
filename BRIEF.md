# 20 Games: shared brief

One session per game. Read all of this, then build only your game.

## Hard rules
- Browser, desktop and phone. Mouse/keyboard and one-thumb touch both fully playable. Any aspect ratio.
- `games/<slug>/index.html` opens and runs with no build step and no network requests. One self-contained file with inline script and style, because modules don't load from disk; Canvas 2D or WebGL. If you use a library, inline it and note its licence.
- Under 5 MB total. 60 fps on a mid-range phone: pool objects, no per-frame allocation, cap devicePixelRatio at 2.
- Gameplay within 3 seconds of load. No splash, no menu before the first run, no text tutorial.
- Art and audio made in code (shapes, shaders, WebAudio synthesis), or CC0 with the source listed. No existing characters, names, logos, music or lookalikes.
- Touch only your own folder. Branch `v2/<slug>`, push, no PR.
- Prototype: no tests, abstractions or validation. Spend the effort on the feel.

## Design rules
Numbers point to findings in `research/`. Rules marked * replaced something in the first brief that the research contradicted.

1. **Toy, then game.** The verb alone on an empty screen must be pleasant for 60 seconds, muted, in grey boxes. Then add space, obstacles and a goal. (design-books 1, 2)
2. **Dull means change or delete a rule.** Never fix a dull core with features, juice, theme or speed. (failures 1, 2, 11)
3. **One input, two jobs.** Depth comes from one action that attacks and moves, or scores and endangers. A new player tracks three things at most. (one-button-arcade 1, failures 8)
4. **Easy to operate, never empty of threat.** Start easy; the player raises the stakes through the action itself. (motivation 4, 5)
5. ***No optional "bank now" button as the main tension.** Holedown's testers never used theirs. Put the risk inside the verb. (physics-toys 10)
6. ***No cooldowns or timed refills.** Refill through skilful play. (one-button-arcade 2)
7. **Chance before the decision, not after it.** The player's action is exact; the first consequence is predictable. (minimal-puzzle 3, physics-toys 2)
8. **Show the loss coming.** The thing that kills you is on screen beforehand, and the death freezes on its cause. Make it funny or informative. (design-books 5, one-button-arcade 9, 10)
9. ***Juice scales with success.** A miss is quiet, a clean hit is loud. Effects not tied to success lowered players' sense of competence in a 1,699-person study. Build hit-pause and sound before particles. (game-feel 1, 10)
10. **Open strong.** The twist happens in the first 10 seconds of run 1. (web-platforms 7, run-based 13)
11. **Unlocks change what a good move is.** No permanent stats, no items that act without the player, 3 words of text at most. (run-based 4, 12, physics-toys 13)
12. **Forgive intent.** Resolve near misses in the player's favour, except where one tap is the whole game. Never fake a near miss. (game-feel 6, motivation 6)
13. ***Bright and bold.** Dark, muted art struggles on game portals. One loud colour is reserved for danger. (web-platforms 11, marketability 14)
14. **Portrait 360 px first,** then widen. No hover, right-click or second finger needed. (web-platforms 12)
15. **Restart feels like carrying on.** One input, under a second, music and motion continue. Never automatic. (one-button-arcade 6)

"Addictive" means one more run because it is good. No rigged odds, fake timers, streaks that break, percentiles or hooks at the moment someone stops. The end of a run is a comfortable place to leave. (motivation 7, 11 to 14)

## Every game ships with
- Runs of 1 to 5 minutes, best score, and at least 6 unlocks that change how you play
- A daily seed with unlimited tries, and a shareable text picture of how the run went, without spoilers. Count days played, never days in a row
- Mute, pause, reduced shake, colour-blind-safe signals, readable at 360 px wide
- One signature look: a palette of 6 colours or fewer and one memorable visual idea
- A title, a one-line hook and a 5-second moment that sells it as a silent clip
- `NOTES.md`: experience sentence, controls, what each pass changed, known weaknesses, and what a human must judge. No self-given fun score: makers rate their own rules badly (finding-the-fun 15)

## Games
The list is in `CONCEPTS.md`. The full design for each is in its `research/` file.

## After the prototypes
The owner plays all 20 and picks keepers. Each keeper gets a strict reviewer and a fix-planner, both Opus at max effort, looping over fun, feel, art, UI, audio, performance, accessibility and marketability until the reviewer finds nothing.
