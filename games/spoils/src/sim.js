// Rules and physics. No drawing in here, so bots can run it in node.
const T = Object.assign({ shot: 1.35, pw0: .34, pwL: .075, gap: 3.1, cage: .6, ph: 1.8, cliff: 1.4, cd: 2.4, start: 2, king: .7 }, globalThis.TUNE);
const G = 18, VMAX = 25, DT = 1 / 60;
const ML = 2.6, MR = 4.1;            // moat left / right
const BX = 6.2, BY = 1.7;            // castle base left edge / height
const SHOT = T.shot;                    // a flying piece hits this much harder than it weighs
const CAP = 6;                       // cart slots
const SPIT = 9, BLAST = 3;
const FLOATS = { wood: 1, ice: 1 };
const PARTS = ['iron', 'keg', 'hook', 'ice', 'spring', 'balloon'];   // unlock order
const SX = 0, SY = 1.6;              // sling pocket
const MAT = {
  wood:  { d: .55, f: .5, r: .15 },
  brick: { d: 1.2, f: .5, r: .1 },
  stone: { d: 2.2, f: .5, r: .05 },
  iron:  { d: 4.5, f: .25, r: .05 },
  keg:   { d: .9, f: .6, r: .1 },
  hook:  { d: 1.6, f: .7, r: .05 },
  ice:   { d: 1.1, f: .01, r: .1 },
  spring:{ d: 2, f: .5, r: .9 },
  balloon:{ d: .6, f: .4, r: .3 },
  crown: { d: T.cd, f: .7, r: .05 },
};
function rng(a) {
  return () => { a |= 0; a = a + 0x6D2B79F5 | 0; let t = Math.imul(a ^ a >>> 15, 1 | a); t = t + Math.imul(t ^ t >>> 7, 61 | t) ^ t; return ((t ^ t >>> 14) >>> 0) / 4294967296; };
}
class Sim {
  constructor(seed, o = {}) {
    this.seed = seed; this.parts = o.parts || []; this.ev = [];
    this.level = 0; this.felled = 0; this.shots = 0; this.over = false; this.t = 0;
    this.cart = []; for (let i = 0; i < T.start; i++) this.cart.push({ mat: 'stone', w: .85, h: .85 });
    this.build();
  }
  world() {
    const w = this.w = new planck.World({ gravity: { x: 0, y: -G }, allowSleep: true });
    this.objs = [];
    const g = this.ground = w.createBody(), E = (a, b, c, d, f = .6, r = .1) =>
      g.createFixture(new planck.Edge(new planck.Vec2(a, b), new planck.Vec2(c, d)), { friction: f, restitution: r });
    this.bank = E(-14, 0, ML, 0, .9, .05);
    E(ML, 0, ML, -4); E(ML, -4, MR, -4); E(MR, -4, MR, .35);
    this.talus = E(MR, .35, MR + .9, .6, .05, .35); E(MR + .9, .6, BX, BY, .05, .35);
    const { gx, ph, bw } = this.plan; E(BX, BY, BX + gx, BY, .4, 0); E(BX + gx, BY, BX + gx, BY + ph, .4, .2); E(BX + gx, BY + ph, BX + bw, BY + ph, .8, 0); if (T.cliff) E(BX + bw, BY + ph, BX + bw + .25, this.plan.top, .3, .25), E(BX + bw + .25, this.plan.top, BX + bw + 30, this.plan.top + 3, .3, .2); else E(BX + bw, BY + ph, BX + bw + .6, -9);
    w.on('begin-contact', c => {
      for (const [a, b] of [[c.getFixtureA(), c.getFixtureB()], [c.getFixtureB(), c.getFixtureA()]]) {
        const o = b.getBody().o; if (!o) continue;
        if (a === this.bank) o.onBank = 1;
        if (o.shot && !o.hit && a.getBody() !== g) { o.hit = .001; o.first = a.getBody().o; if (o.mat === 'hook' && o.first) o.pull = 1; }
        else if (o.shot && !o.hit) o.hit = .001;
      }
    });
    w.on('post-solve', (c, im) => {
      const n = Math.max(im.normalImpulses[0] || 0, im.normalImpulses[1] || 0), a = c.getFixtureA().getBody().o, b = c.getFixtureB().getBody().o;
      if (a) a.imp = Math.max(a.imp, n); if (b) b.imp = Math.max(b.imp, n);
      if (a && b && n > 2) { if (a.shot) b.by = 1; if (b.shot) a.by = 1; }
      if (n > 2) { const m = c.getWorldManifold(null); if (m && m.points[0]) this.ev.push({ k: 'thud', x: m.points[0].x, y: m.points[0].y, n, mat: (a || b).mat, shot: (a && a.shot && a.hit < .05) || (b && b.shot && b.hit < .05) }); }
    });
  }
  add(mat, x, y, w, h, o = {}) {
    const m = MAT[mat], b = this.w.createBody({ type: 'dynamic', position: { x, y }, angle: o.a || 0, bullet: !!o.shot, angularDamping: .3 });
    b.createFixture(o.ball ? new planck.Circle(w / 2) : new planck.Box(w / 2, h / 2), { density: m.d * (o.shot ? mat === 'crown' ? T.king : SHOT : 1), friction: m.f, restitution: m.r });
    const p = Object.assign({ mat, w, h, b, imp: 0, hit: 0, age: 0 }, o); b.o = p; this.objs.push(p);
    if (o.v) b.setLinearVelocity(o.v);
    if (mat === 'balloon' && (o.shot || o.loose)) b.setGravityScale(0);
    p.x0 = o.x0 === undefined ? x : o.x0; p.y0 = o.y0 === undefined ? y : o.y0;
    if (o.av) b.setAngularVelocity(o.av);
    return p;
  }
  kill(o) { this.w.destroyBody(o.b); this.objs.splice(this.objs.indexOf(o), 1); o.dead = 1; }
  // finds a castle that stands on its own; yields so a page can spread the work over frames
  *find(level, parts) {
    const s = Object.create(Sim.prototype); s.ev = []; s.level = level; s.parts = parts;
    for (let k = 0; k < 40; k++) {
      s.plan = plan(level, rng(this.seed * 7919 + level * 104729 + k * 31), parts); s.world();
      for (const p of s.plan.items) s.add(...p);
      const at = s.objs.map(o => o.b.getPosition().clone());
      for (let i = 0; i < 100; i++) { s.w.step(DT, 8, 4); if (i % 3 === 2) yield; }
      if (s.objs.every((o, i) => planck.Vec2.distance(o.b.getPosition(), at[i]) < .13 && Math.abs(o.b.getAngle()) < .05)) break;
    }
    for (const o of s.objs) { o.imp = 0; o.b.setLinearVelocity({ x: 0, y: 0 }); o.b.setAngularVelocity(0); o.b.setAwake(false); }
    return s;
  }
  prep() {   // a little work on the next castle, once per frame
    if (!this.nx || this.nx.level !== this.level + 1 || this.nx.parts !== this.parts) this.nx = { level: this.level + 1, parts: this.parts, g: this.find(this.level + 1, this.parts) };
    if (!this.nx.s) { const r = this.nx.g.next(); if (r.done) this.nx.s = r.value; }
  }
  build() {
    const n = this.nx && this.nx.level === this.level && this.nx.parts === this.parts ? this.nx : { g: this.find(this.level, this.parts) };
    while (!n.s) { const r = n.g.next(); if (r.done) n.s = r.value; }
    this.plan = n.s.plan; this.w = n.s.w; this.objs = n.s.objs; this.ground = n.s.ground; this.host = n.s; n.s.ev = this.ev = [];
    this.bank = n.s.bank; this.crown = this.objs.find(o => o.mat === 'crown');
    this.cy = this.crown.b.getPosition().y; this.won = 0; this.quiet = 0; this.levelShots = 0;
  }
  fire(vx, vy) {
    if (!this.cart.length || this.over || this.won) return false;
    const c = this.cart.shift(); this.shots++; this.levelShots++; this.quiet = this.idle = 0;
    this.last = this.add(c.mat, SX, SY, c.w, c.h, { ball: c.ball, shot: 1, v: { x: vx, y: vy }, av: -3 });
    return this.last;
  }
  collect(o) {
    this.ev.push({ k: 'got', o, x: o.b.getPosition().x, y: o.b.getPosition().y, full: this.cart.length >= CAP });
    if (this.cart.length < CAP) { this.cart.push({ mat: o.mat, w: o.w, h: o.h, ball: o.ball }); this.gained = (this.gained || 0) + 1; }
    this.kill(o);
  }
  step() {
    this.t += DT; this.w.step(DT, 8, 4);
    let moving = 0;
    for (const o of [...this.objs]) {
      if (o.dead) continue;
      const p = o.b.getPosition(), v = o.b.getLinearVelocity();
      if (o.hit) o.hit += DT;
      if (o.shot && (o.hit > (o.mat === 'spring' ? 2.2 : 1.3) || p.x > 40)) { this.ev.push({ k: 'crumble', x: p.x, y: p.y, o }); this.kill(o); moving = 1; continue; }
      if (o.mat === 'brick' && !o.half && o.imp > (o.shot ? 1 : 9) && !this.won) { this.split(o); moving = 1; continue; }
      if (o.pull) { o.pull = 0; const q = o.first; if (!q.dead) { const m = Math.min(1, 3 / q.b.getMass()); q.b.setLinearVelocity({ x: -12 * m, y: 6 * m }); q.b.setAwake(true); this.ev.push({ k: 'yank', x: p.x, y: p.y, o: q }); } }
      if (o.mat === 'keg' && !o.onBank && o.imp > (o.shot ? .5 : 7)) { this.boom(o); moving = 1; continue; }
      if (o.mat === 'balloon' && !o.shot && (o.loose || Math.hypot(p.x - o.x0, p.y - o.y0) > .35)) {
        o.loose = 1; o.b.setGravityScale(0); o.b.setLinearVelocity({ x: v.x + (-3 - v.x) * .04, y: v.y + ((p.x < MR ? -2 : 1) - v.y) * .04 }); moving = 1;
      }
      o.imp = 0;
      if (o.mat === 'crown') { if (p.y < -5) { this.kill(o); } }
      else if (p.y < -5) { this.ev.push({ k: 'lost', x: p.x, y: p.y, o }); this.kill(o); continue; }
      else if (o.onBank && !o.shot) { this.collect(o); moving = 1; continue; }
      else if (p.y < -.5 && p.x > ML - .3 && p.x < MR + .5) {
        if (!o.wet) { o.wet = 1; this.ev.push({ k: 'splash', x: p.x, y: -.5, o }); }
        if (FLOATS[o.mat] && !o.shot) {
          o.b.setGravityScale(0); o.b.setLinearVelocity({ x: -1.8, y: (-.45 - p.y) * 5 }); o.b.setAngularVelocity(-o.b.getAngle()); moving = 1;
          if (p.x - Math.abs(Math.cos(o.b.getAngle()) * o.w / 2) < ML + .15) { this.collect(o); continue; }
        } else { o.b.setLinearVelocity({ x: v.x * .9, y: Math.max(v.y, -3) }); if (p.y < -2.5) { this.ev.push({ k: 'lost', x: p.x, y: p.y, o }); this.kill(o); moving = 1; continue; } }
      }
      if (o.b.isAwake() && (v.x * v.x + v.y * v.y > .02 || Math.abs(o.b.getAngularVelocity()) > .15)) moving = 1;
    }
    if (!this.won && (this.crown.dead || this.crown.b.getPosition().y < this.cy - 1.4)) { this.won = this.t; this.felled++; this.ev.push({ k: 'felled' }); }
    this.idle = (this.idle || 0) + DT; this.quiet = moving && this.idle < 5 ? 0 : this.quiet + DT;
    if (!this.won && !this.cart.length && this.quiet > .35 && !this.over) { this.over = true; this.ev.push({ k: 'dry' }); }
    if (this.won && (this.quiet > .3 || this.t - this.won > 3)) this.next();
  }
  next() {
    this.level++; if (this.cart.length >= CAP) this.cart.pop();
    this.cart.unshift({ mat: 'crown', w: 1, h: 1 });
    this.build(); this.ev.push({ k: 'next' });
  }
  boom(o) {
    const c = o.b.getPosition().clone(); this.ev.push({ k: 'boom', x: c.x, y: c.y }); this.kill(o);
    for (const q of this.objs) {
      const p = q.b.getPosition(), dx = p.x - c.x, dy = p.y - c.y, d = Math.hypot(dx, dy); if (d > BLAST || q.shot) continue;
      const f = 13 * (1 - d / BLAST * .6) / Math.max(1, q.b.getMass() / 1.5); q.b.setAwake(true);
      const v = q.b.getLinearVelocity(); q.b.setLinearVelocity({ x: v.x + dx / (d + .1) * f, y: v.y + dy / (d + .1) * f + 2 }); q.b.setAngularVelocity(f * (dx > 0 ? -.4 : .4));
      if (q.mat === 'keg') q.imp = 99; if (q.mat === 'brick') q.imp = Math.max(q.imp, d < 1.5 ? 99 : 0);
    }
  }
  split(o) {
    const p = o.b.getPosition().clone(), a = o.b.getAngle(), v = o.b.getLinearVelocity().clone(), long = o.w >= o.h, d = (long ? o.w : o.h) / 4;
    this.ev.push({ k: 'split', x: p.x, y: p.y, o });
    const ux = long ? Math.cos(a) : -Math.sin(a), uy = long ? Math.sin(a) : Math.cos(a), w = long ? o.w / 2 : o.w, h = long ? o.h : o.h / 2;
    // a wall brick that is hit spits its outer half back at you
    const spit = !o.shot && o.by, up = uy > 0 ? 1 : -1;
    for (const s of [-1, 1]) this.add('brick', p.x + ux * d * s, p.y + uy * d * s, w * .97, h * .97, { a, half: 1, shot: o.shot, hit: o.shot ? .001 : 0, v: spit && s === up ? { x: -SPIT, y: 6 } : { x: v.x, y: v.y + (o.shot ? s * 2 : 0) } });
    this.kill(o);
  }
  // copy for bots
  clone() {
    const s = Object.create(Sim.prototype); Object.assign(s, this, { cart: this.cart.map(c => ({ ...c })), ev: [], gained: 0 });
    s.world();
    for (const o of this.objs) {
      const { b, dead, first, ...r } = o, p = b.getPosition(), n = s.add(o.mat, p.x, p.y, o.w, o.h, { ...r, a: b.getAngle(), v: b.getLinearVelocity().clone(), av: b.getAngularVelocity() });
      if (o.mat === 'crown') s.crown = n; if (!b.isAwake()) n.b.setAwake(false); if (o.wet && FLOATS[o.mat]) n.b.setGravityScale(0);
    }
    return s;
  }
  // first thing an arc touches
  trace(vx, vy, r = .35, out) {
    let x = SX, y = SY; const g = this.cart[0] && this.cart[0].mat === 'balloon' ? 0 : G;
    for (let i = 0; i < 260; i++) {
      vy -= g * DT; const nx = x + vx * DT, ny = y + vy * DT; let hit = null, f = 1;
      this.w.rayCast({ x, y }, { x: nx, y: ny }, (fx, p, n, fr) => { hit = fx.getBody(); f = fr; return fr; });
      if (!hit && i > 8) this.w.queryAABB({ lowerBound: { x: nx - r * .7, y: ny - r * .7 }, upperBound: { x: nx + r * .7, y: ny + r * .7 } }, fx => { if (fx.testPoint({ x: nx + r * .7, y: ny }) || fx.testPoint({ x: nx, y: ny - r * .7 }) || fx.testPoint({ x: nx, y: ny + r * .7 })) { hit = fx.getBody(); return false; } return true; });
      x += (nx - x) * f; y += (ny - y) * f; if (out) out.push(x, y);
      if (hit) return { o: hit.o || null, x, y }; if (y < -6) break;
    }
    return { o: null, x, y };
  }
}
// Castle: a gallery full of goods hangs over the moat, the keep with the crown stands behind it.
function plan(L, R, parts) {
  const r = (a, b) => a + R() * (b - a), pick = a => a[R() * a.length | 0], items = [];
  const gx = T.gap - .15, ph = r(.4, T.ph), bw = gx + 2.6 + T.cliff, wall = ['brick', 'brick', 'stone', 'wood'], goods = ['brick', 'stone', 'stone', 'wood', 'wood'];
  let tiers = pick(L < 1 ? [2] : ph > 1.2 ? [1, 2, 2, 3] : [1, 1, 2]), y = BY, px = BX + r(.35, .6);
  for (let t = 0; t < tiers; t++) {
    const h = r(1.5, 2.1), pw = r(.4, .55), over = r(1.1, 1.6), back = over + r(.05, .4);
    items.push([pick(wall), px, y + h / 2, pw, h]); y += h;
    const sl = px - over, sr = px + back; items.push([pick(['wood', 'stone', 'brick']), (sl + sr) / 2, y + .16, sr - sl, .32]); y += .32;
    const s = r(.55, .8), s2 = r(.6, .85);
    items.push([pick(goods), sl + s / 2 + .1, y + s / 2, s, s]);
    if (t === tiers - 1) items.push(['stone', sr - s2 / 2 - .1, y + s2 / 2, s2, s2]);
    if (R() < .5) items.push([pick(goods), sl + s / 2 + .1, y + s + .22, .45, .45]);
  }
  const floors = Math.min(1 + (L >= 1) + (L >= 3) + (L >= 7), 4), k0 = BX + T.gap, kw = r(2, 2.4); y = BY + ph;
  for (let f = 0; f < floors; f++) {
    const h = r(1.4, 2), pw = r(.9, 1.1) * Math.min(T.pw0 + L * T.pwL, .85);
    for (const x of [k0 + pw / 2, k0 + kw - pw / 2]) items.push([pick(L < 3 ? wall : ['brick', 'stone', 'stone', 'wood']), x, y + h / 2, pw, h]);
    y += h; items.push([pick(['wood', 'stone']), k0 + kw / 2, y + .16, kw + .3, .32]); y += .32;
  }
  const top = y + .3;
  items.push(['crown', k0 + kw / 2, y + .55, 1.1, 1.1]);
  if (L && R() < T.cage) {   // roofed crown: lobs hit the roof
    for (const x of [k0 + .18, k0 + kw - .18]) items.push([pick(wall), x, y + .7, .36, 1.4]);
    items.push([pick(goods), k0 + kw / 2, y + 1.56, kw + .3, .32]);
  }
  // swap unlocked parts in where they matter: goods, slabs, a keg in the keep
  if (parts.length) {
    const g = items.filter(i => i[0] !== 'crown' && i[3] < .9 && i[4] < .9), n = 1 + (R() < .5) + (L > 3), newest = parts[parts.length - 1];
    for (let i = 0; i < n; i++) {
      const m = i === 0 && R() < .5 ? newest : pick(parts), it = pick(g); if (!it) break;
      if (m === 'ice') { const sl = pick(items.filter(q => q[3] > 1.5)); sl[0] = 'ice'; continue; }
      it[0] = m; if (m === 'keg' && R() < .5) items.push(['keg', k0 + kw / 2, BY + ph + .35, .6, .7]);
    }
  }
  return { items, bw, gx, ph, top };
}
if (typeof module !== 'undefined') module.exports = { Sim, rng, plan, G, PARTS, VMAX, SX, SY, DT, BX, BY, ML, MR, CAP, MAT };
