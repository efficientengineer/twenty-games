# Events of rides.c
`a` is always whose it is (the seat). `p` is where. Those of the vehicle itself and of a player's own cards also come up on the page that guesses ahead, unless it says "server only".

- E_land: it came down after a jump. b vehicle type, v how hard in cm/s, w how long it flew in hundredths of a second (as phys.c sends it)
- E_clang: the ball hit a wall. v how hard in cm/s, q away from the wall. b 1 (server only): it threw a vehicle on, p that vehicle, q the way it goes
- E_bowl: the ball threw units over. b how many. Server only
- E_hkick: the hovercraft's boost kicked it off. q which way
- E_charge, b 1: the mech crouches, sent at every eighth. v how deep, 0 to 100. (b 0 is the fist of move.c)
- E_mleap: the mech leaps. v how deep it had crouched, 0 to 100
- E_stomp: the mech comes down on something. v how strong, 0 to 100, w radius in cm
- E_boom: a blast. v radius in tenths of a metre. From blastLater, b 0 (server only); layer: the bomb goes off; plow; bay
- E_pulse: a ring runs out from p. v radius in tenths of a metre. Cards pulse, superb, press, shockb, react
- E_slam: comes down hard. v radius in tenths of a metre. Cards piled, quake, wedge
- E_zap: a bolt from p to q. b 1 tesla and bay, b 0 gunner and pinball. Server only but for pinball
- E_dash, b 1: spin dash lets go. v how far it was revved, 0 to 100. (Without b: a brute of war.c)
- E_hbomb: the hovercraft dropped a bomb at p, it goes off 0.7 s later (E_boom)
- E_hpress: the press charges, sent every half second. v seconds in hundredths, 300 is full
- E_sgpop, b C_highgr: a hit from high ground, p the target
- E_phoenix: escape saved the vehicle, 3 s unhurt
- E_puff: buzz brushed someone, p where. Server only
- E_hop: drift let go, it shoots forward
- E_flares: flares out, 1.5 s unhurt

To draw without an event: `v->r.rev` (spin dash), `v->r.scr` (scrap stuck on the ball, to 24), `v->r.ch` (crouch), `v->r.pil` (slams down), `v->r.hang`, `v->boosting`, `v->airB`; the leap's arc: `mechArc(v->p,mechAim(m,v,in,v->r.ch),g,L,112)`, g = TN_gravity, × .6 with moon.

# What bots do with these vehicles
In JS bots had hands of their own here (hv, bl, bd, bc, sf, go). In C they only have keys and a look, like people. A direction between two keys: change between the neighbours from step to step.

## Ball (JS prey, every 0.15 s)
- goes for what is in the open ahead. Weight × (1.3 - D/reach) × (faster than 6: .75 + .5 × how straight ahead): driven, unguarded vehicle on the ground 3, within 60 m; unit lighter than 50 1.6 (brute 1), within 40 m. Within 5 m of its own height, nothing in between
- looks at where that will be in D/max(speed,14) seconds and holds K_F, for 0.3 s. It rolls through, turns wide and comes again
- not while dodging, on ice, in the air, under 30% health or on its way to a goal 200 to 399
- piled: a foe on the ground within 10 m and ready: taps Space (under .3 s). In the air over .25 s, falling or rising slower than 2, foe within 9 m: Space again
- spind: slower than 12 with prey: holds Space until `v->r.rev` .9, lets go looking at it. It has to be under 7 to rev up

## Hovercraft (JS think, every step)
- target: its own target, else the nearest foe within its weapon's `bot`+6 m, looked for every 0.3 s. It always looks at the target; without one along its way. It drives by the way, not by the nose
- close to where it wants to fight (under 42 m): circles there at min(max(E-3,3),18) m, side B.s (5% a look to change), softly: .17 to .55 of full, that is keys only part of the time. Space to carve above 4 m/s, no keys above 36 × that part
- on the way: Space when it moves more than 32 degrees off the way above 8 m/s; boost when straight (> .97), over 45 m to go and boost > .5, until .1 or it bends (< .9)
- before a sharp bend (cos < .6, nearer than speed × 1.1, above 18 m/s) .45 of full, above 16 m/s Space alone. Before the end of the way: Space alone from 12+speed²/46 m on
- weaves across the way with sin(2.2 t) × .55 while it has a target and over 18 m to go
- stuck: turns the way round and adds .8 sideways, no Space, no boost
- spikes 3 to 15 m ahead while it fights: Space alone
- dodge: hit within the last .2 s, target, boost > .35, on the ground: boost kick sideways, then the other side next time. Every 6 s; with ghosts, layer or hang every 2.2 s. layer also kicks when under 30 m to go, hang when the target is under 45 m
- press: target under 13 m and charge (`m->r.p[i].s[S_press].n`) under 2.5: stands with Space alone, then drives, 4 s before the next
- hang: in the air with a target and rising slower than 2: a fresh Space, held

## Mech (JS think, leaps every .35 to .65 s when ready)
- never boosts. Turns to the target, walks by the way, sidesteps with sin(2.1 t) when a foe is within 45 m and it stands to fight
- leap: `mechPlan` gives look and crouch. Look there, no direction keys, hold Space until `v->r.ch` reaches c, let go. Next in 1.8 to 3.4 s, with kanga .2 s
- onto whom (75%): 13 to 56 m away. Vehicle under 140 health 5, else 3.4; units: each within 6 m of one adds .8, over 400 health 1.2. × (1.3 - D/90), best over 2.2. Aim .8 × (crouch time × .7 + 2.2) s ahead of its speed. It gives up its own protection (`safe`)
- dodging: 42 m to where it flees
- onto a hill (35%, with highgr 85%) when a driven rival is 25 to 70 m away: twelve places 24 to 46 m round it, the highest over 5 m above it and within 62 m of the rival
- else over what is in between: a point of the way 28 to 58 m off, else 46 m towards the next, if over 38 m to go and it gets 15 m nearer
- not to a goal 300 to 399 without a fight, and no leaps at all to a goal 200 to 399
- in the air: keys to where it wants to land, minus speed/40. Space to drop when within 4.5 m of a target and over 4 m above it (a place: 3 m and 6 m)
- sprung: falling, over 14 m still to go: a fresh Space with `mechPlan` from there
- brace: a foe within 45 m and it stands: crouches and stays down (holds Space) while it shoots. Letting go leaps

## Cards of the old vehicles
- rocketb: K_BOOST in the air while boost > .4 and it rises slower than 2
- shockb: starts a boost when a foe on the ground is within 11 m, boost > .15 and it is ready
- fort, gship, siegem, battery: stops for 4 s out of every 7 to 10 s when its target is in range and nothing hit it for .6 s. gship: `bot` range × 1.2, already in its stat
- after a super jump any of them does a trick by `v->plan`; the hovercraft takes it from fresh keys over 3.8 m up
