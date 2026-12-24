// Bot matches on the same rules as the page: node bots.js [matches per row]
const fs = require('fs'), path = require('path'), html = fs.readFileSync(path.join(__dirname, 'index.html'), 'utf8');
const SIM = new Function(html.match(/<script id="sim">([\s\S]*?)<\/script>/)[1] + ';return SIM')();
const N = +process.argv[2] || 200, { KEYS, ITEMS } = SIM;
const pickFrom = (S, f) => { const c = SIM.choices(S.sides[0]).filter(c => c.item); return c.length ? c[S.rnd() * c.length | 0] : null; };
const POLICY = {
  answer: S => SIM.bestBuy(S, 0, SIM.rivalItemsAfter(S), S.sides[0].gold),
  answerOwned: S => SIM.bestBuy(S, 0, S.sides[1].items, S.sides[0].gold),
  random: S => pickFrom(S),
  fixed: b => S => { const k = b.find(x => !S.sides[0].items.includes(x)); return k && S.sides[0].items.length < 3 ? { item: k } : null; },
};
function play(o, p0, p1) {
  const S = SIM.create(o); if (p1) S.sides[1].next = p1(S);
  while (S.phase !== 'over') { if (S.phase === 'bell') { const c = p0(S); if (c) SIM.buy(S, 0, c); if (p1) { S.sides[1].next = p1(S); S.sides[1].bluffed = true; } SIM.closeBell(S); if (p1) S.sides[1].next = null; } SIM.step(S, 1 / 30); S.events.length = 0; }
  return S;
}
const H = [['ram', 'reed'], ['reed', 'ram'], ['ram', 'ram'], ['reed', 'reed']];
const agg = rs => { const n = rs.length, m = f => rs.reduce((a, r) => a + f(r), 0) / n; return `win ${(100 * m(r => r.winner === 0)).toFixed(0)}%  len ${(m(r => r.t) / 60).toFixed(1)}m  kills ${m(r => r.sides[0].kills).toFixed(1)}-${m(r => r.sides[1].kills).toFixed(1)}  towers ${m(r => r.sides[0].towers).toFixed(1)}-${m(r => r.sides[1].towers).toFixed(1)}  shrines ${m(r => r.sides[0].shrines).toFixed(1)}-${m(r => r.sides[1].shrines).toFixed(1)}  bluffs ${m(r => +r.log.some(l => l.k === 'bluff')).toFixed(2)}  time-out ${(100 * m(r => r.how === 'time')).toFixed(0)}%`; };
module.exports = { SIM, POLICY, play, H, agg };
if (require.main === module) {
  let seed = 1; const t0 = Date.now(), run = (p0, p1, n = N, hs = H) => Array.from({ length: n }, (_, i) => play({ seed: seed++, heroes: hs[i % hs.length] }, p0, p1));
  console.log('PLAYER BOT AGAINST THE RIVAL (rival answers you)');
  for (const k of ['answer', 'answerOwned', 'random']) console.log(k.padEnd(13), agg(run(POLICY[k])));
  const rf = []; const builds = []; for (const a of KEYS) for (const b of KEYS) for (const c of KEYS) if (a !== b && b !== c && a !== c) builds.push([a, b, c]);
  for (let i = 0; i < N * 2; i++) { const b = builds[(i * 397) % builds.length]; const r = play({ seed: seed++, heroes: H[i % 4] }, POLICY.fixed(b)); r.b = b; rf.push(r); } console.log('fixed build  ', agg(rf));
  const pc = {}; for (const r of rf) for (const k in r.sides[1].plans) pc[k] = (pc[k] || 0) + r.sides[1].plans[k] / rf.length; console.log('rival plans per match', Object.entries(pc).map(([k, v]) => k + ' ' + v.toFixed(1)).join(', '));
  const ri = {}; for (const r of rf) for (const x of r.sides[1].spent) ri[x.item] = (ri[x.item] || 0) + 1 / rf.length; console.log('rival buys per match', Object.entries(ri).sort((a, b) => b[1] - a[1]).map(([k, v]) => k + ' ' + v.toFixed(2)).join(', '));
  console.log('\nBOTH SIDES RANDOM, item balance'); const rr = run(POLICY.random, S => { const s = S.sides[1], c = SIM.choices(s).filter(c => c.item); return c.length ? c[S.rnd() * c.length | 0] : null; }, N * 6);
  console.log('mirror side bias', agg(rr)); const it = {}, hw = {}, pr = {}, tm = {};
  for (const r of rr) for (const s of [0, 1]) { const S = r.sides[s], w = +(r.winner === s); if (S.hero !== r.sides[1 - s].hero) (hw[S.hero] ||= []).push(w); for (const k of S.items) { (it[k] ||= []).push(w); (tm[k] ||= []).push(S.towers); } const l = [...S.items].sort(); for (let i = 0; i < l.length; i++) for (let j = i + 1; j < l.length; j++) (pr[l[i] + '+' + l[j]] ||= []).push(w); }
  const p = a => (100 * a.reduce((x, y) => x + y, 0) / a.length).toFixed(0);
  console.log('hero win rate', Object.entries(hw).map(([k, v]) => k + ' ' + p(v) + '%').join(', ')); console.log('win rate when owned', KEYS.map(k => k + ' ' + p(it[k])).join(', '));
  const ps = Object.entries(pr).map(([k, v]) => [k, +p(v), v.length]).sort((a, b) => b[1] - a[1]); console.log('best pairs', ps.slice(0, 5).map(x => x.join(' ')).join(', '), '| worst', ps.slice(-3).map(x => x.join(' ')).join(', '));
  console.log(((Date.now() - t0) / 1000).toFixed(0) + 's');
}
