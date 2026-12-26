/* WASP CHOPPER, the page's own moving parts, as on Wasptribe's page: the bar that names the section, MENU's list, the button that plays the voice, the folds */
{
const $ = (s) => document.querySelector(s);
/* the bar on top is the firmware's title band: it names the section you are in, dark on yellow and yellow on dark; MENU opens the list */
{ const list = $("#mlist"), rows = [...list.querySelectorAll("a")], bar = $(".top"), parts = rows.map((a) => { const e = $(a.hash); return e.closest("details.fold") ?? e; });
  rows.forEach((a, i) => a.parentNode.style.setProperty("--i", i));
  let at = -2, due = false;
  const where = () => { const y = innerHeight * .4, i = parts.findLastIndex((e) => e.getBoundingClientRect().top < y); $("#barAt").textContent = i < 0 ? "" : rows[i].firstChild.textContent; if (i === at) return; at = i; rows.forEach((a, k) => a.toggleAttribute("aria-current", k === i)); };
  const ground = () => bar.classList.toggle("lit", !document.elementsFromPoint(innerWidth / 2, 60).some((e) => e.matches(".tour, .yellow")));
  const look = () => { due = false; where(); ground(); }, ask = () => { if (!due) { due = true; requestAnimationFrame(look); } };
  addEventListener("scroll", ask, { passive: true }); addEventListener("resize", ask); look();
  $("#mopen").onclick = () => { list.showModal(); rows[Math.max(0, at)].focus(); }; $("#mexit").onclick = () => list.close();
  list.onclick = (e) => { if (e.target === list || e.target.closest("a")) list.close(); };
  list.onkeydown = (e) => { const d = { ArrowDown: 1, ArrowUp: -1 }[e.key]; if (d) { e.preventDefault(); rows[(rows.indexOf(document.activeElement) + d + rows.length) % rows.length].focus(); } }; }

/* the voice from the first picture: the same player as the keys further down; the relief shows its waveform meanwhile (film.js) */
{ const hero = $("#heroPlay"), play = $("#taPlay"); window.waspPlaying = null;
  hero.addEventListener("click", () => play.click());
  new MutationObserver(() => { const on = !/^(Abspielen|Play)$/.test(play.textContent.trim()); if (on === (window.waspPlaying !== null)) return; window.waspPlaying = on ? performance.now() : null; hero.setAttribute("aria-pressed", on); }).observe(play, { childList: true, characterData: true, subtree: true }); }

/* a link into a fold opens it */
const open = (id) => { const f = id && document.getElementById(id)?.closest("details.fold"); if (f && !f.open) { f.open = true; return f; } };
addEventListener("click", (e) => { const a = e.target.closest?.('a[href^="#"]'); if (a) open(a.hash.slice(1)); }, true);
addEventListener("hashchange", () => open(location.hash.slice(1))); if (open(location.hash.slice(1))) document.getElementById(location.hash.slice(1)).scrollIntoView();
for (const f of document.querySelectorAll("details.fold")) f.addEventListener("toggle", () => dispatchEvent(new Event("resize")));
}
