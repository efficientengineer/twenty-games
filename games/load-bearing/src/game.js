const $ = id => document.getElementById(id), cv = $('c'), g = cv.getContext('2d', { alpha: false });
const CREAM = '#fff0d4', INK = '#2a1f45', TEAL = '#17b3a6', YEL = '#ffc42e', VIO = '#7b5bf2', RED = '#ff3b2f';
const UNLOCK = [
  ['wide', 2, 'Long floors', 'one break, everything'], ['anvil', 5, 'Anvil', 'survives one crash'], ['ice', 8, 'Ice', 'melts in four'],
  ['keg', 12, 'Powder keg', 'falls, then explodes'], ['glass', 16, 'Glass floors', 'only blows count'], ['hinge', 20, 'Hinged floors', 'tips sideways'],
];
let save = { best: 0, mute: false, shake: !matchMedia('(prefers-reduced-motion: reduce)').matches, days: [], day: '', dayBest: 0 };
try { Object.assign(save, JSON.parse(localStorage.getItem('load-bearing') || '{}')); } catch (e) {}
const keep = () => { try { localStorage.setItem('load-bearing', JSON.stringify(save)); } catch (e) {} };
const today = () => { const d = new Date(); return d.getFullYear() + '-' + String(d.getMonth() + 1).padStart(2, '0') + '-' + String(d.getDate()).padStart(2, '0'); };

let s, aim = W / 2, cab = W / 2, want = false, paused = false, daily = false, crashes = [], ended = false, runDay = '';
let hold = 0, shake = 0, punch = 0, clock = 0, danger = 0, pop = { n: 0, t: 0, x: 0, y: 0 };
function start(d) {
  daily = d; runDay = today(); const on = {}; for (const u of UNLOCK) if (daily || save.best >= u[1]) on[u[0]] = 1;
  let seed = Math.random() * 1e9 | 0; if (daily) { seed = 7; for (const c of runDay) seed = Math.imul(seed, 31) + c.charCodeAt(0) | 0; }
  s = makeSim(seed, { on }); crashes = []; ended = false; want = false; pop.t = 0; danger = 0; hold = 0; $('end').classList.remove('on');
}

// ---------- sound
let ac, out, noise, nextBeat = 0, beat = 0;
function wake() {
  if (!ac) {
    ac = new (window.AudioContext || window.webkitAudioContext)(); out = ac.createDynamicsCompressor(); const v = ac.createGain(); v.gain.value = 0.8; out.connect(v); v.connect(ac.destination);
    noise = ac.createBuffer(1, ac.sampleRate, ac.sampleRate); const d = noise.getChannelData(0); for (let i = 0; i < d.length; i++) d[i] = Math.random() * 2 - 1; nextBeat = ac.currentTime + 0.1;
  }
  if (ac.state !== 'running') ac.resume();
}
function tone(f, len, vol, type = 'sine', to = f, at = 0) {
  if (!ac || save.mute) return; const t = at || ac.currentTime, o = ac.createOscillator(), a = ac.createGain();
  o.type = type; o.frequency.setValueAtTime(f, t); o.frequency.exponentialRampToValueAtTime(Math.max(20, to), t + len); a.gain.setValueAtTime(vol, t); a.gain.exponentialRampToValueAtTime(0.001, t + len); o.connect(a); a.connect(out); o.start(t); o.stop(t + len);
}
function hiss(len, vol, f, q = 1, at = 0) {
  if (!ac || save.mute) return; const t = at || ac.currentTime, n = ac.createBufferSource(), b = ac.createBiquadFilter(), a = ac.createGain();
  n.buffer = noise; b.type = 'bandpass'; b.frequency.value = f; b.Q.value = q; a.gain.setValueAtTime(vol, t); a.gain.exponentialRampToValueAtTime(0.001, t + len); n.connect(b); b.connect(a); a.connect(out); n.start(t, Math.random() * 0.5); n.stop(t + len);
}
const SCALE = [0, 3, 5, 7, 10, 12, 15, 17, 19, 22, 24], note = n => 110 * Math.pow(2, n / 12);
const BASS = [0, -1, 0, -1, 7, -1, 5, 3, 0, -1, 0, -1, 10, -1, 7, 5];
function music() {
  if (!ac || save.mute || paused || ac.state !== 'running') { if (ac) nextBeat = Math.max(nextBeat, ac.currentTime); return; }
  while (nextBeat < ac.currentTime + 0.12) {
    const b = beat % 16, n = BASS[b]; if (n >= 0) tone(note(n - 12), 0.22, 0.16, 'triangle', note(n - 12), nextBeat);
    if (b % 4 === 2) hiss(0.04, 0.05, 7000, 1, nextBeat);
    if (danger > 0.35 && b % 2 === 0) tone(note(b % 4 ? 13 : 12), 0.1, 0.06 * danger, 'square', note(12), nextBeat);
    beat++; nextBeat += 0.145;
  }
}

// ---------- bits
const BITS = Array.from({ length: 260 }, () => ({ t: 0, x: 0, y: 0, vx: 0, vy: 0, a: 0, va: 0, w: 0, h: 0, c: '' })); let bi = 0;
function bit(x, y, vx, vy, w, h, c, t) { const b = BITS[bi++ % BITS.length]; b.x = x; b.y = y; b.vx = vx; b.vy = vy; b.w = w; b.h = h; b.c = c; b.t = t; b.a = Math.random() * 6; b.va = (Math.random() - 0.5) * 14; }
const R = (a, b) => a + Math.random() * (b - a);
const TONE = { clock: YEL, tv: TEAL, globe: TEAL, dresser: VIO, safe: INK, anvil: INK, keg: YEL, ice: CREAM };
const TH = [0, 0.24, 0.4, 0.58], WOOD = { wood: YEL, glass: TEAL, hinge: VIO };
function events() {
  for (const e of s.ev) {
    if (e.e === 'land') { const v = Math.min(1, e.v / 18), m = e.k.m; tone(150 - m * 14, 0.12 + m * 0.02, 0.25 * v + 0.05, 'sine', 45); hiss(0.05, 0.12 * v, 900 - m * 90); squash(e.k, v); }
    else if (e.e === 'thud') { tone(120 - e.k.m * 10, 0.1, 0.1, 'sine', 50); squash(e.k, 0.5); }
    else if (e.e === 'snap') {
      const p = e.p, n = e.chain, x = (p.x0 + p.x1) / 2, w = p.x1 - p.x0; crashes[crashes.length - 1] = n;
      hold = Math.max(hold, Math.min(0.11, 0.035 + n * 0.015)); shake = Math.min(1, shake + 0.22 + n * 0.09); punch = Math.min(1, 0.3 + n * 0.12);
      tone(note(SCALE[Math.min(10, n - 1)] + 12), 0.3, 0.22, 'triangle'); tone(note(SCALE[Math.min(10, n - 1)] + 19), 0.4, 0.1, 'sine');
      tone(95, 0.3, 0.45, 'sine', 32); hiss(0.09, 0.5, p.type === 'glass' ? 5200 : 1700, 0.8); hiss(0.25, 0.16, 420, 0.7);
      for (let i = 0; i < 8 + w * 2; i++) bit(R(p.x0, p.x1), p.y + 0.3, R(-4, 4), R(-7, 2), R(0.15, 0.6), R(0.08, 0.2), WOOD[p.type], R(0.5, 1));
      if (n > 2) { pop.n = n; pop.t = 1.1; pop.x = x < 4.5 ? x + 3 : x - 3; // beside the crash, not over it
        pop.y = p.y; }
    } else if (e.e === 'smash') {
      const q = e.k.body.getPosition(), c = TONE[e.k.kind]; hiss(0.16, 0.2, 2400 - e.k.m * 200, 0.6);
      for (let i = 0; i < 7; i++) bit(q.x + R(-0.3, 0.3), q.y + R(-0.3, 0.3), R(-5, 5), R(-8, -1), R(0.12, 0.35), R(0.12, 0.3), i & 1 ? c : CREAM, R(0.35, 0.7));
      if (KIND[e.k.kind].boom) { tone(70, 0.5, 0.5, 'sine', 25); hiss(0.4, 0.4, 300, 0.4); shake = 1; for (let i = 0; i < 14; i++) bit(q.x, q.y, R(-9, 9), R(-11, 3), 0.35, 0.35, i & 1 ? YEL : CREAM, R(0.3, 0.6)); }
    } else if (e.e === 'melt') { const q = e.k.body.getPosition(); tone(900, 0.2, 0.06, 'sine', 400); for (let i = 0; i < 8; i++) bit(q.x + R(-0.5, 0.5), q.y + R(-0.4, 0.4), R(-1, 1), R(-2, 1), 0.16, 0.16, TEAL, 0.5); }
    else if (e.e === 'clang') { tone(620, 0.5, 0.14, 'square', 600); tone(931, 0.4, 0.08, 'sine'); }
    else if (e.e === 'over') lose();
  }
  s.ev.length = 0;
}
const squash = (k, v) => { k.sq = Math.min(0.28, v * 0.28); };
function lose() {
  want = false; shake = save.shake ? 0.7 : 0; tone(330, 0.7, 0.22, 'sawtooth', 60); tone(80, 0.5, 0.4, 'sine', 30); hiss(0.3, 0.3, 700, 0.6);
  const d = s.depth(), old = save.best, top = Math.max(0, ...crashes.map(c => c || 0)); if (d > save.best) save.best = d;
  if (daily) { if (save.day !== runDay) { save.day = runDay; save.dayBest = 0; } save.dayBest = Math.max(save.dayBest, d); if (!save.days.includes(runDay)) save.days.push(runDay); }
  keep(); const fresh = UNLOCK.filter(u => old < u[1] && save.best >= u[1]), nxt = UNLOCK.find(u => save.best < u[1]);
  $('eb').textContent = 'B' + d;
  $('es').textContent = (daily ? 'today B' + save.dayBest + ' · ' + save.days.length + (save.days.length === 1 ? ' day' : ' days') : d > old ? 'new best' : 'best B' + save.best) + '\nbiggest crash ' + top; $('es').style.whiteSpace = 'pre-line';
  $('en').innerHTML = fresh.map(u => `<div class="new"><b>${u[2]}</b><span>${u[3]}</span></div>`).join('') || (nxt ? `<p>B${nxt[1]} adds: ${nxt[2].toLowerCase()}</p>` : '');
  $('mode').textContent = $('mode2').textContent = daily ? 'Endless' : 'Daily'; $('share').textContent = 'Share';
  setTimeout(() => { if (s.over) { ended = true; $('end').classList.add('on'); } }, 650);
}
function shareText() {
  const bars = ' ▁▂▃▄▅▆▇█', c = crashes.map(n => n ? bars[Math.min(8, n)] : '·').join('').replace(/(.{16})/g, '$1\n').trim();
  return `Load-Bearing ${daily ? runDay : 'endless'}\nB${s.depth()} · biggest crash ${Math.max(0, ...crashes.map(c => c || 0))}\n${c}`;
}

// ---------- input
let S = 40, ox = 0, vw = 0, vh = 0, OFF = 3.45;
const toX = e => (e.clientX * cv.width / innerWidth - ox) / S;
const drop = () => {
  wake(); if (paused) return; if (s.over) { if (ended) start(daily); return; }
  if (!s.ready()) { want = true; return; }
  want = false; s.drop(aim); crashes.push(0); tone(300, 0.07, 0.07, 'triangle', 200);
};
const clamp = () => { const h = s.half(s.q[0]); aim = Math.max(h, Math.min(W - h, aim)); };
let down = false;
cv.onpointermove = e => { if (e.pointerType === 'mouse' || down) aim = toX(e); };
cv.onpointerdown = e => { wake(); if (e.button) return; down = true; try { cv.setPointerCapture(e.pointerId); } catch (_) {} aim = toX(e); };
cv.onpointerup = e => { if (!down) return; down = false; if (!s.over) aim = toX(e); clamp(); drop(); };
cv.onpointercancel = () => { down = false; };
const keys = {};
onkeydown = e => {
  const k = e.key; if (k === 'ArrowLeft' || k === 'a') keys.l = 1; else if (k === 'ArrowRight' || k === 'd') keys.r = 1;
  else if (k === 'p' || k === 'Escape') { pause(!paused); return; } else if (k === 'm') { $('mute').click(); return; }
  else if ((k === ' ' || k === 'Enter' || k === 'ArrowDown') && !e.repeat) { if (document.activeElement.tagName === 'BUTTON' && document.activeElement.offsetParent && (paused || ended) && k !== 'ArrowDown') return; if (!paused) drop(); } else return;
  if (k !== 'Tab') e.preventDefault();
};
onkeyup = e => { const k = e.key; if (k === 'ArrowLeft' || k === 'a') keys.l = 0; if (k === 'ArrowRight' || k === 'd') keys.r = 0; };
function pause(on) { paused = on; $('menu').classList.toggle('on', on); if (on) sheet(); else document.activeElement.blur(); }
function sheet() {
  $('mute').textContent = save.mute ? 'Sound off' : 'Sound on'; $('shake').textContent = save.shake ? 'Shake on' : 'Shake off'; $('mode2').textContent = daily ? 'Endless' : 'Daily';
  $('list').innerHTML = UNLOCK.map(u => `<li class="${save.best >= u[1] ? '' : 'no'}"><b>${u[2]}</b><span>${save.best >= u[1] ? u[3] : 'reach B' + u[1]}</span></li>`).join('');
}
$('pause').onclick = () => { wake(); pause(!paused); }; $('resume').onclick = () => pause(false);
$('mute').onclick = () => { save.mute = !save.mute; keep(); sheet(); }; $('shake').onclick = () => { save.shake = !save.shake; keep(); sheet(); };
$('again').onclick = e => { e.target.blur(); wake(); start(daily); }; $('mode').onclick = $('mode2').onclick = e => { e.target.blur(); wake(); pause(false); start(!daily); };
$('share').onclick = async () => {
  const t = shareText();
  if (navigator.share && matchMedia('(pointer:coarse)').matches) try { await navigator.share({ text: t }); return; } catch (e) { if (e.name === 'AbortError') return; }
  try { await navigator.clipboard.writeText(t); $('share').textContent = 'Copied'; } catch (e) { $('en').innerHTML = '<textarea readonly rows="6"></textarea>'; const x = $('en').firstChild; x.value = t; x.select(); }
};
document.onvisibilitychange = () => { if (document.hidden && !s.over) pause(true); };

// ---------- drawing (world units)
const rooms = [];
function size() {
  const d = Math.min(2, devicePixelRatio || 1); vw = cv.width = Math.round(innerWidth * d); vh = cv.height = Math.round(innerHeight * d);
  S = Math.min(vw / 9.5, vh / 17); ox = (vw - W * S) / 2;
  for (let i = 0; i < 4; i++) { const c = rooms[i] = rooms[i] || document.createElement('canvas'); c.width = Math.ceil(W * S); c.height = Math.ceil(GAP * S) + 1; const x = c.getContext('2d'); x.scale(S, S); room(x, i); }
}
const box = (x, X, Y, w, h, c) => { x.fillStyle = c; x.fillRect(X, Y, w, h); };
function room(x, i) {
  box(x, 0, 0, W, 4, CREAM); x.globalAlpha = [0.3, 0.3, 0.26, 0.45][i]; box(x, 0, 0, W, 4, [YEL, TEAL, VIO, YEL][i]); x.globalAlpha = 0.16; x.fillStyle = [YEL, TEAL, VIO, YEL][i];
  if (i === 0) for (let a = 0; a < 18; a += 2) x.fillRect(a * 0.5, 0, 0.5, 4);
  if (i === 1) for (let a = 0; a < 12; a++) for (let b = 0; b < 4; b++) { x.beginPath(); x.arc(a * 0.8 + (b & 1) * 0.4, b * 0.85 + 0.3, 0.14, 0, 7); x.fill(); }
  if (i === 2) for (let a = -4; a < 12; a++) { x.beginPath(); x.moveTo(a, 0); x.lineTo(a + 0.35, 0); x.lineTo(a + 3.55, GAP); x.lineTo(a + 3.2, GAP); x.fill(); }
  if (i === 3) for (let b = 0; b < 5; b++) x.fillRect(0, b * 0.8, W, 0.4);
  x.globalAlpha = 0.5; const fr = (X, Y, w, h) => { box(x, X, Y, w, h, INK); box(x, X + 0.08, Y + 0.08, w - 0.16, h - 0.16, CREAM); };
  if (i === 0) { fr(1, 0.8, 1.3, 1.5); box(x, 1.6, 0.8, 0.08, 1.5, INK); fr(6.6, 0.8, 1.3, 1.5); box(x, 7.2, 0.8, 0.08, 1.5, INK); }
  if (i === 1) { fr(3.9, 0.7, 1.2, 0.9); fr(7, 1, 0.8, 1); x.fillStyle = TEAL; x.beginPath(); x.arc(4.5, 1.2, 0.25, 0, 7); x.fill(); }
  if (i === 2) { box(x, 1.45, 0, 0.06, 0.6, INK); x.fillStyle = INK; x.beginPath(); x.moveTo(1.1, 1); x.lineTo(1.3, 0.55); x.lineTo(1.65, 0.55); x.lineTo(1.85, 1); x.fill(); fr(5.4, 0.9, 2.2, 0.9); }
  if (i === 3) { fr(4, 0.7, 1, 1.5); box(x, 4.46, 0.7, 0.08, 1.5, INK); box(x, 7.45, 0, 0.06, 0.6, INK); x.fillStyle = INK; x.beginPath(); x.arc(7.48, 0.8, 0.28, 0, 7); x.fill(); }
}
const rr = (x, y, w, h, r) => { g.beginPath(); g.roundRect(x, y, w, h, r); };
const LW = 0.075;
function thing(kind, x, y, a, sx = 1, sy = 1, edge = INK, o) {
  const K = KIND[kind]; g.save(); g.translate(x, y); if (sx !== 1) { const b = K.r || K.h / 2; g.translate(0, b); g.scale(sx, sy); g.translate(0, -b); } g.rotate(a); g.lineWidth = edge === INK ? LW : 0.16; g.strokeStyle = edge; g.fillStyle = TONE[kind];
  if (K.r) { g.beginPath(); g.arc(0, 0, K.r - 0.03, 0, 7); g.fill(); g.stroke(); } else if (kind === 'anvil') { g.beginPath(); g.moveTo(-0.54, -0.33); g.lineTo(0.54, -0.33); g.lineTo(0.3, 0.02); g.lineTo(0.42, 0.33); g.lineTo(-0.42, 0.33); g.lineTo(-0.3, 0.02); g.closePath(); g.fill(); g.stroke(); } else { rr(-K.w / 2 + 0.03, -K.h / 2 + 0.03, K.w - 0.06, K.h - 0.06, 0.12); if (kind === 'ice') g.globalAlpha = 0.85; g.fill(); g.globalAlpha = 1; g.stroke(); }
  g.lineWidth = LW * 0.8; g.strokeStyle = INK;
  if (kind === 'clock') { g.fillStyle = CREAM; g.beginPath(); g.arc(0, 0, 0.23, 0, 7); g.fill(); g.beginPath(); g.moveTo(0, -0.15); g.lineTo(0, 0); g.lineTo(0.11, 0.05); g.stroke(); }
  else if (kind === 'globe') { g.strokeStyle = CREAM; g.beginPath(); g.ellipse(0, 0, 0.2, 0.43, 0, 0, 7); g.moveTo(-0.44, 0); g.lineTo(0.44, 0); g.stroke(); }
  else if (kind === 'tv') { g.fillStyle = CREAM; rr(-0.32, -0.3, 0.64, 0.45, 0.1); g.fill(); g.stroke(); g.fillStyle = INK; g.fillRect(-0.28, 0.24, 0.1, 0.1); g.fillRect(-0.1, 0.24, 0.38, 0.1); }
  else if (kind === 'dresser') { g.strokeStyle = CREAM; for (let i = -1; i < 2; i++) { g.strokeRect(-0.56, i * 0.32 - 0.12, 1.12, 0.24); g.fillStyle = YEL; g.fillRect(-0.1, i * 0.32 - 0.04, 0.2, 0.08); } }
  else if (kind === 'safe') { g.strokeStyle = CREAM; g.strokeRect(-0.36, -0.36, 0.72, 0.72); g.fillStyle = YEL; g.beginPath(); g.arc(0, 0, 0.17, 0, 7); g.fill(); g.strokeStyle = INK; g.beginPath(); g.moveTo(-0.1, 0); g.lineTo(0.1, 0); g.moveTo(0, -0.1); g.lineTo(0, 0.1); g.stroke(); }
  else if (kind === 'anvil') { g.fillStyle = CREAM; g.fillRect(-0.4, -0.27, 0.8, 0.08); }
  else if (kind === 'keg') { g.fillStyle = INK; g.fillRect(-0.46, -0.2, 0.92, 0.1); g.fillRect(-0.46, 0.12, 0.92, 0.1); g.beginPath(); g.moveTo(0, -0.47); g.quadraticCurveTo(0.06, -0.66, 0.2, -0.6); g.stroke(); g.fillStyle = CREAM; g.beginPath(); g.arc(0.2, -0.6, 0.08 + Math.sin(clock * 30) * 0.03, 0, 7); g.fill(); }
  else if (kind === 'ice') { g.globalAlpha = 0.45; g.fillStyle = TEAL; const left = o ? Math.max(0, 1 - (s.drops - o.at) / 5) : 1; g.fillRect(-0.45, 0.45 - 0.9 * left, 0.9, 0.9 * left); g.globalAlpha = 1; g.strokeStyle = CREAM; g.beginPath(); g.moveTo(-0.3, 0.1); g.lineTo(0.05, -0.3); g.stroke(); }
  if (o && o.fell) { g.strokeStyle = kind === 'safe' || kind === 'anvil' ? CREAM : INK; g.lineWidth = 0.06; g.beginPath(); g.moveTo(-0.3, -0.25); g.lineTo(-0.02, -0.05); g.lineTo(-0.12, 0.12); g.lineTo(0.25, 0.3); g.stroke(); }
  g.restore();
}
const sagAt = (p, x) => { const u = (x - p.x0) / (p.x1 - p.x0); return u < 0 || u > 1 ? 0 : p.vis * 4 * u * (1 - u); };
function plank(p, hint, near) {
  const r = Math.min(1, p.load / p.S), th = TH[p.tier], x0 = p.x0 + 0.05, x1 = p.x1 - 0.05, mx = (x0 + x1) / 2, y = p.y - PT / 2, j = r > 0.72 ? Math.sin(clock * 70) * 0.035 * (r - 0.6) * 3 : 0, d = p.vis * 2 + j;
  g.fillStyle = INK; g.beginPath(); g.moveTo(p.x0, y); g.lineTo(p.x0 + 0.42, y + th + 0.02); g.lineTo(p.x0, y + th + 0.45); g.moveTo(p.x1, y); g.lineTo(p.x1 - 0.42, y + th + 0.02); g.lineTo(p.x1, y + th + 0.45); g.fill();
  g.beginPath(); g.moveTo(x0, y); g.quadraticCurveTo(mx, y + d, x1, y); g.lineTo(x1, y + th); g.quadraticCurveTo(mx, y + th + d, x0, y + th); g.closePath();
  g.lineJoin = 'round'; if (near > 0) { g.strokeStyle = RED; g.lineWidth = 0.26 * near; g.stroke(); }
  if (p.type === 'glass') g.globalAlpha = 0.55; g.fillStyle = WOOD[p.type]; g.fill(); g.globalAlpha = 1; g.strokeStyle = INK; g.lineWidth = LW; g.stroke();
  if (p.type === 'wood') for (let i = 1; i < p.tier; i++) { const yy = y + th * i / p.tier; g.beginPath(); g.moveTo(x0, yy); g.quadraticCurveTo(mx, yy + d, x1, yy); g.stroke(); }
  if (p.type === 'glass') { g.strokeStyle = CREAM; g.beginPath(); g.moveTo(x0 + 0.5, y + 0.2 + p.vis); g.lineTo(x0 + 0.62, y + 0.06 + p.vis); g.moveTo(x1 - 0.7, y + 0.2 + p.vis); g.lineTo(x1 - 0.58, y + 0.06 + p.vis); g.stroke(); }
  if (p.type === 'hinge') { const hx = p.dir > 0 ? x0 + 0.2 : x1 - 0.2; g.fillStyle = CREAM; g.beginPath(); g.arc(hx, y + 0.12, 0.17, 0, 7); g.fill(); g.strokeStyle = INK; g.stroke(); g.beginPath(); const tx = p.dir > 0 ? x1 - 0.75 : x0 + 0.75; g.fillStyle = CREAM; g.moveTo(tx, y - 0 + 0.02 + p.vis * 0.7); g.lineTo(tx + 0.45 * p.dir, y + 0.13 + p.vis * 0.7); g.lineTo(tx, y + 0.24 + p.vis * 0.7); g.fill(); }
  // the floor knows
  const ey = y + th / 2 + p.vis + 0.02, big = 0.17 + r * 0.07 + (hint ? 0.04 : 0), look = Math.max(-1, Math.min(1, (cab - mx) / 3));
  for (let i = -1; i < 2; i += 2) {
    const ex = mx + i * (0.26 + r * 0.05); g.lineWidth = LW; g.strokeStyle = INK; g.fillStyle = CREAM; g.beginPath(); g.arc(ex, ey, big, 0, 7); g.fill(); g.stroke();
    if (hint) { g.beginPath(); g.moveTo(ex - 0.09 * i, ey - 0.09); g.lineTo(ex + 0.09 * i * -0.2, ey); g.moveTo(ex - 0.1 * i, ey + 0.09); g.lineTo(ex + 0.09 * i * -0.2, ey); g.moveTo(ex + 0.1 * i, ey - 0.1); g.lineTo(ex - 0.06 * i, ey); g.lineTo(ex + 0.1 * i, ey + 0.1); g.stroke(); }
    else { g.fillStyle = INK; g.beginPath(); g.arc(ex + look * 0.06, ey - 0.06, 0.085 - r * 0.03, 0, 7); g.fill(); }
  }
  if (r > 0.45) for (let i = 0; i < 2; i++) { const q = (clock * 1.4 + i * 0.5 + p.x0) % 1; g.fillStyle = TEAL; g.globalAlpha = 1 - q; g.beginPath(); g.arc(mx + (i ? 0.68 : -0.68) + q * (i ? 0.2 : -0.2), ey - 0.1 + q * 0.7, 0.075, 0, 7); g.fill(); g.globalAlpha = 1; }
}
let camY = 0, grow = 1;
function draw(dt) {
  clock += dt; const L = s.lineY(), crane = s.crane;
  cab += (Math.max(0.4, Math.min(W - 0.4, aim)) - cab) * Math.min(1, dt * 26); shake = Math.max(0, shake - dt * 2.6); punch = Math.max(0, punch - dt * 5);
  const k = save.shake ? shake * shake : 0, qx = Math.sin(clock * 91) * k * 0.22, qy = Math.sin(clock * 77 + 1) * k * 0.3, z = 1 + (save.shake ? punch * 0.012 : 0);
  g.setTransform(1, 0, 0, 1, 0, 0); g.fillStyle = TEAL; g.fillRect(0, 0, vw, vh); // sky
  camY = crane - OFF; const u = vh / S;
  // the town next door
  if (ox > S) {
    g.setTransform(S, 0, 0, S, 0, 0); const wide = vw / S;
    for (let i = 0; i < 14; i++) { const bx = i * 3.1 - 1, h = 5 + (i * 37 % 9), top = 17 - h - crane * 0.18; g.globalAlpha = 0.22; box(g, bx, top, 2.5, 120, i & 1 ? INK : VIO); g.globalAlpha = 0.35; for (let a = 0; a < 26; a++) if ((a * 7 + i * 3) % 4) { const wy = top + 0.6 + a * 1.1; if (wy < u && wy > -1) { box(g, bx + 0.4, wy, 0.5, 0.55, CREAM); box(g, bx + 1.5, wy, 0.5, 0.55, CREAM); } } }
    g.globalAlpha = 1;
  }
  g.setTransform(S * z, 0, 0, S * z, ox + qx * S - (z - 1) * W * S / 2, (-camY + qy) * S - (z - 1) * vh / 2);
  // rooms
  for (const f of s.floors) {
    const ry = f.y - GAP; if (ry > camY + u + 1 || f.y < camY - 1) continue;
    g.drawImage(rooms[f.n % 4], 0, ry, W, GAP + 0.02);
    g.globalAlpha = 0.3; g.fillStyle = INK; g.font = '800 1.05px ui-rounded,"Trebuchet MS",system-ui,sans-serif'; g.textAlign = 'left'; g.textBaseline = 'alphabetic'; g.fillText('B' + (f.n + 1), 0.3, f.y - 0.45); g.globalAlpha = 1;
  }
  const y0 = Math.max(camY - 1, s.floors[0].y - GAP - 0.3), yh = u + 3; box(g, -0.42, y0, 0.42, yh, INK); box(g, W, y0, 0.42, yh, INK);
  if (y0 > camY - 1) { box(g, -0.6, y0 - 0.2, 0.9, 0.4, INK); box(g, W - 0.3, y0 - 0.2, 0.9, 0.4, INK); }
  const guess = s.over ? null : s.guess(aim), will = guess && guess.load > guess.p.S;
  // broken ends, then floors
  for (const f of s.floors) if (f.y < camY + u + 1 && f.y > camY - 1) for (const p of f.planks) {
    if (p.gone) { g.fillStyle = WOOD[p.type]; g.strokeStyle = INK; g.lineWidth = LW * 0.8; const t = p.y - PT / 2, h = TH[p.tier]; g.beginPath(); g.moveTo(p.x0, t); g.lineTo(p.x0 + 0.3, t + 0.05); g.lineTo(p.x0 + 0.16, t + h / 2); g.lineTo(p.x0 + 0.26, t + h); g.lineTo(p.x0, t + h); g.closePath(); g.moveTo(p.x1, t); g.lineTo(p.x1 - 0.26, t + 0.05); g.lineTo(p.x1 - 0.14, t + h / 2); g.lineTo(p.x1 - 0.3, t + h); g.lineTo(p.x1, t + h); g.closePath(); g.fill(); g.stroke(); continue; }
    const r = Math.min(1, p.load / p.S), to = Math.pow(r, 1.2) * 0.5; if (p.vis === undefined) p.vis = 0; p.vis += (to - p.vis) * Math.min(1, dt * 16);
    const near = s.over ? (s.over.p && s.over.p.n === p.n || s.over.k && s.over.k.on === p ? 1 : 0) : Math.max(0, Math.min(1, (2.2 - (p.y - L)) / 1.6)); plank(p, will && guess.p === p, near);
  }
  for (const r of s.ramps) { const q = r.body.getPosition(); g.save(); g.translate(q.x, q.y); g.rotate(r.body.getAngle()); g.fillStyle = VIO; g.strokeStyle = INK; g.lineWidth = LW; g.fillRect(-1.45, -0.12, 2.9, 0.24); g.strokeRect(-1.45, -0.12, 2.9, 0.24); g.restore(); }
  // where it lands, and the bend it would add
  if (guess) {
    g.strokeStyle = INK; g.globalAlpha = 0.4; g.lineWidth = 0.07; g.setLineDash([0.16, 0.22]); g.lineDashOffset = -clock * 0.8; g.beginPath(); g.moveTo(guess.x, crane + 1.1); g.lineTo(guess.x, guess.y); g.stroke(); g.setLineDash([]);
    const p = guess.p, r = Math.min(1, guess.load / p.S), th = TH[p.tier], y = p.y - PT / 2 + th + 0.1, d = Math.pow(r, 1.2); g.globalAlpha = will ? 1 : 0.55; g.strokeStyle = will ? CREAM : INK; g.lineWidth = will ? 0.13 : 0.08; g.setLineDash([0.2, 0.14]); g.beginPath(); g.moveTo(p.x0 + 0.2, y); g.quadraticCurveTo((p.x0 + p.x1) / 2, y + d, p.x1 - 0.2, y); g.stroke(); g.setLineDash([]); g.globalAlpha = 1;
  }
  // pile
  let hi = 99;
  for (const o of s.items) {
    const q = o.body.getPosition(), K = KIND[o.kind]; let to = 0; if (o.landed) { for (const f of s.floors) { if (f.y < q.y) continue; let hit = false; for (const p of f.planks) if (!p.gone && q.x > p.x0 && q.x <= p.x1) { to = sagAt(p, q.x); hit = true; } if (hit) break; } }
    if (o.off === undefined) { o.off = 0; o.sq = o.sq || 0; } o.off += (to - o.off) * Math.min(1, dt * 14); o.sq *= Math.max(0, 1 - dt * 11);
    const top = q.y - (K.r || K.h / 2) - L; if (o.landed && top < hi && o.body.getLinearVelocity().length() < 3) hi = top;
    const bad = s.over ? s.over.k === o : o.over > 0.08 && Math.sin(clock * 26) > 0;
    if (q.y > camY - 1 && q.y < camY + u + 1) thing(o.kind, q.x, q.y + o.off, o.body.getAngle(), 1 + o.sq, 1 - o.sq, bad ? RED : INK, o);
  }
  for (const f of s.floors) if (f.planks.some(p => !p.gone)) { hi = Math.min(hi, f.y - L); break; }
  danger += (Math.max(0, Math.min(1, (3 - hi) / 2.6)) - danger) * Math.min(1, dt * 6);
  // bits
  for (const b of BITS) if (b.t > 0) { b.t -= dt; b.vy += 24 * dt; b.x += b.vx * dt; b.y += b.vy * dt; b.a += b.va * dt; const m = Math.min(1, b.t * 4); g.save(); g.translate(b.x, b.y); g.rotate(b.a); g.fillStyle = b.c; g.strokeStyle = INK; g.lineWidth = 0.05; g.beginPath(); g.rect(-b.w * m / 2, -b.h * m / 2, b.w * m, b.h * m); g.fill(); g.stroke(); g.restore(); }
  // the line
  g.strokeStyle = RED; g.globalAlpha = 0.45 + danger * 0.55; g.lineWidth = 0.07 + danger * 0.12 + (danger > 0.6 ? Math.sin(clock * 14) * 0.03 : 0); g.setLineDash([0.42, 0.26]); g.beginPath(); g.moveTo(0.05, L); g.lineTo(W, L); g.stroke(); g.setLineDash([]); g.globalAlpha = 1;
  if (danger > 0.02) { g.globalAlpha = danger * 0.22; box(g, 0, crane - 0.2, W, L - crane + 0.2, RED); g.globalAlpha = 1; }
  // crane
  const gy = crane - 0.62; box(g, -0.42, camY - 1, W + 0.84, gy - camY + 1.05, INK); box(g, -0.42, gy - 0.02, W + 0.84, 0.3, INK); for (let i = 0; i < 12; i++) { g.fillStyle = YEL; g.beginPath(); g.moveTo(i * 0.8 - 0.3, gy + 0.05); g.lineTo(i * 0.8 + 0.1, gy + 0.05); g.lineTo(i * 0.8 - 0.05, gy + 0.21); g.lineTo(i * 0.8 - 0.45, gy + 0.21); g.fill(); }
  const dead = !!s.over, busy = !s.ready(), tilt = Math.max(-0.35, Math.min(0.35, (aim - cab) * 0.5)) + (dead ? Math.sin(clock * 40) * 0.05 * shake : 0);
  g.save(); g.translate(cab, gy); g.strokeStyle = INK; g.lineWidth = 0.09;
  if (!dead) { const h = KIND[s.q[0]], top = 0.92 - (h.r || h.h / 2); g.beginPath(); g.moveTo(0, 0.2); g.lineTo(0, busy ? 0.35 : top); g.stroke(); }
  // driver
  g.fillStyle = CREAM; rr(-0.62, -0.95, 1.24, 1.05, 0.28); g.fill(); g.stroke(); g.fillStyle = YEL; g.beginPath(); g.arc(0, -0.78, 0.5, Math.PI, 0); g.lineTo(0.68, -0.78); g.lineTo(0.68, -0.68); g.lineTo(-0.62, -0.68); g.closePath(); g.fill(); g.stroke();
  g.fillStyle = INK; if (dead) { g.lineWidth = 0.08; for (let i = -1; i < 2; i += 2) { g.beginPath(); g.moveTo(i * 0.24 - 0.1, -0.5); g.lineTo(i * 0.24 + 0.1, -0.3); g.moveTo(i * 0.24 + 0.1, -0.5); g.lineTo(i * 0.24 - 0.1, -0.3); g.stroke(); } }
  else { const e = 0.085 + danger * 0.05; g.beginPath(); g.arc(-0.22, -0.4, e, 0, 7); g.arc(0.26, -0.4, e, 0, 7); g.fill(); }
  g.beginPath(); if (danger > 0.5 || dead) { g.ellipse(0.02, -0.13, 0.13, 0.1, 0, 0, 7); g.fill(); } else { g.lineWidth = 0.07; g.arc(0.02, -0.26, 0.15, 0.3, Math.PI - 0.3); g.stroke(); } g.restore();
  if (!dead) { grow = busy ? Math.max(0.35, Math.min(0.8, (s.t - s.lastK.born) / 0.8)) : Math.min(1, grow + dt * 6); g.save(); g.translate(Math.max(s.half(s.q[0]), Math.min(W - s.half(s.q[0]), cab)), crane + 0.3 - (1 - grow) * 0.5); g.scale(grow, grow); if (busy) g.globalAlpha = 0.6; thing(s.q[0], 0, 0, tilt); g.restore(); }
  if (pop.t > 0) { pop.t -= dt; const q = 1.1 - pop.t, z2 = (q < 0.12 ? 0.6 + q * 6 : 1.32 - Math.min(0.32, (q - 0.12) * 2)) * Math.min(1.7, 0.8 + pop.n * 0.13); g.globalAlpha = Math.min(1, pop.t * 4); g.save(); g.translate(pop.x, Math.min(camY + u - 1.5, pop.y - 0.9)); g.scale(z2, z2); g.font = '900 1.5px ui-rounded,"Trebuchet MS",system-ui,sans-serif'; g.textAlign = 'center'; g.lineJoin = 'round'; g.strokeStyle = INK; g.lineWidth = 0.34; g.strokeText('×' + pop.n, 0, 0); g.fillStyle = CREAM; g.fillText('×' + pop.n, 0, 0); g.restore(); g.globalAlpha = 1; }
  // hud
  g.setTransform(S, 0, 0, S, ox, 0); g.textAlign = 'left'; g.textBaseline = 'middle'; g.lineJoin = 'round'; g.font = '900 1.15px ui-rounded,"Trebuchet MS",system-ui,sans-serif'; g.strokeStyle = INK; g.lineWidth = 0.26; const d = 'B' + s.depth(); g.strokeText(d, 0.2, 0.85); g.fillStyle = CREAM; g.fillText(d, 0.2, 0.85);
  if (daily) { g.font = '800 0.46px ui-rounded,"Trebuchet MS",system-ui,sans-serif'; g.fillStyle = YEL; g.fillText('daily', 0.24, 1.68); }
  if (!dead) { g.fillStyle = CREAM; g.strokeStyle = INK; g.lineWidth = LW; rr(5.1, 0.2, 2.4, 1.2, 0.3); g.fill(); g.stroke(); g.fillStyle = INK; g.font = '800 0.42px ui-rounded,"Trebuchet MS",system-ui,sans-serif'; g.fillText('next', 5.3, 0.82); const h = s.q[1], K = KIND[h], q = 0.92 / (K.r ? K.r * 2 : Math.max(K.w, K.h)) * Math.min(1, 0.65 + (K.r || K.w / 2) * 0.5); g.save(); g.translate(6.85, 0.8); g.scale(q, q); thing(h, 0, 0, 0); g.restore(); }
}
let last = 0, acc = 0;
function frame(t) {
  const dt = Math.min(0.05, (t - last) / 1000 || 0); last = t; requestAnimationFrame(frame); if (paused) return;
  const mv = (keys.r | 0) - (keys.l | 0); if (mv) aim += mv * 9 * dt; clamp();
  if (hold > 0) hold -= dt; else { acc += dt; while (acc >= DT) { acc -= DT; if (!s.over) { s.step(); events(); if (hold > 0) { acc = 0; break; } } } }
  if (want && s.ready()) drop();
  music(); draw(dt);
}
onresize = size; size(); start(false); requestAnimationFrame(frame);
