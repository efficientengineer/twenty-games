# Wild ride server: brief

Goal: thousands of matches on servers that decide everything, and the same code hosting a match on a phone or PC. In C.

"Read" = I read the source itself. "Extract" = only a search extract or someone else's account of it. "Own" = my judgment, not from a source.

## Where we are (measured on our game, one 2.1 GHz server core, no graphics)

| | now |
|---|---|
| one step of one match | 1.6–1.9 ms, 60 a second, so about 9 matches a core |
| physics engine's share | 0.17–0.26 ms. The rest is our own rules, spread thin over many functions |
| memory a match | about 48 MB on the heap and outside it |
| data | about 4 KB × 8 players × 15 a second: about 4 Gbit/s for 1,000 matches |
| who decides | each player's own page reports its own hits. That can be cheated, so it is not authoritative |

## What the best do, and what we take from it

| # | Finding | Source | For us | Different from the source |
|---|---|---|---|---|
| 1 | Valorant gives a server step 2.34 ms so 3 games fit on a core at 128 a second. It started at 50 ms | [Riot](https://www.riotgames.com/en/news/valorants-128-tick-servers) read | Set a budget first: **0.1 ms a step** averaged, 100+ matches a core at 60 a second | Our 8 players have 300–700 units around them, theirs none |
| 2 | Finding changes by scanning everything for every client is slow. Sending an event when it happens was 100 to 10,000 times cheaper | same, read | Damage, kills and level-ups are events. Only positions are compared | |
| 3 | They animate every 4th step and nothing in the buy phase. The average over a whole game is what counts | same, read | Units think 15 times a second, far ones half as often. Vehicles stay at 60 | |
| 4 | Shared L3 cache slows a full machine. NUMA pinning +5%, scheduler setting +4%, clock source 1–3%, hyperthreading +25% once steps were short | same, read | Keep a match small and in one block. Measure with the machine full, not with one match | |
| 5 | RocketSim, a plain C++ copy of Rocket League's physics: 114,481 steps a second on one thread | [README](https://github.com/ZealanL/RocketSim) read by a helper | Small own physics made for one kind of vehicle beats a general engine | Ours adds hills everywhere and units |
| 6 | Quantum keeps the whole game state in plain memory, allocates nothing while running | [Photon](https://doc.photonengine.com/quantum/current/quantum-intro) read | One flat struct a match. Saving, moving or handing over a match is one memory copy | We don't use its lockstep: every player's phone would have to run the whole match |
| 7 | 901 cubes went from 17.4 Mbit/s to under 256 kbit/s: fewer bits per value, only what changed since the last snapshot the other side confirmed | [Gaffer, compression](https://gafferongames.com/post/snapshot_compression/) read | Same bit packing: 29 bits for a rotation, bounded positions | |
| 8 | Priority accumulator: what waited longest and matters most goes first, until the packet is full | [Gaffer, state sync](https://gafferongames.com/post/state_synchronization/) read | One per player, with a fixed byte budget. Near things weigh more | We have a crude version for everyone together |
| 9 | Velocity is sent so the other side can carry on by itself between updates | same, read | The server knows what each player's page is guessing, and sends a unit **only when the guess is off** by more than you could see from there | Own addition. Marching troops cost almost nothing |
| 10 | Every packet confirms the last 33. Nothing is resent as such, the newest value goes instead | [Gaffer, reliability](https://gafferongames.com/post/reliable_ordered_messages/) read; Tribes, extract | A lost packet marks what was in it as unsent | Simpler than comparing with an old snapshot, and needs no history |
| 11 | Error offsets: jump to the truth in the rules, smooth only the picture. 0.95 for small errors, 0.85 for big ones | Gaffer, state sync, read | For your own vehicle and the others | |
| 12 | Packets under about 1,472 bytes, or they get split | [Gaffer, fragmentation](https://gafferongames.com/post/packet_fragmentation_and_reassembly/) read | Hard limit of 1,200 bytes | |
| 13 | Rocket League: the client predicts its own car, sends its controls each physics step. The server buffers them and tells the client to run a little faster or slower. No lag compensation for the cars | [Jared Cone's slides](https://www.gdcvault.com/play/mediaProxy.php?sid=1025341) extract | The same for vehicles | |
| 14 | Valorant buffers half a step on the server, repeats the last input if one is missing, and rewinds the others to what the shooter saw, within limits | [Riot](https://www.riotgames.com/en/news/peeking-valorants-netcode) read | Same for guns: rewind at most 0.2 s | |
| 15 | TCP holds new data back while it resends old data | [Gaffer, browsers](https://gafferongames.com/post/why_cant_i_send_udp_packets_from_a_browser/) read | UDP between server and app. In a browser WebTransport datagrams, WebSocket as the way back | |
| 16 | One system call per packet is a big part of the cost; UDP segmentation offload cut the cycles by about 40% | [Linux paper](http://vger.kernel.org/lpc_net2018_talks/willemdebruijn-lpc2018-udpgso-paper-DRAFT-1.pdf) extract | 64 packets in one call | Offload only helps with many packets to one address. We send one small one to each |

## Design

- **One C core**, no libraries: rules, vehicle physics, packets. Built natively for the server, and as WebAssembly for phones and PCs, where it runs in its own thread next to the drawing.
- Players send controls only. The host decides everything. Your own vehicle is predicted with the same C code and corrected.
- The map is built once and shared by every match in the process.
- Own physics instead of an engine: 8 vehicles against hills and still things. Box3D (C, MIT) was the alternative; I could not read its source here, and it calls itself alpha.

## Budget

| | target |
|---|---|
| step, average, late in a match | ≤ 0.1 ms |
| 1,000 matches | ≤ 8 cores |
| data to one player | ≤ 64 kbit/s (Gaffer's target was 256) |
| memory a match | ≤ 1 MB |
| hosting on a phone | ≤ 10% of a frame |

## What the experiment does (measured here, 26 December)

In it: the real map and roads, cars and trucks with the game's own drive code, hulls against ground, walls, trees and each other, five kinds of units, packs, waves, bases, the rifle, levels, bots, packets, prediction. **Not in it:** bikes, helicopters and the newer vehicles, darts, ice, portals, grapple, trains, crates, cards and augments, the other weapons.

| | now | C slice |
|---|---|---|
| step, one match alone | 1.6–1.9 ms | 0.025 ms (0.030 as WebAssembly in node) |
| 60 matches in turns on one core, 8 players each | – | 0.032 rules + 0.026 packets |
| memory a match with its 8 connections | about 48 MB | 0.37 MB |
| data to a player | about 480 kbit/s | about 30 kbit/s, headers included |
| real UDP, 400 matches and 3,200 players on 2 cores | – | 82–84% of each core, 0.8–1.3 ms late on average, 0–0.3% of steps late by more than a step |

This is not a 70 times faster game yet. The parts of the old rules that the slice replaces (vehicles, units, bots) are about 60% of the old step, and the slice leaves things out even there. The whole game will cost more than the slice.

- The same match is **bit for bit the same** natively and as WebAssembly after three minutes (`build/bench hash`, `wasmtest.mjs`).
- At 5% loss and about 190 ms there and back: units within 100 m are 0.16 m off on average, your own vehicle's guess is under 1 cm off in 92% of the corrections.

## Try it

`node mapdump.mjs`, `./build.sh`, then `build/bench match`, `build/bench full 60 8`, `build/bench net 5 80`, `build/server run 400 2 14` with `build/server load 400 2 13`, `node wasmtest.mjs`, `node page.mjs`.

## Not found out

- Overwatch's own talk, the Tribes paper and the Rocket League talk itself: only extracts.
- C libraries for browser UDP (libwebsockets, libdatachannel): not tried. The experiment uses plain UDP.
- The claude.ai page probably can't reach a server of ours. The hosted version needs its own web address; `room` stays for hosting by a player.
