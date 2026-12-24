import * as T from 'three'
import S from './sim.js'
const { Sim, predict, L, G, VEH, SHIP, EDGE, SHIPX, CEIL, win } = S
const $ = i => document.getElementById(i), D = 180 / Math.PI, PI = Math.PI
const C = { water: 0x18b4c9, land: 0xffe3a8, yel: 0xffc21a, navy: 0x17325c, white: 0xffffff, red: 0xff2f4e }
const mem = { get(k, d) { try { return JSON.parse(localStorage.getItem('bup.' + k)) ?? d } catch { return d } }, set(k, v) { try { localStorage.setItem('bup.' + k, JSON.stringify(v)) } catch {} } }

// ---------- progress
const UNLOCKS = [
  [8, 'bike', '🏍️', 'Bikes need steep'], [20, 'amb', '🚑', 'Ambulances pay double'], [38, 'spring', '🌀', 'Spring bridge flings'],
  [60, 'tanker', '🛢️', 'Tankers pass slowly'], [90, 'blimp', '🎈', 'Stay below blimps'], [130, 'feather', '🪶', 'Feather bridge floats'],
]
let life = mem.get('life', 0), best = mem.get('best', 0), bridge = mem.get('bridge', 'plain'), daily = false, muted = mem.get('mute', false), calm = mem.get('calm', matchMedia('(prefers-reduced-motion:reduce)').matches), paused = false
const has = () => UNLOCKS.filter(u => life >= u[0]).map(u => u[1])
const dayKey = () => { const d = new Date(); return d.getFullYear() * 1e4 + (d.getMonth() + 1) * 100 + d.getDate() }

// ---------- scene
const R = new T.WebGLRenderer({ canvas: $('c'), antialias: true, powerPreference: 'high-performance' })
R.setPixelRatio(Math.min(2, devicePixelRatio || 1)); R.shadowMap.enabled = true; R.shadowMap.type = T.PCFShadowMap
const scene = new T.Scene(); scene.background = new T.Color(0xfff3d6); scene.fog = new T.Fog(0xfff3d6, 75, 150)
const cam = new T.PerspectiveCamera(40, 1, 1, 260)
scene.add(new T.HemisphereLight(0xffffff, 0xa8d8e8, 2.1))
const sun = new T.DirectionalLight(0xfff2d8, 2.2); sun.position.set(-14, 34, 22); sun.target.position.set(9, 0, -6); sun.castShadow = true
sun.shadow.mapSize.set(1024, 1024); Object.assign(sun.shadow.camera, { left: -24, right: 24, top: 26, bottom: -22, near: 1, far: 90 }); sun.shadow.bias = -0.002; sun.shadow.normalBias = 0.06
scene.add(sun, sun.target)
const mat = new T.MeshLambertMaterial({ vertexColors: true, flatShading: true })
const col = new T.Color()
function build(parts) { // merge simple shapes into one mesh: [geometry, colour, x, y, z, rx, ry, rz]
  const pos = [], cs = []
  const m = new T.Matrix4(), e = new T.Euler(), q = new T.Quaternion(), one = new T.Vector3(1, 1, 1), v = new T.Vector3()
  for (const [geo, c, x = 0, y = 0, z = 0, rx = 0, ry = 0, rz = 0] of parts) {
    const g = geo.index ? geo.toNonIndexed() : geo, p = g.attributes.position
    m.compose(new T.Vector3(x, y, z), q.setFromEuler(e.set(rx, ry, rz)), one); col.set(c)
    for (let i = 0; i < p.count; i++) { v.fromBufferAttribute(p, i).applyMatrix4(m); pos.push(v.x, v.y, v.z); cs.push(col.r, col.g, col.b) }
  }
  const b = new T.BufferGeometry(); b.setAttribute('position', new T.Float32BufferAttribute(pos, 3)); b.setAttribute('color', new T.Float32BufferAttribute(cs, 3)); b.computeVertexNormals()
  const o = new T.Mesh(b, mat); o.castShadow = o.receiveShadow = true; return o
}
const box = (w, h, d) => new T.BoxGeometry(w, h, d), cyl = (r, h, n = 10, r2 = r) => new T.CylinderGeometry(r2, r, h, n), ball = r => new T.IcosahedronGeometry(r, 1)
const wheel = (x, z, r = 0.42) => [cyl(r, 0.35, 12), C.navy, x, r, z, PI / 2]
const taper = (w, h, d, k) => { const g = box(w, h, d).toNonIndexed(), p = g.attributes.position; for (let i = 0; i < p.count; i++) if (p.getY(i) > 0) p.setX(i, p.getX(i) * k); return g }
const hull = (w, h, d) => { const g = box(w, h, d, 1, 1, 1).toNonIndexed(), p = g.attributes.position; for (let i = 0; i < p.count; i++) { if (p.getY(i) < 0) p.setX(i, p.getX(i) * 0.7); if (p.getZ(i) > 0) { p.setX(i, p.getX(i) * 0.25); if (p.getY(i) > 0) p.setZ(i, p.getZ(i) * 1.15) } } return g }
const sail = (w, h) => { const s = new T.BufferGeometry(); const a = [-w, 0, 0, w, 0, 0, 0, h, 0, w, 0, 0, -w, 0, 0, 0, h, 0]; s.setAttribute('position', new T.Float32BufferAttribute(a, 3)); return s }

const MODELS = {
  car: () => build([[box(3, 0.8, 1.7), C.white, 0, 0.75], [taper(1.9, 0.8, 1.5, 0.7), C.navy, -0.2, 1.5], [box(1.2, 0.12, 1.3), C.white, -0.2, 1.93], wheel(-0.95, 0.8), wheel(0.95, 0.8), wheel(-0.95, -0.8), wheel(0.95, -0.8), [box(0.1, 0.3, 1.3), C.yel, 1.52, 0.85]]),
  bus: () => build([[box(5, 1.9, 1.9), C.yel, 0, 1.45], [box(4.5, 0.62, 1.96), C.navy, 0, 1.85], ...[-1.5, -0.5, 0.5, 1.5].map(x => [box(0.14, 0.64, 2), C.yel, x, 1.85]), [box(0.1, 0.8, 1.6), C.navy, 2.48, 1.8], [box(5.02, 0.12, 1.98), C.navy, 0, 0.95], [box(0.12, 0.25, 1.5), C.white, 2.5, 0.85], wheel(-1.6, 0.9, 0.5), wheel(1.6, 0.9, 0.5), wheel(-1.6, -0.9, 0.5), wheel(1.6, -0.9, 0.5)]),
  truck: () => build([[box(2.9, 2.4, 1.9), C.navy, -0.8, 1.75], [box(2.6, 0.5, 1.94), C.white, -0.8, 1.9], [box(1.4, 1.7, 1.8), C.yel, 1.5, 1.3], [box(0.1, 0.6, 1.5), C.navy, 2.2, 1.65], [box(0.9, 0.6, 1.84), C.navy, 1.7, 1.65], wheel(-1.5, 0.85, 0.52), wheel(1.4, 0.85, 0.52), wheel(-1.5, -0.85, 0.52), wheel(1.4, -0.85, 0.52)]),
  bike: () => build([[cyl(0.55, 0.25, 14), C.navy, -0.8, 0.55, 0, PI / 2], [cyl(0.55, 0.25, 14), C.navy, 0.85, 0.55, 0, PI / 2], [box(1.5, 0.4, 0.4), C.yel, 0, 0.95], [box(0.5, 1, 0.55), C.white, -0.25, 1.65, 0, 0, 0, -0.35], [ball(0.36), C.yel, 0.05, 2.4], [box(0.12, 0.8, 0.9), C.navy, 0.65, 1.35]]),
  amb: () => build([[box(3.7, 1.8, 1.8), C.white, -0.1, 1.4], [box(3.72, 0.3, 1.84), C.yel, -0.1, 1.05], [box(0.9, 0.7, 1.84), C.navy, 1.2, 1.75], [box(0.2, 0.8, 1.86), C.navy, -0.7, 1.65], [box(0.8, 0.2, 1.86), C.navy, -0.7, 1.65], [box(0.5, 0.35, 0.8), C.yel, 0.6, 2.45], wheel(-1.2, 0.85, 0.48), wheel(1.2, 0.85, 0.48), wheel(-1.2, -0.85, 0.48), wheel(1.2, -0.85, 0.48)]),
}
const SEA = -3.6
function ship(k) { // origin at water line, returns group with a mast that can snap
  const g = new T.Group(), H = SHIP[k] - SEA, wide = { dinghy: 2.6, tug: 3.6, sloop: 3.4, clipper: 4, tanker: 4.6 }[k], len = { dinghy: 4, tug: 6, sloop: 7, clipper: 9, tanker: 15 }[k]
  const parts = [[hull(wide, 1.8, len), k === 'sloop' || k === 'dinghy' ? C.white : C.navy, 0, 0.4], [box(wide * 0.86, 0.15, len * 0.8), C.yel, 0, 1.32, -len * 0.08]]
  if (k === 'tug') parts.push([box(2, 1.4, 2.2), C.white, 0, 2, -0.6], [box(2.05, 0.4, 2.25), C.navy, 0, 2.2, -0.6])
  if (k === 'tanker') parts.push([box(3, 1.2, 2), C.white, 0, 1.9, -5.6], ...[-2.5, 0.5, 3].map(z => [cyl(1.2, 0.9), C.white, 0, 1.6, z]))
  g.add(build(parts))
  const m = [[cyl(0.17, H - 1, 6, 0.1), C.navy, 0, (H - 1) / 2 - 1], [ball(0.32), C.yel, 0, H - 2.1]] // mast pivot at y = 2, tip at H
  if (k === 'sloop') m.push([sail(1.7, H - 3.6), C.white, 0, 0.2, 0.12])
  if (k === 'dinghy') m.push([sail(1.2, H - 2.6), C.yel, 0, 0, 0.12])
  if (k === 'clipper') for (let i = 0; i < 3; i++) m.push([box(3.6 - i * 0.8, 2.3, 0.12), i % 2 ? C.yel : C.white, 0, 1.7 + i * 2.8, 0.25])
  if (k === 'tug') m.push([cyl(0.5, 1.8, 10, 0.55), C.yel, 0, 1.6])
  const mast = build(m); mast.position.y = 2; g.add(mast); g.mast = mast
  return g
}
MODELS.blimp = () => { const g = new T.Group(), b = build([[new T.SphereGeometry(1, 12, 8), C.yel], [box(1, 0.6, 1.4), C.navy, 0, -1.15], [box(0.15, 2.2, 1), C.navy, 0, 0, -1.3]]); g.add(b); g.mast = b; b.scale.set(1.7, 1.7, 3); return g }
for (const k of ['dinghy', 'tug', 'sloop', 'clipper', 'tanker']) MODELS[k] = () => ship(k)
const pools = {}
const take = k => { const p = pools[k] || (pools[k] = []); for (const o of p) if (!o.visible) { o.visible = true; o.scale.set(1, 1, 1); o.rotation.set(0, 0, 0); if (o.mast) { o.mast.rotation.set(0, 0, 0); o.mast.position.set(0, k === 'blimp' ? 0 : 2, 0) } return o } const o = MODELS[k](); scene.add(o); p.push(o); return o }

// ---------- world
const water = new T.Mesh(new T.PlaneGeometry(400, 260), new T.MeshLambertMaterial({ color: C.water })); water.rotation.x = -PI / 2; water.position.set(0, SEA, -60); water.receiveShadow = true; scene.add(water)
const trees = []
for (const [x, z] of [[-9, -9], [-13, -16], [-16, -6], [16, -8], [21, -9.5], [27, -7], [33, -9], [-20, -12], [-12, 9], [-17, 6], [17, 15], [24, 12], [31, 10], [-25, -4]]) trees.push([cyl(0.25, 1.4, 6), C.navy, x, 0.7, z], [new T.ConeGeometry(1.4, 3.2, 7), x * z % 2 ? C.water : C.white, x, 2.8, z])
const land = build([
  [box(60, 8, 140), C.land, -30, -4, 24], [box(7, 8, 130), C.land, -3.5, -4, -105], [box(60, 8, 80), C.land, 40, -4, 28],
  [box(60, 0.1, 4.6), C.navy, 40, 0.05, 0], [box(6, 0.1, 4.6), C.navy, -3, 0.05, 0], [box(3.6, 0.1, 170), C.navy, -3.2, 0.06, -84],
  ...Array.from({ length: 22 }, (_, i) => [box(0.2, 0.06, 2.4), C.white, -3.2, 0.12, -6 - i * 6]),
  ...Array.from({ length: 12 }, (_, i) => [box(1.6, 0.06, 0.2), C.white, 12 + i * 3.4, 0.1, 0]),
  [box(0.5, 0.5, 5), C.white, 0.1, -0.3, 0], [box(0.5, 0.5, 5), C.white, 10.3, -0.3, 0],
  ...trees,
  [cyl(5, 6, 12, 3.5), C.land, 34, SEA, -62], [cyl(1.6, 10, 10, 1), C.white, 34, 4, -62], [cyl(1.3, 2, 10), C.yel, 34, 10, -62], [new T.ConeGeometry(1.8, 2, 10), C.navy, 34, 12, -62],
  [cyl(9, 5, 9, 5), C.land, -34, SEA, -70], [cyl(8, 4, 9, 4), C.land, 14, SEA, -96],
  [box(3, 4.6, 3), C.white, -6.6, 2.3, 5.2], [new T.ConeGeometry(2.7, 2, 4), C.navy, -6.6, 5.6, 5.2, 0, PI / 4], [box(2.2, 1, 3.1), C.navy, -6.6, 3.2, 5.2],
])
scene.add(land)
const shop = build([[box(7, 6, 6), C.white, 0, 3], [box(7.2, 1, 6.2), C.yel, 0, 4.2], [box(0.1, 2.4, 4), C.navy, -3.5, 1.4], [new T.TorusGeometry(1.7, 0.75, 8, 16), C.yel, -0.6, 7.9, 1], [new T.TorusGeometry(1.72, 0.6, 8, 16), C.white, -0.6, 8, 1.3]])
shop.position.set(EDGE + 4.6, 0, -5.8); scene.add(shop)
const leaf = new T.Group(); scene.add(leaf); leaf.position.y = 0
const deckOf = c => build([[box(L, 0.3, 4.6), C.navy, L / 2, -0.12], [box(L, 0.8, 0.35), c, L / 2, -0.35, 2.3], [box(L, 0.8, 0.35), c, L / 2, -0.35, -2.3], ...[1.4, 4.4, 7.4].map(x => [box(1.6, 0.05, 0.2), C.white, x, 0.05]), [box(0.3, 0.85, 4.7), C.white, L - 0.15, -0.33], ...[1.7, 3.4, 5.1, 6.8, 8.5].map(x => [box(0.25, 0.9, 4.7), c, x, -0.55])])
const decks = { plain: deckOf(C.yel), spring: deckOf(C.white), feather: deckOf(0x8fe3ec) }; for (const k in decks) leaf.add(decks[k])
leaf.add(build([[cyl(0.55, 5.2, 12), C.white, 0, -0.35, 0, PI / 2]]))

// danger slice: the bridge is the needle, the red hatching is where it must not be
const gauge = new T.Mesh(new T.PlaneGeometry(28, 28), new T.ShaderMaterial({
  transparent: true, depthWrite: false, uniforms: { lo: { value: 0 }, hi: { value: 0 }, al: { value: 0 }, cl: { value: 2 }, ca: { value: 0 }, t: { value: 0 }, bad: { value: 0 } },
  vertexShader: 'varying vec2 p;void main(){p=position.xy;gl_Position=projectionMatrix*modelViewMatrix*vec4(position,1.);}',
  fragmentShader: `varying vec2 p;uniform float hi,al,cl,ca,t,bad;
  float slice(float a,float r,float lo,float h,float k){float e=min((a-lo)*r,(h-a)*r);if(e<0.||r>13.)return 0.;float st=step(.5,fract((p.x+p.y)*.55-t*.4));float edge=max(step(e,.22),step(12.75,r));return max(edge,mix(.24,.78,st))*k;}
  void main(){float r=length(p),a=atan(p.y,p.x);if(r<1.||p.x<0.||p.y<-.0)discard;float v=max(slice(a,r,0.,hi,al),slice(a,r,cl,1.45,ca));if(v<.02)discard;
  gl_FragColor=vec4(mix(vec3(1.,.185,.306),vec3(1.),bad*.35),v);}` }))
gauge.position.z = -2.6; gauge.renderOrder = 2; scene.add(gauge); const U = gauge.material.uniforms

const dots = new T.InstancedMesh(new T.SphereGeometry(0.2, 8, 6), new T.MeshBasicMaterial({ color: 0xffffff }), 26); dots.frustumCulled = false; scene.add(dots)
const okC = new T.Color(C.navy), badC = new T.Color(C.red)
const cross = build([[box(2.2, 0.45, 0.45), C.red, 0, 0, 0, 0, 0, PI / 4], [box(2.2, 0.45, 0.45), C.red, 0, 0, 0, 0, 0, -PI / 4]]); cross.castShadow = false; cross.material = new T.MeshBasicMaterial({ color: C.red }); scene.add(cross)
const pad = new T.Mesh(new T.RingGeometry(0.75, 1.1, 24), new T.MeshBasicMaterial({ color: C.yel })); pad.rotation.x = -PI / 2; scene.add(pad)
// particles + foam
const NP = 130, parts = new T.InstancedMesh(new T.IcosahedronGeometry(0.3, 0), new T.MeshLambertMaterial({ color: 0xffffff }), NP); parts.frustumCulled = false; scene.add(parts)
const pp = Array.from({ length: NP }, () => ({ l: 0, x: 0, y: 0, z: 0, vx: 0, vy: 0, vz: 0, s: 1 })); let pi = 0
function burst(x, y, z, n, c, sp, up) { col.set(c); for (let i = 0; i < n; i++) { const q = pp[pi]; parts.setColorAt(pi, col); pi = (pi + 1) % NP; const a = Math.random() * 6.28, r = sp * (0.3 + Math.random() * 0.7); q.x = x; q.y = y; q.z = z; q.vx = Math.cos(a) * r; q.vz = Math.sin(a) * r; q.vy = up * (0.4 + Math.random() * 0.8); q.l = 1; q.s = 0.6 + Math.random() } parts.instanceColor.needsUpdate = true }
burst(0, -90, 0, NP, C.white, 0, 0)
const NF = 70, foam = new T.InstancedMesh(new T.PlaneGeometry(1, 0.16), new T.MeshBasicMaterial({ color: 0x9be6ee, fog: true }), NF); foam.frustumCulled = false; scene.add(foam)
const ff = Array.from({ length: NF }, (_, i) => i < 16 ? [0.8 + Math.random() * 8.4, Math.random() * 60 - 12, 0.8 + Math.random()] : [(Math.random() - 0.3) * 80, -14 - Math.random() * 85, 1 + Math.random() * 3])
const dum = new T.Object3D()

// ---------- audio
let AC, master, hum, humG, noiseB, nextBeat = 0, beat = 0
function audio() {
  if (AC) { if (AC.state === 'suspended') AC.resume(); return }
  const A = window.AudioContext || window.webkitAudioContext; if (!A) return
  AC = new A(); master = AC.createGain(); master.gain.value = muted ? 0 : 0.5; const cp = AC.createDynamicsCompressor(); master.connect(cp); cp.connect(AC.destination)
  hum = AC.createOscillator(); hum.type = 'triangle'; humG = AC.createGain(); humG.gain.value = 0; hum.connect(humG); humG.connect(master); hum.start()
  noiseB = AC.createBuffer(1, AC.sampleRate, AC.sampleRate); const d = noiseB.getChannelData(0); for (let i = 0; i < d.length; i++) d[i] = Math.random() * 2 - 1
  nextBeat = AC.currentTime + 0.1
}
function tone(f, d, v, type = 'sine', f2 = f, at = 0) { if (!AC) return; const t = AC.currentTime + at, o = AC.createOscillator(), g = AC.createGain(); o.type = type; o.frequency.setValueAtTime(f, t); o.frequency.exponentialRampToValueAtTime(Math.max(20, f2), t + d); g.gain.setValueAtTime(0.0001, t); g.gain.linearRampToValueAtTime(v, t + 0.008); g.gain.exponentialRampToValueAtTime(0.0001, t + d); o.connect(g); g.connect(master); o.start(t); o.stop(t + d + 0.02) }
function noise(d, v, f, f2 = f, q = 0.8) { if (!AC) return; const t = AC.currentTime, s = AC.createBufferSource(), b = AC.createBiquadFilter(), g = AC.createGain(); s.buffer = noiseB; s.loop = true; b.type = 'bandpass'; b.Q.value = q; b.frequency.setValueAtTime(f, t); b.frequency.exponentialRampToValueAtTime(f2, t + d); g.gain.setValueAtTime(v, t); g.gain.exponentialRampToValueAtTime(0.0001, t + d); s.connect(b); b.connect(g); g.connect(master); s.start(t); s.stop(t + d) }
const SC = [0, 2, 4, 7, 9, 12, 14, 16, 19, 21, 24], nf = i => 262 * 2 ** (SC[Math.min(10, i)] / 12)
const BASS = [0, 0, 7, 0, 5, 5, 9, 7]
function music() { // bass and shaker always; the marimba joins as the chain grows
  if (!AC || paused || muted) { if (AC) nextBeat = AC.currentTime + 0.1; return }
  while (nextBeat < AC.currentTime + 0.12) {
    const at = nextBeat - AC.currentTime, i = beat++ % 32, ch = Math.min(5, sim.chain)
    if (!sim.over) {
      if (i % 4 === 0) tone(65.4 * 2 ** (BASS[i / 4] / 12), 0.28, 0.32, 'triangle', undefined, at)
      if (ch > 1 && (i % 8 === 3 || i % 8 === 6 || ch > 3 && i % 2)) tone(nf((i * 3 + ch) % 8), 0.14, 0.05 + ch * 0.008, 'sine', undefined, at)
      if (i % 4 === 2) tone(5200, 0.03, 0.025, 'square', 3000, at)
    }
    nextBeat += 60 / (104 + Math.min(40, sim.t * 0.3)) / 4
  }
}

// ---------- run
let sim, freeze = 0, shake = 0, overT = 0, zoom = 0, squash = 0, shopHit = 0, newU = [], shown = 0, lifeAt = 0
const bound = new Map(), dead = []
function start() {
  const a = sim ? sim.a : 0, h = sim ? sim.hold : false
  const seed = daily ? dayKey() : (Math.random() * 1e9) | 0
  for (const o of bound.values()) o.visible = false; bound.clear()
  const db = ['plain', 'spring', 'feather'][dayKey() % 3], dt = ['bike', 'amb', 'tanker', 'blimp']
  sim = new Sim(seed, daily ? { bridge: db, has: [dt[dayKey() % 4], dt[(dayKey() + 1 + dayKey() % 3) % 4]] } : { bridge, has: has() })
  sim.a = a; sim.hold = h; overT = 0; freeze = 0; shown = -1; lifeAt = life; newU = []
  for (const k in decks) decks[k].visible = k === (daily ? db : bridge)
  document.body.className = daily ? 'daily' : ''
  hud()
}
const floats = Array.from({ length: 6 }, () => { const d = document.createElement('div'); d.className = 'fl'; $('ui').append(d); return { d, t: 9, x: 0, y: 0 } }); let fi = 0
const v3 = new T.Vector3()
function float(txt, x, y, big, bad) { const f = floats[fi++ % 6]; f.d.textContent = txt; f.d.className = 'fl' + (big ? ' big' : '') + (bad ? ' bad' : ''); f.t = 0; f.x = x; f.y = y }
function hud() {
  if (shown !== sim.score) { $('sc').textContent = sim.score; if (sim.score > Math.max(0, shown)) { $('sc').classList.remove('pop'); void $('sc').offsetWidth; $('sc').classList.add('pop') } shown = sim.score }
  const m = Math.min(5, sim.chain + 1); $('ch').textContent = sim.chain ? '×' + m : ''; $('ch').style.fontSize = 20 + m * 4 + 'px'
  for (let i = 0; i < 3; i++) $('w' + i).className = i < sim.wrecks ? 'x' : ''
}
const WHY = { mast: 'Bridge too low', stall: 'Too steep', short: 'Fell short', long: 'Flew too far', blimp: 'Bridge too high' }
function end() {
  overT = 0.001; const key = daily ? 'd' + dayKey() : 'best', old = mem.get(key, 0); life += sim.st.jumps; mem.set('life', life)
  newU = UNLOCKS.filter(u => lifeAt < u[0] && life >= u[0])
  if (sim.score > old) { mem.set(key, sim.score); if (!daily) best = sim.score }
  if (daily) { const ds = mem.get('days', []); if (!ds.includes(dayKey())) { ds.push(dayKey()); mem.set('days', ds) } }
  const nx = UNLOCKS.find(u => life < u[0])
  $('why').textContent = WHY[sim.cause.type]; $('fs').textContent = sim.score
  $('fb').textContent = sim.score > old && old ? 'New best' : 'Best ' + Math.max(old, sim.score) + ' · ' + sim.st.over + ' over ships' + (daily ? ' · day ' + mem.get('days', []).length : '')
  $('un').innerHTML = newU.length ? newU.map(u => `<b>${u[2]} ${u[3]}</b>`).join('') : nx ? `<i style="--p:${100 * life / nx[0]}%"></i><span>${nx[2]} jumps to go: ${nx[0] - life}</span>` : ''
  drawBridges(); setTimeout(() => { if (sim.over) $('end').classList.add('on') }, 1700)
}
function drawBridges() {
  const h = has(), L2 = [['plain', '🌉'], ['spring', '🌀'], ['feather', '🪶']].filter(b => b[0] === 'plain' || h.includes(b[0]))
  $('br').innerHTML = !daily && L2.length > 1 ? L2.map(b => `<button data-b="${b[0]}" aria-label="${b[0]} bridge" class="${b[0] === bridge ? 'on' : ''}">${b[1]}</button>`).join('') : ''
  $('day').textContent = daily ? 'Free play' : 'Daily'
}
function share() {
  const M = { '^': '🚌', O: '⛵', _: '➖', x: '💥' }, l = sim.log.slice(-40).map(k => M[k]); let g = ''
  l.forEach((e, i) => g += e + (i % 10 === 9 ? '\n' : ''))
  const t = `Bridges Up${daily ? ' daily ' + dayKey() : ''}\n${sim.score} points, ${sim.st.over} over ships\n${g.trim()}`
  const ok = () => { $('sh').textContent = 'Copied'; setTimeout(() => $('sh').textContent = 'Share', 1200) }
  const fb = () => { const a = document.createElement('textarea'); a.value = t; document.body.append(a); a.select(); document.execCommand('copy'); a.remove(); ok() }
  navigator.clipboard ? navigator.clipboard.writeText(t).then(ok, fb) : fb()
}
function events() {
  for (const e of sim.ev) {
    const o = e.o
    if (e.e === 'launch') { noise(0.35, 0.16, 500, 1800); if (e.flick) tone(180, 0.2, 0.12, 'triangle', 520) }
    else if (e.e === 'land') {
      const m = e.mult; float('+' + e.pts, o.x, 2.5, m > 2 || o.over); burst(o.x, 0.2, 0, 4 + m * 3, m > 2 ? C.yel : C.white, 3 + m, 3 + m * 1.2)
      tone(nf(m + 1), 0.3, 0.2, 'triangle'); tone(nf(m + 3), 0.3, 0.12, 'sine', undefined, 0.06); if (o.over) tone(nf(m + 5), 0.4, 0.14, 'sine', undefined, 0.12); tone(110, 0.12, 0.3, 'sine', 50)
      o.sq = 1; freeze = Math.min(0.07, 0.012 * m + (o.over ? 0.02 : 0)); shake = Math.max(shake, 0.08 * m); if (o.over) float('OVER!', SHIPX, SHIP[o.over.k] + 2, true)
    } else if (e.e === 'flat') float('+1', o.x + 1, 2.5)
    else if (e.e === 'thud') { tone(80, 0.09, 0.16, 'sine', 45) }
    else if (e.e === 'fix') { float('Fixed!', 5, 7, true); tone(nf(3), 0.2, 0.15); tone(nf(5), 0.2, 0.15, 'sine', undefined, 0.1); tone(nf(7), 0.35, 0.15, 'sine', undefined, 0.2) }
    else if (e.e === 'wreck') {
      freeze = sim.over ? 0.65 : 0.16; shake = 1; tone(150, 0.4, 0.3, 'sawtooth', 45); noise(0.4, 0.4, 1400, 200, 0.5)
      const x = e.type === 'mast' ? SHIPX : e.type === 'blimp' ? 5 : o.x, y = e.type === 'mast' ? SHIPX * Math.tan(sim.a) : e.type === 'blimp' ? 5 : o.y
      burst(x, y + 0.6, 0, 16, C.red, 6, 7); float(WHY[e.type] + '!', Math.max(4, Math.min(16, x)), y + 4, false, true); o.dead = 0; o.dx = x
      if (e.type === 'long') shopHit = 1
      if (sim.over) end()
    }
    hud()
  }
  sim.ev.length = 0
}
const lerp = (a, b, t) => a + (b - a) * t
function placeCar(c, o, dt) {
  const a = sim.a; o.position.z = 0; let rz = 0, ry = 0
  if (c.mode === 0) {
    const d = (c.T - sim.t) * 10, turn = 3.2, r = 2
    if (d > turn + 0) { o.position.set(-turn, 0.1, -(d - turn)); ry = -PI / 2 } else { o.position.set(-d, 0.1, 0) }
    const k = Math.max(0, Math.min(1, (d - turn + r) / (2 * r))); ry = -PI / 2 * k
    if (k > 0 && k < 1) { const q = 1 - k; o.position.set(lerp(lerp(-turn, -turn, q), lerp(-turn, -turn + r, q), q), 0.1, lerp(lerp(-r, 0, q), 0, q)) }
    o.position.y += Math.abs(Math.sin(c.id + sim.t * 14)) * 0.05
  } else if (c.mode === 1) { o.position.set(c.s * Math.cos(a), c.s * Math.sin(a) + 0.1, 0); rz = a * Math.min(1, c.s / 1.5) }
  else if (c.mode === 2) { o.position.set(c.x, c.y + 0.1, 0); rz = lerp(o.rotation.z, Math.atan2(c.vy, Math.max(3, c.vx)) * 0.8, 1 - Math.exp(-dt * 7)) }
  else if (c.mode === 3) { o.position.set(c.x, 0.1, 0); c.sq = (c.sq || 0) * Math.exp(-dt * 7); const q = Math.sin(c.sq * 9) * c.sq * 0.35; o.scale.set(1 + q * 0.5, 1 - q, 1 + q * 0.5); rz = lerp(o.rotation.z, 0, 1 - Math.exp(-dt * 22)) }
  else {
    c.dead += dt; const t = c.dead
    if (c.x > EDGE - 0.5) { o.position.set(Math.min(c.x, EDGE + 1.2), 0.2 + Math.abs(Math.sin(Math.min(t, 0.8) * 4)) * 1.2, 0.6); o.rotation.set(0, -t * 0.6 > -1 ? -t * 0.6 : -0.6, lerp(o.rotation.z, 0.5, 0.1)); return }
    const y = c.y, z = Math.min(5, t * 9); c.x = lerp(c.x, Math.max(2.8, Math.min(6.8, c.x)), 1 - Math.exp(-dt * 6))
    if (y < SEA - 0.6) { if (!c.spl) { c.spl = 1; burst(c.x, SEA, z, 22, C.white, 5, 11); noise(0.6, 0.35, 900, 250, 0.4); shake = Math.max(shake, 0.4) } const b = SEA - 1 + Math.sin(t * 3) * 0.25; o.position.set(c.x, Math.max(y, b - Math.max(0, t - 2.2) * 2), z); o.rotation.set(0.3, 0, lerp(o.rotation.z, c.back ? 0.8 : -0.9, 0.08)); return }
    o.position.set(c.x, y, z); o.rotation.z = c.back ? Math.min(1.5, o.rotation.z + dt * 1.6) : o.rotation.z - dt * 3; return
  }
  o.rotation.set(0, ry, rz)
}
function placeShip(s, o, dt) {
  const tt = s.T - sim.t; if (s.k === 'blimp') { o.position.set(5, 5 * Math.tan(CEIL) + 2.9 + Math.max(0, tt) * 0.6 + Math.sin(sim.t * 2) * 0.1, -tt * 12); if (s.done === 2) { s.dead += dt; o.position.y += s.dead * 9; o.position.x += Math.sin(s.dead * 11) * 2; o.rotation.z += dt * 9; const k = Math.max(0.15, 1 - s.dead * 0.5); o.scale.set(k, k, k) } return }
  const z = -tt * (tt > 0 ? 11 : 9); o.position.set(SHIPX, SEA + Math.sin(sim.t * 2 + s.id) * 0.09, z); o.rotation.z = Math.sin(sim.t * 1.6 + s.id) * 0.025
  if (s.done === 2) { s.dead += dt; const t = s.dead; o.mast.rotation.x = Math.min(1.9, t * 3.2); o.mast.rotation.z = t * 0.5; o.mast.position.y = 2 + Math.max(-4, 4 * t - 9 * t * t); o.mast.position.z = t * 3 }
}
let last = 0, clock = 0, camS = 1, W = 0, H = 0, arcA = 0
function frame(now) {
  requestAnimationFrame(frame)
  let dt = Math.min(0.05, (now - last) / 1000 || 0.016); last = now
  if (innerWidth !== W || innerHeight !== H) resize()
  if (paused) return
  clock += dt; music()
  let sd = dt
  if (freeze > 0) { freeze -= dt; sd = 0 }
  if (overT) { overT += dt; if (sd) for (const c of sim.cars) if (c.mode === 4) { c.vy -= G * sd; c.x += c.vx * sd; c.y += c.vy * sd }; if (sd) { sim.w += ((sim.hold ? sim.up : -sim.dn) - sim.w) * Math.min(1, sd * 8); if (overT > 1.1) sim.a = Math.max(0, Math.min(1.3, sim.a + sim.w * sd)) } }
  else if (sd) { const n = Math.ceil(sd / (1 / 120)); for (let i = 0; i < n && !sim.over; i++) sim.step(sd / n) }
  events()
  leaf.rotation.z = sim.a
  if (AC) { hum.frequency.setTargetAtTime(70 + sim.a * 130, AC.currentTime, 0.02); humG.gain.setTargetAtTime(sim.hold && sim.a < 1.29 && !freeze ? 0.09 : Math.abs(sim.w) > 0.1 ? 0.03 : 0, AC.currentTime, 0.03) }
  // objects
  for (const c of sim.cars) { let o = bound.get(c); if (!o) { if (c.T - sim.t > 7) continue; o = take(c.k); bound.set(c, o) } placeCar(c, o, sd) }
  for (const s of sim.ships) { let o = bound.get(s); if (!o) { o = take(s.k); bound.set(s, o) } placeShip(s, o, sd); if (!s.horn && s.T - sim.t < 2.2 && s.need > 0.6) { s.horn = 1; tone(s.k === 'clipper' ? 98 : 131, 0.5, 0.09, 'sawtooth', undefined) } }
  for (const [k, o] of bound) if (!sim.cars.includes(k) && !sim.ships.includes(k)) { o.visible = false; bound.delete(k) }
  // danger slice
  let sh = null, bl = null; for (const s of sim.ships) if (s.done !== 1 && !(s.done === 2 && !sim.over)) { if (s.k === 'blimp') bl = bl || s; else sh = sh || s }
  const vis = s => s ? Math.max(0, Math.min(1, (2.7 - (s.T - sim.t)) / 0.6)) : 0
  if (sh && vis(sh)) U.hi.value = sh.need; U.al.value = lerp(U.al.value, vis(sh) * (sim.a > (sh ? sh.need - 0.035 : 0) ? 0.6 : 1), 0.25)
  const tilt = sim.over && (sim.cause.type === 'stall' || sim.cause.type === 'short'); if (tilt) U.al.value = 0
  U.cl.value = tilt ? sim.cause.o.top : CEIL; U.ca.value = lerp(U.ca.value, tilt ? 1 : vis(bl), 0.25); U.t.value = clock; U.bad.value = sh && sh.T - sim.t < 0.9 && sim.a < sh.need ? 0.5 + 0.5 * Math.sin(clock * 26) : 0
  // flight arc of the next vehicle
  let c = null, air = false; for (const q of sim.cars) { if (q.mode === 2) air = true; if (q.mode < 2) { c = q; break } }
  if (air && c && c.mode === 0 && c.T - sim.t > 0.5) c = null
  const show = c && !sim.over && c.T - sim.t < 1.7; let n = 0; cross.visible = pad.visible = false
  if (show && sim.a > 0.03) {
    const p = c.mode ? predict(c.u, sim.a, sim.w, c.s) : predict(c.v, sim.a); let x = p.x, y = p.h, vy = p.vy
    if (sim.a < 0.1) p.ok = true
    const st = 0.055; for (; n < 26 && y > 0; n++) { dum.position.set(x, y + 0.5, 0.3); const s = 1.15 - n * 0.02; dum.scale.set(s, s, s); dum.rotation.set(0, 0, 0); dum.updateMatrix(); dots.setMatrixAt(n, dum.matrix); dots.setColorAt(n, p.ok ? okC : badC); y += vy * st - G * st * st / 2; vy -= G * st; x += p.vx * st }
    if (p.ok) { pad.visible = true; pad.position.set(p.land, 0.2, 0.3) } else { cross.visible = true; cross.position.set(p.stall ? L * Math.cos(sim.a) : p.land, p.stall ? L * Math.sin(sim.a) + 1.2 : p.land > 10 ? 1 : -0.6, 0.6); const s = 1 + Math.sin(clock * 18) * 0.15; cross.scale.set(s, s, s) }
    if (n) { dots.instanceMatrix.needsUpdate = true; dots.instanceColor.needsUpdate = true }
  }
  dots.count = n
  for (let i = 0; i < NP; i++) { const q = pp[i]; if (q.l > 0) { q.l -= dt * 1.3; q.vy -= 22 * dt; q.x += q.vx * dt; q.y += q.vy * dt; q.z += q.vz * dt } const s = Math.max(0, q.l) * q.s; dum.position.set(q.x, q.y, q.z); dum.rotation.set(q.l * 5, q.l * 3, 0); dum.scale.set(s, s, s); dum.updateMatrix(); parts.setMatrixAt(i, dum.matrix) } parts.instanceMatrix.needsUpdate = true
  for (let i = 0; i < NF; i++) { const f = ff[i]; f[1] += dt * 3; if (i < 16 ? f[1] > 34 : f[1] > -14) f[1] = i < 16 ? -14 : -99; dum.position.set(f[0], SEA + 0.05, f[1]); dum.rotation.set(-PI / 2, 0, 0); dum.scale.set(f[2] * (0.8 + 0.3 * Math.sin(clock * 2 + i)), 1, 1); dum.updateMatrix(); foam.setMatrixAt(i, dum.matrix) } foam.instanceMatrix.needsUpdate = true
  shopHit *= Math.exp(-dt * 3); shop.rotation.z = Math.sin(clock * 30) * shopHit * 0.06
  // camera
  shake *= Math.exp(-dt * 7); zoom = lerp(zoom, overT ? 1 : 0, 1 - Math.exp(-dt * (overT ? 9 : 5)))
  const sk = calm ? 0 : shake * 0.5, zx = overT || zoom > 0.02 ? (endX - cx) * 0.35 * zoom : 0
  cam.position.set(cx + zx + Math.sin(clock * 71) * sk, cy + Math.cos(clock * 83) * sk, cz * (1 - 0.14 * zoom)); cam.lookAt(cx + zx, ly - (W < H ? 5 : 2) * zoom, 0)
  if (overT) { const o = sim.cause.o; endX = Math.max(3, Math.min(sim.cause.type === 'long' ? 22 : 12, o.dx ?? 7)) }
  R.render(scene, cam)
  for (const f of floats) if (f.t < 1.2) { f.t += dt; v3.set(f.x, f.y + f.t * 2.5, 0).project(cam); const x = (v3.x * 0.5 + 0.5) * W, y = (0.5 - v3.y * 0.5) * H, s = f.t < 0.12 ? 0.4 + f.t * 6.5 : 1.18 - Math.min(0.18, f.t * 0.4); f.d.style.transform = `translate(${Math.max(60, Math.min(W - 60, x))}px,${y}px) translate(-50%,-50%) scale(${s * fs})`; f.d.style.opacity = f.t > 0.9 ? Math.max(0, (1.2 - f.t) / 0.3) : 1 }
}
let fs = 1, cx = 9, cy = 15, cz = 42, ly = 2, endX = 7
function resize() {
  W = innerWidth; H = innerHeight; fs = Math.min(1.7, Math.max(1, Math.min(W, H) / 560)); R.setSize(W, H, false); const as = W / H
  const halfW = 13.2, halfH = 11.5, dist = 44; cx = 9.2
  let hh = halfH; if (hh * as < halfW) hh = halfW / as
  cam.fov = 2 * Math.atan(hh / dist) * D; cam.aspect = as; const pitch = as < 1 ? 0.36 : 0.27
  cz = dist * Math.cos(pitch); cy = dist * Math.sin(pitch) + 2; ly = as < 1 ? Math.min(6, 2 + (hh - 11.5) * 0.2) : 3
  cam.updateProjectionMatrix()
}
// ---------- input
function down(e) {
  audio(); if (paused) { pause(false); return }
  $('tip').classList.add('off')
  if (sim.over) { if (overT < 0.95) return; $('end').classList.remove('on'); start() }
  sim.hold = true
}
const up = () => { sim.hold = false; if (AC && AC.state === 'suspended' && !paused) AC.resume() }
function pause(p) { paused = p; up(); $('pz').classList.toggle('on', p); if (AC) p ? AC.suspend() : AC.resume(); $('pa').textContent = p ? '▶' : 'II' }
addEventListener('pointerdown', e => { if (e.target.closest('button')) return; e.preventDefault(); down() }, { passive: false })
addEventListener('pointerup', up); addEventListener('pointercancel', up); addEventListener('blur', up); addEventListener('contextmenu', e => e.preventDefault())
addEventListener('keydown', e => { if (e.repeat) { if (e.code === 'Space') e.preventDefault(); return } if (e.code === 'KeyP' || e.code === 'Escape') return pause(!paused); if (e.code === 'KeyM') return mute(); if (['Space', 'Enter', 'ArrowUp', 'KeyW'].includes(e.code)) { if (e.target.tagName === 'BUTTON' && e.code === 'Enter') return; e.preventDefault(); down() } })
addEventListener('keyup', e => { if (['Space', 'Enter', 'ArrowUp', 'KeyW'].includes(e.code)) { up(); if (e.code === 'Space') e.preventDefault() } })
document.addEventListener('visibilitychange', () => { if (document.hidden && !sim.over) pause(true) })
function mute() { muted = !muted; mem.set('mute', muted); if (master) master.gain.value = muted ? 0 : 0.5; icons() }
function icons() { $('mu').textContent = muted ? '🔇' : '🔊'; $('ca').className = calm ? 'off' : '' }
$('mu').onclick = () => { audio(); mute() }; $('pa').onclick = () => pause(!paused); $('ca').onclick = () => { calm = !calm; mem.set('calm', calm); icons() }
$('sh').onclick = share; $('day').onclick = () => { daily = !daily; $('end').classList.remove('on'); start() }
$('br').onclick = e => { const b = e.target.dataset.b; if (b) { bridge = b; mem.set('bridge', b); drawBridges(); for (const k in decks) decks[k].visible = k === b } }
document.querySelectorAll('button').forEach(b => b.addEventListener('click', () => b.blur()))
icons(); start(); requestAnimationFrame(frame)
window.__g = { get sim() { return sim }, start, set life(v) { life = v }, get info() { return R.info.render } }
