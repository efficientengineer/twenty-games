# 20 Games: shared brief

One session per game. Read all of this, then build only your game.

## Hard rules
- Browser, desktop and phone. Mouse/keyboard and one-thumb touch both fully playable. Any aspect ratio.
- `games/<slug>/index.html` opens and runs with no build step and no network requests. Vanilla JS modules; Canvas 2D or WebGL. If you vendor a library, commit it in your folder and note its licence.
- Under 5 MB total. 60 fps on a mid-range phone: pool objects, no per-frame allocation, cap devicePixelRatio at 2.
- Gameplay within 3 seconds of load. No splash, no menu before the first run, no text tutorial.
- Art and audio made in code (shapes, shaders, WebAudio synthesis), or CC0 with the source listed. No existing characters, names, logos, music or lookalikes.
- Touch only your own folder. Branch `game/<slug>`, push, no PR.
- Prototype: no tests, abstractions or validation. Spend the effort on the feel.

## Design rules
1. Schell, experience first: write one sentence saying what the player should feel. Cut whatever doesn't serve it.
2. Schell, Rule of the Loop: more test-and-improve cycles make a better game. Do at least 5 full play, critique, change passes.
3. Schell, interest curve: hook in the first 10 seconds, rising peaks with rests, biggest moment near the end of a run.
4. Fun with grey boxes first. If the core verb isn't enjoyable alone for 60 seconds, change the verb before adding content.
5. One clear, meaningful choice every few seconds, with visible risk against reward.
6. Juice (Jonasson and Purho; Nijman): tweening, hit-pause, particles, directional shake, pitch-rising sound on streaks. It must reinforce the action and never hide game state.
7. Fair failure: the player can always tell why they lost. Restart in under 1 second, one input.
8. Forgiving input: buffering, coyote time, generous hitboxes in the player's favour.
9. Variety over raw power (Slay the Spire): give each item a distinct purpose, allow rare broken combos, prune weak ideas.
10. Tune with data: write a throwaway bot or simulation, log run length and choice win rates, fix outliers.

"Addictive" means the player wants one more run because it is good: near misses, mastery, discovery, short runs, a visible next goal. No fake timers, streak guilt, paid randomness or punishing the player for leaving.

## Every game ships with
- Runs of 1 to 5 minutes, best score, and at least 6 unlocks that change how you play
- A daily seed and a shareable text result
- Mute, pause, reduced shake, colour-blind-safe signals, readable at 360 px wide
- One signature look: a palette of 6 colours or fewer and one memorable visual idea
- A title, a one-line hook and a 5-second moment that sells it as a silent clip
- `NOTES.md`: experience sentence, controls, what each pass changed, known weaknesses, honest fun score out of 10

## Games
The list is in `CONCEPTS.md`, chosen from the evidence in `research/`. It doesn't exist until the research wave is finished.

## After the prototypes
The owner plays all 20 and picks keepers. Each keeper gets a strict reviewer and a fix-planner, both Opus at max effort, looping over fun, feel, art, UI, audio, performance, accessibility and marketability until the reviewer finds nothing.
