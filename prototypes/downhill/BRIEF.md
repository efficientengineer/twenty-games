# Downhill loop: combo game + our own band

## The game
A run of 3:20 (it was two minutes; Poki counts plays over 3) down a mountain that repeats every 1500 m (about three rounds). Score is points, not distance. You string tricks into one combo, land it to bank it, fall and lose it. Where you rode last round, rails of ice rise along your exact line (grind them) with purple ice between them (dodge or clear it), so every round has more to combo on and more to fall over. Third-wave ska band plays by day, reggae at sunset, dub at night; the band follows the combo.

## What the research says (and what we do with it)
| Finding | Source | Here |
|---|---|---|
| Combo score = sum of base points x multiplier; every trick adds to both; a bail loses it all | strategywiki / speedrun.com guide (search excerpt), en.wikipedia.org/wiki/Tony_Hawk's_Pro_Skater | same |
| Repeats pay 100, 90, 75, 50, 25 % (sources disagree on exact numbers) | speedrun.com THPS1 mechanics guide (excerpt) | 100, 75, 50, 25, 10 % per run |
| Manuals (THPS2) and reverts (THPS3) join ground to air so combos never have to end | en.wikipedia.org THPS2, THPS3 | "press" (tail/nose press) on snow, 0.45 s after landing to start one |
| Neversoft: downhill levels were fun only for the minute and a half they took | theringer.com oral history (excerpt) | 2 minute run, looping mountain that changes each round |
| Special gauge: fills with tricks, unlocks special tricks, a bail empties it | en.wikipedia.org THPS1 | same |
| SSX: tricks fill boost, boost gives speed and bigger air | giantbomb (excerpt), en.wikipedia.org SSX_Tricky | special also gives speed |
| OlliOlli World made failed landings cost speed and the combo, not a restart | en.wikipedia.org/wiki/OlliOlli_World | a fall costs combo, special, about a second |
| OlliOlli rewards a well timed landing | en.wikipedia.org/wiki/OlliOlli | "Clean" landing pays more and gives speed |
| Fun over realism in physics and levels | en.wikipedia.org THPS1 | same |
| Goals inside a timed run, need not be done in one run; letters to collect; named gaps | en.wikipedia.org THPS1, THPS2 | S K A letters, six goals, named gaps |
| Ska: offbeat upstroke skank, walking bass, horns lead. One drop: kick+cross-stick on 3, beat 1 empty. Rockers: plus kick on each quarter. Steppers: kick on each eighth (of the reggae count). Bubble organ fills around the skank. Dub: parts drop in and out, echo and spring reverb, bass forward | en.wikipedia.org Ska, Reggae, One_drop_rhythm, Ska_stroke, Dub_music | groove templates |
| Layers that play in sync, sections switched on a bar line | construct.net, duskosound.com (excerpts) | stems and sections |
Unverified, own judgment: tempos (172 / 86 / 86), all point values, balance tuning, chord choices.

## Files. Each has one owner; plain scripts sharing one global scope, loaded in this order
music.js tricks.js rails.js after mountain/gl; order in index.html: mountain, gl, rails, tricks, rider, ride, draw, hud, music, sound, main.
Style: dense, short names, plain-word comments only where the code is odd. No libraries. No tests, no validation. Phone target: OnePlus 8T, Firefox on Android, 60 fps: no per-frame garbage of note, no big buffer uploads, no new GL programs mid-run, few draw calls.

## Shared contract
Coordinates: x metres sideways, s metres downhill (0..LOOP=1500, wraps), y up. World height = H(x,s) - SL*s. `P` is the rider: P.x,s,y,v[3],a (heading),air (seconds in the air, 0 on snow),spin,flip,ch (jump charge),fall,inv,lean,sw,n,lap,d.

Events: `on(name,fn)`, `emit(name,data)` (in tricks.js). Names:
 start{} end{score,best,...} tick-free
 trick{name,pts,mult,special}  a trick was added to the live combo
 combo{base,mult,names,live,pts}  live combo changed
 bank{pts,base,mult,names}  bust{pts}  jump{pow} land{air,clean,vn} fall{why}
 grind{on,rail} press{on} special{on} gap{name,pts} letter{c,got} goal{i,text} clock{left} (whole seconds, last ten)
 round{lap}

tricks.js: state `CB={live,base,mult,names,hold}` (hold = seconds of landing grace left), `SC={score,best,left,special(0..1),on,letters,goals}`; `addTrick(name,pts,mult=1)`, `trickStep(dt,inp)` called from step(), `bankCombo()`, `bustCombo()`, `trickReset()`. inp={x,y,j,t}: stick -1..1, jump held, trick held. P gets: grab (-1 or 0..4), grabT, grind (null or {r,u,dir,style}), press (0, 1 tail, -1 nose), bal (-1..1 balance, falls at the ends), balV, spc (name of the special trick being done or '').

rails.js: `RAILS=[{pts:[[x,s,y]..],kind:'rail'|'log'|'ice',name,len,up}]`, y in map height (as H, without the slope), pts evenly about 3 m apart, s rising and allowed to pass LOOP. `railNear(x,s,y,rx,ry)` -> null or {r,i,f,x,s,y,dx,ds,dy(unit direction),d}. `railAt(r,u)` -> the same at u metres along it. `railAdd(pts,kind)`, `railStep(dt)` (ice rails rise), `railReset()`, `railDraw(use)` (one or two instanced draws), `GAPS=[{name,pts,x0,s0,r0,x1,s1,r1}]`, `LETTERS=[{c,x,s,h,got}]`.

rider.js: `riderDraw(BM,box,p,t)`: draws the whole rider with box(matrix,color) calls and posed limbs; at most 24 boxes.

music.js: `MUS={start(),stop(),set({style,heat,air,fall})}` + listens to events. Files `music/<style>-<section>-<stem>.mp3` and `music/manifest.json`.

Controls. Keys: A D steer/spin, W S flip or balance, Space jump, J or K = trick. Touch: left thumb stick, right thumb: big Jump and above it Trick.

## Music pipeline (`tools/band/`, Python, runs here, not in the game)
compose.py (song -> score.json) -> rock.py (songs of the sports) or render.py (reggae and dub of the menu) -> `music/`. Then review.py (numbers of a song) and join.py (the song as the game plays it).
songs.py: one song a sport, two for snow. skate 184 bpm skate punk; surf 168 tremolo guitar, tom solos; dirt 202 D-beat, breakdowns, low brass; ice 174 organ stabs, drum line, claps; snow 195 and snow2 192 the ska songs of ska.py. Written in A major / F sharp minor and moved by `tr`, so the effects of sound.js stay in key.
drummer.py: grooves (snare, kicks: usual, answer, busy), a time hand, fills (written ones per song, recorded ones from fills.json), ghosts, stops, lateness and velocity per limb. Two hands only.
rock.py: kit per song (KIT: snare layers, tuning, room, `d` = drums against all the rest in LU). Band and bass step back under each snare and kick. One stereo mp3 a section, 1 s of ring-out past its end that overlaps the next; files start exactly `len` samples apart.
Why: measured, the old drums lay 6.5 to 7 LU under the band in choruses and a snare stroke lifted the mix by 1 dB; now -0.4 to +1.3 LU (drum breaks +3 to +6) and 4 to 15 dB.
score.json: {style,sport,bpm,key,order,sections:[{name,bars,chords,key,tune,..}],parts:{<part>:[[beat,durBeats,midiNote,velocity0to1,articulation]]}}, beats counted from the start at `bpm`, sections back to back.
manifest.json: {rate,styles:{<song>:{bpm,sport,order,<section>:{len,key,all:{f,n}}}}}; menu songs have no sport and the stems rhythm, skank, horns, dub. MUS plays the song of `C.sport` of the race.
Size: a song at most 1.6 MB, everything under 14 MB, the first file about 40 kB.
Samples: real recorded instruments, licence CC0, MIT, CC-BY or similar that allows a sold game; every source and licence listed in tools/band/SOURCES.md. Samples are downloaded to a cache outside the repo, never committed.
