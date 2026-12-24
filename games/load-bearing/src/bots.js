// node src/bots.js [runs] [bot,bot] [json tuning]
global.planck = require('./planck.min.js');
const { makeSim, KIND, W, rng } = require('./core.js');
const mid = p => (p.x0 + p.x1) / 2, cl = x => Math.min(W, Math.max(0, x));
const best = (s, f) => { let b = -1e9, r; for (const p of s.tops()) { const v = f(p); if (v > b) { b = v; r = p; } } return r; };
const pileTop = (s, p) => { let y = p.y; for (const k of s.items) { const q = k.body.getPosition(), K = KIND[k.kind]; if (q.x > p.x0 && q.x < p.x1) y = Math.min(y, q.y - (K.r || K.h / 2)); } return y; };
const BOT = {
  random: (s, r) => r() * W,
  still: () => W / 2,
  sweep: s => (s.drops % 3 + 0.5) * 3,
  bent: s => mid(best(s, p => p.load / p.S)),               // always the most bent
  top: s => mid(best(s, p => -p.n * 10 + p.load / p.S)),    // always the highest floor, then most bent, in the middle
  low: s => mid(best(s, p => pileTop(s, p))),                // wherever the pile is lowest, floors included
  lowtop: s => mid(best(s, p => -p.n * 10 + pileTop(s, p))), // highest floor, lowest pile
  need: s => mid(best(s, p => -p.n * 10 - Math.abs(p.S - p.load - KIND[s.q[0]].m))), // highest floor, closest match of weight to need
  finish: s => mid(best(s, p => (p.load + KIND[s.q[0]].m * 1.5 > p.S ? 100 : 0) - p.n * 10 + p.load / p.S)), // break something if you can, else highest
};
// thoughtful: scores spots by fill, predicted snap, what falls with it, what it lands on, and headroom
const WT = { urgent: 1, fill: 1, snap: 0.99, chain: 0.27, carry: 0, waste: 0, head: 1.11, hit: 1.92, edge: 0, next: -0.54 }; // from tune.js, seeds 5000 to 5039
function thinkWith(w) {
  return (s, r) => {
    const K = KIND[s.q[0]], m = K.m, m2 = KIND[s.q[1]].m, h = s.half(s.q[0]), L = s.lineY(); let bv = -1e9, bx = 0;
    const hiN = Math.min(...s.tops().map(p => p.n));
    for (let i = 0; i < 18; i++) {
      const x = 0.25 + i * 0.5; if (x < h || x > W - h) continue;
      const col = s.under(x), p = col[0], lv = 1; let on = 0, topY = p.y;
      for (const k of s.items) { const q = k.body.getPosition(), k2 = KIND[k.kind], kr = k2.r || k2.w / 2; if (q.x > p.x0 && q.x < p.x1 && q.y < p.y && q.y > p.y - 5) on += k.m; if (Math.abs(q.x - x) < kr + h - 0.1) topY = Math.min(topY, q.y - (k2.r || k2.h / 2)); }
      const head = topY - 2 * (K.r || K.h / 2) - L, eff = m * lv * w.hit; let v = -(p.n - hiN) * 3 * w.urgent - w.head * Math.max(0, 1.5 - head) * 2;
      if (p.load + eff > p.S) {
        let c = 0, D = on + m; while (col[c + 1] && D * w.hit > col[c + 1].S && c < 5) c++;
        v += 2 * w.snap + w.chain * c + w.carry * on * 0.2 - w.waste * (p.load + m * lv - p.S) * 0.3;
        if (col[1] && c === 0 && (on + m + m2) * w.hit > col[1].S) v -= w.next;
      } else v += w.fill * (p.load + m * lv) / p.S + w.edge * (1 - lv) * m * 0.3;
      v -= Math.abs(x - mid(p)) * 0.01;
      if (v > bv) { bv = v; bx = x; }
    }
    return bx;
  };
}
BOT.think = thinkWith(WT);
const FAST = +(process.env.FAST || 999); // frames between drops, for the masher
function run(seed, bot, opt) {
  const s = makeSim(seed, opt), r = rng(seed * 7 + 1); let right = 0, pred = 0, tb = 0;
  while (!s.over && s.drops < 400) {
    const bend = s.tops().sort((a, b) => b.load / b.S - a.load / a.S)[0], had = bend.load > 0.3;
    const x = cl(bot(s, r) + (r() - 0.5) * 0.6); const n0 = s.snaps;
    if (x > bend.x0 && x <= bend.x1) tb++;
    s.drop(x); let i = 0, first = null;
    while (!s.over && i++ < 240) { s.step(); for (const e of s.ev) if (e.e === 'snap' && !first) first = e.p; s.ev.length = 0; if (i > 25 && !s.busy() || i >= FAST && s.ready()) break; }
    if (first && had) { pred++; if (first === bend) right++; }
  }
  return { d: s.depth(), drops: s.drops, snaps: s.snaps, chain: s.bestChain, right, pred, why: s.over ? s.over.why : 'cap', tb, t: s.t, items: s.items.length };
}
module.exports = { run, BOT, WT, thinkWith };
if (require.main === module) {
  const N = +process.argv[2] || 50, names = process.argv[3] && process.argv[3] !== '-' ? process.argv[3].split(',') : Object.keys(BOT), opt = process.argv[4] ? eval('(' + process.argv[4] + ')') : {};
  for (const n of names) {
    const R = []; const t0 = Date.now(); for (let i = 1; i <= N; i++) R.push(run(i + (+process.env.SEED || 0), BOT[n], opt));
    const m = k => R.reduce((a, r) => a + r[k], 0) / N, d = R.map(r => r.d).sort((a, b) => a - b);
    console.log(n.padEnd(8), 'depth', m('d').toFixed(2), 'med', d[N >> 1], 'p90', d[N * 0.9 | 0], '| drops', m('drops').toFixed(1), 'snaps/drop', (m('snaps') / m('drops')).toFixed(2), 'chain', m('chain').toFixed(1), 'bentNext', (m('right') / m('pred')).toFixed(2), 'onBent', (m('tb') / m('drops')).toFixed(2), 'pile%', (100 * R.filter(r => r.why === 'pile').length / N | 0), 'cap', R.filter(r => r.why === 'cap').length, 'secs', m('t').toFixed(0), (Date.now() - t0) / N | 0, 'ms/run');
  }
}
