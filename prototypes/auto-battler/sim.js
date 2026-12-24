// node sim.js [lobbies] : balance report for the rules inside index.html
const fs = require('fs'), path = require('path');
const html = process.env.RULES || path.join(__dirname, 'index.html');
let src = fs.readFileSync(html, 'utf8'); if (html.endsWith('.html')) src = src.match(/<script id="rules">([\s\S]*?)<\/script>/)[1];
const R = new Function(src + ';return {TUNE,U,TK,RIVALS,playMatch,tribeCount,RNG,odds,fight,mk}')();
module.exports = R;
const avg = a => a.reduce((x, y) => x + y, 0) / (a.length || 1), f = x => x.toFixed(2), pc = x => (100 * x).toFixed(0) + '%';
function rivals(n, o, seed = 1) {
  const names = [...Object.keys(R.RIVALS), 'you'], P = {}; names.forEach(k => P[k] = []); let rounds = [], tri = 0, lead = 0, unitWin = {}, sets = 0;
  for (let i = 0; i < n; i++) { let l8 = -1; const m = R.playMatch(seed + i, names.map(k => R.RIVALS[k] || R.RIVALS.steady), { ...o, each: m => { if (m.round === 8) l8 = m.seats.reduce((b, s) => s.hp > b.hp ? s : b).i; } }); m.seats.forEach((s, j) => { P[names[j]].push(s.place); if (s.place === 1) { if (j === l8) lead++; if (R.TK.some(t => R.tribeCount(s.board, t) >= 4)) sets++; new Set(s.board.map(u => u.id)).forEach(id => unitWin[id] = (unitWin[id] || 0) + 1); } }); rounds.push(m.round); tri += m.stats.triples / 8; }
  rounds.sort((a, b) => a - b); return { P, rounds, tri: tri / n, lead: lead / n, unitWin, sets: sets / n, n };
}
function tribes(n, o, seed = 9e5) { // two seats forced on each tribe
  const P = {}; R.TK.forEach(t => P[t] = []); for (let i = 0; i < n; i++) { const m = R.playMatch(seed + i, [...R.TK, ...R.TK].map(t => ({ ...R.RIVALS.steady, fix: t, loy: 1, fav: 3 })), o); m.seats.forEach((s, j) => P[R.TK[j % 4]].push(s.place)); } return P;
}
function committed(n, o, seed = 5e5) { const A = [], B = []; for (let i = 0; i < n; i++) { const m = R.playMatch(seed + i, [0, 1, 2, 3, 4, 5, 6, 7].map(j => j % 2 ? { ...R.RIVALS.magpie } : { ...R.RIVALS.steady, loy: 1, fav: 2 }), o); m.seats.forEach((s, j) => (j % 2 ? B : A).push(s.place)); } return [A, B]; }
R.rivals = rivals; R.tribes = tribes; R.committed = committed;
if (require.main === module) {
  const n = +process.argv[2] || 2000, o = { salvage: process.argv[3] === 'salvage' }, line = (k, p) => console.log(k.padEnd(12), f(avg(p)), 'wins', pc(p.filter(x => x === 1).length / p.length), 'top4', pc(p.filter(x => x <= 4).length / p.length));
  console.log(`${n} lobbies, salvage ${o.salvage}`); const r = rivals(n, o); for (const k in r.P) line(k, r.P[k]);
  console.log('rounds median', r.rounds[n / 2 | 0], 'p5', r.rounds[n * .05 | 0], 'p95', r.rounds[n * .95 | 0], 'triples/seat', f(r.tri), 'round-8 leader wins', pc(r.lead), 'winner has a set', pc(r.sets));
  console.log('on winning boards:', Object.keys(R.U).filter(k => !R.U[k].tok).map(k => k + ' ' + pc((r.unitWin[k] || 0) / n)).join(', '));
  console.log('-- two seats per tribe'); const t = tribes(n, o); for (const k in t) line(k, t[k]);
  const [a, b] = committed(n, o); console.log('-- committed against mixed'); line('committed', a); line('mixed', b);
}
