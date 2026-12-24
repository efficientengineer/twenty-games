// Planning bot: tries each column on a copy, plays H more drops with `top`, keeps the best. Sees only what a player sees.
// node src/deep.js from to H [json tuning]
const { BOT } = require('./bots.js'); const { makeSim, rng, W } = require('./core.js');
function play(s, x) { s.drop(x); let i = 0; while (!s.over && i++ < 240) { s.step(); s.ev.length = 0; if (i > 25 && !s.busy()) break; } }
const BASE = process.env.BASE || 'top', K = +(process.env.K || 1);
const val = s => s.depth() * 3 + s.crane * 0.3 + s.snaps * 0.3 + s.drops * 0.05 - (s.over ? 5 : 0);
function deep(seed, H, opt) {
  const s = makeSim(seed, opt), r = rng(seed); let agree = 0, mids = 0, hist = Array(9).fill(0);
  while (!s.over && s.drops < 400) {
    let bv = -1e9, bx = 0;
    const cand = process.env.MID ? [1.5, 4.5, 7.5] : [0.75, 2.25, 3.75, 4.5, 5.25, 6.75, 8.25];
    for (const cx of cand) { let v = 0; for (let k = 0; k < K; k++) { const f = s.fork(seed * 31 + s.drops * 7 + k); play(f, cx + (k ? (r() - 0.5) * 0.7 : 0)); for (let i = 0; i < H && !f.over; i++) play(f, BOT[BASE](f, r) + (r() - 0.5) * 0.7); v += val(f) / K; } if (v > bv) { bv = v; bx = cx; } }
    const tp = BOT.top(s, r), on = s.under(bx)[0]; if (Math.abs(bx - tp) < 0.8) agree++; mids++; hist[bx | 0]++;
    play(s, bx + (r() - 0.5) * 0.7);
  }
  return { d: s.depth(), drops: s.drops, snaps: s.snaps, agree: agree / s.drops, mids: mids / s.drops, t: s.t };
}
module.exports = { deep, play };
if (require.main === module) {
  const [a, b, H] = process.argv.slice(2, 5).map(Number), opt = eval('(' + (process.argv[5] || '{}') + ')'), R = [];
  for (let i = a; i <= b; i++) R.push(deep(i, H, opt)); const m = k => (R.reduce((x, r) => x + r[k], 0) / R.length).toFixed(2), d = R.map(r => r.d).sort((x, y) => x - y);
  console.log('plan H' + H, 'n', R.length, 'depth', m('d'), 'med', d[d.length >> 1], 'p90', d[d.length * .9 | 0], 'drops', m('drops'), 'snaps', m('snaps'), 'same as top', m('agree'), 'aims mid', m('mids'), 'secs', m('t'));
}
