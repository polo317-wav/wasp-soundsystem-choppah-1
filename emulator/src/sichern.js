/* ---------------------------------------------------------------- the FM-1's memory to a file and back (section #sichern).
 * What WASP CHOPPER saves: fm1-base's backup protocol (PB, from its web/backup/index.html, device/backup.c); the player's
 * samples (the two zones of VOICE CHOP, the drum kit) after it, in the file's section "SMPL": for each of zones 0, 1, 2:
 * u8 zone, u32 size, its bytes as they lie in the flash. This firmware starts again as soon as a restore is in, before
 * it says so (app_backup_restored: plat_restart): the USB port going after SEL is the yes; then it is found again, the
 * samples sent, and its memory read once more and compared. */
const SICH = (() => {
  const $ = (id) => document.getElementById(id), L = (de, en) => (window.WASP_LANG === "en" ? en : de);
  const TAG = "SMPL", EXT = "wasp", ZN = 3, wait = (ms) => new Promise((r) => setTimeout(r, ms));
  let access = null, busy = false, picked = null, last = null;
  const T = { find: 40000, step: 1500 };
  class Link {
    constructor(input, output) {
      this.input = input; this.output = output; this.q = []; this.waiter = null; this.gone = false;
      input.onmidimessage = (ev) => { if (ev.data[0] !== 0xF0) return; this.q.push(Array.from(ev.data)); if (this.waiter) { const w = this.waiter; this.waiter = null; w(); } };
      this.watch = (e) => { if ((e.port === input || e.port === output || e.port?.id === input.id || e.port?.id === output.id) && e.port.state === "disconnected") this.gone = true; };
      access?.addEventListener?.("statechange", this.watch);
    }
    get lost() { return this.gone || this.input.state === "disconnected" || this.output.state === "disconnected"; }
    send(b) { try { this.output.send(b); return true; } catch { return false; } }
    drain() { this.q.length = 0; }
    async read(ms) {
      if (!this.q.length) { let t; await Promise.race([new Promise((r) => { this.waiter = r; }), new Promise((r) => { t = setTimeout(r, Math.max(ms, 0)); })]); clearTimeout(t); this.waiter = null; }
      return this.q.shift() || null;
    }
    close() { this.input.onmidimessage = null; access?.removeEventListener?.("statechange", this.watch); }
  }
  /* ---- the samples: F0 7D 43 48, zone << 4 | command, 7-bit data, F7 (as VOX.link) */
  const le = (v) => [v & 255, (v >> 8) & 255, (v >> 16) & 255, (v >>> 24) & 255];
  const err = (code, m) => Object.assign(new Error(m || code), { code });
  async function ask(link, cmd, data = [], ms = 4000) {
    link.drain();
    link.send(Uint8Array.from([0xF0, 0x7D, 0x43, 0x48, cmd, ...VOX.pack7(Uint8Array.from(data)), 0xF7]));
    const end = Date.now() + ms;
    while (Date.now() < end) {
      const d = await link.read(Math.min(500, end - Date.now()));
      if (!d) { if (link.lost) throw err("lost"); continue; }
      if (d[1] === 0x7D && d[2] === 0x43 && d[3] === 0x48 && (d[4] & 0x3F) === cmd) {
        if (d[5]) throw err(d[5] === 1 ? "playing" : "zone", "Code " + d[5]);
        return VOX.unpack7(Uint8Array.from(d.slice(6, -1)));
      }
    }
    throw err("stopped");
  }
  async function sizes(link) {
    const a = await ask(link, 1), v = new DataView(a.buffer, a.byteOffset, a.byteLength), k = await ask(link, 0x21), w = new DataView(k.buffer, k.byteOffset, k.byteLength);
    return [v.getUint32(12, true), v.getUint32(24, true), w.getUint32(4, true)];
  }
  async function readSamples(link, on) {
    const sz = await sizes(link), all = sz.reduce((a, b) => a + b, 0) || 1, out = [];
    let done = 0;
    for (let z = 0; z < ZN; z++) {
      out.push(z, ...le(sz[z]));
      for (let off = 0; off < sz[z]; off += 256) {
        const n = Math.min(256, sz[z] - off), r = await ask(link, z << 4 | 5, [...le(off), ...le(n)]);
        if (r.length < 4 + n) throw err("lost");
        for (let i = 0; i < n; i++) out.push(r[4 + i]);
        on((done += n) / all);
      }
    }
    return Uint8Array.from(out);
  }
  function zones(data) {                         /* the section's zones, or a throw */
    const o = [];
    for (let p = 0; p < data.length;) {
      if (p + 5 > data.length) throw err("file");
      const z = data[p], n = (data[p + 1] | data[p + 2] << 8 | data[p + 3] << 16 | data[p + 4] << 24) >>> 0;
      if (z !== o.length || z >= ZN || n > (z === 2 ? 8192 : VOX.ZONE_CAP[z]) || (n && n < 32) || p + 5 + n > data.length) throw err("file");
      o.push(data.subarray(p + 5, p + 5 + n));
      p += 5 + n;
    }
    if (o.length !== ZN) throw err("file");
    return o;
  }
  const names = (zs) => zs.slice(0, 2).flatMap((z) => (z.length ? VOX.splitBank(z).map((b) => VOX.readBank(b).name) : []));
  async function writeSamples(link, zs, on) {
    const all = zs.reduce((a, z) => a + z.length, 0) || 1, have = await sizes(link);
    let done = 0;
    for (let z = 0; z < ZN; z++) {
      const img = zs[z];
      if (!img.length) { if (have[z]) await ask(link, z << 4 | 6, [], 20000); continue; }
      await ask(link, z << 4 | 2, le(img.length), 20000);
      for (let off = 16; off < img.length; off += 512) {
        await ask(link, z << 4 | 3, [...le(off), ...img.subarray(off, off + 512)], 6000);
        on((done + Math.min(off + 512, img.length)) / all);
      }
      await ask(link, z << 4 | 4, img.subarray(0, 16), 8000);
      done += img.length;
    }
  }
  /* ---- the page */
  function say(de, en, kind = "") { last = [de, en, kind]; const s = $("siStatus"); s.textContent = L(de, en); s.className = "si-status " + kind; }
  function bar(p) { const b = $("siBar"); b.hidden = p == null; if (p != null) b.value = Math.round(p * 100); }
  function setBusy(on) { busy = on; $("siSave").disabled = on; $("siFile").disabled = on; $("siPick").classList.toggle("off", on); $("siBack").disabled = on || !picked; if (on) $("siAsk").hidden = true; }
  function fail(e) {
    const M = {
      nomidi: ["Das geht nur in Chrome oder Edge am Computer.", "This works only in Chrome or Edge on a computer."],
      denied: ["Der MIDI-Zugriff wurde nicht erlaubt. Links in der Adresszeile MIDI erlauben und noch einmal drücken.", "MIDI access was not allowed. Allow MIDI at the left of the address bar and press again."],
      notfound: ["Kein FM-1 mit WASP CHOPPER gefunden. Datenkabel prüfen, einschalten und andere MIDI-Programme schließen.", "No FM-1 with WASP CHOPPER found. Check the data cable, switch it on and close other MIDI programs."],
      model: ["Auf dem FM-1 läuft eine andere Firmware. Sichern geht nur mit WASP CHOPPER.", "The FM-1 runs another firmware. This works only with WASP CHOPPER."],
      lost: ["Die Verbindung ist abgebrochen. Kabel prüfen und noch einmal versuchen.", "The connection was lost. Check the cable and try again."],
      stopped: ["Das FM-1 antwortet nicht mehr. Noch einmal versuchen.", "The FM-1 stopped answering. Try again."],
      playing: ["Erst STOP: PLAY am FM-1 drücken, bis der Track steht, dann noch einmal.", "Stop first: press PLAY on the FM-1 until the track has stopped, then try again."],
      file: ["Diese Datei ist keine Sicherung von WASP CHOPPER oder sie ist beschädigt.", "This file is no WASP CHOPPER backup, or it is damaged."],
    }[e && e.code] || ["Das hat nicht geklappt: " + (e && e.message || e), "That did not work: " + (e && e.message || e)];
    const add = e && e.after ? ["Einstellungen und Patterns sind zurück, die Samples noch nicht. ", "Settings and patterns are back, the samples are not yet. "] : ["", ""];
    say(add[0] + M[0], add[1] + M[1], "bad");
  }
  async function connect() {
    if (!navigator.requestMIDIAccess) throw err("nomidi");
    if (!access) { try { access = await navigator.requestMIDIAccess({ sysex: true }); } catch { throw err("denied"); } }
    return PB.find(access, (i, o) => new Link(i, o));
  }
  async function again() {                       /* the FM-1 back after its restart */
    const end = Date.now() + T.find;
    await wait(T.step);
    for (;;) {
      try { return await connect(); } catch (e) { if (Date.now() > end || (e.code !== "notfound" && e.code !== "lost")) throw e; }
      await wait(T.step);
    }
  }
  const fileName = () => { const d = new Date(), p = (v) => String(v).padStart(2, "0"); return `wasp-chopper-sicherung-${d.getFullYear()}-${p(d.getMonth() + 1)}-${p(d.getDate())}.${EXT}`; };
  async function save() {
    if (busy) return;
    setBusy(true);
    let dev = null;
    try {
      say("Suche dein FM-1 …", "Looking for your FM-1 …");
      dev = await connect();
      bar(0);
      const { image, flags } = await PB.backup(dev.link, (n) => { bar(Math.min(0.2, n / 60000 * 0.2)); say("Lese Einstellungen, Kicks und Patterns …", "Reading settings, kicks and patterns …"); });
      const smp = await readSamples(dev.link, (p) => { bar(0.2 + 0.8 * p); say(`Lese deine Samples … ${Math.round(p * 100)} %`, `Reading your samples … ${Math.round(p * 100)}%`); });
      const file = PB.join(image, [{ tag: TAG, data: smp }]), chk = PB.split(file);
      PB.parse(chk.image);
      const nm = names(zones(chk.sections[0].data)), a = document.createElement("a"), url = URL.createObjectURL(new Blob([file], { type: "application/octet-stream" }));
      a.href = url; a.download = fileName();
      document.body.append(a); a.click(); a.remove();
      setTimeout(() => URL.revokeObjectURL(url), 60000);
      const play = flags & 1;
      say(`Gesichert: ${a.download} liegt in deinen Downloads, mit ${nm.length} ${nm.length === 1 ? "Sample" : "Samples"}.` + (play ? " Der Track lief: Was noch nicht gespeichert war, fehlt darin. Für alles erst STOP drücken und noch einmal sichern." : ""),
          `Backed up: ${a.download} is in your downloads, with ${nm.length} ${nm.length === 1 ? "sample" : "samples"}.` + (play ? " The track was running: what was not saved yet is missing. For everything, stop first and back up again." : ""), "ok");
    } catch (e) { fail(e); } finally { bar(null); dev?.link.close(); setBusy(false); }
  }
  async function choose(f) {
    picked = null;
    $("siAsk").hidden = true;
    if (f) try {
      const { image, sections } = PB.split(new Uint8Array(await f.arrayBuffer())), objs = PB.parse(image).objs, s = sections.find((x) => x.tag === TAG), zs = s ? zones(s.data) : null, nm = zs ? names(zs) : [];
      picked = { name: f.name, image, objs, zs };
      say(`${f.name} ist in Ordnung. ` + (zs ? `Samples darin: ${nm.length ? nm.join(", ") : "keine"}.` : "Samples sind nicht darin, die auf dem FM-1 bleiben."),
          `${f.name} is fine. ` + (zs ? `Samples in it: ${nm.length ? nm.join(", ") : "none"}.` : "It holds no samples, those on the FM-1 stay."));
    } catch (e) { fail(e.code ? e : err("file")); }
    setBusy(false);
  }
  /* the memory read again: the same as the file's? (the settings aside, object 0 and the last: they change by being used) */
  async function same(link, objs) {
    const now = PB.parse((await PB.backup(link)).image).objs;
    return objs.slice(1, -1).every((o) => { const n = now.find((x) => x.obj === o.obj); return n && n.data.length === o.data.length && n.data.every((b, i) => b === o.data[i]); });
  }
  async function back() {
    if (busy || !picked) return;
    const p = picked;
    setBusy(true);
    let dev = null, asked = false, after = false;
    try {
      say("Suche dein FM-1 …", "Looking for your FM-1 …");
      dev = await connect();
      bar(0);
      let code = 0;
      try {
        code = await PB.restore(dev.link, p.image, (what, pct) => {
          if (what === "progress") { bar(pct / 100 * 0.2); say("Schicke die Sicherung und prüfe sie …", "Sending the backup and checking it …"); }
          if (what === "ask") { asked = true; say("Jetzt am FM-1: SEL drücken zum Zurückspielen, HOME zum Abbrechen.", "Now on the FM-1: press SEL to restore, HOME to cancel.", "ask"); }
        });
      } catch (e) { if (!(asked && e.code === "lost")) throw e; }   /* (gone after the question: its restart, the yes) */
      if (code === PB.PLAYING) throw err("playing");
      if (code === PB.DECLINED) { say("Abgebrochen. Auf dem FM-1 ist alles, wie es war.", "Cancelled. Everything on the FM-1 is as it was."); return; }
      if (code) throw err("code", PB.ERRORS[code] || "Code " + code);
      dev.link.close(); dev = null;
      say("Das FM-1 startet neu …", "The FM-1 restarts …");
      dev = await again();
      say("Prüfe, ob alles angekommen ist …", "Checking that everything arrived …");
      if (!(await same(dev.link, p.objs))) { say("Das FM-1 hat nicht alles übernommen. Noch einmal zurückspielen und am FM-1 SEL drücken.", "The FM-1 did not take everything. Restore again and press SEL on the FM-1.", "bad"); return; }
      after = true;
      if (p.zs) await writeSamples(dev.link, p.zs, (q) => { bar(0.2 + 0.8 * q); say(`Schicke deine Samples … ${Math.round(q * 100)} %`, `Sending your samples … ${Math.round(q * 100)}%`); });
      say("Fertig. Alles ist wieder auf dem FM-1.", "Done. Everything is back on the FM-1.", "ok");
    } catch (e) { if (after) e.after = true; fail(e); } finally { bar(null); dev?.link.close(); setBusy(false); }
  }
  function init() {
    $("siSave").addEventListener("click", save);
    if (/iPhone|iPad|iPod|Android/.test(navigator.userAgent)) $("siFile").removeAttribute("accept");
    $("siFile").addEventListener("change", (e) => { choose(e.target.files[0]); e.target.value = ""; });
    $("siBack").addEventListener("click", () => { $("siAsk").hidden = false; $("siYes").focus(); });
    $("siNo").addEventListener("click", () => { $("siAsk").hidden = true; $("siBack").focus(); });
    $("siYes").addEventListener("click", back);
    addEventListener("resize", () => { if (last) $("siStatus").textContent = L(last[0], last[1]); });   /* (the language's switch tells by it) */
    addEventListener("beforeunload", (e) => { if (busy) { e.preventDefault(); e.returnValue = ""; } });
  }
  return { init, T };
})();
/* ---------------------------------------------------------------- a fault told (section #melden): a GitHub issue filled in, or its text to copy */
const MELDEN = (() => {
  const $ = (id) => document.getElementById(id), L = (de, en) => (window.WASP_LANG === "en" ? en : de), VER = "0.9.4.0";
  const ISSUES = "https://github.com/polo317-wav/wasp-chopper/issues/new";
  function browser() {
    const u = navigator.userAgent, m = /(Edg|OPR|Firefox|CriOS|FxiOS|Chrome)\/(\d+)/.exec(u) || /(Version)\/([\d.]+).*Safari/.exec(u);
    const os = /iPhone|iPad/.test(u) ? "iOS" : /Android/.test(u) ? "Android" : /Windows/.test(u) ? "Windows" : /Mac/.test(u) ? "macOS" : /CrOS/.test(u) ? "ChromeOS" : /Linux/.test(u) ? "Linux" : "?";
    return `${m ? ({ Edg: "Edge", OPR: "Opera", CriOS: "Chrome", FxiOS: "Firefox", Version: "Safari" }[m[1]] || m[1]) + " " + m[2] : "?"}, ${os}`;
  }
  const facts = () => `${L("Webseite", "Website")}: ${VER} · Browser: ${browser()} · ${L("Fenster", "Window")}: ${innerWidth} × ${innerHeight}`;
  const text = () => {
    const w = $("meWhere"), v = $("meVer").value.trim();
    return [`**${L("Wo", "Where")}:** ${w.options[w.selectedIndex].text}`, `**${L("Version auf dem Startbild", "Version on the start screen")}:** ${v || L("nicht angegeben", "not given")}`, "",
            `**${L("Was ist passiert?", "What happened?")}**`, $("meWhat").value.trim() || "…", "", facts()].join("\n");
  };
  const title = () => { const t = $("meWhat").value.trim().split(/[\n.!?]/)[0].slice(0, 70).trim(); return t || L("Fehler in der Beta", "Fault in the beta"); };
  function note(de, en, bad) { const s = $("meStatus"); s.textContent = L(de, en); s.classList.toggle("bad", !!bad); }
  function ok() { if ($("meWhat").value.trim().length > 4) return true; note("Schreib kurz, was passiert ist.", "Write a few words on what happened.", true); $("meWhat").focus(); return false; }
  function init() {
    const f = () => { $("meFacts").textContent = facts(); };
    f(); addEventListener("resize", f);
    $("meGo").addEventListener("click", (e) => {
      if (!ok()) { e.preventDefault(); return; }
      $("meGo").href = `${ISSUES}?title=${encodeURIComponent(title())}&body=${encodeURIComponent(text().slice(0, 5000))}`;
      note("GitHub öffnet sich mit deinem Text. Dort noch auf „Create“ drücken.", "GitHub opens with your text. Press “Create” there.");
    });
    $("meCopy").addEventListener("click", async () => {
      if (!ok()) return;
      try { await navigator.clipboard.writeText(title() + "\n\n" + text()); note("Kopiert. Schick den Text an DJ Poloch 23.", "Copied. Send the text to DJ Poloch 23."); }
      catch { note("Kopieren geht hier nicht. Nimm den Knopf für GitHub.", "Copying does not work here. Use the GitHub button.", true); }
    });
  }
  return { init };
})();
