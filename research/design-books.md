# design-books: choosing and testing a small game's core idea

What Schell, Koster, Swink, and Salen and Zimmerman say, checked against what makers of small games report.

**How far to trust this.** None of the four books was read cover to cover.
- **Schell**: his own GDC 2009 handout, the free part of chapter 7 with its section headings, and three sets of readers' notes. The filter wording comes from a blog.
- **Koster**: his own 2004 essay and his 2005 and 2012 slide decks.
- **Swink**: about the first half of his own 2006 article and of a course-hosted copy of chapter 1, plus a reviewer's summary.
- **Salen and Zimmerman**: Zimmerman's own full essay on iteration. The book's "meaningful play" and "anatomy of a choice" come only from readers' notes.

Not reached: Swink's full 2007 feature (fetch blocked), and Schell's worked prototype examples (paywalled). About 80 web calls were used, the full budget. Several articles were read as stored copies.

## Findings

1. **Build the toy, then the game.** Schell's prototyping tips include building the toy first. Zimmerman's first LOOP prototype let you draw lines and nothing else. The CMU students who made 50+ games in a semester got the basic toy running within hours.
   *For us:* pass one is the verb on an empty screen, no score. If it isn't pleasant to fiddle with, change the verb.
   Sources: [Schell notes](https://research.tedneward.com/reading/gamedev/art-of-game-design/index.html), [Zimmerman](https://jayisgames.com/games/loop/iterativedesign.html), [Gabler et al.](https://www.gamedeveloper.com/game-platforms/how-to-prototype-a-game-in-under-7-days). Confidence: high.

2. **A good toy is not yet a game.** Swink says aimless control soon bores and that feel needs a space to push against. To The Core is the proof: its dash felt good, but its maker ran out of time to build anything to dash through and called the result forgettable.
   *For us:* the second pass adds obstacles and spacing, before juice or unlocks.
   Sources: [Swink ch. 1](https://puccjogos.github.io/balanceamento-2017-1s/materiais/GameFeel_Chap1.pdf), [To The Core](https://medium.com/expdump/to-the-core-a-post-mortem-5ff778c92399). Confidence: high.

3. **Number of loops matters; hours spent doesn't.** Schell: "The more iterations, the better the game." The CMU team saw no link between development time and a game's success, and a later team's two-week rounds gave no benefit over one-week rounds.
   *For us:* one question per prototype, answered the same day. Give no candidate extra time because it is struggling.
   Sources: [Schell GDC 2009](https://web.cs.wpi.edu/~rich/courses/imgd4000-d09/lectures/schell-GDC09.pdf), [Gabler et al.](https://www.gamedeveloper.com/game-platforms/how-to-prototype-a-game-in-under-7-days), [CMU postmortem](https://www.etc.cmu.edu/projects/experimentalgameplay/images/ExperimentalGameplayPostmortem.pdf). Confidence: high for the accounts; the student sample is one school.

4. **If you keep adding features, the core rule is wrong.** Threes grew walls, arrows, a monster and power-ups. Vollmer later called them band-aids. Stripping them and fixing one merge rule took it, in his words, "from 10 percent complete to 90 percent complete".
   *For us:* when a prototype is dull, change its one rule. Adding content is not allowed as a fix.
   Source: [PocketGamer.biz](https://www.pocketgamer.biz/feature/58813/fighting-the-monsters-the-making-of-threes/). Confidence: high.

5. **Players must see what happened and why it matters later.** Rules of Play calls this discernable and integrated. SiSSYFiGHT tests felt arbitrary because each result depended on everybody's hidden choices; the fix was clearer reporting of results.
   *For us:* show the cause of every loss on the frame it happens, and make each choice change the next one.
   Sources: [chapter notes](https://singhgg.vercel.app/20-literature-notes/salen2003/), [Zimmerman](https://jayisgames.com/games/loop/iterativedesign.html). Confidence: high for SiSSYFiGHT, medium for the book.

6. **Break the choice into five parts when it feels flat.** What came before, how the option is shown, how the player acts, what results, how the result is shown.
   *For us:* use it as the debugging checklist. Most small-game faults will be in the second or fifth part (my inference).
   Source: [study notes](https://library-sigma-mauve.vercel.app/details/game-design/The-Fundamentals-of-Game-Design). Confidence: medium; the page doesn't credit the list directly.

7. **Fun ends when the pattern is solved.** Koster ties fun to mastering patterns, and warns: "Any loop that trends towards certainty is a bad loop." His checklist also asks for varied challenges, variable feedback and a cost for failure.
   *For us:* before building, ask what a player still doesn't know at run 10. Have a simple bot play; if it never loses, the loop is solved.
   Sources: [2004 essay](https://www.raphkoster.com/?p=4090), [2005 deck](https://www.raphkoster.com/wp-content/uploads/2026/07/A-Grammar-of-Gameplay.pdf). Confidence: high that he says it, medium that it holds (see Conflicts).

8. **Hunt for the safe, dull strategy and charge for it.** SiSSYFiGHT players defended until matches stalled, so cowering twice in a row was penalised. Koster warns that strong players feed on easy targets unless the rules stop them.
   *For us:* test each prototype by playing as timidly as possible. If that works, waiting needs a visible price.
   Sources: [Zimmerman](https://jayisgames.com/games/loop/iterativedesign.html), [2004 essay](https://www.raphkoster.com/?p=4090). Confidence: high.

9. **Make one input do two jobs.** Downwell began as an ordinary instant-death platformer its maker found dull. Gun boots put jumping and shooting on one button, then recoil and reload-on-landing tied movement to ammo. Ammo boxes and a refill delay were cut for breaking the tempo.
   *For us:* on one thumb, depth comes from an action with two consequences, not a second button.
   Source: [Fumoto's GDC 2016 talk, write-up](https://www.thumbsticks.com/gdc-2016-ojiro-fumoto-on-polishing-downwells-gun-boots/). Confidence: high.

10. **Let the player set the difficulty with the same action that scores.** Canabalt changed from "further means harder" to speed-based difficulty, and hitting a crate slows you down, so a stumble doubles as a brake.
    *For us:* avoid difficulty menus and blind timers. Tie danger to something the player chose to have.
    Sources: [GDC 2010 report](https://www.engadget.com/2010-03-11-gdc-2010-canabalt-postmortem.html), [Saltsman interview](https://gamedeveloper.com/design/the-tip-of-the-iceberg-storytelling-and-reactive-design-in-i-canabalt-i-and-i-capsule-i-). Confidence: high.

11. **Remove what is dead, and make runs end.** Pajitnov's field filled in about 20 seconds, so he deleted finished lines because they no longer did anything. Holedown had the reverse problem: unlimited shots let testers play one round for days, so limits were added.
    *For us:* check both ends early. Something must clear the board, and something must beat the player inside 5 minutes.
    Sources: [Pajitnov interview](https://www.gamereactor.eu/tetris-creator-reveals-the-three-aha-moments-that-changed-gaming-1645373/), [Jonasson on Holedown](https://gamedeveloper.com/design/the-ins-and-outs-of-bouncing-balls-in-the-joyful-brick-breaker-i-holedown-i-). Confidence: high.

12. **A choice nobody takes is not a choice.** Holedown let players leave early to bank diamonds. In testing no one ever did, and tuning didn't help, so it was cut.
    *For us:* log how often each option is picked. Be wary of an optional "bank now" button; scoring should pass through the risk.
    Source: [Jonasson on Holedown](https://gamedeveloper.com/design/the-ins-and-outs-of-bouncing-balls-in-the-joyful-brick-breaker-i-holedown-i-). Confidence: high.

13. **Neither pure chance nor pure clockwork.** Junkbot's first playable was not fun, partly because its obstacles were too deterministic; hazards that reacted in real time helped. SiSSYFiGHT failed the other way, by feeling arbitrary. Swink asks for predictable results from the controls but novelty in the situations.
    *For us:* the player's own action is exact every time. Variety comes from the layout and from things that react.
    Sources: [Zimmerman](https://jayisgames.com/games/loop/iterativedesign.html), [Swink 2006](https://www.gamedeveloper.com/design/principles-of-virtual-sensation). Confidence: high.

14. **Theme and polish can't rescue a dull verb.** Spin to Win was dressed in a 1960s look to hide a weak idea and became one of its site's most hated games. Star Driller Ultra got its maker's most jam votes, yet he calls its core mechanic boring.
    *For us:* judge in grey boxes, and don't count votes on a pretty clip as proof of fun.
    Sources: [Gabler et al.](https://www.gamedeveloper.com/game-platforms/how-to-prototype-a-game-in-under-7-days), [Star Driller Ultra](https://www.gamedeveloper.com/design/i-hate-my-popular-game-star-driller-ultra-post-mortem). Confidence: high.

15. **Test the idea against several questions, then real players.** Schell's eight filters cover: feels right, suits the audience, well designed, new enough, will sell, can be built, meets social goals, playtesters like it. The response budget for feel is under 100 ms per Swink's reviewer.
    *For us:* the four that can kill a small web game cheaply are new enough, buildable, readable in a clip, and liked by strangers. Aim well below 100 ms from touch to visible reaction.
    Sources: [filter summary](https://roadtogamedev.blogspot.com/2012/11/the-eight-filters-of-game-design.html), [review of Swink](https://lizengland.com/blog/wp-json/wp/v2/posts/1812). Confidence: medium; both second-hand.

## Conflicts

| Question | One side | Other side | When each is right |
|---|---|---|---|
| Is fun learning? | Koster's book: fun is mastering patterns | Koster in 2012 separated fun from flow, delight and comfort. In 2024 he said the book [needs updating](https://gamedeveloper.com/design/raph-koster-wants-developers-to-get-back-to-the-game-of-making-games-) and fun isn't solved | Use mastery to predict replay over ten runs. Use Swink's pleasure of control for the first ten seconds |
| Dull prototype: drop it or push on? | CMU: cut losses early. Leaf Rider's founder: "We didn't fail fast enough" ([source](https://www.pocketgamer.biz/killing-your-darlings-post-mortem-of-a-cancelled-game)) | Junkbot wasn't fun at first; the team pushed on and it worked | Push on if you can name the fault and fix it with one rule. Drop it if fixes only add content |
| Does more time help? | CMU: no link between time and success | Threes took 14 months, Downwell about 15 | Short time finds the idea; long time tunes a proven one. We are at the finding stage |
| Plan first or play first? | CMU: brainstorm meetings produced none of their games; simulate it in your head alone | SiSSYFiGHT began with set play values and group play of other games | Think alone, then test on paper or in code. Play values are a filter, not a source |
| Toy first or goal first? | Schell, Zimmerman: the bare activity | Swink: aimless control fades quickly. CMU: the best goal is part of the action | Toy on day one, a goal built into the verb on day two |
| Harder over time? | Schell's interest curve alternates pressure and relief | Super Hexagon starts brutal and stays there | Constant pressure suits runs under a minute. 1 to 5 minutes needs rests |

## Games studied

"Decides" entries are my reading of the mechanics unless the linked account says so. Replay reasons are marked (maker), (press) or (mine).

| Game | Core verb | Decides every few seconds | Why replayed | What makers say changed |
|---|---|---|---|---|
| [Threes](https://www.pocketgamer.biz/feature/58813/fighting-the-monsters-the-making-of-threes/) | Slide | Which direction; what to leave unmerged | Better planning shows in the score (mine) | Walls, monster and power-ups cut; one merge rule fixed it |
| [Downwell](https://www.thumbsticks.com/gdc-2016-ojiro-fumoto-on-polishing-downwells-gun-boots/) | Shoot downward | Fire, or land to reload | Random levels (press) | Gun boots added; ammo boxes and refill wait cut; levels opened up |
| [Canabalt](https://www.engadget.com/2010-03-11-gdc-2010-canabalt-postmortem.html) | Jump | When to jump; hit a crate to slow down | Strong from the first second, easy to return to (maker) | Flood and ledge climbing cut; difficulty tied to speed |
| [Super Hexagon](https://www.timeextension.com/features/the-making-of-super-hexagon-the-game-terry-cavanagh-never-expected-anyone-else-to-get) | Rotate | Which gap, which way round | Something to obsess over and master (maker) | 3D effects tried and mostly removed; close to the jam version |
| [Holedown](https://gamedeveloper.com/design/the-ins-and-outs-of-bouncing-balls-in-the-joyful-brick-breaker-i-holedown-i-) | Aim | Which pocket gives the best bounces | Short rounds that add up (maker) | Shots and depth limited; banking, bombs and damage upgrades cut |
| [Mini Metro](https://www.gamedeveloper.com/audio/postmortem-dinosaur-polo-club-s-i-mini-metro-i-) | Connect | Which line serves the new station | Built for repeat play; familiar map (maker) | Weekend prototype; balance and an art redesign overran by over a year |
| [Tetris](https://www.gamereactor.eu/tetris-creator-reveals-the-three-aha-moments-that-changed-gaming-1645373/) | Rotate and drop | Where this piece goes | Competition (maker) | Began as two-player pentominoes; made real time; full lines removed |
| [SiSSYFiGHT 2000](https://jayisgames.com/games/loop/iterativedesign.html) | Pick one of six actions | Attack, team up or cower | Reading other people (mine) | Paper, then text chat, then graphics; clearer results; cowering penalised |
| [LOOP](https://jayisgames.com/games/loop/iterativedesign.html) | Draw loops | What to enclose now | Fluid gesture (mine) | Lines only at first; live tuning values answered the open questions |
| [LEGO Junkbot](https://jayisgames.com/games/loop/iterativedesign.html) | Stack bricks | Where to build the path | Puzzle variety (mine) | Not fun at first; stacked moves, fans and reactive hazards added |
| **Failed:** [StarLicker](https://gamedeveloper.com/business/reflections-on-an-indie-failure-starlicker-postmortem) | Plan a turn (mine) | Unit moves, then wait for a rival | Rarely: 6.8% of matches ended normally | Scope grew, then was cut late; playtest changes not made; about 11K downloads, under $300 |
| **Failed:** [Leaf Rider](https://www.pocketgamer.biz/killing-your-darlings-post-mortem-of-a-cancelled-game) | Blow leaves | Where to push the leaves (mine) | Never shipped | Tools and levels built before the mechanic worked; cancelled |
| **Failed:** [Spin to Win](https://www.gamedeveloper.com/game-platforms/how-to-prototype-a-game-in-under-7-days) | Spin the mouse | Little beyond spinning (mine) | It wasn't | Theme added to cover a weak verb |
| **Faded:** [To The Core](https://medium.com/expdump/to-the-core-a-post-mortem-5ff778c92399) | Dash | Aim and release | Little to do | Stamina, wall-stick and charge jump cut; good feel, no space to use it |

## Candidates

Clone checks were one search each plus the closest pages found, so "different" means no match turned up, not that none exists. `tall-order` and `shove-off` were added after the web budget ran out; their comparisons are **from memory** and need a search before anyone builds them.

### 1. `last-chair`
- **Hook:** Musical chairs, but you control the music.
- **Familiar + twist:** everyone circles the chairs. You decide when the song stops.
- **Verb:** stop.
- **Choice every few seconds:** stop now while you're beside a chair, or let the song run for more points while rivals drift into better spots.
- **Losing, and knowing why:** everyone dashes for the nearest chair and you're left standing. A line shows who beat you and by how much.
- **Run 10 vs run 1:** new chair layouts and guests with readable habits (one dawdles, one cuts corners, one shoves). You learn to read the ring.
- **Still image:** a ring of odd guests frozen mid-scramble around one empty chair.
- **Controls:** tap, or click, to stop. The next round starts by itself.
- **From findings:** 5, 7, 8, 10. A song that runs too long speeds everyone up, so waiting is priced.
- **Closest games:** [Drop the Beat, Take a Seat!](https://hydroemperor.itch.io/drop-the-beat-take-a-seat) and similar titles are reaction games where the music stops on you. Here you choose the moment, so it is about prediction and greed.
- **Cheapest test of "not fun":** dots on a circle, one button, ten minutes. It fails if players stop at the first safe moment every time, or if the best moment is always obvious.

### 2. `firewood`
- **Hook:** Your brakes are your cargo.
- **Familiar + twist:** a downhill sled run. The only way to slow down is to throw a log off, and logs are your score.
- **Verb:** throw.
- **Choice every few seconds:** burn a log for control, or trust your steering. Picking up more logs makes you heavier and faster.
- **Losing, and knowing why:** you hit a tree at a speed you chose. The replay marks the last point where one log would have saved you.
- **Run 10 vs run 1:** seeded slopes, riskier wood piles, and cargo with side effects (a barrel that rolls ahead and clears a path).
- **Still image:** an overloaded sled mid-turn, logs flying, a tiny lit cabin far below.
- **Controls:** drag to steer, lift and tap to throw. Mouse position steers, click throws.
- **From findings:** 2, 9, 10, 12. There is no optional bank button: the cabin at the bottom is the only payout.
- **Closest games:** [SledFree:D](https://twingemgames.itch.io/sledfreed) and other sled games have a free brake key.
- **Cheapest test of "not fun":** a circle, trees and a log count. It fails if players throw everything early, or never throw, in most runs.

### 3. `crowd-pleasers`
- **Hook:** Seat guests who each want an exact number of neighbours.
- **Familiar + twist:** placing numbered tiles. A guest leaves happy when their neighbour count equals their number, and sulks forever if it goes over.
- **Verb:** seat.
- **Choice every few seconds:** which empty seat for this guest: finish someone now, or set up a chain and risk crowding.
- **Losing, and knowing why:** no seats left, mostly filled by sulkers you crowded.
- **Run 10 vs run 1:** new room shapes and guests who change the counting (one counts double, one swaps seats).
- **Still image:** a packed party of faces, one furious guest boxed in by four others.
- **Controls:** tap or click a seat. The next guest is always visible.
- **From findings:** 4, 5, 7, 11.
- **Closest games:** Drop7 counts tiles in a row or column; this counts touching neighbours, so filling and clearing happen in the same place. One possible relative, [numfall](https://sbox.game/windupdragon/numfall), wouldn't load, so its rules are unknown.
- **Already tested, roughly:** a throwaway bot on a 5x5 board.
  - Placing freely, a bot looking one move ahead never lost in 400 turns. The bare rule is solved.
  - With uninvited guests arriving at random and speeding up (0.3 a turn, rising 0.01 a turn), over 60 runs each: random play lasted a median 36 turns and scored 27; the bot lasted 61 and scored 71. Skill counts and runs end.
  - The median best chain was still 1 for both. Chains don't happen by accident, so don't sell the game on them yet.
- **Cheapest test of "not fun":** play the paper version with uninvited guests. It fails if people can't set up a chain on purpose after five runs.

### 4. `house-rules`
- **Hook:** You're the bouncer. Nobody told you the rule.
- **Familiar + twist:** let people in or turn them away. You work out the hidden rule from the boss's reaction, and it changes once you've got it.
- **Verb:** judge.
- **Choice every few seconds:** three guests wait at the door and you pick who to judge next: the safe one, or the one that would settle your theory.
- **Losing, and knowing why:** three wrong calls. The rule is revealed and your mistakes are lined up beside it.
- **Run 10 vs run 1:** new rules, then pairs of rules, then a guest who lies about one feature. You get better at asking questions.
- **Still image:** three absurd guests under a neon door, a boss glaring from the window.
- **Controls:** swipe a guest right for in, left for out. Mouse drags the same way.
- **From findings:** 5, 7, 13. It is Koster's claim turned directly into a game.
- **Closest games:** Eleusis has [digital versions](https://joshij10.itch.io/eleusis), and brain-training apps have [similar exercises](https://lumositybeta.zendesk.com/hc/en-us/articles/34997115805591-Ruled-Out). The difference is speed, choosing who to test, and a rule that moves. This is the closest of the six to an existing idea.
- **Cheapest test of "not fun":** 30 cards and a human saying yes or no. It fails if the first rule feels like guessing, or if solving it brings no "aha".

### 5. `tall-order`
- **Hook:** One more plate. You can carry one more plate.
- **Familiar + twist:** a waiter with a swaying stack. The stack is both your score and your handicap.
- **Verb:** balance.
- **Choice every few seconds:** grab another plate, worth more than the last, or head for the hatch while you still can.
- **Losing, and knowing why:** the stack leans past its limit after a turn you made. The lean is visible all along.
- **Run 10 vs run 1:** new rooms, moving diners, and dishes that behave differently (soup sloshes, jelly bounces).
- **Still image:** a tiny waiter under an impossible curve of crockery.
- **Controls:** drag to move, or follow the mouse. Walking into plates picks them up.
- **From findings:** 1, 2, 10, 12. Only delivered plates count, so banking is never optional.
- **Closest games (from memory):** stack-carrying mobile games, mostly on fixed forward tracks. The claimed difference is free movement where your own turning causes the sway.
- **Cheapest test of "not fun":** a swaying stack in an empty room, no score. It fails if nobody plays with the sway for a full minute.

### 6. `shove-off`
- **Hook:** You can see everyone's next step. Use it to make them ruin each other.
- **Familiar + twist:** last one standing on a shrinking platform. Every rival shows an arrow, and pushes pass down the line.
- **Verb:** shove.
- **Choice every few seconds:** which way to step so their moves collide, or whether to grab the coin near the edge.
- **Losing, and knowing why:** you're pushed off by an arrow you could see.
- **Run 10 vs run 1:** new platform shapes and rival types (one heavy, one charging, one copying you).
- **Still image:** a crumbling tile island, a row of characters toppling like dominoes.
- **Controls:** swipe in four directions, or arrow keys, or click a neighbouring tile.
- **From findings:** 5, 8, 13. A tile you wait on cracks, which stops cowering.
- **Closest games (from memory):** Into the Breach and Hoplite use visible enemy intent. The claimed difference is one-swipe turns and no attack at all, only position.
- **Cheapest test of "not fun":** checkers on a paper grid with drawn arrows. Then a cautious bot: if it survives as well as a daring one, the idea fails.

**Strongest first:** `last-chair`, `firewood`, `shove-off`, `crowd-pleasers`, `tall-order`, `house-rules`. This is my judgement; nobody has played any of them.

### Dropped after checking

- **Draw a closing net around fish**, with the rope as your life: [River Roundup](https://threee-partners.itch.io/g25) already has limited line that fish can break, and [LassoLine](https://kaideu.itch.io/lassoline) shares the gesture.
- **Push a paper boat with ripples that also move mines**: [Paper Boat, Sea Mine Mayhem](https://dyslexicdcuk.itch.io/paper-boat-sea-mine-mayhem) is almost exactly this.

## Kill list

- **A satisfying movement toy with levels to come later.** To The Core shows feel without a space to use it is forgettable (2).
- **An optional "cash out now" button.** Holedown's testers never used it (12).
- **Real-opponent multiplayer.** StarLicker had about 11K downloads, and only 6.8% of its matches finished normally.
- **Audio-only play.** The CMU team called its two attempts "utter failures" ([source](https://www.gamedeveloper.com/game-platforms/how-to-prototype-a-game-in-under-7-days)), and phones are often muted (my addition).
- **Physics as the whole idea.** The same team lost a week to Potato, a soft-body simulation that was never fun.
- **Fast wrist or finger spinning as the verb.** Spin to Win was among that site's most hated games.
- **Many-input aiming.** Spaceball Munch, with two angles and a velocity in 3D, was their example of too many controls.
- **Fixing a dull prototype with power-ups.** Threes spent months there (4).
- **A merge puzzle whose only change is the number rule.** The 1024 clone followed Threes [21 days after release](https://www.pocketgamer.biz/feature/58813/fighting-the-monsters-the-making-of-threes/). The field is crowded and easily copied.
- **Gravity flipping as the only idea.** One developer found he was [remaking VVVVVV](https://itch.io/blog/655650/two-failed-game-ideas) and abandoned it.
- **Ripple-pushing and lasso-fishing.** Already done; see above.
