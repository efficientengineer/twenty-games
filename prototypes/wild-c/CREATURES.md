# Up the food chain: creatures and the drop

What the balls become. Read: in full unless marked *part* (search excerpts only) or *own* (judgment, not from a source).

## Found, and what we take from it

| Found | Source | We do |
|---|---|---|
| Rain World: the body that collides is two balls. Limbs and tail are "cosmetic additions drawn on top of this base" | [Unity interview](https://unity.com/blog/exploring-procedural-design-rain-world) | The ball stays the physics. The creature is drawn over it. No rule changes |
| Bones on the CPU stop at thousands. A few cosines in the vertex shader do not: sway, pivot, wave, twist, masked to the back half, each with its own time offset | [Godot docs, after ABZÛ](https://github.com/godotengine/godot-docs/blob/3.6/tutorials/performance/vertex_animation/animating_thousands_of_fish.rst) | All motion in the vertex shader from a few numbers per creature. One draw call per kind |
| Spore's skin: balls blended along the spine, turned into a mesh. Chosen because it never tears | [Hecker's notes](https://www.chrishecker.com/My_Liner_Notes_for_Spore), *part* (site down) | Same, but baked by `tools/creature.mjs`: we have five bodies, not millions, so no meshing at run time |
| Spore's walk: speed sets the gait, legs work in groups, big ones get their own lumbering style | [Hecker et al. 2008](https://doi.org/10.1145/1360612.1360626), *part* | Step length and speed set the beat, so a foot on the ground stays put |
| A foot is on the ground for a fixed share of the stride: over half is a walk, under half a run. Insects move three legs at a time | [Gait](https://en.wikipedia.org/wiki/Gait) | That share falls with speed. Six legs: tripod. Four: diagonal pairs, and one at a time for the huge |
| An elephant is not a big mouse: thicker bones for its size. Muscles slow with the cube root of weight. The fastest are of middle size | [Square-cube law](https://en.wikipedia.org/wiki/Square%E2%80%93cube_law), [Allometry](https://en.wikipedia.org/wiki/Allometry) | A different body for each size, legs thicker and straighter as they grow. Speeds are already so |
| Spore let looks and effect come apart: parts were "canned" stats. Only in the cell stage did a part's place matter, and it is the part that gets praised | [Soren Johnson](https://www.designer-notes.com/spore-my-view-of-the-elephant/) | The mouth is in front and only the front eats. No stat shop |
| Spore made five games at once, each shallow | same | Same two buttons everywhere, the drop included |
| flOw shows the layer below, blurred, behind this one. Spore's cell stage draws the big ones in the background into the foreground as you grow | [Flow](https://en.wikipedia.org/wiki/Flow_(video_game)), [Spore](https://en.wikipedia.org/wiki/Spore_(2008_video_game)) | From the drop you see those on land, huge and blurred |
| Rain World's creatures live for themselves: a table of who eats whom, not obstacles for the player. Fully free ones made hopeless starts | [Game Developer](https://gamedeveloper.com/design/crafting-the-complex-chaotic-ecosystem-of-i-rain-world-i-) | Bots hunt smaller, flee bigger |
| Cells move by whip, by many small hairs, or by flowing into feet | [Protist locomotion](https://en.wikipedia.org/wiki/Protist_locomotion) | Whip first, hairs around the rim |

Closest things: Spore (one player, one scale at a time), slither.io (many players, one scale). Different here: all scales are one place with everybody in it.
Licences: everything is made by our own code. No outside models, textures or code.

## The five

| Size | Body | Legs |
|---|---|---|
| Cell, in the drop | see-through, a core inside | whip and hairs |
| Small, 0.2 to 0.4 m | round bug, big eyes | six thin, sprawled |
| Middle, 2 to 3 m | hunter with a tail | four, bent |
| Giant, 20 to 30 m | heavy, horned | four thick |
| Colossus, 160 to 240 m | a walking hill, moss and trees on its back, small head | four columns |

Bodies are round because the ball is what others stand on. *own*

Same two buttons, renamed by what they already do: the punch is a **bite** (you lunge, jaws open), the grapple is a **tongue** (smaller ones come to you, on bigger ones you go to them). Scrap is meat. *own*

## The drop

A drop of water on the map, and its own place: no hills, pits or jumps. It loops, as the land does. You start here, and come back here when a small one dies. Eat enough and you climb out where the drop lies. Everyone in it is a cell. *own*

- You stop when you stop swimming: at that size water is thick. *own, from memory*
- Bite what is smaller, by the front. Tongue pulls it in.
- Behind the water: those on land near the drop, huge and blurred.

## Size is not all

In slither.io where you are decides, not how big you are. Here too: a bite from behind counts whatever the size. On land the big one falls a whole size, in the drop it dies. From the front the bigger one wins. The red spot shows where; the bigger you are, the slower you turn it away. *own*, after the slither.io rule. `tools/behind.c` measures it.

## Prey

Animals nobody plays, in the colours of the ground, a few around every player in the size that player can eat. They wander, run from their eater, and are eaten by touch (`core/prey.c`). The drop has its own. So there is always something to hunt, however few players share your size.

## Order

1. `tools/creature.mjs` and the four on land. 2. The drop. 3. Strict review and fix plan, until nothing shows. 4. List what is no longer needed, and ask.
