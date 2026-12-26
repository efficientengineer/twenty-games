# Events of war.c
`a` is a seat unless it says otherwise, 8 nobody (raiders, keepers), 255 no one in particular. Units' own shots and blows are not sent: `held` and `tg` say who hits what, a page draws E_zap and E_swing from that.

- E_boom: something blows up. a whose, b 1 big, c 1 a barrel, 2 a unit that reached a base (b 1: a walker), v size in tenths of a metre, p where
- E_coreLost: a base fell. a its seat, b who took it (255 the end of time), p where. Its units go in the same step without an E_kill, its vehicles with an E_boom each
- E_raid: a missile starts after a kill. a who sends it, b whose base, c 1 a shield stops it, p that base. It lands 2.2 s later
- E_took: c over 0: a player took out another. a who, b whom, c 1 a squad did it, 2 with a missile, 3 a shield stops that missile, v 1 it was revenge, p where. (c 0 is match.c's: a card was taken)
- E_scored: an objective ended. a who did most (gold), b second (silver) or 255, c the site, 100 the train, 101 the runaway crate, p where
- E_horn: something new is up. b 1 a round of objectives: c kind of site (0 mountain, 1 crater, 3 camp and island, 4 sky island), v 1 the Titan. b 2 the train is loaded. b 3 the runaway crate, p where
- E_grab: a took a crate. b which, p where
- E_board: a jumped onto the train. b wagon, p where
- E_cast: a keeper starts an attack. b 0 a barrel flies to p, 1 slam round p, 2 vortex round p. Size and moment are in `m->w.tl`
- E_thud: a keeper's barrel landed at p
- E_slam, E_burst: a slam comes down, a vortex goes off. v radius in tenths of a metre, p where
- E_spiked: spikes got a. b 1 the vehicle, 0 on foot, p where
- E_roar, E_dash: a brute of a winds up at p, then runs along q
- E_warp: a unit went through a portal. a whose, b T_UNIT, v slot, p where it came out

# What to know about the match
- `m->nu` is one past the highest unit slot in use; look at `used` and `hp>0`. A dropped unit may hang in a square's list until the next `grid()`, with `hp` 0.
- 10 s before a round (`roundAt(k)`, k = `m->w.k`) and before the train (`m->w.tr.at`) a page can announce it from the clock alone.
- `wp.ko`-1 is who took a player out this time, `wp.nem`-1 the one it has a score to settle with.

# What bots read
- `m->w.lv[s]`, one place for each site: `.ob.on` it is up, `.s` the site, `map.site[s]` where, `.titan` the Titan sits there.
- `.u.k` 0: a place to hold. Stay within `holdR(kind)` (kind = `map.site[s].k`; 14 m, sky island 20 m and up there) alone for 13 s (sky island 16 s). With a rival inside it goes half as fast and counts for both.
- `.u.k` T_UNIT: kill the keeper `.u`. Every bit of damage counts as a part.
- `.hp` how far it is, `.who` the only one inside or 255, `.sc[i]` the part each player has had, `.by` who hit the keeper last. Prizes: gold, silver, then bronze for everyone with a part.
- `endsAt(m,&lv[s])`: when it goes away if nobody is within 60 m; whoever had a part still gets the prize.
- `m->w.tl[]`, `.ob.on`: attacks on their way. `.k` 1 slam, 2 vortex: be out of `.r` round `.p` by step `.at`. A vortex drags for 216 steps more.
- `m->w.cr[i].ob.on`, i < `m->w.ncr`: a crate hangs at `crAt(i,&br)`; a bot in a vehicle takes it within `br`. The first 12 hang over the jumps with `ab0`, `ab1` in the map's order, then sky island, mountain top, three off the edge of the sky island (br 0: bots leave them), tunnels.
- `m->w.tr`: `.ob.on` the train is loaded. Shoot both gunners `.g[0]`, `.g[1]`, then be the only one aboard for 8 s: on the roof, or as a bot within 11 m of wagon 2 (`carAt(m->t,2)`). `.who`, `.hp` who has how much.
- `m->w.dr.u.k` T_UNIT: the runaway crate flies, `.u` is the unit to shoot, `dronePos(t,0,0)` where it is at any time.
- `m->w.ft[4]`: the last places where players hurt each other, `.t` when (0 never).
- `m->w.pn[i]`>0: raider pack i lives, at `map.pack[i]`.
- `m->w.rv[i][0..nrv[i]-1]`: the rivals of base i, nearest first. `m->w.zone[i]`: bits of the bases whose sites are its own (`map.site[s].e & zone`).
- Roads: `laneAt` from base to base round living ones, `pathTo` from anywhere to a base or a crossing (`(int)map.s0+s` is site s) and `pathAt` for its points.
- `behind(m,i)`: how much harder i hits keepers. `heatOf(m)`: how hard raiders hit. `siegeOf(m)`: how soft bases are.
