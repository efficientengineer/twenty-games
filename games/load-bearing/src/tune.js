// hill-climbs the thoughtful bot. node src/tune.js seed iterations [json tuning]
const { run, WT, thinkWith } = require('./bots.js'), { rng } = require('./core.js');
const r = rng(+process.argv[2]), IT = +process.argv[3], opt = eval('(' + (process.argv[4] || '{}') + ')');
const ev = (w, a, n) => { let t = 0; const b = thinkWith(w); for (let i = a; i < a + n; i++) { const q = run(i, b, opt); t += q.d + q.drops * 0.05; } return t / n; };
let b = Object.assign({}, WT), bv = ev(b, 5000, 40);
for (let i = 0; i < IT; i++) {
  const c = Object.assign({}, b); for (const k in c) if (r() < 0.35) c[k] = Math.max(-1, c[k] * (0.5 + r()) + (r() - 0.5) * (k === 'hit' ? 0.1 : 0.7));
  const a = 5000; let v = ev(c, a, 40); if (v > bv) { b = c; bv = v; for (const k in b) b[k] = +b[k].toFixed(2); console.log(i, v.toFixed(2), JSON.stringify(b)); }
}
