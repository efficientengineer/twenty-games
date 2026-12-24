// node bots.js [runs] [names]  : bots and kill test
if (process.env.T) globalThis.TUNE = eval('(' + process.env.T + ')');
global.planck = require('./planck.min.js');
const { Sim, rng, PARTS, G, VMAX, SX, SY, DT, BX } = require('./sim.js');
const N = +process.argv[2] || 50, only = process.argv[3] && process.argv[3].split(','), KC = 15, SC = 70;
// both arcs through a point at a given speed
function arcs(x, y, v) {
  const dx = x - SX, dy = y - SY, q = v ** 4 - G * (G * dx * dx + 2 * dy * v * v); if (q < 0) return [];
  return [-1, 1].map(s => Math.atan2(v * v + s * Math.sqrt(q), G * dx)).map(a => ({ vx: v * Math.cos(a), vy: v * Math.sin(a) }));
}
function reach(s) {   // shots whose first contact is a castle block, tagged with it
  const out = [];
  if (s.cart[0] && s.cart[0].mat === 'balloon') {
    for (const o of s.objs) if (!o.shot) { const p = o.b.getPosition(), d = Math.hypot(p.x - SX, p.y - SY), c = { vx: (p.x - SX) / d * VMAX, vy: (p.y - SY) / d * VMAX }; if (s.trace(c.vx, c.vy).o === o) out.push({ ...c, o, hi: 0, full: true }); }
    return out;
  }
  for (const o of s.objs) if (!o.shot) for (const v of [VMAX, VMAX * .8]) arcs(o.b.getPosition().x, o.b.getPosition().y, v).forEach((c, i) => {
    const t = s.trace(c.vx, c.vy); if (t.o === o) out.push({ ...c, o, hi: i, full: v === VMAX }); });
  return out;
}
const settle = (s, max = 6) => { const l = s.level; for (let i = 0; i < max / DT && (s.quiet < .4 || s.won) && !s.over && s.level === l; i++) s.step(); };
const free = (R) => { const a = R() * 1.4, v = VMAX * (.4 + .6 * R()); return { vx: v * Math.cos(a), vy: v * Math.sin(a) }; };
const best = (a, f) => a.reduce((m, c) => { const v = f(c); return !m || v > m[0] ? [v, c] : m; }, null)?.[1];
const P = o => o.b.getPosition(), full = a => a.some(c => c.full && !c.hi) ? a.filter(c => c.full && !c.hi) : a;
function look(s, R, k, val) {
  let cs = reach(s); if (!cs.length) return free(R);
  cs = cs.sort(() => R() - .5).slice(0, k);
  return best(cs, c => { const q = s.clone(), l = s.level, cy = P(s.crown).y, f0 = s.felled; q.next = function () { this.level++; }; q.fire(c.vx, c.vy); settle(q, 4); return val(q, s, cy, q.felled > f0) + R() * .01; });
}
const BOTS = {
  never: () => null,
  always: () => ({ vx: VMAX * .85, vy: VMAX * .5 }),
  random: (s, R) => free(R),
  randomBlock: (s, R) => { const a = reach(s); return a[R() * a.length | 0] || free(R); },
  crown: (s, R) => best(full(reach(s)), c => c.o.mat === 'crown' ? 100 : -Math.hypot(P(c.o).x - P(s.crown).x, P(c.o).y - P(s.crown).y)) || free(R),
  lowest: (s, R) => best(full(reach(s)), c => -P(c.o).y) || free(R),
  underCrown: (s, R) => best(full(reach(s)), c => c.o.h > c.o.w * 1.3 ? P(c.o).y : -9) || free(R),
  leftmost: (s, R) => best(full(reach(s)), c => -P(c.o).x) || free(R),
  topFront: (s, R) => best(full(reach(s)), c => c.o.mat === 'crown' ? -9 : P(c.o).y - P(c.o).x) || free(R),
  galleryLow: (s, R) => best(full(reach(s)).filter(c => P(c.o).x < BX + 2.5), c => -P(c.o).y) || free(R),
  keepOnly: (s, R) => best(full(reach(s)).filter(c => P(c.o).x > BX + 2.5), c => -P(c.o).y) || BOTS.crown(s, R),
  mix: (s, R) => (s.cart.length < 3 ? BOTS.galleryLow : BOTS.keepOnly)(s, R),
  greedy: (s, R) => look(s, R, 12, (q, s, cy, w) => w ? 100 : cy - P(q.crown).y + Math.abs(P(q.crown).x - P(s.crown).x)),
  hoard: (s, R) => look(s, R, 12, (q, s, cy, w) => q.cart.length + (w ? .5 : 0)),
  thoughtful: (s, R) => look(s, R, 12, (q, s, cy, w) => { const c = q.cart.length; return (w ? 4 : 0) + 3 * Math.min(c, 1) + 1.2 * Math.min(c, 4) + .8 * (cy - P(q.crown).y) + .02 * (s.objs.length - q.objs.length); }),
};
if (require.main === module) for (const [name, f] of Object.entries(BOTS)) {
  if (only && !only.includes(name)) continue;
  const n = N, ks = [], sh = []; let dry3 = 0, cap = 0, t0 = Date.now(), gain = 0, roles = {}, choices = 0, simT = 0, stuck = 0;
  for (let i = 0; i < n; i++) {
    const s = new Sim(1000 + i, { parts: process.env.P ? PARTS : [] }), R = rng(i * 77 + 5);
    if (name !== 'never') while (!s.over && s.felled < KC && s.shots < SC) {
      const c = f(s, R); if (!c) break;
      const g = s.gained || 0; if (c.o) c.gx = P(c.o).x < BX + 2.7; s.fire(c.vx, c.vy); settle(s); for (let z = 0; z < 600 && !s.cart.length && !s.over; z++) s.step(); if (!s.over && !s.cart.length) { s.over = 1; stuck++; }
      if (c.o) { const o = c.o, r = (c.gx ? 'gallery ' : 'keep ') + (o.mat === 'crown' ? 'crown' : o.h > o.w * 1.3 ? 'pillar' : o.w > o.h * 1.3 ? 'slab' : 'block'); roles[r + (c.hi ? '^' : '')] = (roles[r + (c.hi ? '^' : '')] || 0) + 1; choices++; }
    }
    ks.push(s.felled); sh.push(s.shots); gain += s.gained || 0; simT += s.t; if (s.over && s.shots <= 3) dry3++; if (!s.over && name !== 'never') cap++;
  }
  ks.sort((a, b) => a - b); const S = a => a.reduce((x, y) => x + y, 0);
  console.log(name.padEnd(12), 'mean', (S(ks) / n).toFixed(2), 'med', ks[n >> 1], 'p90', ks[n * .9 | 0], 'shots', (S(sh) / n).toFixed(1), 'dry<=3', (dry3 / n * 100 | 0) + '%', 'capped', cap, 'stuck', stuck, 'gain/shot', (gain / S(sh)).toFixed(2), 'simT', (simT / n).toFixed(0), Object.entries(roles).sort((a, b) => b[1] - a[1]).slice(0, 6).map(([k, v]) => k + ' ' + (v / choices * 100 | 0)).join(' '), ((Date.now() - t0) / 1000).toFixed(0) + 's');
}
module.exports = { BOTS, arcs, reach, settle };
