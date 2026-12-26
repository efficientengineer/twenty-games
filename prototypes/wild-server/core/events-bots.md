# Events of darts.c
a is a seat. Not sent while predicting. bots.c sends none.
- E_mine: a mine is gone or used up. a whose strip, b 0 it went off under someone, 1 shot away for good, p where
- E_plop: a strip of mines is laid. a whose, b 2 (I_MINES), p the middle mine. Where all five are: mineAt
- E_puff: the big moment of a special. a whose, b 5 the meteor lands, 6 the vortex bomb throws it all out, c 1 up on the sky island, p where
- E_fling: thrown out by a gravity dart, a meteor or a vortex. a who, p where
- E_thud: someone thrown by a vortex is back on the ground and hurt. a whose vortex, p where
- E_tshot: a turret on a vehicle fires. a whose, b 1 repeater, 2 flak, c which barrel, v the vehicle, p from, q to
- E_pop: a flak shell goes off. b 1 at something in the air, v radius in tenths of a metre, p where

Darts themselves need no event: `m->d.s[]` has them from the throw on. `t0` thrown, `at` it sticks, dartAt says where it is in between, and after that it lives SLIFE[k] seconds at `p`.
