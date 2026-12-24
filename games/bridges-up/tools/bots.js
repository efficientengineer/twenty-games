const { Sim, predict, topAngle, need, VEH, SHIP, MAXA, EDGE, CEIL } = require('../src/sim.js')
if (process.argv[3]) globalThis.OPT = JSON.parse(process.argv[3])
const N = +process.argv[2] || 1000, DT = 1 / 60, D = 180 / Math.PI
const nextCar = s => s.cars.find(c => c.mode < 2)
const nextShip = s => s.ships.find(c => !c.done && c.k !== 'blimp')
const seek = (s, a) => s.a + s.w * 0.08 < a
// best static angle per speed: highest apex with margin
const bestA = {}; for (const m of [0.02, 0.06, 0.12]) { bestA[m] = {}; for (const k in VEH) { let b = 0, ba = 0; for (let a = 0.12; a < MAXA; a += 0.01) { const o = predict(VEH[k].v, a - m).ok && predict(VEH[k].v, a + m).ok, p = predict(VEH[k].v, a); if (o && p.apex > b) { b = p.apex; ba = a } } bestA[m][k] = ba } }
const okAt = (c, a) => a < 0.09 || predict(c.v, a).ok
function smart(margin, over) { return s => {
  const c = nextCar(s), h = nextShip(s); let lo = 0, want = c ? bestA[margin][c.k] : 0.3
  if (h) { const tt = h.T - 0.28 - s.t; const req = h.need + 0.04
    if (tt < Math.max(0, req - s.a) / 1.0 + 0.18) lo = req }
  if (c && lo > want) { // conflict: who is first at the tip
    const tip = c.mode ? s.t + (10 - c.s) / c.u : c.T + 1
    if (okAt(c, lo + 0.03)) want = lo + 0.03
    else if (tip < h.T - 0.28) want = want; else want = lo + 0.02
  } else if (lo > want) want = lo
  return seek(s, want) } }
const bots = {
  random: s => (s.rt = (s.rt || 0) - DT) < 0 ? (s.rt = 0.1 + Math.random() * 0.6, s.rh = !s.rh) : s.rh,
  always: () => true, never: () => false,
  openshut: s => { const h = nextShip(s); return !!h && h.T - s.t < 1.1 },
  openshutCarAware: s => { const h = nextShip(s), c = nextCar(s); if (!h || h.T - s.t > 1.1) return false; return !(c && c.mode === 1 && h.T - s.t > .7) },
  greedyArc: s => { const c = nextCar(s); return !!c && seek(s, bestA[0.06][c.k]) },
  shipOnly: s => { const h = nextShip(s); return !!h && seek(s, h.need + 0.05) },
  thoughtful: smart(0.06), daring: smart(0.02), careful: smart(0.12),
}
for (const d of [10, 15, 20, 25, 30, 35, 40, 45, 50]) bots['fixed' + d] = s => seek(s, d / D)
// human: sees the world 160 ms late but extrapolates it, aims with noise, cannot press or release for under 90 ms
const limit = {}; for (const k in VEH) { const ok = []; for (let a = 0.12; a < MAXA; a += 0.01) if (predict(VEH[k].v, a).ok) ok.push(a); let i = ok.length - 1; while (i && ok[i] - ok[i - 1] < 0.02) i--; limit[k] = [ok[i], ok[ok.length - 1]] }
function human(f, o = {}) { const LAG = o.lag ?? 0.16, NO = (o.noise ?? 3) / D, MIN = 0.09
  return s => {
    s.hq = s.hq || []; s.hq.push(s.a, s.w); const back = Math.round(LAG / DT) * 2, i = Math.max(0, s.hq.length - 2 - back)
    const c = nextCar(s), h = nextShip(s); let lo = 0, want = 0.25
    if (c) { if (s.aimFor !== c.id) { s.aimFor = c.id; const g = () => Math.random() + Math.random() + Math.random() - 1.5; s.noise = g() * NO * 1.4 } const [x, y] = limit[c.k]; want = (o.flat ? 0 : x + (y - x) * f) + s.noise }
    if (h && !o.blind) { const tt = h.T - 0.28 - s.t, req = h.need + 0.07; if (tt < Math.max(0, req - s.a) / 0.75 + 0.3) lo = req }
    if (lo > want) { if (c) { const tip = c.mode ? s.t + (10 - c.s) / c.u : c.T + 0.9; if (!(okAt(c, lo + 0.02)) && tip < h.T - 0.28) lo = 0 } want = Math.max(want, lo) }
    const bl = s.ships.find(q => q.k === 'blimp' && !q.done); if (bl && bl.T - s.t < 0.9) want = Math.min(want, CEIL - 0.06)
    const est = s.hq[i] + s.hq[i + 1] * (LAG + 0.1)
    s.hh = (s.hh || 0) + DT; const d = est < want; if (d !== s.hold && s.hh > MIN) { s.hh = 0; return d } return s.hold } }
for (const f of [0, 0.15, 0.3, 0.45, 0.6, 0.7, 0.8, 0.9, 1]) bots['human' + f] = human(f)
bots.humanFlat = human(0, { flat: 1 }); bots.humanNoShips = human(0.6, { blind: 1 }); bots.novice = human(0.5, { lag: 0.25, noise: 6 })
let H = []
function run(f, seed) { const s = new Sim(seed, globalThis.OPT || {}); let half = 0, n = 0; while (!s.over && s.t < 400) { s.hold = f(s); s.step(DT); n++; for (const e of s.ev) if (e.e === 'launch' || e.e === 'flat') { const b = e.e === 'flat' ? 0 : Math.min(7, Math.floor(e.o.ang * D / 10) + 1); H[b] = (H[b] || 0) + 1 }; if (s.a > 0.12 && s.a < MAXA - 0.1) half++; s.ev.length = 0 } return { p: s.score, t: s.t, st: s.st, c: s.cause, half: half / n } }
if (require.main === module) {
  console.log('limits', Object.keys(VEH).map(k => { const r = []; let on = false; for (let a = 0.1; a < MAXA; a += 0.01) { const o = predict(VEH[k].v, a).ok; if (o !== on) { r.push(Math.round(a * D)); on = o } } return k + ':' + r.join('-') }).join(' '), '| need', Object.keys(SHIP).map(k => k + ':' + Math.round(need(SHIP[k]) * D)).join(' '))
  const res = []
  for (const k in bots) { H = []; const R = []; for (let i = 0; i < N; i++) R.push(run(bots[k], i + 1)); const m = g => R.reduce((s, r) => s + g(r), 0) / N
    const c = {}; R.forEach(r => { const q = r.c ? r.c.type : 'alive'; c[q] = (c[q] || 0) + 1 })
    res.push({ k, p: m(r => r.p), med: R.map(r => r.p).sort((a, b) => a - b)[N >> 1], t: m(r => r.t), jumps: m(r => r.st.jumps), flat: m(r => r.st.flat), half: m(r => r.half), c: JSON.stringify(c), H: (x => { const t = x.reduce((a, b) => a + (b || 0), 0) || 1; return Array.from({ length: 8 }, (_, i) => Math.round(100 * (x[i] || 0) / t)).join(' ') })(H) }) }
  res.sort((a, b) => b.p - a.p); const top = res[0].p
  for (const r of res) console.log(r.k.padEnd(18), (r.p.toFixed(0)).padStart(7), (100 * r.p / top).toFixed(0).padStart(4) + '%', 'med', String(r.med).padStart(6), 't', r.t.toFixed(0).padStart(4), 'jumps', r.jumps.toFixed(1).padStart(6), 'flat', r.flat.toFixed(1).padStart(5), 'half', (r.half * 100).toFixed(0) + '%', r.c, 'launch% flat,0-10..60+:', r.H)
}
module.exports = { bots, run, smart, human }
