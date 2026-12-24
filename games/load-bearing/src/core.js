// Simulation. No drawing, no DOM. y grows downward. Units are metres.
const W = 9, GAP = 3.2, U = W / 6, PT = 0.22, G = 30, DT = 1 / 60;
const TUNE = {
  S: [0, 3, 6, 10.5], tau: 0.4, step0: 0.2, stepMax: 0.8, stepRamp: 0.004, lead: 6.4, line: 1.5,
  tiers: d => d < 1 ? [1, 1, 2] : [1, 2, 3], // thin, medium and thick equally common: that spread is what makes the choice
  bag: ['clock', 'clock', 'tv', 'tv', 'globe', 'globe', 'safe', 'dresser', 'dresser'],
  on: {}, // unlocked extras
};
// darker = heavier
const KIND = {
  clock: { m: 1, r: 0.36 }, tv: { m: 2, w: 0.9, h: 0.9 }, globe: { m: 2, r: 0.52 },
  dresser: { m: 3.2, w: 1.4, h: 1.1 }, safe: { m: 5.5, w: 1.05, h: 1.05 },
  anvil: { m: 4, w: 1.1, h: 0.7, keep: true }, keg: { m: 2, r: 0.5, boom: 6 }, ice: { m: 4.5, w: 1.1, h: 1.1, melt: 4 },
};
function rng(a) { return () => { a |= 0; a = a + 0x6D2B79F5 | 0; let t = Math.imul(a ^ a >>> 15, 1 | a); t = t + Math.imul(t ^ t >>> 7, 61 | t) ^ t; return ((t ^ t >>> 14) >>> 0) / 4294967296; }; }

function makeSim(seed, opt = {}) {
  const T = Object.assign({}, TUNE, opt);
  const pl = planck, V = (x, y) => new pl.Vec2(x, y);
  const world = new pl.World({ gravity: V(0, G), allowSleep: true });
  const rf = rng(seed), rb = rng(seed ^ 0x5bd1e995), rk = rng(seed ^ 0x1b873593);
  const wall = world.createBody();
  const s = { T, world, items: [], floors: [], crane: 0, craneTo: 0, drops: 0, t: 0, over: null, ev: [], bag: [], q: [], snaps: 0, chain: 0, bestChain: 0, log: [] };
  for (const x of [-0.5, W + 0.5]) wall.createFixture(new pl.Box(0.5, 5000, V(x, 4000), 0), { friction: 0.1 });

  function plankBody(p) {
    p.body = world.createBody({ type: 'static', position: V((p.x0 + p.x1) / 2, p.y) });
    p.body.createFixture(new pl.Box((p.x1 - p.x0) / 2 - 0.03, PT / 2), { friction: 0.6, restitution: 0.05 }); p.body.setUserData(p);
  }
  function addFloor() {
    const n = s.floors.length, y = 6 + n * GAP, tiers = T.tiers(n), f = { n, y, planks: [] };
    const wide = rk(), cut = T.on.wide && n > 1 && wide < 0.3 ? (wide < 0.1 ? [6] : wide < 0.2 ? [2, 4] : [4, 2]) : [2, 2, 2]; let u = 0;
    for (const w of cut) {
      let tier = tiers[rf() * tiers.length | 0]; const r = rk(), type = T.on.glass && n > 1 && r < 0.12 ? 'glass' : T.on.hinge && n > 1 && w === 2 && r > 0.86 ? 'hinge' : 'wood';
      if (type !== 'wood') tier = 1;
      const p = { plank: true, n, y, x0: u * U, x1: (u + w) * U, tier, type, S: T.S[tier], body: null, acc: 0, load: 0, slow: 0, soft: 0, dir: u === 0 ? 1 : u === 4 ? -1 : rk() < 0.5 ? 1 : -1 };
      u += w; plankBody(p); f.planks.push(p);
    }
    s.floors.push(f);
  }
  const pull = () => {
    if (!s.bag.length) { s.bag = T.bag.slice(); if (T.on.anvil) s.bag[6] = 'anvil'; if (T.on.keg) s.bag[4] = 'keg'; if (T.on.ice) s.bag[7] = 'ice'; for (let i = s.bag.length - 1; i > 0; i--) { const j = rb() * (i + 1) | 0;[s.bag[i], s.bag[j]] = [s.bag[j], s.bag[i]]; } }
    return s.bag.pop();
  };
  s.q = ['dresser', pull()]; s.ramps = [];
  for (let i = 0; i < 9; i++) addFloor();

  world.on('post-solve', (c, imp) => {
    const a = c.getFixtureA().getBody().getUserData(), b = c.getFixtureB().getBody().getUserData();
    if (!a || !b) return;
    const p = a.plank ? a : b.plank ? b : null;
    if (p) { const k = p === a ? b : a; if (k.body.getPosition().y < p.y) for (const v of imp.normalImpulses) p.acc += v || 0; k.on = p; k.onT = s.t; }
  });
  world.on('begin-contact', c => {
    const a = c.getFixtureA().getBody().getUserData(), b = c.getFixtureB().getBody().getUserData();
    if (!a || !b) return;
    for (const k of [a, b]) if (!k.plank) {
      const o = k === a ? b : a; if (k.fell && (o.plank && !o.gone || o.hit || !o.fell && o.landed)) k.hit = true;
      if (!k.landed) { k.landed = true; if (k.vow) k.vow.soft = s.t + 0.8; s.ev.push({ e: 'land', k, v: Math.abs(k.body.getLinearVelocity().y) }); }
      else if (k.fell && Math.abs(k.body.getLinearVelocity().y) > 6) s.ev.push({ e: 'thud', k, v: Math.abs(k.body.getLinearVelocity().y) });
    }
  });

  s.half = kind => { const K = KIND[kind]; return K.r || K.w / 2; };
  s.lineY = () => s.crane + T.line;
  s.under = x => { const out = []; for (const f of s.floors) for (const p of f.planks) if (!p.gone && x > p.x0 && x <= p.x1) out.push(p); return out; };
  s.tops = () => { const out = []; for (let u = 0; u < 6; u++) { const p = s.under((u + 0.5) * U)[0]; if (!out.includes(p)) out.push(p); } return out; };
  s.stepSize = () => Math.min(T.stepMax, T.step0 + s.drops * T.stepRamp);
  s.depth = () => s.floors.find(f => f.planks.some(p => !p.gone)).n;
  const spawn = (kind, x, y, a = 0) => {
    const K = KIND[kind], b = world.createBody({ type: 'dynamic', position: V(x, y), angle: a, linearDamping: 0.02, angularDamping: 0.8 });
    const area = K.r ? Math.PI * K.r * K.r : K.w * K.h;
    b.createFixture(K.r ? new pl.Circle(K.r) : new pl.Box(K.w / 2, K.h / 2), { density: K.m / area, friction: 0.5, restitution: 0.08 });
    const k = { kind, m: K.m, body: b, fell: 0, landed: false, born: s.t, die: 0, over: 0, at: s.drops };
    b.setUserData(k); s.items.push(k); return k;
  };
  // a settled copy for the planning bot: same floors and pile, unknown future items
  s.fork = seed2 => {
    const o = makeSim(seed2, opt); o.floors.forEach(f => f.planks.forEach(p => p.body && o.world.destroyBody(p.body))); o.adopt(s); return o;
  };
  s.adopt = src => {
    s.floors.length = 0;
    for (const f of src.floors) {
      const g = { n: f.n, y: f.y, planks: [] };
      for (const p of f.planks) { const q = Object.assign({}, p, { body: null }); if (!p.gone) plankBody(q); g.planks.push(q); }
      s.floors.push(g);
    }
    s.q = src.q.slice(); for (const n of ['crane', 'craneTo', 'drops', 'snaps']) s[n] = src[n];
    for (const k of src.items) { const a = k.body.getPosition(), n = spawn(k.kind, a.x, a.y, k.body.getAngle()); n.landed = k.landed; n.fell = k.fell; n.die = k.die; n.at = k.at; n.used = k.used; n.hit = k.hit; n.body.setLinearVelocity(k.body.getLinearVelocity()); }
  };
  s.drop = x => {
    const vow = s.guess(x), kind = s.q.shift(), h = s.half(kind); s.q.push(pull());
    x = Math.max(h + 0.02, Math.min(W - h - 0.02, x));
    const k = spawn(kind, x, s.crane + 0.3); k.body.setLinearVelocity(V(0, 4)); s.lastK = k; if (vow.load > vow.p.S) k.vow = vow.p; s.drops++; s.chain = 0;
    s.craneTo += s.stepSize();
    for (let i = s.items.length - 1; i >= 0; i--) { const o = s.items[i], M = KIND[o.kind].melt; if (M && s.drops - o.at > M) kill(i, 'melt'); }
    return k;
  };
  const kill = (i, e) => { const k = s.items[i]; world.destroyBody(k.body); s.items.splice(i, 1); s.ev.push({ e, k }); for (const o of s.items) o.body.setAwake(true); };
  s.snap = p => {
    p.gone = true; world.destroyBody(p.body);
    if (p.type === 'hinge') { // swings down and tips its load into the next column
      const L = p.x1 - p.x0, a = 0.7 * p.dir, px = p.dir > 0 ? p.x0 : p.x1, b = world.createBody({ type: 'static', position: V(px + Math.cos(a) * L / 2 * p.dir, p.y + Math.abs(Math.sin(a)) * L / 2), angle: a });
      b.createFixture(new pl.Box(L / 2, PT / 2), { friction: 0.05 }); s.ramps.push({ body: b, p, t: s.t + 1 });
    } s.snaps++; s.chain++; s.bestChain = Math.max(s.bestChain, s.chain);
    s.lastSnap = s.t;
    for (const k of s.items) { const q = k.body.getPosition(); k.body.setAwake(true); if (q.x > p.x0 && q.x < p.x1 && q.y < p.y && q.y > p.y - GAP * 1.5 && k.landed) { k.fell++; k.die = 0; k.hit = false; } }
    s.ev.push({ e: 'snap', p, chain: s.chain });
  };
  s.step = () => {
    if (s.over) return;
    s.t += DT;
    for (const f of s.floors) for (const p of f.planks) p.acc = 0;
    s.items.forEach(k => { const v = k.body.getLinearVelocity(); if (v.y > 19) k.body.setLinearVelocity(V(v.x, 19)); });
    world.step(DT, 8, 3);
    const a = DT / T.tau;
    for (const f of s.floors) for (const p of f.planks) if (!p.gone) {
      // sleeping bodies stop reporting, so hold the last load
      if (p.acc || !s.items.some(k => k.on === p && !k.body.isAwake())) {
        let F = p.acc / DT / G;
        if (p.type === 'glass') { const hit = F > 1.6 * p.slow + 0.8; p.slow += (Math.min(F, p.slow + 4) - p.slow) * DT / 0.5; if (!hit) F = 0; } // only blows count
        p.load += (F - p.load) * a;
      }
      if (p.load > p.S * (s.t < p.soft ? 0.72 : 1)) s.snap(p); // if the screen said it breaks, a near miss still breaks
    }
    for (let i = s.ramps.length - 1; i >= 0; i--) if (s.t > s.ramps[i].t) { world.destroyBody(s.ramps[i].body); s.ramps.splice(i, 1); for (const o of s.items) o.body.setAwake(true); }
    for (let i = s.items.length - 1; i >= 0; i--) {
      const k = s.items[i];
      if (k.fell) {
        if (k.hit || k.body.getLinearVelocity().length() < 0.6) k.die += DT; // once it has landed, nothing keeps it alive
        if (k.die > 0.5 && KIND[k.kind].keep && !k.used) { k.used = true; k.fell = k.die = 0; s.ev.push({ e: 'clang', k }); } // the anvil survives one crash
        else if (k.die > 0.5) { if (KIND[k.kind].boom && k.on && !k.on.gone) k.on.load += KIND[k.kind].boom; kill(i, 'smash'); }
      }
    }
    // crane sinks a notch per drop, and always follows the highest thing left
    let hi = s.floors.find(f => f.planks.some(p => !p.gone)).y;
    s.craneTo = Math.max(s.craneTo, hi - T.lead - T.line + 0);
    s.crane += Math.min((s.craneTo - s.crane) * 0.12, 0.25);
    const L = s.lineY();
    while (s.floors[s.floors.length - 1].y < s.crane + 26 || s.floors[s.floors.length - 4].planks.some(p => p.gone)) addFloor();
    for (const f of s.floors) if (f.y < L) for (const p of f.planks) if (!p.gone) { s.over = { why: 'floor', p }; }
    for (const k of s.items) {
      const K = KIND[k.kind], y = k.body.getPosition().y - (K.r || K.h / 2);
      if (k.landed && y < L && Math.abs(k.body.getLinearVelocity().y) < 2) { k.over += DT; if (k.over > 0.7) s.over = { why: 'pile', k }; } else k.over = 0;
    }
    if (s.over) s.ev.push({ e: 'over' });
  };
  // what a drop here would do to the plank below: peak load, exactly the rule the plank uses
  s.guess = x => {
    const kind = s.q[0], K = KIND[kind], h = s.half(kind); x = Math.max(h + 0.02, Math.min(W - h - 0.02, x));
    const p = s.under(x)[0]; let y = p.y - PT / 2;
    for (const k of s.items) { const q = k.body.getPosition(), k2 = KIND[k.kind], r2 = k2.r || k2.w / 2, d = Math.abs(q.x - x); if (d < r2 + h - 0.08 && q.y < y) { const top = K.r && k2.r ? q.y - Math.sqrt(Math.max(0, (r2 + h) ** 2 - d * d)) + h : q.y - (k2.r || k2.h / 2); y = Math.min(y, top); } }
    const v = Math.min(19, Math.sqrt(16 + 2 * G * Math.max(0, y - h - s.crane - 0.3)));
    const hit = K.m * v / (G * T.tau); return { p, x, y: y - (K.r || K.h / 2), load: (p.type === 'glass' ? 0 : p.load) + (p.type === 'glass' ? hit : Math.max(K.m, hit)) };
  };
  s.ready = () => !s.lastK || s.t - s.lastK.born > 0.65 && (s.lastK.landed || s.t - s.lastK.born > 1.5); // hammering must not stack blows
  s.busy = () => Math.abs(s.craneTo - s.crane) > 0.05 || s.items.some(k => !k.landed || k.fell || k.body.getLinearVelocity().length() > 0.4);
  return s;
}
if (typeof module !== 'undefined') module.exports = { makeSim, TUNE, KIND, W, U, GAP, rng };
