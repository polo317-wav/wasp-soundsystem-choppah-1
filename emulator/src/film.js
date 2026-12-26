/* The film on top, as on Wasptribe's page: the display as a relief. Every lit pixel of a page stands up as a block, in WebGL without
 * a library; scrolling turns one page into the next, a finger or the mouse presses the blocks down. The pages: media/film (drawn by
 * src/film_pages.py), a strip of pictures each. Without WebGL 2, or when less motion is asked for, the page keeps its still hero */
{
const tour = document.getElementById("tour"), cv = document.getElementById("swarm"), calm = matchMedia("(prefers-reduced-motion: reduce)").matches;
const gl = calm ? null : cv.getContext("webgl2", { alpha: false, antialias: true });
/* each page's strip: its name, its pictures, which of them at a time t (seconds; b: the 16ths at 170 BPM) */
const PAGES = [["graffiti", 1, () => 0], ["voice", 16, (t, b) => [0, 1, 2, 3, 2, 3, 6, 7, 8, 8, 10, 11, 4, 5, 14, 15][b % 16]], ["scratch", 10, (t) => { const p = t * 170 / 120 % 1, u = p < .5 ? 2 * p : 2 - 2 * p; return Math.round(u * u * (3 - 2 * u) * 9); }],
  ["kick", 4, (t, b) => Math.max(0, 3 - b % 4)], ["fm1", 8, (t, b) => (b >> 1) % 8]];
/* shared by blocks and ground: how high the block of a place stands. A page changes into the next from left to right */
const HIGH = `precision highp sampler2DArray; uniform sampler2DArray pages; uniform vec3 mix2; uniform vec3 finger;
float rnd(vec2 p) { return fract(sin(dot(p, vec2(12.9898, 78.233))) * 43758.5453); }
float high(ivec2 c) { if (c.x < 0 || c.y < 0 || c.x > 127 || c.y > 63) return 0.;
  float m = clamp(mix2.z * 1.7 - float(c.x) / 128. * .5 - rnd(vec2(c)) * .2, 0., 1.); m = m * m * (3. - 2. * m);
  float a = texelFetch(pages, ivec3(c, int(mix2.x)), 0).r, b = texelFetch(pages, ivec3(c, int(mix2.y)), 0).r;
  vec2 d = vec2(c) + .5 - finger.xy; return (mix(a, b, m) * 2.6 + max(a, b) * sin(3.1416 * m) * 5.) * (1. - .85 * finger.z * exp(-dot(d, d) / 60.)); }`;
const BLOCK = `#version 300 es
layout(location=0) in vec3 p; layout(location=1) in vec3 n; uniform mat4 cam; out vec3 col; ${HIGH}
void main() { ivec2 c = ivec2(gl_InstanceID & 127, gl_InstanceID >> 7); float h = high(c);
  vec3 w = vec3(float(c.x) - 64. + p.x, 32. - float(c.y) - p.y, p.z * h); gl_Position = h < .03 ? vec4(2., 2., 2., 1.) : cam * vec4(w, 1.);
  col = n.z > .5 ? vec3(.075, .063, .02) : n.x < -.5 ? vec3(.62, .45, .0) : n.y > .5 ? vec3(.4, .28, 0.) : n.x > .5 ? vec3(.2, .13, 0.) : vec3(.27, .18, 0.);
  if (n.z < .5) col *= .55 + .45 * p.z; }`;
const COL = `#version 300 es
precision highp float; in vec3 col; out vec4 o; void main() { o = vec4(col, 1.); }`;
const GROUND = `#version 300 es
layout(location=0) in vec2 p; uniform mat4 cam; out vec2 at; void main() { at = vec2(p.x + 64., 32. - p.y); gl_Position = cam * vec4(p, 0., 1.); }`;
const SHADE = `#version 300 es
precision highp float; in vec2 at; out vec4 o; ${HIGH}
void main() { vec3 y = vec3(251., 210., 0.) / 255.; float s = 0.;
  for (int i = 1; i < 15; i++) { float t = float(i) * .5; if (high(ivec2(floor(at + vec2(-.8, -.6) * t))) > t * .62) { s = 1.; break; } }
  vec2 e = max(vec2(0.), abs(at - vec2(64., 32.)) - vec2(64., 32.)), f = abs(fract(at) - .5), w = fwidth(at);
  float line = max(smoothstep(.5 - w.x * 1.2, .5, f.x), smoothstep(.5 - w.y * 1.2, .5, f.y)) * step(max(e.x, e.y), 0.) * clamp(1. - max(w.x, w.y) * 2.2, 0., 1.);
  o = vec4(y * (1. - .2 * s - .07 * line), 1.); }`;

async function film() {
  const clamp = (v, a = 0, b = 1) => Math.min(b, Math.max(a, v)), soft = (v) => v * v * (3 - 2 * v);
  const copy = document.getElementById("copy"), steps = [...document.querySelectorAll("#steps li")], N = 128 * 64, LAST = steps.length;
  /* the pages, a byte a pixel: nothing, then each strip's pictures */
  const pages = [new Uint8Array(N)], first = [];
  await Promise.all(PAGES.map(async (p) => { const i = new Image(); i.src = `media/film/${p[0]}.png`; await i.decode(); p.img = i; }));
  for (const p of PAGES) {
    const c = document.createElement("canvas"), W = 128 * p[1]; c.width = W; c.height = 64; const g = c.getContext("2d", { willReadFrequently: true }); g.drawImage(p.img, 0, 0); const d = g.getImageData(0, 0, W, 64).data;
    first.push(pages.length); for (let k = 0; k < p[1]; k++) pages.push(Uint8Array.from({ length: N }, (_, i) => d[((i >> 7) * W + (i & 127) + k * 128) * 4] > 128 ? 255 : 0));
  }
  const program = (vs, fs) => { const p = gl.createProgram(); for (const [t, src] of [[gl.VERTEX_SHADER, vs], [gl.FRAGMENT_SHADER, fs]]) { const s = gl.createShader(t); gl.shaderSource(s, src); gl.compileShader(s); gl.attachShader(p, s); } gl.linkProgram(p); if (!gl.getProgramParameter(p, gl.LINK_STATUS)) throw new Error(gl.getProgramInfoLog(p) || "WebGL"); return { p, u: Object.fromEntries(["cam", "mix2", "finger"].map((n) => [n, gl.getUniformLocation(p, n)])) }; };
  const blocks = program(BLOCK, COL), ground = program(GROUND, SHADE);
  const mesh = (data, sizes) => { const a = gl.createVertexArray(); gl.bindVertexArray(a); gl.bindBuffer(gl.ARRAY_BUFFER, gl.createBuffer()); gl.bufferData(gl.ARRAY_BUFFER, new Float32Array(data), gl.STATIC_DRAW); let o = 0; const all = sizes.reduce((x, y) => x + y) * 4; sizes.forEach((n, i) => { gl.enableVertexAttribArray(i); gl.vertexAttribPointer(i, n, gl.FLOAT, false, all, o); o += n * 4; }); return a; };
  const cube = [], a = .04, b = .96, face = (n, q) => { for (const i of [0, 1, 2, 0, 2, 3]) cube.push(...q[i], ...n); };
  face([0, 0, 1], [[a, a, 1], [b, a, 1], [b, b, 1], [a, b, 1]]); face([-1, 0, 0], [[a, a, 0], [a, a, 1], [a, b, 1], [a, b, 0]]); face([1, 0, 0], [[b, a, 0], [b, b, 0], [b, b, 1], [b, a, 1]]); face([0, 1, 0], [[a, a, 0], [b, a, 0], [b, a, 1], [a, a, 1]]); face([0, -1, 0], [[a, b, 0], [a, b, 1], [b, b, 1], [b, b, 0]]);
  const cubes = mesh(cube, [3, 3]), floor = mesh([-80, -48, 80, -48, 80, 48, -80, -48, 80, 48, -80, 48], [2]);
  gl.bindTexture(gl.TEXTURE_2D_ARRAY, gl.createTexture()); gl.pixelStorei(gl.UNPACK_ALIGNMENT, 1);
  const all = new Uint8Array(N * pages.length); pages.forEach((p, i) => all.set(p, i * N)); gl.texImage3D(gl.TEXTURE_2D_ARRAY, 0, gl.R8, 128, 64, pages.length, 0, gl.RED, gl.UNSIGNED_BYTE, all);
  for (const k of [gl.TEXTURE_MIN_FILTER, gl.TEXTURE_MAG_FILTER]) gl.texParameteri(gl.TEXTURE_2D_ARRAY, k, gl.NEAREST);
  gl.enable(gl.DEPTH_TEST); gl.clearColor(251 / 255, 210 / 255, 0, 1);

  /* how the display is looked at, by stop: up from the table, round, where on the screen (halves of it), its width against the screen's */
  const wide = () => innerWidth > 820 && innerWidth > innerHeight;
  const LOOK = [[[48, -20, .38, .4, .56], [58, 16, .36, 0, .6], [50, -18, .36, 0, .62], [66, 10, .36, .02, .58], [58, 0, 0, .26, .8]],
    [[48, -18, 0, .42, 1.02], [62, 12, 0, .36, .94], [54, -14, 0, .36, .96], [70, 8, 0, .36, .92], [62, 0, 0, .3, 1.0]],
    [[52, -16, .48, .04, .46], [58, 14, .42, .02, .5], [54, -14, .42, .02, .5], [66, 8, .42, .02, .5], [66, 0, 0, .26, .52]]];   // (a phone held sideways)
  const FOV = Math.tan(14 * Math.PI / 180); let W = 1, H = 1, seen = false, now = 0, born = 0, last = 0, cam = null, loud = 0; const finger = [64, 32, 0], aim = [64, 32, 0];
  function size() { const r = Math.min(devicePixelRatio, 2); W = cv.clientWidth; H = cv.clientHeight; cv.width = W * r; cv.height = H * r; gl.viewport(0, 0, cv.width, cv.height); }
  /* eye on a ball round the middle of the display: right, up and back of it, then the screen */
  function look([up, round, ox, oy, width]) {
    const p = up * Math.PI / 180, r = round * Math.PI / 180, asp = W / H, d = 64 / (FOV * asp * width) + 6, back = [Math.sin(r) * Math.cos(p), -Math.cos(r) * Math.cos(p), Math.sin(p)], right = [Math.cos(r), Math.sin(r), 0], top = [-Math.sin(p) * Math.sin(r), Math.sin(p) * Math.cos(r), Math.cos(p)];
    const fx = 1 / (FOV * asp), fy = 1 / FOV, n = 10, f = 2000, z = -(f + n) / (f - n), m = [];
    for (let i = 0; i < 3; i++) { const w = -back[i]; m.push(right[i] * fx + w * ox, top[i] * fy + w * oy, back[i] * z, w); }
    m.push(d * ox, d * oy, -d * z - 2 * f * n / (f - n), d);
    cam = { m, d, back, right, top, fx, fy, ox, oy };
  }
  /* where a finger on the glass meets the display */
  function under(e) {
    const q = cv.getBoundingClientRect(), u = ((e.clientX - q.left) / W * 2 - 1 - cam.ox) / cam.fx, v = (1 - (e.clientY - q.top) / H * 2 - cam.oy) / cam.fy, ray = [0, 1, 2].map((i) => cam.right[i] * u + cam.top[i] * v - cam.back[i]), t = -cam.back[2] * cam.d / ray[2];
    aim[0] = cam.back[0] * cam.d + ray[0] * t + 64; aim[1] = 32 - (cam.back[1] * cam.d + ray[1] * t); aim[2] = t > 0 ? 1 : 0;
  }
  const show = (e, o, y) => { e.style.opacity = o; e.style.transform = `translate3d(0,${y.toFixed(1)}px,0)`; e.style.visibility = o < .01 ? "hidden" : "visible"; };
  function frame(ms) {
    if (!seen) return; requestAnimationFrame(frame);
    const t = ms / 1000, dt = Math.min(.05, t - last); last = t; born ||= t;
    const goal = clamp((scrollY - tour.offsetTop) / Math.max(1, tour.offsetHeight - innerHeight)) * LAST; now += (goal - now) * (1 - Math.exp(-dt * 9)); if (Math.abs(goal - now) > 1.6) now = goal;
    const at = Math.min(LAST - 1, Math.floor(now)), f = clamp((now - at - .3) / .6), come = clamp((t - born - .1) / 1.5), L = LOOK[wide() ? innerHeight < 560 ? 2 : 0 : 1], k = soft(f);
    const play = window.waspPlaying ?? null, beat = Math.floor((play === null ? t : (ms - play) / 1000) * 170 / 60 * 4), page = (i) => first[i] + PAGES[i][2](t, beat);
    loud = clamp(loud + (play === null ? -dt : dt) * 1.6);                 // the voice plays: the graffiti gives way to its waveform
    look(L[at].map((q, j) => q + (L[at + 1][j] - q) * k + (j === 1 ? Math.sin(t * .4) * 1.6 : 0)));
    const go = 1 - Math.exp(-dt * 10); if (finger[2] < .02) { finger[0] = aim[0]; finger[1] = aim[1]; } for (let i = 0; i < 3; i++) finger[i] += (aim[i] - finger[i]) * go;
    const change = come < 1 && now < .3 ? [0, first[0], come] : at === 0 && f === 0 && loud > 0 ? [first[0], page(1), loud] : [page(at), page(at + 1), f];
    gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT);
    for (const [g, a, n] of [[ground, floor, 0], [blocks, cubes, N]]) { gl.useProgram(g.p); gl.uniformMatrix4fv(g.u.cam, false, cam.m); gl.uniform3fv(g.u.mix2, change); gl.uniform3fv(g.u.finger, finger); gl.bindVertexArray(a); if (n) gl.drawArraysInstanced(gl.TRIANGLES, 0, 30, n); else gl.drawArrays(gl.TRIANGLES, 0, 6); }
    show(copy, 1 - clamp(now / .32), -now * 150);
    steps.forEach((e, i) => { const d = now - (i + 1), o = d < 0 ? clamp(1 + (d + .08) / .24) : i === LAST - 1 ? 1 : clamp(1 - (d - .2) / .2); show(e, o, d < 0 ? (1 - o) * 60 : (o - 1) * 60); });
  }
  document.documentElement.classList.add("film"); size(); new ResizeObserver(size).observe(cv);
  tour.addEventListener("pointermove", (e) => { if (cam) under(e); }, { passive: true });
  for (const n of ["pointerleave", "pointerup", "pointercancel"]) tour.addEventListener(n, (e) => { if (n === "pointerleave" || e.pointerType !== "mouse") aim[2] = 0; });
  cv.addEventListener("webglcontextlost", () => { seen = false; document.documentElement.classList.remove("film"); for (const e of [copy, ...steps]) e.removeAttribute("style"); });
  new IntersectionObserver((e) => { const was = seen; seen = e[e.length - 1].isIntersecting; if (seen && !was) { last = performance.now() / 1000; requestAnimationFrame(frame); } }).observe(tour);
}
if (gl) film().catch((e) => { console.warn("Film:", e); document.documentElement.classList.remove("film"); });
}
