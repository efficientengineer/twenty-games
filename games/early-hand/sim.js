// node sim.js [runs]: kill-test bots over the real rules in index.html
const fs = require('fs')
const src = fs.readFileSync(__dirname + '/index.html', 'utf8').match(/<script id="core">([\s\S]*?)<\/script>/)[1]
const C = new Function(src + ';return{RIVALS,rng,newRun,rival,late,fallMs,prior,makeHand,gainOf,resolve,A0,A1,G0,G1,REV}')()
const N = 50, LAT = +process.env.LAT || 300, MISS = +(process.env.MISS || .2)
let R = Math.random, W = 0 // W: how much the planner values points on top of ground
// what the bot believes it sees at u: 0 fist, 1 half (index+middle), 2 open
function view(h, u, fooled) {
  if (u >= h.b) return 2
  if (u >= h.a) return 1
  if (fooled && u >= h.bluff && u < h.bluff + .16) return h.kind ? 2 : 1
  return 0
}
// best throw for belief p; null-safe argmax over the three signs
function bestThrow(run, p, e) {
  let b = -9, s = 0
  for (let m = 0; m < 3; m++) { let v = 0; for (let t = 0; t < 3; t++) { const g = C.gainOf(run, m, (m - t + 3) % 3, e); v += p[t] * (g + (g > 0 ? W * g : 0)) } if (v > b) { b = v; s = m } }
  return [b, s]
}
const norm = p => { const s = p[0] + p[1] + p[2] || 1; return p.map(x => x / s) }
const fistP = (p, u) => { const q = Math.min(1, Math.max(0, (C.A1 - u) / (C.A1 - C.A0))); return norm([p[0] + 1e-9, p[1] * q, p[2] * q]) }
const halfP = (p, s) => { const q = Math.min(1, Math.max(0, (C.G1 - s) / (C.G1 - C.G0))); return norm([0, p[1] * (1 - C.REV) * q, p[2] + 1e-9]) }
function solve(run, lat) { // optimal stopping: act[state] = sign or -1 (wait)
  const p = C.prior(run), du = 1 / N, E = u => Math.max(0, 1 - u - lat)
  const H = [], F = []
  const open = u => bestThrow(run, [0, 1, 0], E(u))[0]
  for (let i = N; i >= 0; i--) {
    H[i] = []
    for (let s = 0; s <= i; s++) {
      const q = halfP(p, s * du), [v, m] = bestThrow(run, q, E(i * du)); let w = -9
      if (i < N) { const q2 = halfP(p, (s + 1) * du), haz = q[1] ? Math.min(1, Math.max(0, 1 - (q[2] / q2[2]))) : 0; w = haz * open((i + 1) * du) + (1 - haz) * H[i + 1][s + 1].v }
      H[i][s] = { v: Math.max(v, w), m: v >= w ? m : -1 }
    }
    const q = fistP(p, i * du), [v, m] = bestThrow(run, q, E(i * du)); let w = -9
    if (i < N) {
      const q2 = fistP(p, (i + 1) * du), still = q[0] / q2[0], mv = 1 - still, tot = q[1] + q[2] || 1, rv = q[1] / tot * C.REV
      w = still * F[i + 1].v + mv * (rv * open((i + 1) * du) + (1 - rv) * H[i + 1][0].v)
    }
    F[i] = { v: Math.max(v, w), m: v >= w ? m : -1 }
  }
  return { F, H }
}
const pick = (run, p, u) => bestThrow(run, p, 1 - u)[1]
const belief = (run, st, u, since) => st == 2 ? [0, 1, 0] : st == 1 ? halfP(C.prior(run), since) : fistP(C.prior(run), u)
const flat = (st, u, s) => st == 2 ? [0, 1, 0] : st == 1 ? halfP([1/3,1/3,1/3], s) : fistP([1/3,1/3,1/3], u)
const bots = {
  random: () => { const t = R(), m = R() * 3 | 0; return (st, u) => u >= t ? m : -1 },
  mash: () => () => R() * 3 | 0,
  onlyRock: () => () => 0,
  never: () => () => -1,
  certain: () => (st, u, s) => st == 2 ? 2 : st == 1 ? (s >= .32 ? 0 : -1) : u >= .5 ? 1 : -1,
  firstMove: () => (st, u) => st ? 2 : u >= .4 ? 1 : -1, // any finger moves -> scissors (win or tie), else paper
  greedy: () => (st, u, s, run) => { const p = belief(run, st, u, s); return Math.max(...p) >= .6 ? [1, 2, 0][p.indexOf(Math.max(...p))] : -1 },
  habit: run => { const p = C.prior(run); const m = pick(run, p, 0); return () => m },
  think: (run, h) => { W = +(process.env.W || .4); const S = solve(run, LAT / h.T); W = 0; return (st, u, s) => { const i = Math.min(N, Math.round(u * N)); return st == 2 ? 2 : st == 1 ? S.H[i][Math.min(i, Math.round(s * N))].m : S.F[i].m } },
}
for (const t of [.1, .15, .2, .25, .3, .35, .4, .45, .5, .6]) bots['fixed' + t] = () => (st, u, s, run) => u >= t ? pick(run, belief(run, st, u, s), u) : -1
for (const t of [.1, .2, .3, .4, .5]) bots['move/' + t] = () => (st, u) => st == 2 ? 2 : st == 1 ? 2 : u >= t ? 1 : -1
for (const t of [.5, .55, .6, .65, .7, .75, .8, .9]) bots['sure' + t] = () => (st, u, s, run) => { const p = belief(run, st, u, s), x = Math.max(...p); return x >= t ? [1, 2, 0][p.indexOf(x)] : -1 }
for (const t of [.6, .7, .8]) bots['handOnly' + t] = () => (st, u, s) => { const p = flat(st, u, s), x = Math.max(...p); return x >= t ? [1, 2, 0][p.indexOf(x)] : -1 }
const blind = { random: 1, mash: 1, onlyRock: 1, habit: 1 }
function play(bot, seed, stats, setup) {
  const run = C.newRun(seed, false); let ms = 0
  R = C.rng(seed ^ 0x55555); if (setup) setup(run)
  while (run.throws < 600) {
    const h = C.makeHand(run), f = bots[bot](run, h), fooled = R() < MISS
    let since = -1, m = -1, u = 0
    for (let i = 0; i <= N; i++) { u = i / N; const st = view(h, u, fooled); if (st == 1) { if (since < 0) since = u } else since = -1; m = f(st, u, since < 0 ? 0 : u - since, run); if (m >= 0) break }
    if (m >= 0) u += blind[bot] ? 0 : Math.max(.3, 1 + (R() + R() - 1) * .3) * LAT / h.T
    if (u > 1.04) m = -1
    const o = C.resolve(run, h, m, Math.min(1, u)); ms += Math.min(1, u) * h.T + 750
    if (stats) { stats.u.push(u); stats.m[m] = (stats.m[m] || 0) + 1; stats.r[o.res]++; stats.tot++ }
    if (o.dead) break
  }
  return { score: run.score, n: run.n, throws: run.throws, s: ms / 1000 }
}
function table(runs, setup, only) {
  const out = []
  for (const b of only || Object.keys(bots)) {
    const st = { u: [], m: {}, r: [0, 0, 0], tot: 0 }, a = []
    for (let i = 0; i < runs; i++) a.push(play(b, i * 7919 + 1 + +(process.env.SEED || 0), st, setup))
    const mean = k => a.reduce((x, y) => x + y[k], 0) / runs, sc = a.map(x => x.score).sort((x, y) => x - y)
    const mu = st.u.reduce((x, y) => x + y, 0) / st.tot, sd = Math.sqrt(st.u.reduce((x, y) => x + (y - mu) ** 2, 0) / st.tot)
    out.push({ bot: b, score: Math.round(mean('score')), median: sc[runs >> 1], rivals: +mean('n').toFixed(1), throws: Math.round(mean('throws')), secs: Math.round(mean('s')), win: +(st.r[1] / st.tot).toFixed(2), tie: +(st.r[0] / st.tot).toFixed(2), u: +mu.toFixed(2), uSd: +sd.toFixed(2), topSign: +(Math.max(...Object.values(st.m)) / st.tot).toFixed(2) })
  }
  const best = Math.max(...out.map(x => x.score)); out.forEach(x => x.pct = Math.round(100 * x.score / best)); return out.sort((a, b) => b.score - a.score)
}
module.exports = { C, table, solve }
if (require.main == module) console.log(table(+process.argv[2] || 1000, null, process.argv[3] && process.argv[3].split(',')).map(x => Object.values(x).map(v => String(v).padStart(9)).join('')).join('\n'))
