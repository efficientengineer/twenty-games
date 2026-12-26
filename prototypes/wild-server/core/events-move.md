# Events of move.c
a is always whose it is (the seat). Not sent while predicting.
- E_hook: the rope caught. b: T_ of what it holds (0 a point), v: its number, p: where. Draw it from MoveW.r[a]: rope t or p, vehicle v
- E_unhook: let go. b 1: nothing to hook there, or not ready
- E_charge: the fist is charging, sent at every eighth. v: charge in hundredths
- E_punch: the fist shoots out. v: charge in hundredths, p: where from, q: the speed it gives
- E_slam: the flying fist hit someone. v: radius in cm, p: where
- E_crash: a vehicle ran into something. b: its type, c 1: into ice, v: how hard in cm/s, p: where
- E_frost: a new point of an ice strip. p: where
- E_crack: a piece of ice goes. b 0: all of it, q: the way across it, v: its height in cm. b 1: only its foot, p: the middle of the foot
- E_boom: b 0, v: radius in cm, p: where. Card iboom: ice blows up as it breaks
- E_portal: placed. b 0 orange, 1 blue. c 1: both at once on one spot. p: from where, q: the middle
- E_deny: b 1: no room for a portal there
- E_warp: came through a portal. b 0 on foot, 1 vehicle v, 2 squad unit v. c 1: a dive that became speed along the ground. w: signed, how far it turned in 1/10000 rad. p: where it is now, q: the orb it went into

# How bots use it, in buttons of In
Every one of these is held by keeping its bit set, and let go by clearing it. The aim is yaw and pit of the same In.
- Rope (C_grapple): set K_ALT while aiming at the target, keep it 1.5 s at most, or until 35 m farther than its reach (95 + 40 a cable). Over a post (what it holds is no target) or a heavy one, let go within 5 m + .12 s of your speed: that hops over it with all the speed. .4 s before the next one. Not under 7 m to a point, 4 m to a target
- Fist (C_grapple): set K_FIRE without K_ZOOM, and it charges if p->mp.puT <= t. Aim at the target led by its speed, let go after .3 to 1 s. To shoot the gun instead while the fist is ready: K_FIRE with K_ZOOM. The JS bots wait 1 to 4 s more than the cooldown before the next one
- Ice (C_ice): keep K_ALT to lay. K_L and K_R bend it, pit tilts it: the strip aims at pit * 1.3 + .1 rad. When MoveP.end is set the strip is over, let go for a step before a new one. K_B or K_JUMP brakes on it
- Portals (C_portal): the order A_PORT with arg 0 orange or 1 blue puts one where the bot aims, arg 2 both right in front of it (turns it about at full speed). No button is needed. With buttons: K_ALT for up to 12 steps orange, longer blue, K_REFL or K_FIRE while K_ALT is down: both in front
