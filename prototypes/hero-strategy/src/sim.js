// Match rules only: nothing here touches the page. bots.js runs this same text in Node.
const SIM = (() => {
const T = {
  towerHp: 3000, towerDmg: 120, coreHp: 3000, coreDmg: 80, pawnHp: 300, pawnDmg: 20, pawnVsBuilding: 2, heroVsBuilding: .5,
  waveEvery: 20, bellEvery: 120, startGold: 350, bellGold: 250, itemCost: 300, killGold: 50, towerGold: 150, shrineGold: 100, shrineHold: 6,
  heroHp: 1, heroSpeed: 1, abilityDmg: 1, abilityCd: 1, guardHp: 900, guardDmg: 45, respawn: 12, respawnBell: 3, pawnGrow: .28,
  tradeBias: 1, mapTaste: .8, bluffChance: .6, slowTime: .2, hitStop: 1, shake: 1,
};
const HEROES = {
  ram: { name: 'Ram', role: 'close fighter', hp: 1230, spd: 6.2, dmg: 65, rate: 1.1, range: 2.8, cds: { q: 5, e: 8, r: 30 }, abl: { q: 130, e: 110, r: 260 },
    names: { q: 'Charge', e: 'Slam', r: 'Topple' }, desc: { q: 'Dash 7 m, knock back the first piece hit', e: 'Smash all around you, slows', r: 'Big wind-up, wide cone, stuns' } },
  reed: { name: 'Reed', role: 'archer', hp: 700, spd: 5.7, dmg: 50, rate: 1.35, range: 7.5, cds: { q: 5, e: 8, r: 30 }, abl: { q: 120, e: 90, r: 260 },
    names: { q: 'Pierce', e: 'Hop', r: 'Volley' }, desc: { q: 'Shot through everything in a line', e: 'Leap 6 m, blast where you stood', r: 'Arrows rain on a circle after a warning' } },
};
const ITEMS = {
  blade: { name: 'Blade', kind: 'plan', dmg: 38, text: '+38 attack damage' },
  grip: { name: 'Grip', kind: 'plan', rate: .52, text: 'Attack 52% faster' },
  ember: { name: 'Ember', kind: 'plan', abl: 1.15, text: '+115% ability damage' },
  cup: { name: 'Cup', kind: 'plan', steal: .35, hp: 150, text: 'Heal 35% of damage you deal, +150 health' },
  plate: { name: 'Plate', kind: 'answer', block: 36, hp: 100, text: 'Blocks 36 from every attack, +100 health', beats: 'many small hits' },
  cloak: { name: 'Cloak', kind: 'answer', ward: .6, hp: 240, text: 'Abilities hurt you 60% less, +240 health', beats: 'Ember' },
  salt: { name: 'Salt', kind: 'answer', dmg: 22, cut: .9, hp: 50, text: 'Your hits cut healing by 90%, +22 damage, +50 health', beats: 'Cup' },
  pike: { name: 'Pike', kind: 'answer', pct: .036, pierce: .8, text: 'Hits add 3.6% of full health, ignore 80% of blocking', beats: 'Plate and big health' },
  horn: { name: 'Horn', kind: 'map', wave: .5, stout: .12, text: 'Your pawns hit towers 50% harder and have 12% more health', beats: 'an empty lane' },
  maul: { name: 'Maul', kind: 'map', siege: 6, haste: .18, text: 'You and your guards move 18% faster and hit towers 6x harder', beats: 'an empty lane' },
};
const KEYS = Object.keys(ITEMS);
const hyp = (a, b) => Math.sqrt(a * a + b * b);
const TX = 16, LZ = 18, CX = 33, TR = 9;
// ---- ground -------------------------------------------------------------
const POLY = [[5.5, 2.5], [25.5, 2.5], [25.5, 14.7], [2.5, 14.7], [2.5, 5.5]]; // one block, mirrored four times
const EDGES = POLY.map((p, i) => { const q = POLY[(i + 1) % 5], dx = q[0] - p[0], dz = q[1] - p[1], l = hyp(dx, dz); return [p[0], p[1], dz / l, -dx / l, q[0], q[1]]; });
function collide(u) {
  u.x = Math.max(-36, Math.min(36, u.x)); u.z = Math.max(-21.6, Math.min(21.6, u.z));
  const sx = u.x < 0 ? -1 : 1, sz = u.z < 0 ? -1 : 1, x = u.x * sx, z = u.z * sz, r = Math.min(u.r, .8);
  let best = -1e9, b = null;
  for (const e of EDGES) { const d = (x - e[0]) * e[2] + (z - e[1]) * e[3]; if (d > best) { best = d; b = e; } }
  if (best < r) { u.x = (x + b[2] * (r - best)) * sx; u.z = (z + b[3] * (r - best)) * sz; return true; }
  return false;
}
function hitsBlock(x0, z0, x1, z1, m) { // segment against the four inflated blocks
  for (let sx = -1; sx < 2; sx += 2) for (let sz = -1; sz < 2; sz += 2) {
    let a = 0, b = 1, ok = true;
    const ax = x0 * sx, az = z0 * sz, dx = x1 * sx - ax, dz = z1 * sz - az;
    for (const e of EDGES) {
      const d0 = (ax - e[0]) * e[2] + (az - e[1]) * e[3] - m, dd = dx * e[2] + dz * e[3];
      if (Math.abs(dd) < 1e-9) { if (d0 >= 0) { ok = false; break; } } else { const t = -d0 / dd; if (dd < 0) a = Math.max(a, t); else b = Math.min(b, t); if (a >= b) { ok = false; break; } }
    }
    if (ok && b - a > 1e-6) return true;
  }
  return false;
}
const NODES = []; for (const sx of [-1, 1]) for (const sz of [-1, 1]) for (const [x, z] of [[5, 1.2], [26.7, 1.3], [26.7, 15.9], [1.3, 15.9], [1.2, 5]]) NODES.push([x * sx, z * sz]);
const N = NODES.length, ND = NODES.map(a => NODES.map(b => a === b ? 0 : hitsBlock(a[0], a[1], b[0], b[1], .75) ? 1e9 : hyp(a[0] - b[0], a[1] - b[1])));
for (let k = 0; k < N; k++) for (let i = 0; i < N; i++) for (let j = 0; j < N; j++) if (ND[i][k] + ND[k][j] < ND[i][j]) ND[i][j] = ND[i][k] + ND[k][j];
function route(x, z, tx, tz) { // [next x, next z, length]
  const dd = hyp(tx - x, tz - z);
  if (dd < 1 || !hitsBlock(x, z, tx, tz, .6)) return [tx, tz, dd];
  let best = 1e9, bi = -1; const tv = [];
  for (let j = 0; j < N; j++) if (!hitsBlock(NODES[j][0], NODES[j][1], tx, tz, .6)) tv.push(j);
  for (let i = 0; i < N; i++) {
    const d = hyp(NODES[i][0] - x, NODES[i][1] - z); if (d < .7 || hitsBlock(x, z, NODES[i][0], NODES[i][1], .6)) continue;
    for (const j of tv) { const c = d + ND[i][j] + hyp(NODES[j][0] - tx, NODES[j][1] - tz); if (c < best) { best = c; bi = i; } }
  }
  return bi < 0 ? [tx, tz, dd] : [NODES[bi][0], NODES[bi][1], best];
}
const dist = (a, b) => hyp(a.x - b.x, a.z - b.z);
const isPiece = u => u.kind === 'hero' || u.kind === 'guard';
const isBuilding = u => u.kind === 'tower' || u.kind === 'core';
// ---- places: nine of them, named from the left player's side -------------
const PLACES = [
  { id: 'homeCore', name: 'your core', x: -CX, z: 0 }, { id: 'homeN', name: 'your north tower', x: -TX, z: -LZ }, { id: 'homeS', name: 'your south tower', x: -TX, z: LZ },
  { id: 'laneN', name: 'north lane', x: 0, z: -LZ }, { id: 'laneS', name: 'south lane', x: 0, z: LZ }, { id: 'shrine', name: 'the shrine', x: 0, z: 0 },
  { id: 'farN', name: 'rival north tower', x: TX, z: -LZ }, { id: 'farS', name: 'rival south tower', x: TX, z: LZ }, { id: 'farCore', name: 'rival core', x: CX, z: 0 }];
const P = Object.fromEntries(PLACES.map((p, i) => [p.id, i]));
const mirror = i => [8, 6, 7, 3, 4, 5, 1, 2, 0][i];
// ---- stats --------------------------------------------------------------
function sum(items, k) { let s = 0; for (const i of items) s += ITEMS[i][k] || 0; return s; }
function statsOf(hero, items) {
  const h = HEROES[hero];
  return { hp: h.hp * T.heroHp + sum(items, 'hp'), dmg: h.dmg + sum(items, 'dmg'), rate: h.rate * (1 + sum(items, 'rate')), abl: (1 + sum(items, 'abl')) * T.abilityDmg,
    block: sum(items, 'block'), ward: sum(items, 'ward'), steal: sum(items, 'steal'), cut: sum(items, 'cut'), pct: sum(items, 'pct'), pierce: sum(items, 'pierce'),
    siege: sum(items, 'siege') || 1, wave: 1 + sum(items, 'wave'), stout: 1 + sum(items, 'stout'), haste: 1 + sum(items, 'haste'), range: h.range, spd: h.spd };
}
function hitFor(a, d) { const raw = a.dmg + a.pct * d.hp; return Math.max(raw * .25, raw - d.block * (1 - a.pierce)); }
const memo = new Map();
function duel(h1, i1, h2, i2) { // odds that side 1 wins a straight fight, each with half a guard beside it
  const key = h1 + [...i1].sort() + '|' + h2 + [...i2].sort() + T.abilityDmg + T.heroHp + T.guardDmg; let m = memo.get(key); if (m !== undefined) return m;
  const a = statsOf(h1, i1), b = statsOf(h2, i2);
  const side = (a, h, b) => { const c = HEROES[h], land = h === 'ram' ? .8 : .72; let ab = 0; for (const k of 'qer') ab += c.abl[k] / (k === 'r' ? 20 : c.cds[k] + .8);
    const own = hitFor(a, b) * a.rate * (h === 'ram' ? .78 : .92) + ab * land * a.abl * (1 - b.ward), g = Math.max(T.guardDmg * .25, T.guardDmg - b.block) * .5; return [own, own + g]; };
  const [o1, d1] = side(a, h1, b), [o2, d2] = side(b, h2, a);
  const n1 = Math.max(8, d2 - o1 * a.steal * (1 - b.cut)), n2 = Math.max(8, d1 - o2 * b.steal * (1 - a.cut));
  const t1 = a.hp / n1, t2 = b.hp / n2; m = t1 ** 3 / (t1 ** 3 + t2 ** 3); if (memo.size > 60000) memo.clear(); memo.set(key, m); return m;
}
function compare(h, items, foe, foeItems) { // plain facts for the shop
  const a = statsOf(h, items), b = statsOf(foe, foeItems), c = HEROES[h], f = HEROES[foe];
  return { rate: +a.rate.toFixed(1), give: Math.ceil(b.hp / hitFor(a, b)), take: Math.ceil(a.hp / hitFor(b, a)), combo: Math.round((c.abl.q + c.abl.e + c.abl.r) * a.abl * (1 - b.ward)), foeCombo: Math.round((f.abl.q + f.abl.e + f.abl.r) * b.abl * (1 - a.ward)),
    heal: Math.round(hitFor(a, b) * a.rate * a.steal * (1 - b.cut)), foeHeal: Math.round(hitFor(b, a) * b.rate * b.steal * (1 - a.cut)),
    siege: Math.round(T.towerHp / (a.dmg * a.rate * T.heroVsBuilding * a.siege + 3 * T.pawnDmg * a.wave * T.pawnVsBuilding)) };
}
// ---- match --------------------------------------------------------------
function rng(seed) { let a = seed >>> 0; return () => { a = a + 0x6D2B79F5 | 0; let t = Math.imul(a ^ a >>> 15, 1 | a); t = t + Math.imul(t ^ t >>> 7, 61 | t) ^ t; return ((t ^ t >>> 14) >>> 0) / 4294967296; }; }
function create(o = {}) {
  const S = { t: 0, phase: 'bell', bell: 0, nextBell: T.bellEvery, nextWave: 3, units: [], tele: [], shots: [], events: [], log: [], id: 1, tick: 0, rnd: rng(o.seed ?? Math.random() * 1e9),
    shrine: { wakes: [180, 300, 420], awake: false, side: -1, prog: 0, pick: null }, winner: -1, human: !!o.human, hands: o.hands || [{ react: .35, miss: .12 }, { react: .35, miss: .12 }],
    sides: [0, 1].map(s => ({ s, hero: (o.heroes || ['ram', 'reed'])[s], items: [], gold: T.startGold, spent: [], next: null, bluffed: false, plan: null, planT: -9, planName: 'Opening', planWhy: 'one piece in each lane', earned: 0, kills: 0, shrines: 0, towers: 0, plans: {} })) };
  for (const s of [0, 1]) {
    const d = s ? 1 : -1;
    add(S, s, 'core', d * CX, 0, { hp: T.coreHp, r: 2.2, dmg: T.coreDmg, rate: 1 / 1.2, range: 8 });
    for (const l of [-1, 1]) add(S, s, 'tower', d * TX, l * LZ, { hp: T.towerHp, r: 1.3, dmg: T.towerDmg, rate: 1 / 1.2, range: TR, lane: l });
    const h = add(S, s, 'hero', d * 28, 0, { r: .75, cds: { q: 0, e: 0, r: 0 }, hero: S.sides[s].hero }); S.sides[s].unit = h; refit(S, s, true);
    S.sides[s].guards = [-1, 1].map((l, i) => add(S, s, 'guard', d * 28, l * 4, { hp: T.guardHp, r: .65, dmg: T.guardDmg, rate: 1, range: 3, spd: 5.5, n: i, order: s ? (l < 0 ? P.farN : P.farS) : (l < 0 ? P.homeN : P.homeS) }));
  }
  S.sides[1].next = chooseNext(S, 1);
  return S;
}
function add(S, side, kind, x, z, o) {
  const u = Object.assign({ id: S.id++, side, kind, x, z, px: x, pz: z, hp: 1, max: 0, r: .5, dmg: 0, rate: 1, range: 2, spd: 0, cd: S.rnd() * .3, wind: 0, windMax: 1, tgt: null, slow: 0, stun: 0, cutT: 0, dead: false, face: side ? Math.PI : 0, mx: 0, mz: 0, think: S.rnd() * .1, order: null, retreat: false, vx: 0, vz: 0, lastHit: -9, st: null, cds: null, hero: null, lane: 0, big: false, n: 0, leg: 0, focus: null, last: null, lastBy: null, kb: null, dash: null, cast: null, snap: null, follow: false, soft: false, back: 0, nextCast: 0, say: null, healed: 0, retreatWhy: '', cutT: 0 }, o);
  u.max = u.hp; S.units.push(u); return u;
}
function refit(S, s, full) { const side = S.sides[s], u = side.unit, st = statsOf(side.hero, side.items), add = st.hp - u.max; u.st = st; u.max = st.hp; u.hp = full ? st.hp : Math.min(st.hp, u.hp + (u.dead ? 0 : Math.max(0, add))); u.dmg = st.dmg; u.rate = st.rate; u.range = st.range; u.spd = st.spd * T.heroSpeed; }
const say = (S, u, txt, d = 2.2) => { if (u.say?.txt === txt && S.t - u.say.at < 5) return; u.say = { txt, at: S.t, end: S.t + d }; S.events.push({ e: 'say', u, txt }); };
const note = (S, side, k, txt, x) => S.log.push({ t: S.t, side, k, txt, ...x });

function damage(S, src, d, amt, how) {
  if (d.dead || S.phase !== 'play') return 0;
  if (d.kind === 'core' && !coreOpen(S, d.side)) { S.events.push({ e: 'block', d }); return 0; }
  const a = src.st, ds = d.st;
  let v = amt, blocked = 0;
  if (how === 'atk') {
    if (a && !isBuilding(d)) v += a.pct * d.max;
    if (ds) { const w = Math.max(v * .25, v - ds.block * (1 - (a ? a.pierce : 0))); blocked = v - w; v = w; }
    if (isBuilding(d)) v *= src.kind === 'pawn' ? (src.big ? 1.3 : T.pawnVsBuilding) * S.sides[src.side].unit.st.wave : T.heroVsBuilding * S.sides[src.side].unit.st.siege;
  } else { if (isBuilding(d)) return 0; if (ds) { const w = v * (1 - ds.ward); blocked = v - w; v = w; } }
  v = Math.min(v, d.hp); d.hp -= v; d.lastHit = S.t; d.lastBy = src;
  if (a && a.cut) d.cutT = 3;
  if (how === 'atk' && src.hero === 'ram' && isPiece(d)) d.slow = Math.max(d.slow, .45); // his hits stick
  if (a && a.steal && !isBuilding(d)) heal(S, src, v * a.steal * (d.kind === 'pawn' ? .6 : 1));
  S.events.push({ e: 'hit', src, d, v, how, blocked });
  if (d.hp <= .01) die(S, d, src);
  return v;
}
function heal(S, u, v) { if (u.dead) return; if (u.cutT > 0) v *= .1; v = Math.min(v, u.max - u.hp); if (v <= 0) return; u.hp += v; u.healed = (u.healed || 0) + v; if (u.healed > 25) { S.events.push({ e: 'heal', u, v: u.healed }); u.healed = 0; } }
const coreOpen = (S, s) => S.t >= 600 || (S.t >= 240 && S.units.some(u => u.kind === 'tower' && u.side === s && u.dead));
function whereIs(S, s) { const n = u => PLACES.reduce((b, p) => hyp(p.x - u.x, p.z - u.z) < hyp(b.x - u.x, b.z - u.z) ? p : b).id; return [S.sides[s].unit, ...S.sides[s].guards].map(u => u.dead ? 'down' : n(u)); }
function die(S, d, src) {
  d.dead = true; d.hp = 0; d.wind = 0; d.dash = null; d.cast = null; S.tele = S.tele.filter(t => !(t.own && t.src === d));
  S.events.push({ e: 'die', d, src });
  const w = 1 - d.side, side = S.sides[w];
  if (d.kind === 'hero') { d.back = T.respawn + T.respawnBell * S.bell; side.gold += T.killGold; side.earned += T.killGold; side.kills++; note(S, w, 'kill', (w ? 'Rival' : 'You') + ' defeated ' + (w ? 'your hero' : 'the rival'), { x: d.x, z: d.z, odds: odds(S), by: src.kind }); }
  else if (d.kind === 'guard') { d.back = 12; d.retreat = false; }
  else if (d.kind === 'tower') { side.gold += T.towerGold; side.earned += T.towerGold; side.towers++; note(S, w, 'tower', (w ? 'Your ' : "Rival's ") + (d.lane < 0 ? 'north' : 'south') + ' tower fell', { lane: d.lane, where: whereIs(S, d.side) }); }
  else if (d.kind === 'core') end(S, w, 'core');
}
function end(S, w, how) { if (S.phase === 'over') return; S.phase = 'over'; S.winner = w; S.how = how; note(S, w, 'end', how === 'core' ? (w ? 'Your core fell' : "Rival's core fell") : 'Time: healthier core wins'); S.events.push({ e: 'over' }); }
const odds = S => duel(S.sides[0].hero, S.sides[0].items, S.sides[1].hero, S.sides[1].items);

// ---- abilities ----------------------------------------------------------
function cast(S, u, k, ax, az) {
  if (u.dead || u.stun > 0 || u.cast || u.dash || u.cds[k] > 0 || S.phase !== 'play') return false;
  const reach = { ram: { q: 7, e: 4, r: 6 }, reed: { q: 12, e: 12, r: 12 } }[u.hero][k];
  let best = 1.5; for (const o of S.units) if (!o.dead && o.side !== u.side && !isBuilding(o)) { const d = hyp(o.x - ax, o.z - az) - (isPiece(o) ? .6 : 0); if (d < best && dist(u, o) < reach + 2) { best = d; u.snap = o; ax = o.x; az = o.z; } }
  let dx = ax - u.x, dz = az - u.z, l = hyp(dx, dz) || 1; dx /= l; dz /= l;
  const h = HEROES[u.hero], dmg = h.abl[k] * u.st.abl, tele = o => { const t = Object.assign({ src: u, side: u.side, x: u.x, z: u.z, dx, dz, t: 0, dmg, k }, o); S.tele.push(t); return t; };
  u.cds[k] = h.cds[k] * T.abilityCd; u.wind = 0; u.face = Math.atan2(-dz, dx);
  if (u.hero === 'ram') {
    if (k === 'q') { u.cast = { k, t: .12, max: .12, go: () => { u.dash = { dx, dz, left: 7, spd: 27, dmg, hit: new Set(), charge: true }; S.events.push({ e: 'dash', u }); } }; tele({ shape: 'line', len: 7.5, w: 1.8, dur: .12, own: true, show: true }); }
    if (k === 'e') { u.cast = { k, t: .28, max: .28 }; tele({ shape: 'circle', r: 4, dur: .28, own: true, follow: true, slow: 1.5 }); }
    if (k === 'r') { u.cast = { k, t: .6, max: .6, root: true }; tele({ shape: 'cone', r: 6, ang: .75, dur: .6, own: true, stun: .8, big: true }); }
  } else {
    if (k === 'q') { u.cast = { k, t: .25, max: .25 }; tele({ shape: 'line', len: 12, w: 1.5, dur: .25, own: true, follow: true }); }
    if (k === 'e') { tele({ shape: 'circle', r: 3, dur: .3 }); u.dash = { dx, dz, left: 6, spd: 20, hop: true }; S.events.push({ e: 'dash', u }); }
    if (k === 'r') { const d = Math.min(l, 12); u.cast = { k, t: .15, max: .15 }; tele({ shape: 'circle', r: 5, x: u.x + dx * d, z: u.z + dz * d, dur: .8, big: true }); }
  }
  S.events.push({ e: 'cast', u, k });
  return true;
}
function inTele(t, o, m = 0) {
  const dx = o.x - t.x, dz = o.z - t.z, d = hyp(dx, dz), r = o.r * .6 + m;
  if (t.shape === 'circle') return d < t.r + r;
  const f = dx * t.dx + dz * t.dz, s = Math.abs(dx * t.dz - dz * t.dx);
  if (t.shape === 'line') return f > -r && f < t.len + r && s < t.w / 2 + r;
  return d < t.r + r && (d < 1 || Math.acos(Math.max(-1, Math.min(1, f / d))) < t.ang + r / Math.max(d, 1));
}
function teleTick(S, dt) {
  for (const t of S.tele) {
    if (t.follow) { t.x = t.src.x; t.z = t.src.z; } t.t += dt;
    if (t.t >= t.dur && !t.done) { t.done = true; if (t.show) continue; let n = 0;
      S.events.push({ e: 'burst', t });
      for (const o of S.units) if (!o.dead && o.side !== t.side && !isBuilding(o) && inTele(t, o)) { n++; damage(S, t.src, o, t.dmg, 'abl'); if (t.slow) o.slow = Math.max(o.slow, t.slow); if (t.stun) { o.stun = t.stun; o.wind = 0; o.cast = null; S.tele.forEach(q => { if (q.own && q.src === o) q.done = true; }); } }
      if (isPiece(t.src)) S.events.push({ e: 'land', t, n });
    }
  }
  S.tele = S.tele.filter(t => !t.done);
}
// ---- moving and hitting -------------------------------------------------
function stepUnit(S, u, dt) {
  u.px = u.x; u.pz = u.z;
  if (u.slow > 0) u.slow -= dt; if (u.cutT > 0) u.cutT -= dt; if (u.stun > 0) { u.stun -= dt; if (u.kb) knock(u, dt); return; }
  if (u.cds) for (const k in u.cds) if (u.cds[k] > 0) u.cds[k] -= dt;
  if (u.kb) knock(u, dt);
  if (u.cast) { u.cast.t -= dt; if (u.cast.t <= 0) { const g = u.cast.go; u.cast = null; if (g) g(); } }
  if (u.dash) {
    const d = u.dash, s = Math.min(d.left, d.spd * dt); u.x += d.dx * s; u.z += d.dz * s; d.left -= s; const wall = collide(u);
    if (d.charge) for (const o of S.units) if (!o.dead && o.side !== u.side && !isBuilding(o) && !d.hit.has(o) && dist(u, o) < 1.1 + o.r) { d.hit.add(o); damage(S, u, o, d.dmg, 'abl'); S.events.push({ e: 'land', t: { src: u, k: 'q', x: o.x, z: o.z }, n: 1 }); if (isPiece(o)) { o.kb = { dx: d.dx, dz: d.dz, left: 3 }; o.wind = 0; d.left = 0; } }
    if (d.left <= 0 || (wall && d.charge && d.left < 5.5)) u.dash = null; return;
  }
  // hit
  if (u.dmg) {
    u.cd -= dt;
    if (u.wind > 0) {
      u.wind -= dt; const t = u.tgt;
      if (!t || t.dead) { u.wind = 0; u.cd = Math.min(u.cd, .1); }
      else if (u.wind <= 0) { u.wind = 0;
        if (dist(u, t) < u.range + u.r + t.r + 1.2) { if (u.range > 5) S.shots.push({ src: u, t, x: u.x, z: u.z, spd: isBuilding(u) ? 22 : 30, big: isBuilding(u) }); else damage(S, u, t, u.dmg, 'atk'); S.events.push({ e: 'swing', u }); } else u.cd = .1; }
    } else if (u.cd <= 0 && !u.cast) {
      const t = pick(S, u); u.tgt = t;
      if (t) { u.wind = u.windMax = Math.min(isBuilding(u) ? .35 : .24, .3 / u.rate); u.cd = 1 / u.rate; u.face = Math.atan2(-(t.z - u.z), t.x - u.x); if (isBuilding(u)) S.events.push({ e: 'aim', u, t }); }
    }
  }
  if (!u.spd) return;
  let l = hyp(u.mx, u.mz), v = l > .01 ? u.spd * (isPiece(u) ? S.sides[u.side].unit.st.haste : 1) * (u.slow > 0 ? .7 : 1) * (u.retreat && u.kind === 'guard' ? 1.25 : 1) * (u.wind > 0 && isPiece(u) ? .75 : 1) * (u.cast ? (u.cast.root ? 0 : .5) : 1) : 0;
  const tx = l > .01 ? u.mx / l * v : 0, tz = l > .01 ? u.mz / l * v : 0, k = Math.min(1, dt * 22); u.vx += (tx - u.vx) * k; u.vz += (tz - u.vz) * k;
  u.x += u.vx * dt; u.z += u.vz * dt;
  if (l > .01 && !(u.wind > 0) && !u.cast) u.face = Math.atan2(-u.mz, u.mx);
  collide(u);
}
function knock(u, dt) { const s = Math.min(u.kb.left, 14 * dt); u.x += u.kb.dx * s; u.z += u.kb.dz * s; u.kb.left -= s; if (u.kb.left <= 0) u.kb = null; collide(u); }
function pick(S, u) {
  const inR = o => !o.dead && o.side !== u.side && dist(u, o) < u.range + u.r + o.r && !(o.kind === 'core' && !coreOpen(S, o.side));
  if (u.focus && inR(u.focus)) return u.focus;
  let b = null, bd = 1e9;
  for (const o of S.units) if (inR(o)) { let d = dist(u, o); if (isBuilding(u) || u.kind === 'pawn') { if (o.kind !== 'pawn') d += 50; } if (isBuilding(o)) d += 100; if (d < bd) { bd = d; b = o; } }
  return b;
}
function separate(S) {
  const a = S.live;
  for (let i = 0; i < a.length; i++) for (let j = i + 1; j < a.length; j++) {
    const p = a[i], q = a[j]; if (!p.spd && !q.spd) continue; const m = p.r + q.r, dx = q.x - p.x, dz = q.z - p.z; if (dx > m || dx < -m || dz > m || dz < -m) continue; const d = hyp(dx, dz); if (d >= m || p.dash || q.dash) continue;
    const o = (m - d) * (p.spd && q.spd ? .35 : 1), nx = d > .01 ? dx / d : .1, nz = d > .01 ? dz / d : (i % 2 ? 1 : -1);
    const wp = !p.spd ? 0 : !q.spd ? 1 : isPiece(p) && !isPiece(q) ? .25 : isPiece(q) && !isPiece(p) ? .75 : .5;
    p.x -= nx * o * wp; p.z -= nz * o * wp; q.x += nx * o * (1 - wp); q.z += nz * o * (1 - wp);
  }
}
function go(u, x, z, stop = .4) { const d = hyp(x - u.x, z - u.z); if (d < stop) { u.mx = u.mz = 0; return true; } const r = route(u.x, u.z, x, z); u.mx = r[0] - u.x; u.mz = r[1] - u.z; return false; }
function pawnThink(S, u) {
  let b = null, bd = 6.5; for (const o of S.live) if (o.side !== u.side && !(o.kind === 'core' && !coreOpen(S, o.side))) { const d = dist(u, o) - o.r + (o.kind === 'pawn' ? 0 : isBuilding(o) ? 1 : 2); if (d < bd) { bd = d; b = o; } }
  if (b) { if (dist(u, b) < u.range + u.r + b.r - .2) u.mx = u.mz = 0; else go(u, b.x, b.z, .1); return; }
  const d = u.side ? -1 : 1, x = u.x * d, off = ((u.id % 3) - 1) * 1.1 + .5;
  if (u.leg === 0 && x > -27.5) u.leg = 1; if (u.leg === 1 && x > 27) u.leg = 2;
  if (u.leg === 0) go(u, -27 * d, u.lane * LZ + off, .1); else if (u.leg === 1) go(u, 28 * d, u.lane * LZ + off, .1); else go(u, CX * d, 0, 2);
}
// ---- strength: how much a group is worth ---------------------------------
function power(S, u) {
  if (u.dead) return 0; const f = Math.sqrt(Math.max(0, u.hp / u.max));
  if (u.kind === 'hero') { const o = odds(S); return (1.25 + .28 * S.sides[u.side].items.length) * (.65 + .7 * (u.side ? 1 - o : o)) * f * (.85 + (u.cds.r <= 0 ? .2 : 0)); }
  if (u.kind === 'guard') return .85 * f; if (u.kind === 'pawn') return (u.big ? .8 : .13) * f; return 0;
}
function near(S, x, z, r, side) { let p = 0, n = 0, w = 0; for (const o of S.live) if (o.side === side && !isBuilding(o) && hyp(o.x - x, o.z - z) < r) { p += power(S, o); if (isPiece(o)) n++; else w++; } return { p, n, w }; }
// ---- piece brain: how to fight at a place, never which place ------------
function brain(S, u) {
  const hands = S.hands[u.side], me = u.side, foeS = 1 - me, d = me ? 1 : -1, hero = u.kind === 'hero';
  u.focus = null;
  // step out of a warned attack
  for (const t of S.tele) if (t.side !== me && t.t > hands.react && !t.show && inTele(t, u, .5)) {
    let ex = u.x - t.x, ez = u.z - t.z; if (t.shape === 'line') { const s = ex * t.dz - ez * t.dx; ex = t.dz * (s < 0 ? -1 : 1); ez = -t.dx * (s < 0 ? -1 : 1); }
    if (hyp(ex, ez) < .1) ex = d; u.mx = ex; u.mz = ez; if (hero && u.hero === 'reed' && t.big && u.cds.e <= 0) cast(S, u, 'e', u.x + ex * 9, u.z + ez * 9); return; }
  const A = near(S, u.x, u.z, 10, me), E = near(S, u.x, u.z, 10, foeS), hp = u.hp / u.max, foe = S.sides[foeS].unit;
  const home = { x: d * (CX - 3.5), z: 0 };
  const chasing = !foe.dead && dist(foe, u) < 9;
  // stay or leave
  const low = hero ? .3 : .35, canFinish = hero && chasing && foe.hp / foe.max < hp * .75 && A.p > E.p * .9;
  if (!u.retreat) {
    if (hp < low && !canFinish && (hero || E.n > A.n || hp < .22)) { u.retreat = true; u.retreatWhy = E.n > 1 ? (E.n > 2 ? 'Three on me' : 'Two on me') : 'Too hurt, healing'; }
    else if (!hero && hp < (S.sides[me].unit.dead || dist(S.sides[me].unit, u) > 10 ? .65 : .45) && chasing && !(foe.hp < foe.max * .3)) { u.retreat = true; u.retreatWhy = E.n > 1 ? 'Two on me' : 'Their hero is on me'; }
    else if (!hero && hp < .45 && E.p > A.p) { u.retreat = true; u.retreatWhy = 'Too many here'; }
    else if (E.n > A.n && E.p > A.p * (hero ? 1.9 : 1.4) && hp < (hero ? .7 : .85)) { u.retreat = true; u.soft = true; u.retreatWhy = E.n > 2 ? 'Three on me' : 'Two on me'; }
    if (u.retreat) say(S, u, u.retreatWhy, 3);
  } else if (hp > .88 || (u.soft && hp > .4 && E.p < A.p * 1.2 && E.n <= A.n)) { u.retreat = false; u.soft = false; if (!hero) say(S, u, 'Going back in'); }
  if (u.retreat) {
    if (hero && chasing) { const k = u.hero === 'reed' ? 'e' : 'q'; if (dist(foe, u) < 6 && u.cds[k] <= 0) { const r = route(u.x, u.z, home.x, home.z); cast(S, u, k, u.x + (r[0] - u.x) * 5, u.z + (r[1] - u.z) * 5); } else if (dist(foe, u) < 3.8 && u.hero === 'ram') cast(S, u, 'e', u.x, u.z); }
    go(u, home.x, home.z, 1); return;
  }
  // where the order points right now
  let a = anchor(S, u);
  const lord = u.follow && S.sides[me].unit, leash = u.follow ? 8 : 11;
  // choose someone to hit
  let b = null, bs = -1e9;
  for (const o of S.live) if (o.side !== me && !(o.kind === 'core' && !coreOpen(S, o.side))) {
    const ds = dist(u, o); if (ds > 13 || hyp(o.x - a.x, o.z - a.z) > leash + (o.kind === 'hero' && o.hp < o.max * .35 ? 4 : 0)) continue;
    let s = -ds * .55; if (o.kind === 'hero') s += 4 + (1 - o.hp / o.max) * 5; else if (o.kind === 'guard') s += 2.5 + (1 - o.hp / o.max) * 4; else if (o.kind === 'pawn') s += 1.5 + (1 - o.hp / o.max) * 2 + (a.push ? 1.2 : 0); else s += a.push ? 2 : -3;
    if (o === u.last) s += 1; if (s > bs) { bs = s; b = o; } }
  u.last = b;
  const tw = S.live.find(o => isBuilding(o) && o.side !== me && hyp(o.x - u.x, o.z - u.z) < TR + 5);
  const tank = tw && (tw.kind === 'core' && A.n >= 2 && hp > .45 && E.n <= A.n || S.live.some(o => o.kind === 'pawn' && o.side === me && dist(o, tw) < TR + .5));
  const under = (x, z) => tw && !tank && hyp(x - tw.x, z - tw.z) < TR + 1.8;
  const bold = A.p > E.p * (S.sides[me].brave || .82);
  if (!b) { let x = a.x, z = a.z; if (under(x, z)) { const v = hyp(u.x - tw.x, u.z - tw.z) || 1; if (v < TR + 2) { u.mx = u.x - tw.x + d * 3; u.mz = 0; return; } x = tw.x + d * (TR + 2.4); z = tw.z; } go(u, x, z, .8); return; }
  u.focus = b; const ds = dist(u, b), kill = isPiece(b) && b.hp < u.dmg * 2.2;
  if (hero) useAbilities(S, u, b, A, E, bold);
  if (u.dash) return;
  let want = u.range + b.r + u.r - .5;
  if (under(u.x, u.z) && !kill) { const v = hyp(u.x - tw.x, u.z - tw.z) || 1; u.mx = (u.x - tw.x) / v + d; u.mz = (u.z - tw.z) / v * .3; return; }
  if (!bold && isPiece(b) && E.n >= A.n && !kill) { // outmatched: give ground toward help but keep hitting
    const back = u.range > 5 ? 7.5 : 6; if (ds < back) { const r = route(u.x, u.z, d * TX, u.z < -6 ? -LZ : u.z > 6 ? LZ : 0); go(u, d * (Math.abs(u.x) > 20 && u.x * d > 0 ? 30 : TX + 1), Math.abs(u.x) > 20 && u.x * d > 0 ? 0 : (u.z < -6 ? -LZ : u.z > 6 ? LZ : 0), .5); return; } if (!a.hold) { u.mx = u.mz = 0; return; } }
  if (u.range > 5 && isPiece(b)) { // archer keeps its distance
    const close = foe && !foe.dead && foe.range < 5 && dist(foe, u) < 4.6 ? foe : ds < 4 && b.range < 5 ? b : null;
    if (close) { u.mx = (u.x - close.x) + d * 1.5; u.mz = (u.z - close.z); const px = u.x + u.mx / 3, pz = u.z + u.mz / 3; if (under(px, pz)) { u.mx = d; u.mz = 0; } return; } }
  if (under(b.x, b.z) && !kill && hyp(b.x - tw.x, b.z - tw.z) < TR + 1 - (want - 1)) { if (ds > want) { u.mx = u.mz = 0; } return; }
  if (ds > want) go(u, b.x, b.z, .2); else { u.mx = u.mz = 0; if (S.shrine.awake && u.order === P.shrine && hyp(u.x, u.z) > 4) go(u, 0, 0, 3.5); }
}
function anchor(S, u) {
  const me = u.side, d = me ? 1 : -1; if (u.follow) { const h = S.sides[me].unit; if (!h.dead) return { x: h.x + d * 1.6, z: h.z + (u.n ? 2 : -2) }; u = { ...u, order: u.n ? (me ? P.farS : P.homeS) : (me ? P.farN : P.homeN) }; }
  const i = u.order ?? (me ? P.farN : P.homeN), p = PLACES[i], own = me ? i >= 6 : i <= 2, enemy = me ? i <= 2 : i >= 6;
  const sp = u.kind === 'hero' ? 0 : u.n ? 1.4 : -1.4;
  if (own) return i === 0 || i === 8 ? { x: d * (CX - 4.5), z: sp * 2, hold: true } : S.units.find(o => o.kind === 'tower' && o.x === p.x && o.z === p.z).dead ? { x: d * 25.5, z: Math.sign(p.z) * 16.5, hold: true } : { x: p.x - d * 3, z: p.z + sp, hold: true };
  if (!enemy) return { x: p.x + d * .8, z: p.z + sp };
  if (i === 0 || i === 8) return { x: -d * (CX - 3), z: sp * 1.5, push: true };
  const tw = S.units.find(o => o.kind === 'tower' && o.x === p.x && o.z === p.z);
  if (tw.dead) return { x: -d * (CX - 3), z: Math.sign(p.z) * 2 + sp, push: true };
  let f = null; for (const o of S.live) if (o.kind === 'pawn' && o.side === me && o.lane === Math.sign(p.z) && (!f || o.x * -d > f.x * -d)) f = o; // walk just behind the wave
  let fx = f && f.x * -d > -14 ? f.x * -d - .8 : -3; fx = Math.min(fx, TX - 2); if (f && dist(f, tw) < TR) fx = TX - 3;
  return { x: fx * -d, z: p.z + sp, push: true };
}
function useAbilities(S, u, b, A, E, bold) {
  const h = S.hands[u.side]; if (u.cast || S.t < (u.nextCast || 0)) return; const ds = dist(u, b), pc = isPiece(b);
  const lead = b.vx ? .22 : 0, e = (S.rnd() - .5) * 2 * (S.rnd() < h.miss ? 4.5 : .7), ax = b.x + b.vx * lead + e, az = b.z + b.vz * lead - e; let did = false;
  let around = 0, ah = 0; for (const o of S.live) if (o.side !== u.side && !isBuilding(o) && dist(o, u) < 4) { around++; if (isPiece(o)) ah++; }
  if (u.hero === 'ram') {
    if (u.cds.r <= 0 && pc && ds < 5 && (b.kind === 'hero' || E.n > 1) && bold) did = cast(S, u, 'r', ax, az);
    else if (u.cds.e <= 0 && (ah || around >= 3)) did = cast(S, u, 'e', u.x, u.z);
    else if (u.cds.q <= 0 && pc && bold && ds > 3 && ds < 7) did = cast(S, u, 'q', ax, az);
  } else {
    if (u.cds.r <= 0 && pc && ds < 12 && (b.kind === 'hero' || E.n > 1)) did = cast(S, u, 'r', b.x + b.vx * .6 + e, b.z + b.vz * .6 - e);
    else if (u.cds.q <= 0 && ds < 11 && (pc || around > 0 || E.w >= 3)) did = cast(S, u, 'q', ax, az);
    else if (u.cds.e <= 0 && pc && ds < 3.2 && b.range < 5) did = cast(S, u, 'e', u.x * 2 - b.x, u.z * 2 - b.z);
  }
  if (did) u.nextCast = S.t + h.react * .8 + S.rnd() * .2;
}
// ---- commander: scores whole plans (who goes where), keeps the best -------
function options(S, s) {
  const up = i => { const p = PLACES[i]; return !S.units.find(o => o.kind === 'tower' && o.x === p.x && o.z === p.z).dead; }, me = i => s ? mirror(i) : i, o = [];
  for (const [i, l] of [[P.homeN, 'N'], [P.homeS, 'S']]) if (up(me(i))) o.push({ i: me(i), k: 'defend', l });
  if (coreOpen(S, s) || o.length < 2) o.push({ i: me(P.homeCore), k: 'guardCore' });
  const wake = S.shrine.wakes[0]; if (S.shrine.awake || (wake && wake - S.t < 9)) o.push({ i: P.shrine, k: 'shrine' });
  for (const [i, l] of [[P.farN, 'N'], [P.farS, 'S']]) if (up(me(i))) o.push({ i: me(i), k: 'push', l });
  if (coreOpen(S, 1 - s)) o.push({ i: me(P.farCore), k: 'core' });
  return o;
}
function command(S, s) {
  const side = S.sides[s], d = s ? 1 : -1, foe = 1 - s, team = [side.unit, ...side.guards].filter(u => !u.dead && !u.retreat), opts = options(S, s); if (!team.length) return;
  const core = S.units.find(o => o.kind === 'core' && o.side === s), fcore = S.units.find(o => o.kind === 'core' && o.side === foe), late = S.t > 540, raid = 1 + .12 * side.items.filter(i => ITEMS[i].kind === 'map').length; // a map build looks for empty lanes
  for (const o of opts) {
    const p = PLACES[o.i]; o.p = p; o.E = 0; o.W = 0; o.n = 0;
    for (const q of S.live) if (!isBuilding(q)) { const ds = hyp(q.x - p.x, q.z - p.z); if (q.side === foe) { if (q.retreat) continue; const inf = power(S, q) * Math.exp(-Math.max(0, ds - 7) / 6); o.E += inf; if (isPiece(q) && ds < 13) o.n++; } else if (!isPiece(q) && ds < 16) o.W += power(S, q); }
    const b = S.units.find(q => isBuilding(q) && q.x === p.x && q.z === p.z); o.b = b; const h = b ? b.hp / b.max : 1;
    o.val = o.k === 'defend' ? .75 * (1.5 - .5 * h) : o.k === 'guardCore' ? 1.6 * (1.7 - h) : o.k === 'shrine' ? .85 : o.k === 'push' ? raid * .62 * (1.7 - h * .8) : raid * 1.25 * (1.8 - h) * (late ? 1.2 : 1);
    if (o.k === 'defend' || o.k === 'guardCore') o.T = b && S.t - b.lastHit < 3 ? 1 : Math.min(1, o.E / 1.1);
    o.tr = team.map(u => route(u.x, u.z, p.x, p.z)[2] / u.spd);
  }
  const pw = team.map(u => power(S, u)); let best = null, bs = -1e9, n = opts.length, tot = team.length === 3 ? n * n * n : team.length === 2 ? n * n : n;
  for (let c = 0; c < tot; c++) {
    const as = [c % n, (c / n | 0) % n, c / n / n | 0].slice(0, team.length);
    let sc = 0; const keep = side.plan && team.every((u, j) => side.plan.get(u) === opts[as[j]].i); if (keep) sc += .16;
    for (let i = 0; i < n; i++) {
      const o = opts[i]; let M = o.W, cnt = 0; for (let j = 0; j < as.length; j++) if (as[j] === i) { M += pw[j] * Math.exp(-o.tr[j] / 14); cnt++; sc -= o.tr[j] * .012; }
      const own = o.k === 'defend' || o.k === 'guardCore', m = own ? M + .5 : M, win = m * m / (m * m + o.E * o.E + .02);
      if (own) sc -= o.val * o.T * (1 - win) * (cnt ? 1 : 1.12 / T.tradeBias);
      else if (cnt) sc += o.val * win * (o.k === 'shrine' ? 1 : (.45 + .55 * Math.min(1, o.W / .35)) * (.55 + .2 * cnt)) * (o.k === 'push' ? T.tradeBias : 1);
      if (cnt) sc -= (1 - win) * .22 * cnt * Math.min(1, o.E);
    }
    sc += S.rnd() * .02; if (sc > bs) { bs = sc; best = as; }
  }
  const same = side.plan && team.every((u, j) => side.plan.get(u) === opts[best[j]].i); if (same) { side.planNote = null; } else if (S.t - side.planT < 4) return;
  if (!same) { side.plan = new Map(team.map((u, j) => [u, opts[best[j]].i])); side.planT = S.t; }
  team.forEach((u, j) => { u.order = opts[best[j]].i; u.follow = false; });
  name(S, s, opts, best, same);
}
function name(S, s, opts, as, same) { // put the plan in words
  const side = S.sides[s], who = s ? 'you' : 'the rival', cnt = opts.map((o, i) => as.filter(a => a === i).length), P1 = o => o.k === 'shrine' ? 'the shrine' : o.k === 'core' ? (s ? 'your core' : 'their core') : o.k === 'guardCore' ? 'its core' : (o.k === 'push' ? (s ? 'your ' : 'their ') : 'its ') + (o.l === 'N' ? 'north' : 'south') + ' tower';
  const lost = opts.find((o, i) => (o.k === 'defend') && o.T > .55 && o.E > .9 && !cnt[i]), grp = cnt.findIndex(c => c >= 3), two = cnt.findIndex(c => c === 2), hero = side.unit.retreat || side.unit.dead ? null : opts[as[0]];
  const att = opts.findIndex((o, i) => cnt[i] && (o.k === 'push' || o.k === 'core')), def = opts.findIndex((o, i) => cnt[i] && (o.k === 'defend' || o.k === 'guardCore') && o.T > .4);
  const left = o => o.n === 0 ? (s ? 'you left it empty' : 'it is empty') : o.n === 1 ? 'only one piece there' : o.n + ' pieces there';
  let nm, why;
  if (side.unit.retreat && !side.unit.dead) { nm = 'Retreat'; why = 'hero at ' + Math.round(side.unit.hp / side.unit.max * 100) + '% health, guards hold'; }
  else if (lost && att >= 0) { nm = 'Trade'; why = 'gives up ' + P1(lost) + ' to take ' + P1(opts[att]) + ', ' + left(opts[att]); }
  else if (grp >= 0 && opts[grp].k !== 'defend') { nm = 'Group'; why = 'all three on ' + P1(opts[grp]) + ', ' + left(opts[grp]); }
  else if (def >= 0 && (cnt[def] > 1 || hero === opts[def])) { nm = 'Defend'; why = 'saves ' + P1(opts[def]) + ' from ' + (opts[def].n ? opts[def].n + (opts[def].n > 1 ? ' pieces' : ' piece') : 'your pawns'); }
  else if (hero && hero.k === 'shrine') { nm = 'Shrine'; why = (S.shrine.awake ? 'it is awake' : 'it wakes soon') + ', ' + (hero.n ? 'expects a fight' : 'nobody is there'); }
  else if (att < 0) { nm = 'Hold'; why = 'waits at its towers for your move'; }
  else if (two >= 0 && opts[two].k !== 'defend') { nm = 'Overload'; why = 'two on ' + P1(opts[two]) + ', ' + left(opts[two]); }
  else { nm = 'Split'; why = !hero ? 'hero at base' : hero.k === 'defend' || hero.k === 'guardCore' ? 'hero guards ' + P1(hero) + ', the others spread out' : 'hero to ' + P1(hero) + ', ' + left(hero); }
  if (!same || nm !== side.planName) { if (nm !== side.planName || !same) { side.plans[nm] = (side.plans[nm] || 0) + 1; S.events.push({ e: 'plan', s, nm, why }); } }
  side.planName = nm; side.planWhy = why; side.planAt = opts.filter((o, i) => cnt[i]).map(o => o.i);
}
// ---- buyer --------------------------------------------------------------
const price = (side, item, swap) => T.itemCost - (swap ? T.itemCost / 2 : 0);
function choices(side, gold = side.gold) { // every legal purchase
  const o = [{ item: null, items: side.items }]; for (const k of KEYS) if (!side.items.includes(k)) { if (side.items.length < 3) { if (gold >= T.itemCost) o.push({ item: k, items: [...side.items, k] }); } else if (gold >= T.itemCost / 2) side.items.forEach(x => o.push({ item: k, swap: x, items: side.items.map(y => y === x ? k : y) })); }
  return o;
}
function mapWorth(S, s, items, foeItems) { // what a build is worth away from the duel
  const o = duel(S.sides[s].hero, items, S.sides[1 - s].hero, foeItems), hurt = S.units.filter(u => u.kind === 'tower' && u.side !== s && (u.dead || u.hp < u.max * .6)).length;
  let v = 0; if (items.includes('horn')) v += .13 + .03 * hurt; if (items.includes('maul')) v += .11 + .04 * hurt; if (items.includes('horn') && items.includes('maul')) v += .02; if (items.includes('ember')) v += .02; if (items.includes('plate')) v += .02;
  if (o < .3) v *= 1.35; return v * T.mapTaste; // losing the duel anyway: go for the map
}
const worth = (S, s, items, foeItems) => duel(S.sides[s].hero, items, S.sides[1 - s].hero, foeItems) + mapWorth(S, s, items, foeItems);
function bestBuy(S, s, foeItems, gold, noise = 0) { let b = null, bv = -1e9; for (const c of choices(S.sides[s], gold)) { const v = worth(S, s, c.items, foeItems) + (c.item ? S.rnd() * noise : c.items.length < 3 ? -.5 : 0) - (c.swap ? .03 : 0); if (v > bv) { bv = v; b = c; } } return b; }
const BEATS = { // why an item answers another, in words the rival can say
  plate: { grip: 'many small hits get blocked', blade: 'it takes the edge off each hit', salt: 'it blocks those hits' }, cloak: { ember: 'your abilities do half' }, salt: { cup: 'your healing stops' },
  pike: { plate: 'it goes through blocking', cup: 'it eats big health', cloak: 'it eats big health' }, blade: { plate: 'big hits beat blocking', cloak: 'cloaks do not stop attacks' }, grip: { cloak: 'cloaks do not stop attacks', cup: 'it out-hits your healing' },
  ember: { plate: 'abilities ignore blocking', cup: 'it bursts you before you heal' }, cup: { cloak: 'it wins long fights', plate: 'it wins long fights' } };
function chooseNext(S, s) {
  const side = S.sides[s], foe = S.sides[1 - s], b = bestBuy(S, s, foe.items, 999, side.items.length ? .06 : .5); if (!b.item) return { item: null, why: 'happy with this build, saves its gold' };
  const it = ITEMS[b.item]; let why = '';
  if (it.kind === 'map') { const o = duel(side.hero, side.items, foe.hero, foe.items); why = o < .42 ? 'your build wins the fight, so it plays the map' : foe.items.length ? 'it can fight you already, now it wants towers' : 'opens for the lanes'; }
  else { let cause = null, cv = .01; const base = duel(side.hero, b.items, foe.hero, foe.items) - duel(side.hero, b.items.filter(x => x !== b.item), foe.hero, foe.items);
    for (const x of foe.items) if (BEATS[b.item]?.[x]) { const f = foe.items.filter(y => y !== x), g = base - (duel(side.hero, b.items, foe.hero, f) - duel(side.hero, b.items.filter(y => y !== b.item), foe.hero, f)); if (g > cv) { cv = g; cause = x; } }
    if (cause && !BEATS[b.item]?.[cause]) cause = null; const o0 = duel(side.hero, side.items, foe.hero, foe.items), o1 = duel(side.hero, b.items, foe.hero, foe.items);
    why = cause ? 'because you own ' + ITEMS[cause].name + ': ' + BEATS[b.item][cause] : !foe.items.length ? (it.kind === 'plan' ? 'opens with its own plan' : 'expects your ' + HEROES[foe.hero].name + (b.item === 'cloak' ? "'s abilities" : "'s attacks")) : foe.items.some(x => ITEMS[x].kind === 'map') ? 'you bought for the map, so it buys to win fights' : 'lifts its odds in a straight fight from ' + Math.round(o0 * 100) + '% to ' + Math.round(o1 * 100) + '%'; }
  if (b.swap) why += ', drops ' + ITEMS[b.swap].name;
  return { item: b.item, swap: b.swap, why };
}
const canBuy = (side, c) => c && c.item && !side.items.includes(c.item) && (side.items.length < 3 ? side.gold >= T.itemCost : c.swap && side.items.includes(c.swap) && side.gold >= T.itemCost / 2);
function buy(S, s, c) { const side = S.sides[s]; if (!canBuy(side, c)) return false; const before = odds(S); const sw = side.items.length >= 3 ? c.swap : null; side.gold -= price(side, c.item, sw); side.items = sw ? side.items.map(x => x === sw ? c.item : x) : [...side.items, c.item]; refit(S, s, S.t === 0); side.spent.push({ t: S.t, item: c.item, swap: sw }); note(S, s, 'buy', (s ? 'Rival bought ' : 'You bought ') + ITEMS[c.item].name + (sw ? ' for ' + ITEMS[sw].name : ''), { item: c.item, before, after: odds(S) }); return true; }
const shownBuy = S => canBuy(S.sides[1], S.sides[1].next) ? S.sides[1].next : null; // what the rival's page promises at this bell
function rivalItemsAfter(S) { const r = S.sides[1], n = shownBuy(S); return !n ? r.items : r.items.length < 3 ? [...r.items, n.item] : r.items.map(x => x === n.swap ? n.item : x); }
function closeBell(S) { // player has bought. The rival now buys what it showed, or bluffs once a match
  const r = S.sides[1], you = S.sides[0]; let real = shownBuy(S), res = { shown: real, real, bluff: false };
  if (real && S.bell > 0 && !r.bluffed && you.spent.at(-1)?.t === S.t && S.rnd() < T.bluffChance) {
    const now = worth(S, 1, rivalItemsAfter(S), you.items), alt = bestBuy(S, 1, you.items, r.gold); if (alt.item && alt.item !== real.item && worth(S, 1, alt.items, you.items) > now + .1) { real = alt; r.bluffed = true; res = { shown: r.next, real, bluff: true }; note(S, 1, 'bluff', 'Rival bluffed: showed ' + ITEMS[r.next.item].name + ', bought ' + ITEMS[alt.item].name); } }
  if (real) buy(S, 1, real);
  r.next = chooseNext(S, 1); S.phase = 'play'; S.events.push({ e: 'bought', res }); return res;
}
// ---- clock --------------------------------------------------------------
function step(S, dt) {
  if (S.phase !== 'play') return; S.t += dt; S.tick++;
  if (S.t >= S.nextBell && S.bell < 4) { S.bell++; S.nextBell += T.bellEvery; for (const s of S.sides) s.gold += T.bellGold; S.phase = 'bell'; S.events.push({ e: 'bell' }); return; }
  if (S.t >= S.nextWave) { S.nextWave += T.waveEvery; const n = S.t >= 600 ? 6 : 3; for (const s of [0, 1]) for (const l of [-1, 1]) for (let i = 0; i < n; i++) spawnPawn(S, s, l, i); }
  S.live = S.units.filter(u => !u.dead);
  shrineTick(S, dt);
  if (S.t >= (S.nextCmd || 0)) { S.nextCmd = S.t + 1; if (S.human) command(S, 1); else { command(S, S.tick % 2); command(S, 1 - S.tick % 2); } }
  const L = S.tick % 2 ? S.live : [...S.live].reverse();
  for (const u of L) { if (u.dead) continue; u.think -= dt; if (u.think <= 0) { u.think = .1; if (u.kind === 'pawn') { u.think = .2; pawnThink(S, u); } else if (isPiece(u) && !(S.human && u === S.sides[0].unit)) brain(S, u); } stepUnit(S, u, dt); }
  separate(S); teleTick(S, dt);
  for (const b of S.shots) { b.px = b.x; b.pz = b.z; const dx = b.t.x - b.x, dz = b.t.z - b.z, d = hyp(dx, dz), s = b.spd * dt; if (b.t.dead) b.done = true; else if (d <= s + .3) { b.done = true; damage(S, b.src, b.t, b.src.dmg, 'atk'); } else { b.x += dx / d * s; b.z += dz / d * s; } }
  S.shots = S.shots.filter(b => !b.done);
  for (const u of S.units) if (isPiece(u)) {
    if (u.dead) { u.back -= dt; if (u.cds) for (const k in u.cds) if (u.cds[k] > 0) u.cds[k] -= dt; if (u.back <= 0) { u.dead = false; u.hp = u.max; u.x = u.px = (u.side ? 1 : -1) * 31; u.z = u.pz = u.kind === 'hero' ? 0 : u.n ? 3 : -3; u.stun = u.slow = 0; u.kb = null; u.retreat = false; u.vx = u.vz = 0; S.events.push({ e: 'back', u }); } }
    else if (hyp(u.x - (u.side ? CX : -CX), u.z) < 6) { u.hp = Math.min(u.max, u.hp + u.max * .08 * dt * (u.cutT > 0 ? .2 : 1)); }
  }
  if (S.tick % 60 === 0) S.units = S.units.filter(u => !(u.dead && u.kind === 'pawn'));
  if (S.t >= 600 && !S.open) { S.open = true; S.events.push({ e: 'open' }); }
  if (S.t >= 720) { const c = [0, 1].map(s => S.units.find(u => u.kind === 'core' && u.side === s).hp), tw = [0, 1].map(s => S.units.reduce((a, u) => a + (u.kind === 'tower' && u.side === s ? u.hp : 0), 0)); end(S, c[0] === c[1] ? (tw[0] >= tw[1] ? 0 : 1) : c[0] > c[1] ? 0 : 1, 'time'); }
}
function spawnPawn(S, s, l, i, big) { const hw = S.sides[s].unit.st.stout, w = (1 + T.pawnGrow * Math.max(0, S.t / 60 - 4)), d = s ? 1 : -1; return add(S, s, 'pawn', d * (30 + i * 1.1), l * 3.5, big ? { hp: 1500 * w * hw, dmg: 80 * w, rate: 1, range: 2, spd: 3.6, r: 1.1, lane: l, big: true } : { hp: T.pawnHp * w * hw, dmg: T.pawnDmg * w, rate: 1, range: 1.6, spd: 4, r: .45, lane: l }); }
function shrineTick(S, dt) {
  const sh = S.shrine; if (!sh.awake && sh.wakes.length && S.t >= sh.wakes[0]) { sh.wakes.shift(); sh.awake = true; sh.prog = 0; sh.side = -1; S.events.push({ e: 'shrine' }); }
  if (sh.pick) { sh.pick.t -= dt; if (sh.pick.t <= 0) sendBig(S, sh.pick.best); }
  if (!sh.awake) return; const c = [0, 0]; for (const u of S.live) if (isPiece(u) && hyp(u.x, u.z) < 5) c[u.side]++;
  sh.fight = c[0] > 0 && c[1] > 0; const s = c[0] && !c[1] ? 0 : c[1] && !c[0] ? 1 : -1;
  if (s < 0) { if (!sh.fight) sh.prog = Math.max(0, sh.prog - dt * .5); return; } if (sh.side !== s) { sh.prog -= dt * 2; if (sh.prog <= 0) { sh.prog = 0; sh.side = s; } return; }
  sh.prog += dt; if (sh.prog >= T.shrineHold) { sh.awake = false; sh.prog = 0; const side = S.sides[s]; side.gold += T.shrineGold; side.earned += T.shrineGold; side.shrines++; note(S, s, 'shrine', (s ? 'Rival' : 'You') + ' took the shrine');
    const tw = S.units.filter(u => u.kind === 'tower' && u.side !== s), best = (tw[0].dead ? -1 : tw[0].hp) <= (tw[1].dead ? -1 : tw[1].hp) ? tw[0].lane : tw[1].lane; S.events.push({ e: 'took', s }); sh.pick = { s, best, t: S.human && s === 0 ? 6 : .1 }; }
}
function sendBig(S, lane) { const p = S.shrine.pick; if (!p) return; S.shrine.pick = null; spawnPawn(S, p.s, lane, 0, true); S.events.push({ e: 'big', s: p.s, lane }); }
function order(S, u, place) { u.follow = false; u.order = place; u.retreat = u.retreat && u.hp < u.max * .4; S.events.push({ e: 'order', u, place }); say(S, u, 'To ' + PLACES[place].name.replace('your ', 'our ')); }
function callBoth(S) { for (const g of S.sides[0].guards) { g.follow = true; if (!g.dead) say(S, g, 'With you'); } S.events.push({ e: 'order' }); }
return { T, HEROES, ITEMS, KEYS, PLACES, P, mirror, POLY, TX, LZ, CX, TR, create, step, cast, buy, canBuy, choices, bestBuy, chooseNext, shownBuy, rivalItemsAfter, closeBell, compare, duel, odds, worth, order, callBoth, sendBig, coreOpen, route, dist, isPiece, isBuilding, near, statsOf, price };
})();
if (typeof module !== 'undefined') module.exports = SIM;
