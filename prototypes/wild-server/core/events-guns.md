# Events of guns.c
`a` is the seat of the shooter. A weapon number is a W_. Nothing is sent while guessing ahead: the page makes its own sound and flash when `shotT` in its own GunP moves.

- E_shot: one pull of the trigger. b weapon it looks like (slug: sniper, semi: rifle), c pellets, +64 a side shot of a volley, +128 a piece behind a portal, p q from and to
- E_flame: the flame burns. p from, q which way, v reach in tenths of a metre
- E_thump: a grenade or a fireball leaves. b augment (C_), p where. It then is a Shot in m->g.s
- E_hit: a hit, for its shooter only. b 1 head or crit, 2 it is dead, c kind (T_), v index, p where. Once for all pellets on one target. c T_MINE: a rival's sticky bomb was shot off
- E_puff: a bullet ends in the ground, a wall, ice or a base. p where
- E_deny: b 1: bullets do nothing to a base. Once a match
- E_boom: a blast. b weapon or 255 a card, v radius in hundredths of a metre, p where
- E_burn: fire takes health from something. p where
- E_zap: a jump from one target to the next. b weapon, p q from and to. b 255, c 1: lightning out of the sky (Storm)
- E_slam: a landing that hurts all around (Acrobat). v radius in hundredths, p where
- E_sgpop: a card did something worth a mark over the target. b the card (backb), p where
- E_arcup: the arc gun steps up. b stage 1 to 3, p the target
- E_arcout, E_arcok: it is too hot, it is ready again. p where
- E_arclock: Lockdown has stopped a vehicle for 2 s. p the vehicle
- E_dthrow: the saw leaves. b 1 a hot throw, p where
- E_dcut: it cuts. b 1 hot, c kind (T_), p where
- E_dbounce, E_dskim, E_dturn, E_dcatch, E_dlost: off a wall (b how many so far), down on the ground, it turns for home, it is back in the hand, its owner is gone. p where
- E_dgrind: it hangs, sticks or circles and has cut again. p where
- E_plop: a sticky bomb leaves. p where
- E_stuck: it sticks. b to what (T_), v index, p where
- E_bang: a sticky bomb goes off. b which of c that go together, v radius in hundredths, p where
- E_fizz: a sticky bomb is gone without a blast. p where
- E_wire: the wires between bombs have hit someone. p the first bomb
- E_hopp: your own bombs throw you. b how many, p where you are
- E_swlock: a lock more, for the shooter only. b how many now, c 1 all tubes are full
- E_swgo: a missile leaves. b which one of the volley, 5 a sleeper wakes, p where, q which way
- E_swhit: a missile hits. b kind (T_), 0 only the ground, v index, p where
- E_swmiss: a missile has lost a vehicle or player. b kind, v index, p where
- E_swout: a missile has burnt out. p where

# How a bot uses them
Bots only have buttons: K_FIRE, A_SWAP and where they look. `gunStats(m,i,w)` says what a weapon is now: `bot` the distance it likes, `est` how much of its paper damage really arrives, `vs` how good it is against units [0] and vehicles [1]. Worse bots err: 0.08, 0.045, 0.008 of the distance for skill 0, 1, 2 unless said otherwise. With several bonus cards nothing changes in how to aim.

- rifle, sniper, scatter, flame: hold while the target is in range and in sight. Lead nothing, a bullet is there at once. JS bots never shot more than 6 times a second and made up for it in damage: here they simply hold
- launcher: hold to aim, let go to throw, at once when `ready` is reached. Lead by D/v0 and add g/2 t² of drop, take .6 of the own speed and `lift` off. Aim .5 m lower at units on the ground
- arc: hold on the target, within `lock` (.07 rad) to take hold and `keep` (.17) to stay. Stay on one target: it steps up. When `g.arRest` or `g.arOh` is set take the other weapon until it clears
- disc: press and let go to throw, once `m->g.d[i].ob.on` is 0 or md is 2. Lead by far/`spd`. Don't press while it is out, that calls it back. Good bots let go again as it lands (g.dcHotT > m->t) for a hot throw. A target alone: press again once it was cut (seen), so it comes back through it sooner
- sticky: hold to lay, about `clip` of them, lead by far/(sp+2). At vehicles half the bombs go .7 s ahead of it on the ground. Error (.6+.045 far) m times 1.7, 1, .2. Then let go. bombVal says what they would do: press when kill, or val is under .85 of what it was and over 30, or all of them reach one (3 or more, or the clip is empty). Wait .08 to .28 s first, skill 2 .02 s. A press with a bomb ready always sets them off, so to lay more keep holding
- swarm: hold with the crosshair on the target until g.nlk is enough: all tubes for skill 2, up to 2 fewer for the others, .17 s each and .3 s for the first. Then let go. No lock: let go anyway, two fly straight
- far: stay further away, it does more beyond 110 m. saw: go in to 30 m, held. semi, rail, rico, trick, tracer, blastr, spin, hard, driveby, adren: as the weapon. trick, airst, above, skyh, aircool: better in the air, so shoot in jumps. driveby: keep moving
- spin: keep holding, it winds down after .35 s. tracer: stay on one target
- slug, flak: range 75 and 50, held. auto, dragon, breach, recoil: as the scatter gun. recoil throws you back: not with an edge behind
- fball: it flies like a grenade (v0 70, g 5, lift 1) but is held, not let go. blue, after, backb, napalm, pyre: as the flame. backb: from behind
- direct: straight, v0 125, no drop. airst, prox, bouncer, barrage: as the launcher. prox: a near miss is enough. rjump: throw at your own feet to jump
- fork, melt, lockdn: as the arc gun. melt: never rest, being too hot is the blast. siphon: once arSi is 1 swap to the other weapon and use it. whiteh: stand still while you hold
- guided: keep the crosshair on the target all the way. halt: a press while it hangs calls it home. tnt, bite, orbit, juggle: as the disc. orbit: it circles you when it comes back, throw it from there. juggle: always the hot throw
- hair: set off at once when val is over .55 of one bomb. field: lay them all over, set off when 2 or more reach one: look at the middle of them, only those within 9 m go. weight: no lead on the ground needed. batter: just hold, they hang on your own ride; drive into them and press at .8 of the bombs' damage or with 5 on. fence: lay a row, never set off for less than a kill
- laser: keep looking at the target after the launch. wolf, sleeper: as the swarm. javelin: one target, all locks on it
- battery, siegem: stand still for a moment before you shoot. skyh: lock in the air. draw: swap often. ghostr: wait 4 s without being hit. thunder, airraid, storm, keg, domino, army, ignite, broad, acrobat, wrecker, driveb: nothing to do differently
- missiles at yourself: inbound(m,t,&time). In the last half second break hard sideways, or put a wall between
- rivals' sticky bombs near you: shoot at them, one that is hit is gone (not with sticky bombs or grenades)
