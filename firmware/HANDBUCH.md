# WASP CHOPPER: das Handbuch

WASP CHOPPER von DJ Poloch 23 macht aus dem M-VAVE FM-1 eine Hardcore-Break-Maschine mit deinen eigenen Vocals im Takt.
Dieses Handbuch erklärt jede Seite, jeden Regler und jedes Tastenkürzel. Die Seiten VOICE und VOICE FX sowie HOT DRIVE und
LOUD DIST haben ihre eigene [Anleitung](ANLEITUNG.md). Die Firmware basiert auf LOAF BREAKER von FLEXOR
([NOTICE.md](NOTICE.md)). ([English](MANUAL.md))

Der Break ist ein Schlagzeug: Die Firmware erkennt in jedem Slice einen Kick, eine Snare oder eine Hi-Hat (die Slice Map, §4).

## In fünf Minuten loslegen

Zum Anfangen brauchst du nicht das ganze Handbuch. Ein neues FM-1 startet im Modus **BEGINNER** (nur die wichtigsten Seiten).
**EXPERT** (alles) findest du unter SYSTEM › SETUP: GLO drücken, SELECT einmal drehen, K3 MODE nach rechts.

**1. PLAY drücken.** Der Break läuft mit seinem Kick. **ALGORITHM** wählt einen anderen Break (er kommt am Ende der laufenden
Schleife, ohne Lücke), **SELECT** stellt das Tempo ein.

**2. Die weißen Tasten spielen.** Jede ist ein Slice des Breaks. Antippen: dieser Slice. Halten: Er läuft im Takt in Schleife,
bis du loslässt. Spiel ein paar nacheinander, und du choppst.

**3. Eine schwarze Taste halten.** Die schwarzen Tasten sind Live-Effekte: Rolls, Rückwärts, Bandstopp, Filter, Echo. Sie wirken,
solange du sie hältst, und lassen sich kombinieren. Währenddessen stellen K1–K4 sie ein.

**4. EDIT drücken.** Das ist der Kick, groß gezeichnet. Im BEGINNER: K1 ein eingebauter Kick (909 bis DOOMCORE), K2 sein DISTO,
K3 sein SUB DRIVE, K4 sein DRIVE. EDIT noch einmal: die nächste Seite (DIST, SHAPE, TONE, SCULPT, EQ, MIX).

**5. Droppen.** **SEL** halten und **ENV** drücken: Der Break baut sich auf, wird still und droppt am Ende seiner Schleife.

Dann sichern: **SAVE** speichert alles (oder AUTO SAVE einschalten, SYSTEM › SETUP K4).

Drei Dinge, die von Anfang an helfen:

- **SEL allein antippen**, und der Bildschirm zeigt alle Kürzel, die gerade gehen.
- **Die Taste einer Seite noch einmal drücken** öffnet ihre zweite Seite (EXPERT; 1/2 oder 2/2 rechts neben den Tabs). ENV noch
  einmal ist zum Beispiel TRACKS, PLAY und die Chains. **HOME gehalten** öffnet die zweite Seite von HOME: SPLIT+, CHAOS, CHAOS+,
  SHRED. FX geht zurück zu HOME. Im BEGINNER bringt dich jede Seitentaste zurück zu HOME.
- **SEL halten und K1–K4 drehen, auf jeder Seite**: Der Kick ändert sich, während er spielt (ab Werk DRIVE, SCREAM, D+ SCREECH,
  DISTO). Zweimal schnell auf SEL, und es bleibt gehalten (es blinkt). So hast du beide Hände frei.


---

## Inhalt

1. Installieren und aktualisieren
2. Das FM-1 und seine Modi
3. Sich zurechtfinden
4. HOME: den Break spielen
5. Die schwarzen Tasten
6. ARP: Effekte, Regler und Motion
7. Patterns und der Sequencer
8. SONG: Tracks, Builds und Drops
9. Der Kick
10. Snare, Hi-Hat und Clap
11. MIX
12. EFFECTS: die FX-Kette
13. SYSTEM
14. Mit dem Computer
15. Alle Kürzel
16. Die Bedienkarte
17. Speichern und Speicher
18. Hilfe bei Problemen

---

## 1. Installieren und aktualisieren

**Erst ausprobieren.** Auf der Webseite läuft WASP CHOPPER im Browser, mit Ton und mit der Maus gespielt. Es ist derselbe Code
wie auf dem FM-1.

**Installieren.** Öffne am Computer den Flasher der Webseite in Chrome oder Edge, schließ das FM-1 per USB an und drück Install.
Beim Schreiben zeigt das FM-1 das Bild von WASP CHOPPER, UPDATING und DO NOT UNPLUG, dazu füllt sich ein Balken. Die Seite sagt,
wann es fertig ist. Läuft auf dem FM-1 die Firmware FM1 Open von M-VAVE, spiel erst die Original-Firmware zurück (Workbench von
M-VAVE, *Restore original*) und installiere dann WASP CHOPPER.

**Aktualisieren.** Dieselbe Seite installiert die neueste Version über deine. Was du gespeichert hast, bleibt: Kicks, Patterns,
Tracks, Einstellungen, deine Breaks und Drum-Samples. Eine neue Einstellung beginnt mit ihrem Standardwert.

**Zurück.** Die Workbench von M-VAVE (*Restore original*) spielt die Original-Firmware zurück. Bevor du eine andere Firmware über
WASP CHOPPER installierst, leert SYSTEM › RESET › WIPE MEMORY (§13) den Speicher des FM-1.


---

## 2. Das FM-1 und seine Modi

### Das Bedienfeld

| Bedienelement | In WASP CHOPPER |
| --- | --- |
| 16 weiße Tasten | Die 16 Slices des Breaks (auf den meisten Seiten), die Schritte auf SEQ, die Effekte auf ARP |
| 11 schwarze Tasten | Live-Effekte und Schalter, jede mit einer Funktion (§5) |
| PLAY | Start / Stopp |
| REC | Nimmt die Tasten ins Pattern auf; im REC MODE BLACK KEYS ein zweites SEL (§5) |
| SEL | Die Umschalttaste: SEL + eine Taste oder ein Regler macht deren zweite Aufgabe |
| SAVE | Speichert alles |
| Seitentasten | HOME, EDIT, SEQ, ENV, LFO, FX, ARP, GLO: die Seiten (§3) |
| OCT− / OCT+ | Die Tonhöhe des Breaks in Halbtönen (beide zusammen: zurück auf 0) |
| Obere Drehgeber | SELECT, ALGORITHM, PRESETS: die Tabs, was du bearbeitest, was hineinkommt (§3) |
| K1–K4 | Die vier Werte der Seite, unten auf dem Bildschirm |
| MASTER | Die Lautstärke |

### Der Bildschirm

Beim Einschalten zeigt WASP CHOPPER sein Bild, dann den Startbildschirm: Der Break fällt Slice für Slice herein, während ein Licht
durch die Tasten läuft. Eine beliebige Taste oder zwei Sekunden Warten öffnen die Hauptansicht (PLAY startet dort auch gleich den
Break).


Von oben nach unten:

- **Die Kopfzeile.** Play oder Stopp, der Name des Breaks, das Pattern (P1–P64; „P2>“, solange P2 wartet), im EXPERT daneben das
  Break-Pattern (BP1 oder der Name eines Presets), REC während der Aufnahme, eine Pegelanzeige und das Tempo, das auf jedem Schlag
  leuchtet. Während eines Builds zeigt sie dessen Fortschritt oder was auf den Drop wartet.
- **Die Tabs.** Der Name der Seite (LIVE, SOUNDS, PATTERN, SONG, MIX, EFFECTS, SYSTEM) oder ihre Abschnitte, der aktuelle leuchtet.
  Beim Wechsel steht der Name des Tabs kurz in der Kopfzeile.
- **Der Streifen.** Die Wellenform von dem, was spielt; der spielende Slice leuchtet.
- **Die Seite.** Worum es geht: der Break, der groß gezeichnete Kick, der Sequencer, ein Mixer.
- **Die Reihe der schwarzen Tasten.** Die Funktionen der elf schwarzen Tasten, beleuchtet, solange sie an sind (nicht auf Seiten,
  die den Platz brauchen: KICK-Menü, Drums, SEQ, BRK SEQ).
- **Die Karten.** Die vier Regler K1–K4, jeder mit Name, Wert und, wo es passt, einem Fader. Eine Karte mit Rahmen gehört zu etwas
  Gehaltenem (eine schwarze Taste: weiß; SEL: die zweite Farbe des Skins; REC: die helle); eine Karte ohne Rahmen gehört zur Seite.

### BEGINNER und EXPERT

**SYSTEM › SETUP K3 MODE** (GLO, dann SELECT einmal) schaltet um. Es geht nichts verloren: BEGINNER versteckt nur Seiten.

**BEGINNER** behält, was du zum Spielen und Formen eines Sounds brauchst:

- HOME: PERFORM, GENERATOR und BRK SEQ nur mit Presets.
- Den Kick auf sieben Seiten, EDIT geht sie der Reihe nach durch: KICK, DIST, SHAPE, TONE, SCULPT, EQ, MIX (§9).
- Snare, Hi-Hat und Clap: jeweils PRESET, FX, LEVEL, DECAY (SELECT geht durch KICK SN HH CP).
- SEQ: die Spuren des Patterns (jede Länge), ohne Einstellungen pro Schritt.
- Die FX-Kette: zwei Slots, eine kurze Liste von Effekten.
- SONG und MIX ganz.

Ein Regler, den BEGINNER weglässt, sagt es an seiner Stelle: sein Name und **IN EXPERT: SETUP K3**.

**EXPERT** zeigt jede Seite: auf HOME auch SPLIT, SPLIT+, CHAOS, CHAOS+, SHRED und den Sequencer BRK SEQ, das ganze Kick-Menü, die
Labs der Drums, die Tabs von ARP und die Einstellungen pro Schritt.

---

## 3. Sich zurechtfinden

### Die Seiten

Jede Seitentaste steht für einen **Bereich**, dessen Name auf dem Bildschirm steht:

| Taste | Seite | Ihre Tabs (SELECT) |
| --- | --- | --- |
| HOME | **LIVE**, die Hauptseite | Seite 1: PERFORM, KICKS, SPLIT, GEN (GENERATOR), BRK SEQ (BSQ), DISPLAY (DISP); HOME gehalten, Seite 2: SPLIT+ (SPL+), CHAOS, CHAOS+ (CHS+), SHRED. BEGINNER: PERFORM, GENERATOR, BRK SEQ, KICKS (§4). VOICE und VOICE FX stehen gleich nach PERFORM |
| EDIT | **SOUNDS** | Die Abschnitte des Kicks: P, ATTACK, BODY, TAIL, DIST, EQ, FX1, FX2, MORE (§9); EDIT noch einmal: Snare, Hi-Hat, Clap, Kick (§10) |
| SEQ | **PATTERN** (die Reihe beginnt mit dem Namen des Patterns, P1+BP1) | Seite 1: BAR, LANE, FULL, STEP, GROOVE; SEQ noch einmal, Seite 2: KICK KEYS (die Kick-Rhythmen der weißen Tasten, §7) |
| ENV | **SONG** | Seite 1: DROP, BUILD, BUILD BRK, DROP BANK; ENV noch einmal, Seite 2: TRACKS, PLAY, CHAIN, BRK CHAIN (§8) |
| LFO | **MIX** | Seite 1: LEVELS, ROUTING, MASTER, DYNAMICS; LFO noch einmal, Seite 2: FILTERS, BRK MIX, CROSS (§11) |
| FX | **EFFECTS** | Die vier Slots der FX-Kette (§12); FX noch einmal geht zurück zu HOME |
| ARP | **ARP** | Seite 1: ARP, BLACK, SEL BLACK, (REC, REC K); ARP noch einmal, Seite 2: ASSIGN, HOME K4, MOTION, M SET (§6) |
| GLO | **SYSTEM** | Seite 1: MIDI, SETUP, LIGHTS, RESET; GLO noch einmal, Seite 2: DISPLAY, SCREEN FX, SCREEN SET (§13) |

Ist für den ganzen Namen eines Tabs kein Platz, kürzt ihn der Bildschirm (GEN, ROUTE, DYN, BLK …); in der Kopfzeile steht er ganz.

### Was umgezogen ist (18. Dezember 2026)

Wenn du die Bedienung von früher kennst: Im EXPERT arbeiten die Seitentasten anders (BEGINNER ist wie zuvor). Nach dem Update zeigt das FM-1
einmal den Bildschirm WHAT'S NEW, jede Taste schließt ihn.

| Früher | Jetzt |
| --- | --- |
| Seitentaste noch einmal: zurück zu HOME | Ihre zweite Seite; noch einmal, die erste (FX geht weiter zurück zu HOME) |
| HOME: alle Tabs in einer Runde | Seite 1: PERFORM, KICKS, SPLIT, GEN, BRK SEQ, DISPLAY; **HOME gehalten**, Seite 2: SPLIT+, CHAOS, CHAOS+, SHRED. HOME allein oder HOME gehalten + SELECT: der nächste Tab der Seite |
| HOME gehalten auf PERFORM: Wellenform / Slices | K1 VIEW auf DISPLAY (letzter Tab der ersten HOME-Seite, dieselbe wie SYSTEM › DISPLAY); BEGINNER wie zuvor |
| ENV: zuerst TRACKS | ENV: zuerst DROP; ENV noch einmal: TRACKS, PLAY, CHAIN, BRK CHAIN |
| LFO, GLO, ARP: alle Tabs in einer Reihe | Je zwei Seiten (Tabelle oben) |
| SEQ noch einmal: zurück zu HOME | Seite 2 von SEQ, KICK KEYS: die Rhythmen, die HOME › KICKS spielt, BASE und vier eigene Bänke |

### Überall dieselben Handgriffe

- **SELECT** dreht die Tabs oben (auf BRK SEQ den Takt, nach dem letzten Takt den nächsten Tab). Auf HOME ist es das Tempo (HOME
  gehalten + SELECT dreht die Tabs von HOME).
- **ALGORITHM** wählt, was du auf der Seite bearbeitest: einen Teil des Kicks, eine Spur des Sequencers, eine Reihe von BRK SEQ, einen
  Teil eines FX-Slots. Wo es nichts zu wählen gibt (HOME, MIX), ist es der Break.
- **PRESETS** wählt, was hineinkommt: einen Kick, einen Drum-Sound, einen Effekt. Sonst ist es das Pattern, P1–P64.
- **K1–K4** sind die vier Werte der Seite, ihre Namen stehen auf den Karten.
- **Eine Seitentaste noch einmal öffnet ihre andere Seite** (ENV, LFO, GLO, ARP; EXPERT), auf dem Tab, den du zuletzt dort hattest;
  **1/2** oder **2/2** rechts sagt, welche es ist. HOME noch einmal geht zum nächsten Tab, **HOME gehalten** zur anderen Seite von HOME, FX
  noch einmal zurück zu HOME, EDIT noch einmal zum nächsten Sound. Im BEGINNER hat jede Seite nur eine Seite, und ihre Taste geht zurück zu HOME.
- **Die weißen Tasten spielen Slices**, außer auf SEQ, BRK SEQ, den Effekten von ARP und SYSTEM › MIDI (dort tippst du das Tempo). Auf den
  SONG-Seiten spielen sie weiter Slices, dort wählen die Regler.

### SEL, die Umschalttaste

**SEL allein antippen**: Eine Karte zeigt erst die Kombinationen, die überall gehen, dann die der Seite. SEL noch einmal oder irgendetwas
anderes schließt sie.


**SEL zweimal schnell rastet ein**: SEL blinkt und gilt als gehalten, für Kürzel mit einer Hand. Noch einmal SEL löst es. Einige Dinge
brauchen ein wirklich gehaltenes SEL, damit nichts aus Versehen kopiert, zurückgeholt oder gelöscht wird: Kopieren (SEL + ARP, SEL + SEQ),
Rückgängig (SEL + SAVE) und Löschen (SEL + REC). Eingerastet sagen sie HOLD SEL und tun nichts.

| SEL + | Macht |
| --- | --- |
| K1–K4 | Die Live-Regler: ab Werk DRIVE, SCREAM, D+ SCREECH, DISTO des Kicks, auf jeder Seite (§9) |
| SELECT | Das Tempo, auf jeder Seite |
| ALGORITHM | Der Break, auf jeder Seite |
| PRESETS | Der Kick (KICK 1–20), auf jeder Seite; im KICK-Menü, wo PRESETS allein der Kick ist: das Pattern |
| ENV | Ein Build, dann der Drop (§8) |
| EDIT | Die nächste Quelle: KICK, DRUMS, BREAK |
| ARP | GROOVE (§7); auf einem Kick, einer Drum oder einem Drop: kopieren, dann auf einem anderen einfügen |
| SEQ | Das Pattern kopieren; auf einem anderen einfügen |
| SAVE | Rückgängig (noch einmal: wiederholen) |
| REC | Auf SEQ: die gezeigte Spur leeren; auf VOICE: die Stimme aus dem Pattern nehmen |
| Eine schwarze Taste | Ihre SEL-Funktion (ARP › SEL BLACK, §5) |

**REC als zweites SEL.** Im REC MODE BLACK KEYS (ARP › SEL BLACK K4) arbeitet REC wie SEL: gehalten oder eingerastet (zweimal) spielen die
schwarzen Tasten und K1–K4 ihre REC-Funktionen. **REC + ALGORITHM** wählt von jeder Seite aus das BRK SEQ-Pattern, **REC + SELECT** die
BREAK TIME (§5).

### Eine Raste bei OFF

Eine Einstellung mit OFF (DISTO, SCREAM, X FREQ, HARMONICS, CHAOS, ROLLS, GATE, jede Regler-Funktion) bleibt kurz (0,3 s) auf OFF stehen, wenn
du darauf drehst, und bewegt sich dann Schritt für Schritt. Dreh also schnell zurück: Du landest auf OFF, ohne darüber hinauszudrehen. Die
DJ-Filter (BRK FLT, DRUM FLT) laufen durch ihre Mitte wie immer, und die Fader von BREAK MIX halten genauso bei 0 dB (eine halbe Sekunde).

### Rückgängig

**SEL + SAVE** nimmt das letzte Löschen in einem Pattern zurück: eine geleerte Spur (SEL + REC), ein FILL, ein CLR / 4X4, eine Kopie, ein
CHAOS PRINT, einen auf STEP geschriebenen Schritt. Noch einmal: wiederholen.

---

## 4. HOME: den Break spielen

**HOME** ist die Hauptseite. Im EXPERT hat sie zwei Seiten: PERFORM, KICKS, SPLIT, GENERATOR, BRK SEQ und DISPLAY (die Einstellungen
der Wellenform: VIEW, WAVE TYPE, WAVE ZOOM, BREAK TIME, wie SYSTEM › DISPLAY), dann, mit **HOME gehalten**, SPLIT+, CHAOS, CHAOS+ und
SHRED (1/2 oder 2/2 rechts neben den Tabs). **HOME** noch einmal geht zum nächsten Tab der Seite (**HOME gehalten + SELECT** in beide
Richtungen). SELECT allein ist das Tempo (auf BRK SEQ der Takt). Im BEGINNER hat HOME die Tabs PERFORM, GENERATOR, BRK SEQ, KICKS. VOICE und
VOICE FX stehen in beiden Modi gleich nach PERFORM ([Anleitung](ANLEITUNG.md)).

| Tab | Wofür | Modus |
| --- | --- | --- |
| PERFORM | Spielen: der Break, seine Filter, das Gate | beide |
| GENERATOR | Der Break, neu geordnet, während er spielt | beide |
| SPLIT | Zwei Breaks in einer Schleife | EXPERT |
| CHAOS, CHAOS+ | Der Break, variiert mit seinen eigenen Drums | EXPERT |
| SHRED | Ein Breakcore-Move am Ende eines Takts | EXPERT |
| BRK SEQ | Ein Sequencer mit den Kicks, Snares und Hi-Hats des Breaks | EXPERT (BEGINNER: seine Presets) |
| KICKS | Die weißen Tasten spielen die Kicks in Rhythmen | beide |

Auf HOME ist **SELECT** das Tempo (1 BPM pro Raste) und **ALGORITHM** der Break.

### PERFORM


Die Seite zeigt, **was aus dem Mix kommt**. Es läuft von rechts herein wie ein Track auf einem CDJ: Bässe rot, Mitten grün, Höhen blau
(ein Kick ist rot bis orange, eine Snare grün, die Hi-Hats blau). Vier Schläge füllen den Bildschirm, Takt und Schlag stehen oben links.
Läuft ein Track, zeigt oben eine Linie, wie weit er ist, und „DROP IN 4“ zählt die Takte bis zum nächsten Drop.

**Halte HOME** (eine Drittelsekunde) für die **Slices**: sechzehn Blöcke, einer pro weißer Taste, jeder mit der Form seines Slices und oben
links dem, was drin ist: **K** ein Kick, **S** eine Snare, **H** eine Hi-Hat, **P** ein anderer Schlag. Das hört WASP CHOPPER beim Laden selbst
aus dem Break heraus (die Slice Map). CHAOS, BRK SEQ, BREAK MIX und CROSS benutzen sie alle. Im EXPERT stellst du die Ansicht mit K1 VIEW auf
DISPLAY um; SYSTEM › DISPLAY bestimmt auch Farben und Zoom.

| Regler | Macht |
| --- | --- |
| K1 GATE | Kürzt jeden Slice: 50 % spielt die Hälfte, bis hinunter zu 5 % für Staccato; ganz oben OFF |
| K2 BRK FLT | Der DJ-Filter des Breaks: links Tiefpass, rechts Hochpass, in der Mitte OFF. Die Drums bleiben voll darüber |
| K3 DRUM FLT | Derselbe Filter für Kick, Snare, Hi-Hat und Clap |
| K4 SUB DECAY | Die Länge des SUB im Kick, 4 % pro Raste (doppelt so schnell wie sonst); oder jede andere Funktion, die du ihm auf ARP › HOME K4 gibst (§6) |

### Die Breaks

**ALGORITHM** wählt den nächsten oder vorigen Break. Läuft der Break, blätterst du nur: Die Kopfzeile zeigt den Namen grau (NEXT BREAK?), und
beim Drehen ändert sich nichts. Lass den Regler 0,7 s ruhen, dann ist der gezeigte Break angefordert (Name in Bernstein) und kommt am Ende der
laufenden Schleife (nach 32 Schritten), ohne Lücke. Im Stopp kommt er sofort. Die eingebauten Breaks, je zwei Takte, in deinem Tempo gespielt:

| Break | Herkunft |
| --- | --- |
| AMEN10 135, AMEN19 172, AMEN14 175 | Der Amen-Break der Winstons, geschnitten von Cyberworm (lizenzfrei) |
| UPDOWN 165 | Ein Amen aus dem Huge Amen Pack von Cyberworm (lizenzfrei) |
| FOCUZ 175 | Matt Green, „Focuz (DNGN DRGNS Remix)“ |

Danach kommen **deine eigenen Breaks**, falls welche im Speicher sind.

**Die Tonhöhe.** OCT− und OCT+ stimmen den Break in Halbtönen (gehalten: schneller; beide: zurück auf 0). Nach jedem Einschalten steht sie auf 0.

**Der Klang des Breaks** ist **SOUNDS › BREAK** (SEL + EDIT geht durch KICK, DRUMS, BREAK):

| Regler | Macht |
| --- | --- |
| K1 PITCH | SPEED (die Tonhöhe ändert auch die Länge der Slices, wie im Sampler), KEEP LENGTH (die Länge bleibt, ab Werk) oder KEEP PITCH (dazu bleibt die Tonhöhe des Breaks in jedem Tempo gleich) |
| K2 GRAIN | Die Körnung von KEEP LENGTH und KEEP PITCH, 10–80 ms: kurz ist körnig, lang ist glatt |
| K3 SNAP | Wann der Slice einer weißen Taste beim Spielen beginnt: OFF (sofort) oder auf dem nächsten 1/8, 1/4, 1/2, 1, 2 oder 4 Slices |
| K4 LEVEL | Die Lautstärke des Breaks (der BREAK-Fader des MIX) |

**Das Tempo.** SELECT auf HOME (oder überall SEL + SELECT): 1 BPM pro Raste, 40–300. Auf SYSTEM › MIDI stellt K4 es auf 0,1 BPM genau, und jede
weiße Taste ist Tap Tempo. Folgt CLOCK IN einer MIDI-Clock, bestimmt sie das Tempo (§13).

**BREAK TIME** spielt den Break im halben Tempo, während Kick und Drums im Tempo bleiben: ein 115er-Break unter einem 230er-Kick. **NORMAL**,
**HALF** (Break und BRK SEQ in den 16teln des Breaks), **HALF FAST** (Break halb, BRK SEQ und seine Rolls in den 16teln des Tempos: doppelt so
dicht), **DOUBLE** (Break im doppelten Tempo, zwei seiner Schritte pro 16tel, BRK SEQ mit seinen Rolls genauso: ein 115er-Kick unter einem
230er-Break). Du findest es auf SYSTEM › DISPLAY K4, mit **REC + SELECT** auf jeder Seite und auf der schwarzen Taste **BTM**. Kommst du von HALF
FAST, bleibt eine schnelle Raste nach links auf HALF: So wechselst du zwischen beiden, ohne auf NORMAL zu fallen. Für NORMAL 0,4 s warten, dann
noch eine Raste nach links.

### Die weißen Tasten

Die 16 weißen Tasten sind die 16 Slices des Breaks. Läuft er, beginnt eine Taste ihren Slice am nächsten Snap-Punkt (SOUNDS › BREAK K3), im Stopp
sofort.

**Halte eine Taste, und sie läuft in Schleife**: ein Fenster ab ihrem Slice, immer wieder im Takt, bis du loslässt. Danach geht der Break dort
weiter, wo er gerade ist; im Stopp endet er mit dem Fenster. Hältst du kurz, zeigt der Streifen die Schleife vergrößert, den gespielten Teil
beleuchtet und einen Punkt pro Wiederholung.

Solange du die Taste hältst, **stellen K1–K4 ihre Schleife ein**. Die Werte gehören zu dieser Taste **und zum laufenden Break**: Jeder Break hat
seine eigenen weißen Tasten. Eine Taste mit eigener Schleife hat einen Punkt auf ihrem Block.


| Regler | Stellt ein |
| --- | --- |
| K1 LENGTH | Das Fenster: 1/8 Slice bis 16 Slices, als Notenwert gezeigt (1/64 … 2 BAR), dazwischen die Jungle-Längen 3/32, 3/16 und 3/8 |
| K2 PITCH | Die eigene Tonhöhe der Taste, −12 … +12 Halbtöne, zusätzlich zu OCT |
| K3 MODE | LOOP, PING-PONG (jede zweite Wiederholung rückwärts), REVERSE, ONE SHOT (einmal, dann still, solange gehalten) |
| K4 DECAY | Jede Wiederholung klingt aus: OFF, dann 25 ms … 2 s |

**SEL bei gehaltener Taste** setzt ihre Schleife zurück: ein Slice, keine Tonhöhe, LOOP, kein DECAY. Hältst du mehrere, läuft die zuletzt
gedrückte; lässt du sie los, übernimmt die tiefste noch gehaltene. Die schwarzen Tasten wirken zusätzlich (REV dreht die Schleife um, ein Roll
übernimmt sie).

**Effekte pro Slice.** Halte eine Taste und drück **FX**: K1–K4 werden zum eigenen Effekt dieses Slices. Du hörst ihn immer, wenn der Slice spielt
(in der Schleife, mit seiner Taste, im Roll). FX noch einmal geht zurück zur Schleife.

| Regler | Stellt ein |
| --- | --- |
| K1 EFFECT | OFF, LO-PASS, HI-PASS, CRUNCH, DRIVE, RING MOD, ECHO (der Slice ins Delay), VERB (in den Hall) |
| K2 AMOUNT | Wie viel: dunkler, dünner, kaputter, die Tonhöhe des Rings, der Pegel ins Delay oder in den Hall |
| K3 TONE | Die Resonanz der Filter, der Mix von RING MOD |
| K4 LEVEL | Die eigene Lautstärke des Slices: Akzente, Ghost Notes |

Ein Block mit Effekt zeigt sein Kürzel (LP, HP, CR, DR, RM, EC, VB, LV). ECHO und VERB schicken nur diesen Slice: Setz ein DELAY oder REVERB in die
FX-Kette, FX unter MIX › ROUTING niedrig, und nur die markierten Slices klingen nach. Das ist der Dub-Wurf.

### GENERATOR

Der Generator ordnet den Break neu, während er spielt. Die Ansicht ist dieselbe wie auf PERFORM.

| Regler | Macht |
| --- | --- |
| K1 CMPLX | Wie oft er zu einem anderen Slice springt |
| K2 ANCHOR | Wie fest Kicks und Snares auf den Schlägen bleiben |
| K3 ROLL | Wie oft er einen Slice wiederholt oder den daneben nimmt |
| K4 FILL | Wie sehr er im letzten Takt einer Phrase die Regeln bricht |

### SPLIT und SPLIT+ (EXPERT)

**Zwei Breaks in einer Schleife**: Break A (der laufende) und Break B teilen sich die 32 16tel, B wird auf den Takt von A gestimmt, damit beide
zusammenbleiben. Welches 16tel wem gehört, ist das **DISPO**. SPLIT und SPLIT+ sind zwei Tabs, der eine auf der ersten, der andere auf der zweiten Seite von HOME.

| SPLIT | Stellt ein |
| --- | --- |
| K1 SPLIT | OFF / ON: Am Ende der Schleife spielt sie A + B (die Kopfzeile zeigt „AMEN10+FOCUZ“) |
| K2 BREAK B | Ein beliebiger Break, eingebaut oder deiner |
| K3 DISPO | HALF (Takt von A, dann von B), QUARTER (je 8 16tel im Wechsel), 8TH (je 4), 16TH (je 2), B \| A (B zuerst), LAST QTR B, BAR END B (letzter Schlag jedes Takts B), EVERY 2ND (jedes zweite 16tel B), B SNARES (B auf der 2 und der 4), A KICKS (A auf den Plätzen der Kicks, sonst B), GRID (dein eigenes, siehe unten) |
| K4 B PITCH | LOCKED: B auf den Takt von A gestimmt; ITS OWN: B wie es ist, seine Slices auf den 16teln von A |

| SPLIT+ | Stellt ein |
| --- | --- |
| K1 BAR OF A | Welcher Takt von A spielt: BAR 1, BAR 2 |
| K2 BAR OF B | Welcher Takt von B spielt |
| K3 B LEVEL | Die Lautstärke der Slices von B, 0–100 % |
| K4 CHANGE | CUT: Ein neuer Break kommt allein. BY SPLIT: erst eine Schleife mit dem alten als A und dem neuen als B, dann der neue allein (gilt für alle Breaks) |

**PRESETS auf SPLIT: das GRID.** Unter den Tabs stehen die zwei Takte der Schleife, ein Kästchen pro 16tel, grau gerahmt für A und rot für B.
PRESETS schaltet das GRID ein: Die weißen Tasten sind die 16tel eines Takts (beleuchtet: B), eine Taste schaltet ihres zwischen A und B um, K3 wählt den
Takt auf den Tasten. Ab dann ist das DISPO GRID, ausgehend von dem, das du hattest. PRESETS noch einmal: zurück zur Liste.

Die Tasten 1–8 sind die Slices von A, 9–16 die von B. Hältst du von beiden eine, spielen sie übereinander. ALGORITHM ändert A. **Jeder Break behält
seinen eigenen Split** (mit B, Takten, DISPO, Grid, Tonhöhe und Pegel von B und den weißen Tasten). Die schwarze Taste **SPL** schaltet ihn live ein und aus.
SYSTEM › RESET › SPLITS schaltet alle aus.


### CHAOS und CHAOS+ (EXPERT)

**CHAOS variiert den Break nach Rollen**: Ein Kick wird gegen einen anderen Kick des Breaks getauscht, eine Snare gegen eine andere Snare, manche
spielen rückwärts oder als Roll. **Derselbe Seed ergibt in jeder Schleife dasselbe Chaos**, deshalb groovt es.

| CHAOS | Macht |
| --- | --- |
| K1 CHAOS | OFF … 100: wie viele Schläge getauscht werden; ab 50 auch manche rückwärts |
| K2 MATH | OFF, 3, 5, 7, 11, 13: Die ersten N 16tel jedes Takts laufen im Kreis gegen den Takt (eine krumme Taktart); dann SHIFT 3, 5, 7: Sie laufen über die Takte weiter, die Schleife rutscht gegen den Beat |
| K3 ROLLS | OFF … 100: Snares als Dreier-, Hi-Hats als Zweier-Rolls; über 50 auch 4er und 6er, höher oder tiefer |
| K4 SEED | 0 … 99: welche Variation |

**PRESETS** auf CHAOS wählt einen Stil, alle Werte von CHAOS und CHAOS+ auf einmal: LIGHT, ODD METER, BREAKCORE, STUTTER, GLITCH, FILLS. Danach
stellst du nach.

**CHAOS+** bestimmt, wer, wo und wie:

| CHAOS+ | Macht |
| --- | --- |
| K1 EVOLVE | OFF oder alle 1, 2, 4 oder 8 Schleifen eine neue Variation (bei jedem Abspielen dieselbe) |
| K2 TARGET | ALL, NO KICK (die Kicks bleiben, der Groove hält), SNARES, HATS |
| K3 WHERE | ALL, BAR END (letzter Schlag jedes Takts), BAR 2, 1 LOOP/2 (jede zweite Schleife) |
| K4 COLOR | OFF, PITCH (manche Schläge −12, −7, +7, +12), CUT (manche gekürzt), BOTH |

**PRESETS auf CHAOS+: PRINT.** Fünf Rasten nach rechts innerhalb von 2 s schreiben das Chaos dieser Schleife in die Break-Schritte des Patterns (SEQ ›
STEP zeigt sie), und CHAOS schaltet sich aus. SEL + SAVE nimmt es zurück.

CHAOS wirkt auf alles, was der Break spielt: Schleife, Generator, Schritte des Patterns, BRK SEQ. Kick und Drums bleiben unberührt. Die schwarze
Taste **CHS** schaltet es aus und ein (ohne Einstellung: CHAOS 40).


### SHRED (EXPERT)

Ein Breakcore-**Move** am Ende eines Takts, gespielt mit den Kicks, Snares und Hi-Hats des Breaks.

| Regler | Macht |
| --- | --- |
| K1 MOVE | OFF, SNARE RUSH, DRILL BURST, REVERSE, TAPE STOP, SLICE LOOP, 7/8 BAR, PITCH DIVE, GATE CHOP |
| K2 EVERY | Wann er kommt: OFF (nie, auch nicht mit der Taste), BY KEY (nur mit der schwarzen Taste SHR), alle 1, 2, 4, 8 oder 16 Takte, RANDOM |
| K3 LENGTH | AUTO (so lang wie der Move), 1/4 BAR, 1/2 BAR, 1 BAR |
| K4 WHERE | BAR END, BAR START (ab dem Anfang des nächsten Takts), NEXT BEAT |

Die schwarze Taste **SHR** löst ihn aus (am Ende dieses Takts oder des nächsten). Halte SHR auf jeder Seite: K1 MOVE, K2 EVERY, K4 WHERE. Mit EVERY OFF
änderst du den Move, ohne ihn auszulösen. Ein Move hat in seinem Takt Vorrang vor BRK SEQ.


### BRK SEQ: der Break-Sequencer (EXPERT)

**Ein Sequencer mit den Drums des Breaks** und sechzehn eigenen Patterns, **BP1–BP16**. Statt den Break zu spielen, wie er aufgenommen ist, setzt du
seinen Kick, seine Snare und seine Hi-Hat selbst, Schritt für Schritt. Fünf Spuren:

- **K**, **S**, **H**: Kick, Snare und Hi-Hat des Breaks (aus der Slice Map);
- **L**, LOOP: der Slice des Breaks auf diesem 16tel, wie ihn die Schleife spielt;
- **FX**: ein Effekt auf dem, was dort spielt: REVERSE, ein ROLL (1/4 … 1/64, Triolen), RISE, RUSH, DIVE, OCT DOWN, OCT UP, CUT, REST (Stille) oder
  STOP (Bandstopp bis zum nächsten Schlag).

Treffen sich zwei Spuren auf einem Schritt, gewinnt die Snare, dann der Kick, die Hi-Hat, die Schleife.


**Bewegen.** **ALGORITHM** wählt die Reihe: K, S, H, L, FX des linken Takts, dann des rechten, dann **MIX**, dann die Takte 3–4 einer Spur mit 64
Schritten. **SELECT** springt zum nächsten Takt und behält die Reihe (das Tempo ist hier SEL + SELECT). **Die weißen Tasten** schalten die 16 Schritte
der Reihe; auf FX setzen sie den Effekt, den K2 gewählt hat. Die Seite zeigt zwei Takte nebeneinander (SYSTEM › DISPLAY, SEL + ALGORITHM: 16 STEPS für
einen Takt in voller Breite).

| Regler | K, S, H, L | FX | MIX |
| --- | --- | --- | --- |
| K1 | LENGTH: 1 … 15, 16, 32, 64 (ab Werk 32: ein ganzer Break) | LENGTH | VARY: auf leeren Schritten ab und zu eine Ghost-Snare, ein Kick oder eine gerollte Hi-Hat |
| K2 | HITS: die Spur neu mit so vielen Schlägen, gleichmäßig verteilt | Der Effekt, den die Tasten setzen | GAPS: HOLD (der Slice davor klingt weiter) oder BREAK (der Ton des Breaks selbst) |
| K3 | ROTATE: die Spur einen Schritt später oder früher | ROTATE | PICK: welchen Schlag des Breaks K, S oder H spielt: FIRST, FOLLOW (wo der Break ist: Takt 2 spielt den aus Takt 2), CYCLE (jeder den nächsten), RANDOM |
| K4 | RATE: 1/16, 1/8, 1/4 oder gerollt (1/16 X2 …) | LOAD: ein Preset oder Schema in dieses BP-Pattern, zum Bearbeiten; OWN holt es zurück | CLEAR (fünf Rasten links) · COPY ins nächste Pattern (fünf rechts) |

**PRESETS** wählt das Pattern: BP1–BP16, dann die **eingebauten Presets** (AMEN, TWO STEP, JUNGLE, BREAKBEAT, HALFTIME, GABBER, 3:3:2, STUTTER,
TRIPLETS, BROKEN, DRILL, ROLLER; BOOM BAP, FOUR FLOOR, DEMBOW, FOOTWORK, SPEEDCORE, BREAKCORE; END ROLL, REV END, TAPE END, SNARE BUILD, CHOPPED, OCT JUMP,
DIVE OUT, STUTTER END), dann die viertaktigen **Schemas** (AMEN CUT, RUSH, ODD 5/8, REVERSE, HALF DOUBLE, STUTTER 2, HARD CUT, SKIPPY, FLIP, STABS, DOUBLE,
PITCH JUMP, KICK PUSH, SNARE SPRAY), im Kreis. Beim Spielen kommt der Wechsel am Ende des Takts. Ein Preset spielt, wie es ist; bearbeite es, und COPY
(MIX K4) legt es in dein erstes leeres Pattern. **REC + PRESETS** lädt auf dieser Seite ein Preset direkt in das aktuelle BP-Pattern.

**Jedes Pattern hat sein eigenes Break-Pattern.** Wähl ein BRK SEQ-Pattern, während P1 läuft, und es gehört zu P1: Mit P1 kommt es wieder. Die
Kopfzeile zeigt es daneben: P1 BP3, P2 AMEN. **REC + ALGORITHM** wählt es von jeder Seite aus.

CHAOS und CHAOS+ variieren auch die Schläge von BRK SEQ. Die schwarze Taste **BSQ** schaltet BRK SEQ aus und ein, die Patterns bleiben; gehalten: K1 das
Pattern, K2 PICK, K3 VARY, K4 GAPS.

**Im BEGINNER** gibt es von BRK SEQ nur die Presets: K1 oder PRESETS wählt eines (OFF, dann die Presets), K2 BRK FLT, K3 DRUM FLT, K4 PICK; die weißen
Tasten spielen Slices.


---

### KICKS

Die weißen Tasten spielen die Kicks, im EXPERT und im BEGINNER. Die sechzehn Kacheln sind die Tasten, jede mit ihrem Rhythmus in
sechzehn Punkten.

- **K2 KICK KEYS**: **OFF** (die Tasten spielen die Slices, wie auf PERFORM), **REPLACE** (Taste gehalten: ihr Rhythmus statt der Kicks des Patterns,
  ab dem nächsten 16tel; losgelassen wieder die des Patterns), **ADD** (die Kicks der Tasten zusätzlich), **KEYS ONLY** (auf diesem Tab sind die Kicks
  des Patterns aus), **CHAIN** (siehe unten). Ab Werk REPLACE; SAVE merkt es sich.
- **CHAIN**: Drück nacheinander Tasten von 1–15 (höchstens vier). Beim Spielen läuft jeder Rhythmus einen Takt, in der gedrückten Reihenfolge, dann von
  vorn, statt der Kicks des Patterns und auf jeder Seite. Jede Kachel zeigt ihren Platz (1–4), die laufende blinkt. Eine Taste noch einmal gedrückt
  verlässt die Kette. Im Stopp wartet sie, bei PLAY beginnt sie von vorn. K2 weg von CHAIN leert sie.
- **Tasten 1–15** beim Spielen: 1 4/4, 2 1/8, 3 1/16, 4 1/8T, 5 HALF, 6 1 7, 7 1 7 11, 8 1 3 7 11, 9 1 7 11 15, 10 1 11, 11 1 4 7 10 13,
  12 1 4 7 9 12 15, 13 OFFBEAT, 14 1 2 5 9 13, 15 4/4 + FILL. Mehrere gehalten: die zuletzt gedrückte.
- **Taste 16** spielt einen Kick, zum Spielen von Hand; im Stopp spielt jede Taste einen. Gehalten hat sie eigene Regler (SAVE merkt sie sich):
  **K1 TIMING** FREE (sofort) / 1/16 / 1/8 / BEAT (auf dem nächsten), **K2 REPEAT** OFF / 1/4 / 1/8 / 1/16 (so oft ein Kick, solange du hältst),
  **K4 PITCH** −12 bis +12; K3 gehört zur Seite.
- **K1 LATCH**: **OFF** (der Rhythmus läuft, solange du hältst), **ON** (er läuft nach dem Loslassen weiter, auf jeder Seite; eine andere Taste
  wechselt ihn, dieselbe beendet ihn, ebenso STOP, LATCH OFF und KICK KEYS OFF). Nach dem Einschalten steht es auf OFF.
- **Die Lichter**: Bei REPLACE leuchten die Tasten 1, 3, 5 … 15 ganz, 2, 4 … 16 sind aus, zur Orientierung. Die spielende Taste blinkt bei REPLACE und
  leuchtet ganz bei KEYS ONLY und ADD.
- K3, K4 und die schwarzen Tasten wie auf PERFORM.
- **Die Ansicht** (SYSTEM › DISPLAY, ALGORITHM; SAVE merkt sie sich): **TILES** (oben die Wellenform, darunter die Kacheln), **TOP** (oben läuft der Mix
  durch wie auf einem CDJ), **SCROLL** (nur die laufende Wellenform; die spielende Taste zeigt ihre Kachel unten links mit dem Namen des Rhythmus). WAVE
  TYPE und WAVE ZOOM dort bestimmen Farben und Ausschnitt.
- **Eigene Rhythmen** schreibst du auf Seite 2 von SEQ, KICK KEYS (EXPERT, zweimal SEQ, §7): BASE sind die oben, BANK 1–4 deine. Die dort gewählte Bank
  spielt hier.

## 5. Die schwarzen Tasten

Die elf schwarzen Tasten sind Live-Regler: Sie wirken, solange du sie hältst, oder schalten etwas ein und aus, und sie lassen sich kombinieren. Hältst
du eine mit Einstellungen, **stellen K1–K4 sie ein** (Karten weiß gerahmt), und der Streifen zeigt, was sie macht. K3 bleibt möglichst bei der Seite (auf
HOME DRUM FLT). Auf VOICE und VOICE FX wirken sie auf die Stimme.

### Layouts

Welche Taste was macht, bestimmt ein **Layout** auf **ARP › BLACK** (§6), Tasten 1–11 von links nach rechts:

- **CHOPPAH** (ab Werk): R8 R16 R32 REV FRZ HLF VNL GAT RND FLT DUB.
- **WASP LAYOUT**: R8 R16 R32 DUB ARP(RISE) TRI X4 X2 ARP(CHOP) CHS KIL. Es hat zwei weitere Ebenen: mit **SEL** Taste 4 ARP, 5 REV, 6 FLT, 7 FLT, 8 RND,
  9 GAT, 10 VNL (den Break choppen); mit **REC** Taste 4 SPL, 5 CHS, 6 PEQ, 7 XSB, 8 DRV, 9 DST, 10 KBR (die Schalter des Kicks, während du ihn formst).
  Es stellt REC MODE auf BLACK KEYS.
- **CUSTOM**: jede Funktion auf jeder Taste. Änderst du ein Preset, wird es ein CUSTOM.

Zusätzlich kann jede Taste eine **SEL-Funktion** haben (mit SEL gehalten oder eingerastet: ARP › SEL BLACK) und im REC MODE BLACK KEYS eine
**REC-Funktion** (mit REC: ARP › REC). Auch OCT− und OCT+ können SEL- und REC-Funktionen haben.


### Alle Funktionen

Es gibt fünf Familien, wie auf ARP › BLACK: **BREAK**, **LIVE**, **KICK**, **SCULPT**, **DRUMS**. Die Spalten K1–K4 gelten bei gehaltener Taste.

**BREAK**

| Taste | Macht | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- | --- |
| R8 · R16 · R32 | Rollt den Break im Raster (auch ein kurzer Tipp spielt einen Roll). Was rollt, BREAK, KICK oder BOTH, steht unter MIX › ROUTING K4 | RATE: 3/8, 1/4, 3/16, 1/8, 3/32, 1/16, 1/32, 1/64, Triolen | START: NOW, NEXT GRID (nächstes 16tel, ab Werk), NEXT 1/8, NEXT BEAT | (DRUM FLT) | DECAY: DOWN (jede Wiederholung leiser) oder UP (anschwellend) |
| REV | Rückwärts | Geschwindigkeit | | | LATCH |
| FRZ | Freeze: der laufende Slice in Schleife | LENGTH: der Slice, 1/2, 1/4, 1/8 | PITCH ±12 | | LATCH |
| HLF | Halbes Tempo: Der Break kriecht weiter und ist nach dem Loslassen wieder im Takt. Unter x0.25 wird daraus STRETCH: der Klang fast angehalten, die Tonhöhe bleibt immer | SPEED: x0.75 bis x0.25, dann 1/8, 1/16, 1/32 | MASTER TEMPO: Tonhöhe bleibt oder fällt | | LATCH |
| VNL | VINYL BREAK: Die Platte läuft aus und dreht nach dem Loslassen wieder hoch; auf dem Bildschirm ein Plattenteller | MODE: KICK, BREAK oder BOTH (was anhält), ganz rechts SCRATCH | LATCH | STOP (Schläge) | SPIN UP |
| VNL mit MODE SCRATCH | Der laufende Slice wird im Takt gescratcht, der Break läuft stumm weiter und ist nach dem Loslassen im Takt. Eine weiße Taste dazu wählt einen anderen Slice | MODE | LATCH | MOVE: BABY (vor und zurück), CHIRP, TRANS (zerhackt), CUT (nur vor), HAND (du drehst die Platte mit ALGORITHM) | RATE: 1/2, 1/4, 1/8, 1/8T, 1/16 |
| GAT | Gate: der Break im Takt zerhackt | RATE | LENGTH | | LATCH |
| RND | Zufällige Slices | Menge | Zufällige Tonhöhe | | LATCH |
| FLT | Filterwurf: Der DJ-Filter fährt zum Ziel, solange du hältst | TARGET: links Tiefpass, rechts Hochpass | RESO | SPEED | THRU: BREAK, DRUMS, BOTH |
| DUB | Dub-Wurf: der Break ins Echo, das nachklingt | TIME: 1/8, 3/16, 1/4, 3/8 | FEEDBACK | TONE | MIX |
| KBR | KILL BREAK: Break aus, Kick und Drums laufen | MODE: FADE, CUT, BAR END (das letzte 8tel in den Hall), END FADE (bis zum Ende der Schleife, dann ausblenden) | TIME (FADE); ECHO (BAR END) | REVERB (BAR END) | LATCH |
| BTM | BREAK TIME: ein Druck wechselt zwischen NORMAL und dem letzten | BREAK TIME | | | |

LATCH ON: ein Druck schaltet ein, der nächste aus. OFF: nur an, solange gehalten.

**LIVE**

| Taste | Macht | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- | --- |
| ARP | Ein Effekt von ARP, solange gehalten (§6); mehrere ARP-Tasten, jede mit eigenem Effekt | EFFECT | AMOUNT | RATE / SWEEP | LATCH (RISE: RETURN) |
| CHS | CHAOS aus / ein (§4) | LATCH | SEED | CHAOS | ROLLS |
| SPL | Der SPLIT des Breaks ein / aus (§4) | BREAK B | BAR OF A | | BAR OF B |
| SHR | Löst den Move von SHRED aus (§4) | MOVE | EVERY | | WHERE |
| BSQ | BRK SEQ aus / ein (§4) | PATTERN | PICK | VARY | GAPS |
| MOT | Die Regler-Motions aus / ein (§6) | | | | |

**KICK**

| Taste | Macht | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- | --- |
| KIL | Die Kicks des Sequencers still, solange gehalten (oder die Drums oder beides); ein Kick-Roll spielt weiter | LATCH | MUTES: KICKS, DRUMS (Snare, Hi-Hat, Clap), ALL | LINK FX: OFF / ON | LINK TO: OFF, FX1–FX4 |
| X2 | Die Kicks verdoppelt: ein Kick auf jedem ungeraden Schritt eines Takts mit Kicks | LATCH (ab Werk ON) | | | |
| X4 | Ein Kick auf jedem Schritt eines Takts mit Kicks | LATCH | | | |
| TRI | Die Kicks in Achteltriolen ab dem nächsten Schlag | LATCH | | | |
| DST | Das DISTO des Kicks aus / ein (der Wert bleibt) | DISTO | | | |
| DRV | Der DRIVE des Kicks aus / ein | DRIVE | | | |
| SUB | Der Effekt der SUB-Schicht aus / ein | | | | |
| SDR | SUB DRIVE: die SUB-Schicht durch ihren DRIVE oder nicht | SUB DRIVE | | | |
| XSB | Der SUB SPLIT des Kicks stumm / zurück (§9) | X FREQ: nach einer Pause bei 40 Hz hinunter auf OFF; dort macht die Taste nichts, bis K1 wieder höher steht | | | |
| PEQ | Der PRE EQ des Kicks flach / zurück, die Bänder bleiben | PRE LOW | PRE MID | | PRE HIGH |

Von X2, X4 und TRI ist immer nur eines eingerastet; rastest du ein anderes ein, geht das erste aus. Eines ohne LATCH gehalten spielt über dem
eingerasteten und lässt es an.

**LINK TO bei KIL** umgeht einen Effekt der Kette, solange die Kicks weg sind (LINK FX OFF), oder spielt ihn nur dann (ON): Ein EQ auf FX2, der die Bässe
des Breaks ausdünnt, gibt dem Break so seinen Bass zurück, wenn du den Kick wegnimmst. Kommen die Kicks zurück, geht der Filter der Drums auf OFF, außer
du hast ihn inzwischen gedreht (MIX › FILTERS, KICK SW).

**SCULPT**: den Kick live auf- oder abbauen. Ein Druck schaltet beim spielenden Kick ab, was die Taste nennt, jeder Wert bleibt; der nächste holt es
zurück. Gehalten: die Werte, von jeder Seite aus.

| Taste | Schaltet | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- | --- |
| HRM | HARMONICS | 2ND | 3RD | 4TH | 5TH |
| SCR | SCREAM | SCREAM | | | |
| SCK | SCREECH | SCREECH | | | |
| D+ | DISTO + (klingt dann wie einfaches DISTO) | D+ DRIVE | D+ TYPE | | D+ TAIL |
| WRK | WRECK | TYPE | AMOUNT | | MIX |
| DEN | DRIVE ENV | MODE | DEPTH | | TIME |
| PNC · GRT · CLK | Die Schicht PUNCH, GRIT oder CLICK | LEVEL | | | |

**DRUMS**

| Taste | Macht | K1 |
| --- | --- | --- |
| KCK · SNR · HAT · CLP | Spielt diese Drum, auf jeder Seite; mit REC und PLAY schreibt sie in ihre Spur: ein Pattern mit den Fingern trommeln | |
| KDR · KSN · KHH · KCP | Drums aus / ein: KDR Snare, Hi-Hat und Clap, die anderen je eine; das Pattern bleibt | LATCH (OFF: nur aus, solange gehalten) |
| BMX | BREAK MIX aus / wieder ein (§11) | KICK · K2 SNARE · K3 HAT · K4 ACTIVE |

**NOTE**: NTE spielt eine andere Note. Gehalten, wird der Kick (oder der Break oder beide) um die NOTE der Taste verstimmt; mit LATCH bleibt es, bis du
dieselbe Taste noch einmal drückst. Leg NTE auf mehrere Tasten, jede mit eigener NOTE, eigenem TARGET und LATCH: Die zuletzt gedrückte gilt.
Es ist die letzte Funktion im Raster (ARP › BLACK, K3 links von R8).

| Taste | Macht | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- | --- |
| NTE | Eine andere Note, gehalten oder eingerastet | NOTE (−24 … +24 Halbtöne, ab Werk +12) | TARGET: KICK, BREAK (seine Tonhöhe), BOTH | | LATCH |

Beim Kick kommt die Note zur eigenen Note des Schritts dazu (NOTE auf SEQ), beim Break zu OCT− / OCT+. SAVE merkt sich NOTE, TARGET und LATCH jeder Taste.

Jeder Kick (KICK 1–20) behält seine eigenen Schalter DST, DRV, SUB, XSB, PEQ und SCULPT. Wählst du einen eingebauten Kick, gehen DST, DRV und SUB wieder an,
wo er sie braucht. SAVE merkt sich auch, was eingerastet ist: KIL, KBR, X2, X4, TRI und die ausgeschalteten Drums.


### Die Ebenen SEL und REC

**ARP › SEL BLACK** gibt jeder schwarzen Taste eine zweite Funktion, gespielt mit SEL gehalten oder eingerastet: K2 KEY (oder ALGORITHM, oder die Taste
drücken: Sie wählt sich selbst), K3 **SEL +** die Funktion, ITS OWN für keine. Links von Taste 1 stehen **O−** und **O+** für SEL + OCT− / OCT+. Solange
SEL gehalten ist, zeigen Streifen und Lichter die SEL-Funktionen. Eine mit SEL gedrückte Taste behält ihre Funktion bis zum Loslassen; eine gehaltene
schwarze Taste mit Reglern hat Vorrang vor SEL + K1–K4.

**ARP › SEL BLACK K4 REC MODE**: **CLASSIC** (REC nimmt auf) oder **BLACK KEYS**: REC arbeitet dann genau wie SEL (gehalten oder zweimal zum Einrasten), mit
eigener Ebene:

- **ARP › REC**: die REC-Funktion jeder Taste, wie SEL BLACK.
- **ARP › REC K**: was **REC + K1–K4** drehen (NONE: die Regler der Seite), für alle Kicks gleich.
- **REC + ALGORITHM**: das BRK SEQ-Pattern, von jeder Seite.
- **REC + SELECT**: BREAK TIME, von jeder Seite.
- **REC + PRESETS** auf BRK SEQ: ein Preset ins BP-Pattern laden.

SEL und REC sind nie gleichzeitig eingerastet: Ein Druck auf das eine löst das andere. Zum Aufnehmen stell REC MODE zurück auf CLASSIC. SYSTEM › RESET › SEL
KEYS leert beide Ebenen.


---

## 6. ARP: Effekte, Regler und Motion

### Die Effekte von ARP

**ARP** legt sechzehn Effekte über das, was spielt, einen auf jede weiße Taste. Sie wirken, solange du hältst, und lassen sich mischen: DIVE, RISE,
RADIO, CRUSH, LO-FI, DIST, RING, CHOP, GATE, DUCK, PAN, BOOM, JET und für die Kicks KICK X2, KICK X4, KICK TRI (wie die schwarzen Tasten). Die Tasten der
aktiven Effekte leuchten.

| Regler | Macht |
| --- | --- |
| K1 AMOUNT | Die Stärke des zuletzt berührten Effekts |
| K2 THRU | Was er erfasst, für jeden Effekt einzeln: BREAK (Break und Drums), KICK (nur der Kick), THRU (der ganze Mix) |
| K3 RATE / SWEEP | CHOP, GATE, PAN: ihr Tempo; DIVE, RISE: ihre Fahrt |
| K4 LATCH | An: Eine Taste schaltet ihren Effekt ein und aus. RISE rastet nie ein: K4 ist dort **RETURN**, wie er nach dem Loslassen zurückfährt (CUT, 1/16, 1/8, 1/4 BAR … 2 BARS) |

**ALGORITHM** geht die sechzehn durch, ohne sie zu spielen. Die Seite ARP und die schwarze Taste ARP teilen sich den Effekt: Berühr hier einen, und die Taste
spielt ihn.


### Die anderen Tabs von ARP (EXPERT)

**SELECT** geht durch die Tabs der Seite, **ARP noch einmal** öffnet die andere (Seite 1: ARP, BLACK, SEL BLACK, REC, REC K; Seite 2: ASSIGN, HOME K4, MOTION, M
SET). Die ganzen Namen stehen in der Kopfzeile: **BLACK** (das Layout der schwarzen Tasten, §5), **SEL BLACK**, **REC** und **REC K** (nur im REC MODE BLACK
KEYS), **ASSIGN** (KNOB ASSIGN), **K4** (HOME K4), **MOTION**, **M SET** (MOTION SETTINGS).

**BLACK**: K1 das Layout (CLASSIC, WASP LAYOUT, CUSTOM), K2 die Taste (oder drück sie), K3 ihre Funktion (Reihe für Reihe durchs Raster), K4 bei einer
ARP-Taste ihr Effekt.

### KNOB ASSIGN

Was **SEL + K1–K4** drehen. Links die vier Regler, der zuletzt berührte leuchtet, rechts alle Funktionen nach Familien:

- **DIST**: DISTO, SCREAM, DRIVE, SUB DRIVE, DISTO +, D+ TYPE, D+ SCREECH, D+ TAIL;
- **SHAPE**: PUNCH, DECAY, PITCH DROP, RUMBLE, HOLD, CLEAN SUB, REV BASS, GLIDE, MORPH, KICK FX;
- **PRE EQ**: Pegel, Frequenz und Q jedes Bandes;
- **XSUB**: XSUB FREQ;
- **HOME**: GATE, BRK FLT, DRUM FLT.

Dreh K1–K4, um dem Regler eine Funktion zu geben (ein nicht beleuchteter leuchtet erst auf und bewegt sich 0,4 s später). ALGORITHM springt eine Familie weiter,
PRESETS setzt alle vier auf einmal nach einem Stil (siehe unten). Jeder Kick behält seine eigenen vier (§9).


### HOME K4

Was K4 auf HOME dreht: eine beliebige Funktion aus derselben Liste (ab Werk SUB DECAY).

### MOTION

**Nimmt deine Reglerbewegungen auf und spielt sie mit dem Pattern ab.** Schalte mit K2 REC ein, drück PLAY und dreh SEL + K1–K4: Jede Bewegung wird auf den
laufenden Schritt der 64 Schritte geschrieben (vier Takte) und kommt in jeder Schleife wieder. Zwischen zwei geschriebenen Schritten bleibt der Wert stehen.
Drehst du einen Regler, wartet seine Spur auf deine Hand.

| Regler | Macht |
| --- | --- |
| K1 MOTION | Die Motion des Patterns: OFF, M1–M8 (jedes Pattern wählt eine) |
| K2 REC | OFF / ON (nach jedem Einschalten OFF) |
| K3 LANE | K1–K4 oder ALL (auch mit ALGORITHM) |
| K4 CLEAR | Fünf Rasten rechts innerhalb von 2 s: diese Spur (oder ALL) leeren |

**M SET** (MOTION SETTINGS):

| Regler | Macht |
| --- | --- |
| K1 LENGTH | OFF, M1–M8 (64 Schritte), M1+M2 … M7+M8 (128 Schritte), M1>M4, M5>M8 (256 Schritte, 16 Takte): Ein Durchgang mit REC schreibt die ganze Kette |
| K2 RESTART | PATTERN (von vorn bei PLAY und bei jedem Pattern) oder PLAY (läuft über die Patterns weiter) |
| K3 REC MODE | TOUCH (nur, was du drehst) oder LATCH (ein berührter Regler wird auf jeden Schritt geschrieben, bis REC aus ist) |
| K4 COPY | Links wählt ein Paar (M1 > M2 …), fünf Rasten rechts kopieren es |

Die schwarze Taste **MOT** schaltet die Motions aus und ein.


---

## 7. Patterns und der Sequencer

WASP CHOPPER hat **64 Patterns**, P1–P64. Ein Pattern besteht aus:

- **den Schritten des Breaks**: 32 Schritte (zwei Takte), jeder spielt den Slice der Schleife (LOOP), einen eigenen oder nichts;
- **vier Drum-Spuren**: KICK, SNARE, HAT und CLAP, je 16, 32 oder 64 Schritte lang (ab Werk 32);
- **deinen Chops von VOICE** mit ihrer Stimme, zwei Takte lang ([Anleitung](ANLEITUNG.md));
- seinem **Break-Pattern** (BRK SEQ, §4) und seinem **Kick** (KICK 1–20, K2 auf der Kick-Spur).

**PRESETS** wählt auf den meisten Seiten das Pattern. Beim Spielen beginnt das neue, wenn das laufende alle Schritte gespielt hat (seine längste Spur; die Kopfzeile
zeigt so lange „P2>“).

**Vier Gruppen zu 16.** Das FM-1 hat immer eine Gruppe im Speicher (P1–16, P17–32, P33–48, P49–64). Eine andere wird ohne Lücke im Ton gelesen. Hat die verlassene
Gruppe ungesicherte Änderungen und das FM-1 spielt, legt es sie beiseite und schreibt sie, sobald du stoppst (oder SAVE drückst). So kann nur eine Gruppe
warten: Wartet schon eine und du hast wieder Änderungen, bleibt das FM-1, wo es ist, und sagt **SAVE OR STOP**.

### Die Tabs von SEQ

**SEQ** öffnet den Sequencer. Die Tab-Reihe beginnt mit dem Pattern und seinem Break-Pattern (**P1+BP1**), dann wählt **SELECT** die Ansicht:

| Tab | Zeigt | ALGORITHM wählt |
| --- | --- | --- |
| BAR | Einen Takt von allem, groß: oben die Schritte des Breaks, darunter Kick, Snare, Hi-Hat und Clap mit Schlägen, Bedingungen und Verschiebung | Die Reihe, Takt für Takt |
| LANE | Die vier Takte einer Drum und die Einstellungen der Schritte des gewählten Takts | Die Drum |
| FULL | Alle Takte der vier Drums in ihren Farben (Kick rot, Snare bernstein, Hi-Hat cyan, Clap violett) | Alle Spuren von oben nach unten |
| STEP | Den Break, Schritt für Schritt geschrieben, im Stopp (siehe unten) | Den Schritt |
| GROOVE | K1 SWING (die ungeraden 16tel später), K2 FOLLOW (die Tasten folgen dem laufenden Takt) | |

**Die weißen Tasten** setzen die 16 Schritte der gewählten Reihe (an oder aus beim Loslassen). **SEQ noch einmal** öffnet Seite 2, KICK KEYS (EXPERT; im BEGINNER geht
es zurück zu HOME).


### KICK KEYS (Seite 2 von SEQ)

Hier schreibst du die Rhythmen, die die weißen Tasten auf HOME › KICKS spielen (§4). **BASE** ist der eingebaute Satz (1 4/4, 2 1/8 … 15 4/4 + FILL) und lässt sich nicht
ändern; **BANK 1–4** beginnen als Kopie davon und gehören dir. Die hier gewählte Bank spielt auf HOME › KICKS, SAVE merkt sie sich.

Oben stehen die Bank und die bearbeitete Taste mit dem Namen ihres Rhythmus, darunter groß ihre 16 Schritte, unten die sechzehn Tasten als Kacheln: die bearbeitete
gerahmt, die spielende mit blinkendem Schritt.

| Bedienelement | Macht |
| --- | --- |
| ALGORITHM, SELECT | Die bearbeitete Taste, 1–16 |
| Weiße Tasten | Die 16 Schritte der Taste an oder aus (in einer Bank, nicht in BASE) |
| K1 BANK | BASE, BANK 1–4: die bearbeitete und gespielte |
| K2 GRID | 1/16 (die Schritte) oder 1/8T (der Roll von TRI, drei pro Schlag, ohne Schritte) |
| K3 SHIFT | Die Schritte ein 16tel später oder früher, im Kreis |
| K4 RESET | Fünf Rasten rechts innerhalb von 2 s: die Taste wie in BASE; fünf links: kein Kick |
| SEL + ARP | Die Bank kopieren; auf einer anderen einfügen (von BASE: den eingebauten Satz) |

**Taste 16** (ein einzelner Kick, nie ein Rhythmus) hat in jeder Bank eigene Werte: K2 TIMING, K3 REPEAT, K4 PITCH, wie gehalten auf HOME › KICKS.

### Eine Drum-Spur

| Regler | Macht |
| --- | --- |
| K1 FILL | 0–16 Schläge, gleichmäßig über den Takt verteilt (ein euklidischer Rhythmus) |
| K2 KICK / SOUND | Kick-Spur: welchen Kick das Pattern spielt (KICK 1–20); andere Drums: ihr Speicherplatz |
| K3 CLR / 4X4 | Links: Takt leeren; rechts: vier auf dem Boden |
| K4 LENGTH | 16, 32 oder 64 Schritte |

**Halte einen Drum-Schritt** (EXPERT), und K1–K4 gelten nur für ihn:

| Regler | Stellt ein |
| --- | --- |
| K1 NOTE | −8 … +7 Halbtöne (die Note des Kicks); bei der HAT **HH / OH**: geschlossen oder offen (offen ist hohl gezeichnet) |
| K2 HITS | 1–4: So oft schlägt der Schritt in seinem 16tel |
| K3 COND | ALWAYS, 75 %, 50 %, 25 % (so oft spielt er), 1:2 (in der ersten von zwei Schleifen), 2:2 (in der zweiten) |
| K4 NUDGE | Pünktlich … 7/16 eines Schritts später |

Ein leerer gehaltener Schritt geht an, sobald du einen seiner Werte drehst, und bleibt nach dem Loslassen an. Ein ausgeschalteter Schritt behält seine Werte; BAR und
LANE zeigen sie abgedunkelt.


### Die Schritte des Breaks

Auf der Reihe des Breaks (die oberste in BAR) wählen die weißen Tasten einen Schritt (umrandet), dann K1 **SLICE** (OFF, LOOP, 1–16), K2 **PITCH** (−12 … +12), K3
**HITS** (×1–×4, ein Ratchet), K4 **REVERSE**.

### STEP: der Break, Schritt für Schritt

**STEP** schreibt die Folge des Breaks im Stopp. Jede weiße Taste spielt ihren Slice, schreibt ihn auf den umrandeten Schritt und geht weiter. **Die schwarze Taste 11 ist
dort (und nur dort) eine Pause, REST**: kein neuer Schlag, der Slice davor klingt weiter. Ein Slice und zwei RESTs sind 3/16, ein Slice und ein REST 1/8. 3 + 3 + 2 ist
also: Slice, REST, REST, Slice, REST, REST, Slice, REST.

| Regler | Macht |
| --- | --- |
| K1 STEP | Bewegt die Umrandung (auch mit ALGORITHM) |
| K2 SLICE | Der umrandete Schritt: REST, LOOP, 1–16 |
| K3 ROLL | Ein Roll auf dem Schritt: OFF, 1/4, 3/16, 1/8, 3/32, 1/8T, 1/16, 1/16T, 1/32, 1/64; er rollt durch die RESTs danach weiter |
| K4 CLEAR | Fünf Rasten rechts: alle Schritte zurück zur Schleife, keine Rolls |

Halte die eben gedrückte weiße Taste, und K2 / K3 ändern den Schritt, den sie geschrieben hat. Ein Schritt mit ROLL hat einen weißen Punkt. Ist GATE auf HOME
zurückgedreht, endet ein Slice an seinem Gate, und ein REST ist Stille. Läuft der Break, spielen die Tasten wieder Slices.


### Aufnehmen, kopieren, löschen

- **REC** (REC MODE CLASSIC): Solange es leuchtet und das FM-1 spielt, wird jede gedrückte weiße Taste auf den Schritt geschrieben, auf den sie fällt, auch MIDI-Noten
  (48–63 Slices, 36 / 38 / 42 / 39 die Drums). Auf einer Drum-Spur schreibt jede weiße Taste diese Drum auf das nächste 16tel: Tipp den Rhythmus ein. Die schwarzen
  Tasten KCK · SNR · HAT · CLP schreiben ihre Drum von jeder Seite aus. Auf VOICE nimmt REC die Chops deiner Stimme auf.
- **SEL + REC** (auf SEQ): die gezeigte Spur leeren. **SEQ gehalten + REC**: alle Drum-Spuren des Patterns leeren.
- **SEQ gehalten + weiße Taste 1–4**: den gezeigten Takt auf Takt 1–4 derselben Spur kopieren.
- **SEQ gehalten + K1**: die ganze Spur einen Schritt später oder früher, im Kreis.
- **SEL + SEQ**: das Pattern kopieren (mit Break-Pattern und Stimme); auf einem anderen fügt SEL + SEQ es ein.
- **SEL + SAVE**: rückgängig; noch einmal: wiederholen.

**Beim Spielen folgen die Tasten dem laufenden Takt**, wenn eine Spur länger als 16 ist (GROOVE K2 FOLLOW): Du schreibst, wo du hörst. Wählst du mit ALGORITHM selbst eine
Spur, bleibt sie, bis du stoppst.

---

## 8. SONG: Tracks, Builds und Drops

**ENV** öffnet SONG auf Seite 1: **SELECT** geht durch DROP, BUILD, BUILD BRK, DROP BANK. **ENV noch einmal**: Seite 2, TRACKS, PLAY, CHAIN, BRK CHAIN; noch einmal: Seite 1
(BEGINNER: eine Seite ab TRACKS, ENV noch einmal geht zu HOME). Die weißen Tasten spielen hier weiter Slices, die Regler wählen.

### Der Drop: SEL + ENV

**SEL + ENV** beim Spielen: ein **Build** (die Drums rollen schneller, ein Filter fährt, ein Rauschen steigt), ein **GAP** (Stille), dann der **Drop** ins nächste Pattern. Der
Drop landet immer am Ende der Break-Schleife (nach dem 32. Schritt); der Build beginnt im passenden Takt. SEL + ENV noch einmal während eines Builds droppt am Ende der
laufenden Schleife.

Während sich ein Drop aufbaut, **wartet ein Break, ein Kick oder ein BRK SEQ-Pattern, das du wählst, auf den Drop**: Die Kopfzeile sagt **AT THE DROP** und den Namen. Es
kommt im GAP oder auf dem ersten Schritt des Drops, nie im Build. Die Kopfzeile nennt, was du zuletzt gedreht hast. Der Kick des Drops wird auf dem letzten Schlag des Builds
eingesetzt, sein allererster Schlag stimmt also schon.


### DROP

| Regler | Stellt ein |
| --- | --- |
| K1 BUILD | NONE (die Schleife spielt zu Ende, dann der Drop), 1, 2, 4 oder 8 Takte |
| K2 AFTER PAT | Das Pattern, das der Drop bringt: NEXT, SAME (das laufende, von vorn), P1–P64 |
| K3 AFTER KICK | Der Kick, den er bringt: SAME (der von vor dem Build) oder KICK 1–20 |
| K4 AFTER BRK | Der Break, den er bringt: SAME, NEXT (bei jedem Drop der nächste) oder ein bestimmter |
| PRESETS | CRASH: die Lautstärke des Crashs |

### BUILD

| Regler | Stellt ein |
| --- | --- |
| K1 STYLE | SNARE ROLL, KICK ROLL, KICK+SNARE, STUTTER (der Break selbst rollt), SWEEP ONLY (nur Filter und Rauschen), RANDOM |
| K2 SWEEP | HIGH-PASS, LOW-PASS, NONE, RANDOM |
| K3 RISER | Das steigende Rauschen, OFF bis 200 % |
| K4 GAP | Die Stille vor dem Drop: keine, ein 16tel, ein 8tel, ein Schlag, ein halber Takt, ein Takt |
| PRESETS | BUILD KICK: der Kick im Build (SAME oder KICK 1–20: für den Roll am besten kurz und trocken) |

### BUILD BRK

Was der Break im Build macht, bei jedem Stil:

| Regler | Stellt ein |
| --- | --- |
| K1 BREAK | STILL (er läuft weiter) oder ROLL (immer kürzer gerollt, R8, R16, dann R32, losgelassen beim Drop) |
| K2 ROLL FROM | START, HALF WAY oder LAST QUARTER |
| K3 GAP KEEPS | Was im GAP spielt: NOTHING, BREAK, DRUMS (Kick und Drums), ECHOES (Hall und Delay der FX klingen nach) |

### DROP BANK

**DROP 1–8**, jeder ein ganzer Drop: alles, was DROP, BUILD und BUILD BRK einstellen. Die Seite zeigt die acht als Karten, der gewählte leuchtet. **K1** wählt ihn (den spielt SEL
+ ENV, und DROP, BUILD und BUILD BRK bearbeiten ihn), **K2–K4** stellen direkt BUILD, STYLE und AFTER PAT ein. **SEL + ARP** kopiert einen Drop und fügt ihn auf einem anderen
ein.


### CHAIN und BRK CHAIN: Patterns, die zusammen spielen

**CHAIN**: acht Ketten (die Spalten **C1–C8**) mit je acht Plätzen (den Zeilen), auf jedem Platz ein Pattern oder nichts. **BRK CHAIN**: dasselbe für die Patterns von BRK SEQ
(**B1–B8**: BP1–BP16 oder die Presets).

Eine Kette spielt, wenn du sie auf ihrem **Rad** wählst: **PRESETS** geht P1 … P64, dann **C1 … C8**, dann wieder P1; auf BRK SEQ geht es durch dessen Patterns und Presets, dann
**B1 … B8**. Der erste Platz kommt am Ende von dem, was gerade spielt (im Stopp sofort). Jeder Platz spielt bis zu seinem eigenen Ende (ein Pattern bis zum Ende seiner längsten
Spur, ein BRK SEQ-Pattern seine Takte), dann kommt der nächste, am Ende wieder der erste. Mit Patterns zu 64 Schritten sind das bis zu 512 Schritte. Wählst du auf dem Rad ein
Pattern, endet die Kette mit dem laufenden; eine leere sagt EMPTY. **Eine Pattern-Kette spielt nur mit genau 4 oder 8 Patterns**: Sonst sagt sie **4 OR 8 PATTERNS** und
startet nicht, und ihr Name auf dem Tab CHAIN bleibt dunkel (K3 sagt READY TO PLAY, wenn es passt). Stoppst du, geht die Kette auf ihren ersten Platz zurück. Die Kopfzeile zeigt
sie: **C1 P3**, **B2 BP4**.

Im Raster leuchtet die laufende Kette, der spielende Platz in der hellen Farbe, der nächste in Bernstein. **ALGORITHM** geht über die Plätze, eine Kette nach der anderen.

Auf **HOME** zeichnet eine laufende Kette zwischen Tabs und Wellenform einen schmalen Balken pro Platz: den spielenden in der hellen Farbe, die Plätze, auf denen ein Drop landet
(1 und 5), heller. (Die kleinen Striche unter der Kopfzeile sind die vier Schläge des Takts.) BRK CHAIN nimmt jede Anzahl von BRK SEQ-Patterns.

**Ein Drop in einer Kette** (SEL + ENV) landet immer **alle vier Plätze**: bei acht auf Platz 1 oder 5, bei vier auf Platz 1. Genauso bei **BRK CHAIN** mit 4 oder 8 Plätzen
(bei anderer Anzahl kommt der Drop wie immer am Ende der Schleife); dort kommt außerdem das AFTER-Pattern von DROP, und BRK CHAIN spielt von ihrem Platz weiter. Der Drop nimmt
den ersten dieser Plätze, für den der BUILD Zeit hat, und die Kette läuft von dort weiter (AFTER gilt dann nicht). Die Kopfzeile sagt **CHAIN DROP, PLACE 5 > P5** (BRK CHAIN:
**PLACE 5 BP5**), und der Balken des Platzes blinkt. Noch einmal gedrückt ändert sich im Build nichts.

| Regler | CHAIN | BRK CHAIN |
|---|---|---|
| K1 CHAIN | Die bearbeitete Kette, C1–C8 | B1–B8 |
| K2 STEP | Ihr Platz, 1–8 | Ihr Platz, 1–8 |
| K3 PATTERN | P1–P64 oder - (keins: übersprungen) | BP1–BP16 oder ein Preset, oder - |

### TRACKS: Songs aus Patterns und Drops

Acht Tracks (**PRESETS** wählt), jeder mit bis zu 32 Einträgen. Ein Eintrag ist ein Pattern mit einer Anzahl Schleifen, ein **DROP** (sein Build, dann der Drop in den nächsten
Eintrag) oder das Ende, END. **ALGORITHM** geht über die Einträge.

| Regler | Bei einem Pattern | Bei einem DROP |
| --- | --- | --- |
| K1 KICK | SAME oder ab hier KICK 1–20 | Der Kick seines Builds |
| K2 PUT | Was der Eintrag ist: END, EMPTY, DROP 1–8, DROP (der gewählte), P1–P64. Links über EMPTY hinaus: Eintrag löschen | |
| K3 LOOPS | ×1–×16 | STUTTER: OFF / ON (sein Build rollt den Break) |
| K4 BREAK | SAME oder ein Break, der mitkommt | GAP KEEPS: NOTHING, BREAK, DRUMS, ECHOES |

**ENV gehalten** öffnet nach dem bearbeiteten einen leeren Eintrag (K2 füllt ihn); auf einem leeren entfernt es ihn. **SEL + PLAY** macht den bearbeiteten Eintrag zum Startpunkt.
**PLAY** auf TRACKS spielt den Track von dort, ebenso ein MIDI-Start von einer Master-Clock (CLOCK IN an), aber nur auf TRACKS oder PLAY (sonst spielt das Pattern).

### PLAY: das Radio

**K1** stellt den Track ein (1–8, die Nadel gleitet hin), **K2** den Eintrag, mit dem er beginnt, **K3**, was am Ende passiert: LOOP, STOP, HOLD. **PLAY** spielt ab Takt 1 und geht
zurück zu HOME; die Kopfzeile zeigt T1 … T8. Jedes Pattern kommt am Ende der letzten Schleife des vorigen. SEL + ENV droppt in das nächste Pattern des Tracks.


---

## 9. Der Kick

Ein synthetischer Kick für Hardcore: vier Schichten (SUB, PUNCH, GRIT, CLICK) in einen Drive, dann DISTO, SCREAM und die anderen Verzerrungen, zwei EQs und zwei eigene Effekte.
Jede Einstellung hat ihren Platz auf **EDIT**; die wichtigsten liegen auf jeder Seite auf **SEL + K1–K4**.

### Kick-Speicher und eingebaute Kicks

Das FM-1 hat **20 Kicks**, KICK 1–20, jeder mit allem, was hier steht. **PRESETS** im KICK-Menü (oder überall sonst **SEL + PRESETS**) wählt den spielenden. Ein neues FM-1 beginnt
mit den eingebauten Kicks darin, KICK 4 ROTTERDAM spielt.

**Die eingebauten Kicks** legst du mit K1 auf dem Tab **P** auf den gewählten Speicherplatz (Lautstärke und Schritte bleiben):

| Kick | Klang |
| --- | --- |
| 909 | Rund: ein reiner Sinus mit 52 Hz |
| 909 DRIVE | Die 909 mit Drive und etwas DISTO |
| TECHNO | 39 Hz und ein Rumble |
| EARLY HC | Mehr Körper: gesättigter SUB, schiefer Drive, DISTO |
| ROTTERDAM | Der klassische Gabber-Kick (ab Werk) |
| INDUSTRIAL | Dunkler: GRIT durch einen Ringmodulator |
| TERROR | ROTTERDAM mit DISTO, langem sauberem Tail und angehobenen Bässen |
| SPINE | TERROR mit gleichgerichtetem DISTO + und kürzerem Tail |
| GABBER | Hart getrieben, gefaltetes DISTO |
| MILLENNIUM | Ein langer gestimmter Tail |
| DOOMCORE | 34 Hz, ein sehr langer dunkler Tail |

**Einen Kick kopieren**: SEL + ARP im KICK-Menü kopiert ihn (COPIED KICK n), PRESETS geht zu einem anderen, SEL + ARP noch einmal fügt ihn dort ein: der ganze Kick, die Lautstärke
bleibt. BODY › OUT K4 kann dasselbe als COPY K1 … COPY K20.

### Das KICK-Menü (EXPERT)

**EDIT** öffnet es. Das Bild ist der Schlag des Kicks, gezeichnet wie in rekordbox: Bässe rot, Mitten grün, Höhen blau (ein verzerrter Kick ist am Anfang weiß, im Körper orange und
wird im Tail rot), die fallende Tonhöhe weiß. Darunter stehen die Teile des Abschnitts, unten die vier Regler als große Karten.

- **SELECT**: die Abschnitte oben, vom Schlag bis zum Tail: **P, ATTACK, BODY, TAIL, DIST, EQ, FX1, FX2, MORE**. Nach dem letzten kommt der erste der Snare; Pfeile an den Enden zeigen,
  wohin es geht.
- **ALGORITHM**: die Teile des Abschnitts, in einer Reihe unter dem Bild.
- **EDIT gehalten** (eine halbe Sekunde): die nächste Ansicht: **RGB** (ab Werk), **WAVE** (die Welle über ihrem Pegel), **CLASSIC** (die Regler als Balken, die Formen der vier Drums).
- **EDIT**: der nächste Sound: SNARE, HAT, CLAP, KICK.
- **Im Stopp** spielen die weißen Tasten 1–4 Kick, Snare, Hi-Hat und Clap einmal an.


| Abschnitt | Teile |
| --- | --- |
| P | PRESET: K1 ein eingebauter Kick |
| ATTACK | CLICK, CFX, PUNCH, PFX, STACK, TOK |
| BODY | MIX, SUB, SFX, GRIT, GFX, SYNTH, SYN+, MACRO, OUT |
| TAIL | TAIL, TAIL+, BASS, MORPH, GATE |
| DIST | DIST (DISTO), WT (die Wavetable von DISTO), D+ (DISTO +), SCR (SCREAM), HARM, XSUB (SUB SPLIT), D ENV, WRECK |
| EQ | PRE L, PRE M, PRE H (vor der Verzerrung) · EQ L, EQ M, EQ H (der KICK EQ, danach) |
| FX1, FX2 | Die zwei Effekte des Kicks (ALGORITHM: die Teile des Effekts, PRESETS: der Effekt, wie auf der Seite FX, §12) |
| MORE | KNOBS, ASSIGN, K1, K2, K3, K4 (SET), TOOLS, CPU, LEVEL |

### ATTACK und BODY: die Schichten

| Schicht | Ist | PITCH | DECAY |
| --- | --- | --- | --- |
| SUB | Der Bass: ein Sinus, der auf seine Tonhöhe fällt | 30–90 Hz | 60–1500 ms |
| PUNCH | Schlag und Körper: ein schnell fallender Sinus | 50–200 Hz | 20–400 ms |
| GRIT | Die dreckigen Mitten: FM durch einen Drive | 40–400 Hz | 20–800 ms |
| CLICK | Der Anschlag: ein Klick und Rauschen | 1–12 kHz | 1–40 ms |

| Teil | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| SUB · PUNCH · GRIT · CLICK | LEVEL | PITCH | DECAY | TONE (SUB: Sättigung; PUNCH: sein Fall; GRIT: mehr FM und Rauschen; CLICK: vom Klick zum Rauschen) |
| SFX · PFX · GFX · CFX | EFFECT: OFF, DRIVE, CRUNCH, FILTER, RING MOD | Sein erster Wert | Sein zweiter | WET |
| MIX | Pegel SUB | Pegel PUNCH | Pegel GRIT | Pegel CLICK |
| SYNTH | DROP: wie weit über der Note die Tonhöhe beginnt | TIME: wie lange sie fällt, 30–480 ms | SHAPE: die Welle des SUB, vom Sinus bis fast eckig | HOLD: Der SUB bleibt voll stehen, bevor er fällt (das lange „Bwoom“ im Gabber) |
| SYN+ | RUMBLE: der Kick in eine tiefe Rückkopplung darunter | LENGTH: das Echo des Rumble | ASYM: ein schiefer, wärmerer Drive | TUNE: der ganze Kick, ±12 Halbtöne |
| MACRO | SUB (Pegel, Tail, Gewicht) | PUNCH (Pegel, Fall, Klick) | GRIT (Pegel, Dreck, Tail) | INTENSITY: wie stark es in den Clipper geht |
| OUT | VOLUME | DISTO | SCREAM | PRESET: ein eingebauter Kick, dann COPY K1–K20 |
| STACK | ATTACK: OFF oder der Anschlag eines anderen Kicks (KICK 1–20) | CROSS: wo er übergibt, 10–300 ms | FADE: wie lange, 2–150 ms | SOLO: BOTH, ATTACK, TAIL |
| TOK | LEVEL: ein kurzes gestimmtes „Tok“ vor dem Kick | TYPE: SQUARE, NOISE, SINE | PITCH: 400 Hz–4 kHz | LENGTH: 2–30 ms |

**INTENSITY** ist das Herzstück: niedrig ein sauberer runder Kick; ab der Hälfte wird das Clipping hart, und der Tail wird zum langen verzerrten Gabber-Kick. **STACK** legt zwei
Kicks übereinander: den Anschlag des einen, den Tail von diesem.

### TAIL

| Teil | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| TAIL | MODE: CLASSIC, CLEAN, SPLIT, DIRTY, CHOP | NOTE: FREE oder der Tail auf einer Note (A#0 … A2) | CURVE: der Fall der Tonhöhe EXP, LINEAR, SNAP | END: Der Kick endet bei 40 ms … 3 s |
| TAIL+ | FILTER: ein Tiefpass, der sich mit dem Kick schließt | F TIME | DRIVE: der Tail stärker getrieben | SPLIT AT, DIRT RISE oder CHOP AT (je nach Modus) |
| BASS | GLIDE: Die Tonhöhe gleitet zwischen den Noten der Schritte | REV BASS: der Rawstyle-Reverse-Bass zwischen den Kicks | START: wo im Schlag | CURVE: SLOW, SOFT, SHARP, SNAP |
| MORPH | CLEAN SUB: ein sauberer Sinus unter der Verzerrung | MORPH: hin zu einem anderen Kick | TO KICK: zu welchem | |
| GATE | DIVISION: der Tail im Takt zerhackt, 1/8 … 1/32 | LENGTH: wie viel davon klingt | FADE IN | |

Die Modi des Tails:

- **CLASSIC**: Der Kick klingt vor seiner Verzerrung aus, sie ändert beim Fallen ihre Farbe (der Tail „spricht“).
- **CLEAN**: Die Verzerrung bekommt einen gleichmäßigen Ton, ausgeblendet wird danach: eine Note vom Schlag bis zum Ende. Der Modus von TERROR.
- **SPLIT**: erst der dreckige Körper, ab SPLIT AT ein sauberer Sinus auf der Note des SUB: harter Schlag, runder Bass danach.
- **DIRTY**: umgekehrt: ein knapper Schlag, der Drive steigt über DIRT RISE, der Tail wird beim Fallen dreckiger.
- **CHOP**: wie CLASSIC, ab CHOP AT fällt der Tail schnell auf einer Kurve weg: kürzer und straffer, nie einfach abgeschnitten.


### DIST: die Verzerrungen

| Teil | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| DIST (DISTO) | AMOUNT: die Faltverzerrung | SUB: was darunter sauber bleibt | FIZZ: ihre Höhen, dunkler oder heller | SUSTAIN: stirbt mit dem Kick oder steht wie eine Wand |
| WT (Wavetable) | POSITION: die Kurve von DISTO, gleitend von einer zur nächsten | DRIVE: der D+ DRIVE | SCAN: Schlag und Tail auf verschiedenen Kurven | TABLE: CLASSIC, FAT, FOLD, DIGITAL |
| D+ (DISTO +) | DRIVE: der Gain der Faltung | TYPE: eine Kurve der Wavetable pro Raste (CLASSIC: FOLD, CLIP, CRUSH, RECT, TUBE, HALF, SINE, WRAP, FUZZ) | SCREECH: ein resonantes Pfeifen, 500 Hz–5 kHz | TAIL: stirbt schnell oder hält sich |
| SCR (SCREAM) | AMOUNT | SUB: was darunter sauber bleibt | SCREAM: die Mitten, die es drückt | PUSH: wie hart |
| HARM | 2ND: eine Oktave höher | 3RD | 4TH | 5TH (je −100 … +100 %, Obertöne in den Drive) |
| XSUB (SUB SPLIT) | X FREQ: OFF, 40–300 Hz: Die Bässe umgehen die Verzerrung | SUB LEVEL | SUB DIRT: CLEAN oder eigene Sättigung | SUB DECAY |
| D ENV (DRIVE ENV) | MODE: OFF, ATTACK (dreckiger Schlag, sauberer Tail), TAIL (umgekehrt) | DEPTH | TIME: 10 ms–1 s | TARGET: ALL, DRIVE, DISTO |
| WRECK | TYPE: OFF, DECIMATE, BITS, SUB OCT, RING, STAGES, BIAS, TAPE, DIODE | AMOUNT | TONE: die Farbe jedes Typs | MIX |

**Der SUB SPLIT** hält die Bässe aus dem Dreck: Alles unter X FREQ umgeht den Drive und die DISTOs und kommt danach sauber dazu. Schnell zurückgedreht hält X FREQ bei 40 Hz; OFF
ist nach einer kurzen Pause eine Raste weiter. Sein Bild zeigt die Frequenzen: Bässe blau, was in den Dreck geht, rot.

**WRECK** ist eine eigene Verzerrung nach den DISTOs, hörbar auch bei wenig DRIVE und DISTO.


### EQ: vor und nach der Verzerrung

**Der PRE EQ** (PRE L, PRE M, PRE H, orange) formt, was **in** die Verzerrung geht: Ein angehobenes tiefes Band treibt den Körper stärker, eine schmale Spitze in den Mitten gibt ihr
etwas zum Schreien, eine Absenkung lässt ein Loch, das DISTO nicht füllt. **Der KICK EQ** (EQ L, EQ M, EQ H, blau) formt, was **herauskommt**, vor FX1 und FX2.

| Teil | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| PRE L · PRE M · PRE H | DB: −18 … +18 (0: Band aus) | FREQ: 20 Hz–12 kHz, jedes Band überall | Q: schmal für eine Spitze, breit für eine Neigung | RESET: fünf Rasten rechts innerhalb von 2 s, das Band wieder flach |
| EQ L · EQ M · EQ H | DB: −12 … +12 | FREQ (LOW 40–400 Hz, MID 200 Hz–5 kHz, HIGH 2–16 kHz) | Q | LEVEL: der Ausgang des KICK EQ |

SYSTEM › SETUP K2 KICK EQ OFF nimmt den KICK EQ für alle Kicks heraus, zum Vergleichen. Die schwarze Taste PEQ schaltet den PRE EQ flach und zurück.


### MORE: die Live-Regler

**SEL + K1–K4 ändern den Kick auf jeder Seite**: ab Werk DRIVE, SCREAM, D+ SCREECH und DISTO. Jeder Kick behält seine eigenen vier. Solange SEL gehalten ist, zeigen die Karten unten
sie in Bernstein.

- **KNOBS**: K1–K4 drehen hier groß, was sonst SEL + K1–K4 drehen.
- **ASSIGN**: K1–K4 geben jedem Regler seine Funktion; **PRESETS** einen Stil, alle vier auf einmal: TERROR (DRIVE, SCREAM, D+ SCREECH, DISTO), EARLY NEXT GEN, HARDCORE, NEW SCHOOL,
  RAWSTYLE, INDUSTRIAL, FRENCHCORE, LIVE BUILD, WASP (DRIVE, D+ TYPE, SUB DRIVE, DISTO), dann **PRESET 1–4**: deine, Funktionen und Werte. SAVE speichert in ein leeres Preset; ein
  belegtes überschreibt es nur auf der STYLE-Seite.
- **K1 … K4 (SET)**: die Funktion eines Reglers mit allen Werten; PRESETS gibt ihm eine andere.
- **TOOLS**: K1 **MUTATE** (rechts: der Kick zufällig etwas anders; links: zurück), K2 **A/B** (der Kick gegen sich selbst, wie zuletzt gespeichert), K3 **EDIT VIEW** (der ganze Kick
  oder der bearbeitete Teil), K4 **DRUM ZOOM** (wie viel Zeit die Bilder zeigen).
- **CPU**: was jeder Teil des Kicks kostet. Zwei Spalten (VOICE, DISTO, SCREAM, RUMBLE, PRE EQ, SUB SPLIT, LAYER FX, WRECK, HARMONICS, TAIL SPLIT, SCREECH, TAIL FILTER, CLEAN SUB, ASYM,
  DRIVE ENV, STACK) mit Balken und Anteil: beim Spielen an der CPU, im Stopp am Kick; ein Strich heißt unbenutzt. K1 **STAGE**, K2 **ON / OFF** (den Teil aus, die Werte bleiben;
  jeder Kick für sich, mit SAVE gespeichert; auf seiner eigenen Seite gedreht kommt er zurück), K3 **GO TO** (nach rechts: zu seiner Seite). VOICE ist immer an.
- **LEVEL**: alle Kicks gleich laut, auf jedem FM-1. Groß steht die gehörte Lautheit des Kicks (Stimme, RUMBLE, KICK EQ, ohne FX1 / FX2 und STACK), einen Schlag lang im aktuellen
  Tempo, gemessen wie die Breaks (LUFS mit K-Bewertung; jeder Break liegt bei −12). Eine Skala zeigt sie neben dem **TARGET** und den Breaks. Gemessen wird Stück für Stück, solange die
  Seite offen ist, und neu, wenn sich Kick oder Tempo ändern; so lange ist die Zahl grau (**MEASURING ...**). Jeder Kick hat seinen eigenen **TRIM**, einen Pegel nach VOLUME, den SAVE
  speichert und COPY mitnimmt; ein eingebautes PRESET oder RESET KICK löscht ihn.

  | Regler | Macht |
  |---|---|
  | K1 TARGET | Die Ziel-Lautheit, −30 bis −4 LUFS in halben Schritten, ab Werk −9 (der Kick 3 LU über den Breaks). Für gleich laute FM-1 überall denselben Wert nehmen |
  | K2 MATCH | Nach rechts: der TRIM dieses Kicks so, dass er das TARGET trifft (WAIT, solange gemessen wird). Am Ende des TRIM sagt es das (STILL UNDER: VOLUME UP, STILL OVER: VOLUME DOWN). Ein stummer Kick oder VOLUME 0: nichts wird gesetzt. Wählst du einen anderen Kick oder drehst K4, verfällt ein wartendes MATCH |
  | K3 MATCH ALL | Fünfmal nach rechts, im Stopp, mit offener Seite (nur EXPERT): alle zwanzig Kicks nacheinander (KICK n OF 20), dann zurück zu deinem. Am Ende steht, wie viele das TARGET treffen, stumm sind oder am Ende des TRIM liegen. Jede Taste und jeder Regler außer K1–K4 dieser Seite sowie ein MIDI-Start brechen es ab (MATCH ALL STOPPED); fertige Kicks behalten ihren TRIM |
  | K4 TRIM | Der Pegel von Hand, ein halbes dB pro Raste, −24 bis +12 dB |

  Liegt beim Spielen eine Pattern-Gruppe beiseite (§7), wird ein Kick mit langem RUMBLE erst beim nächsten Stopp gemessen: **MEASURED AT THE NEXT STOP** (K2: AT STOP).

  Zwei FM-1 mit denselben Kicks, Werten, TARGET, VOLUME, MASTER und Mixer klingen gleich laut. Sehr laute Kicks treffen den Limiter, der sie flach drückt; ein TARGET von −9 oder weniger
  hält sie darunter. Soll der Kick führen, dreh lieber die Breaks leiser (MIX › LEVELS K1 BREAK) als das TARGET hoch.

Diese Funktionen kann ein Regler haben: DRIVE, DISTO, SCREAM, SUB DRIVE, DISTO + (D+ DRIVE, D+ TYPE, D+ SCREECH, D+ TAIL), DECAY, PITCH DROP, RUMBLE, PUNCH, HOLD, CLEAN SUB, REV
BASS, GLIDE, MORPH, KICK FX (der Mix von FX1 und FX2), Pegel, Frequenz und Q des PRE EQ, XSUB FREQ und GATE, BRK FLT und DRUM FLT von HOME. **ARP › ASSIGN** stellt sie mit der ganzen
Liste ein (§6), **ARP › MOTION** nimmt sie auf (§6).


### Der Kick im BEGINNER

Sieben Seiten, **EDIT** geht sie der Reihe nach durch (die Tabs oben):

| Seite | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| KICK | PRESET (die eingebauten Kicks) | DISTO | SUB DRIVE | DRIVE |
| DIST | SCREAM | D+ DRIVE | D+ TYPE | WRECK |
| SHAPE | P DROP (Fall der Tonhöhe) | DROP TIME | TAIL | TAIL MODE |
| TONE | TUNE | PUNCH | RUMBLE | REV BASS |
| SCULPT | PRE LOW | PRE MID | PRE HIGH | XSUB |
| EQ | LOW | MID | HIGH | LEVEL |
| MIX | SUB | PUNCH | GRIT | CLICK |

SCULPT und EQ zeigen die Frequenzen mit laufenden Kurven. SELECT geht durch KICK SN HH CP.


---

## 10. Snare, Hi-Hat und Clap

Drei synthetische Drums spielen mit dem Kick unter dem Break, auf den Spuren des Patterns. **EDIT** (EXPERT) geht vom Kick zur **SNARE**, zur **HAT** und zum **CLAP**; **SEL + EDIT** öffnet die
DRUMS. Jede Seite ist gebaut wie die des Kicks: groß der Schlag, die Abschnitte als Tabs (**SELECT**), ihre Teile (**ALGORITHM**), **PRESETS** die Speicherplätze (je 10). Im Stopp spielen die
Tasten 1–4 weiter die vier Drums an.

| Drum | Abschnitte (SELECT) |
| --- | --- |
| SNARE | P, SOUND, SHAPE, SPACE, TONE (CRACK, BODY, NOISE), CLAP (CLAP, CLAP +), GATE, MAKE |
| HAT | P, SOUND, SHAPE, SPACE, TONE (METAL, FILTER, CRACK), MOVE, GATE, MAKE |
| CLAP | P, SOUND, SHAPE, SPACE, BURST (BURSTS, BAND), TONE (CRACK, BODY), GATE, MAKE |


### Der Klang

| Teil | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| P | PRESET | FX: DRY, ROOM, CRUSH, SMASH, SMASH+BITS | LEVEL | DECAY |
| SOUND | LEVEL | TUNE | DECAY | TONE (Hi-Hat: METAL / NOISE) |
| SHAPE | SNAP (Hi-Hat: CUT; Clap: SPREAD) | DRIVE | PRESET | DIRT: SOFT, HARD, FOLD, BITS |
| SPACE | DROP: wie weit der Körper der Snare fällt (Hi-Hat: OH DECAY) | TIME (Hi-Hat: OH LEVEL) | LIFT: der Tail angehoben | ROOM: ein kurzer Raum |

**Die Presets**:

| Drum | Presets |
| --- | --- |
| SNARE | 909, TIGHT, FAT, GABBER; industriell: SHRAPNEL, GRINDER, PISTON, CONCRETE, BUNKER, SHRAP CRUSH, GRIND CRUSH, CONCR SMASH, GABBER BITS; Drum & Bass und Crossbreed: DNB TIGHT, ROLLER, DNB FAT, AMEN SNAP, CROSS, CROSS FOLD, CROSS SMASH |
| HAT | 909 CH, 808, 909 OH, TRASH, DNB HAT, DNB METAL, CROSS HAT |
| CLAP | 808, 909, TIGHT, BIG, BUNKER CLAP, FURNACE CLAP, DNB CLAP, CROSS CLAP |

Als letztes Preset folgt **dein eigenes Sample**, falls du eines geschickt hast. Ein neues FM-1 beginnt mit einem 909-Kit.

**Geschlossene und offene Hi-Hats.** Jeder Schritt der Hi-Hat ist geschlossen (HH) oder offen (OH): den Schritt auf SEQ halten und K1 drehen. Die offene ist dieselbe mit längerem Tail
(SPACE: OH DECAY, OH LEVEL); wie bei der 909 schneidet die nächste Hi-Hat sie ab.

### Die Labs

Jede Drum hat ein **LAB** (EXPERT), in dem du sie aus Einzelteilen baust. Ist alles aus, klingt sie genau wie ihr Preset. Jeder Speicherplatz behält sein eigenes Lab, ein Preset schaltet es aus.

**Das SNARE LAB**

| Teil | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| CRACK | CRACK: Rauschen auf dem Schlag | CR TONE: 1–12 kHz | CR TIME: 1–30 ms | RIM: das Klopfen eines Rims |
| BODY | WAVE: SINE, TRI, SQUARE, FM | PITCH 2: der zweite Ton | B DECAY | MIX 2 |
| NOISE | WIDTH: das Band des Teppichs | RING: eine klingende Note im Rauschen | RING HZ: 150–1500 Hz | N DECAY |
| CLAP | CLAP: ein Clap in der Snare | CL TUNE | SPREAD | CL DECAY |
| CLAP + | DELAY: 0–40 ms, ein Flam | CL TONE | BURSTS: 1–8 | GLUE: IN DRIVE oder CLEAN |
| GATE | GATE: Ende bei 15–480 ms | FADE | HOLD | CURVE: EXP, LINEAR, SWELL |
| MAKE | STYLE: 909, DNB, JUNGLE, CROSS, GABBER, INDUSTRIAL, LO-FI, BIG CLAP | MAKE: rechts eine neue Snare in diesem Stil, links die davor | MUTATE | CLAP IN: der laufende CLAP mit hinein |

**Das HAT LAB**

| Teil | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| METAL | WAVE: SQUARE, PULSE, TRI, RING | SPREAD | DETUNE | VOICES: 2–6 |
| FILTER | BAND: ein resonantes Band | RESO | LOW PASS | GRIT |
| CRACK | CRACK | CR TONE | CR TIME | PING |
| MOVE | SHIMMER: ein Tremolo | RATE: 4–64 Hz | SWEEP: ein Zischen auf dem Schlag | SW TIME |
| GATE | GATE | FADE | HOLD | CURVE |
| MAKE | STYLE: 909, 808, DNB, CROSS, GABBER, INDUSTRIAL, LO-FI, SHAKER | MAKE | MUTATE | RESET |

**Das CLAP LAB**

| Teil | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| BURSTS | BURSTS: 1–8 | SHAPE: EVEN, TIGHT, LOOSE, HUMAN | B DECAY | FIRST: der erste Schlag lauter oder leiser |
| BAND | WIDTH | RESO | BAND 2 | B2 MIX |
| CRACK | CRACK | CR TONE | CR TIME | SLAP |
| BODY | THUMP: ein tiefer Körper darunter | TH TUNE: 60–300 Hz | TH DECAY | TAIL: dunkler |
| GATE | GATE | FADE | HOLD | CURVE |
| MAKE | STYLE: 909, 808, DNB, CROSS, GABBER, INDUSTRIAL, LO-FI, BIG ROOM | MAKE | MUTATE | RESET |

**MAKE** nach rechts baut eine neue Drum im gewählten Stil mit dem Namen MADE, nach links geht es eine zurück. SAVE (oder SEL + ARP auf einen anderen Speicherplatz) behält die guten.


**Im BEGINNER** hat jede Drum eine Seite: K1 PRESET, K2 FX, K3 LEVEL, K4 DECAY.

**MIDI**: Note 38 die Snare, 39 der Clap, 42 und 44 die Hi-Hat, 46 die offene, auf jedem Kanal, auch im Stopp.

---

## 11. MIX

**LFO** öffnet den Mixer auf Seite 1: **SELECT** geht durch LEVELS, ROUTING, MASTER, DYNAMICS. **LFO noch einmal**: Seite 2, FILTERS, BRK MIX, CROSS; noch einmal: Seite 1 (BEGINNER: LEVELS, ROUTING,
LFO noch einmal geht zu HOME).

**Von jeder Seite: LFO gehalten + K1–K4** regelt Break, Kick, Drums und (K4) den FX-Fader; die Seite bleibt.

| Tab | K1 | K2 | K3 | K4 |
| --- | --- | --- | --- | --- |
| LEVELS | BREAK | KICK | PERC: Snare, Hi-Hat und Clap | SPEAKER: ON, USB OFF (stumm, solange ein Computer angeschlossen ist: per USB aufnehmen, ohne dass der Lautsprecher spielt), OFF |
| ROUTING | FX: die FX-Kette, von trocken bis nass | DRUMS: AROUND, an der Kette vorbei (ab Werk), oder THRU, hindurch | DUCKS: was DUCK bei jedem Kick herunterdrückt: BREAK, PERC (nur die Drums), BOTH | ROLL: was R8 · R16 · R32 rollen: BREAK, KICK, BOTH |
| MASTER | COMP: der Kompressor (mit Anzeige) | RATIO | DUCK: der Break weicht dem Kick aus | MAX OUT: wie laut MASTER wird, −12 … 0 dB (ab Werk −3) |
| DYNAMICS | C ATTACK | C RELEASE | D RELEASE: von DUCK | D SPARE: was DUCK in Ruhe lässt: OFF, SNARE, HAT, SN+HAT, RAISED (was BRK MIX anhebt) |
| FILTERS | BREAK FLT: die Art des Break-Filters: CLASSIC, SMOOTH (wie im DJ-Mixer), SOFT (6 dB), RESO | DRUM FLT: dasselbe für die Drums | RESO: Resonanz für beide | KICK SW: was mit dem Filter der Drums passiert, wenn die Kicks nach KIL zurückkommen: SMART, FLT OFF, FLT KEEP |

**Nichts übersteuert.** Egal was die Effekte tun, am Ende hält eine Sicherung jede Spitze unter Vollausschlag, indem sie leiser macht und nicht abschneidet.


### BRK MIX: der Break nach Drums gemischt

Jeder Slice wird lauter oder leiser, je nachdem, was in ihm steckt (seine Rolle in der Slice Map; ein Slice mit Snare zählt als Snare). So drehst du die Snares des Breaks auf und seine Kicks
herunter, ohne den Rest zu verändern.

| Regler | Macht |
| --- | --- |
| K1 KICK | Die Kick-Slices des Breaks: OFF … 0 dB (Mitte) … +12 dB |
| K2 SNARE | Seine Snare-Slices |
| K3 HAT | Seine Hi-Hat-Slices |
| K4 ACTIVE | Wann: OFF (ab Werk), KICK PLAYS (nur solange die Kicks spielen), KICK KILLED (nur solange KIL sie wegnimmt), ALWAYS, ON KICK (nur auf Schritten, auf denen das Pattern einen Kick spielt), ON 5+13 (die Snare nur auf den Schritten 5 und 13, solange die Kicks spielen) |

Auf dem Weg zurück hält ein Fader bei 0 dB: eine halbe Sekunde warten oder zurückdrehen, dann geht es weiter. Die schwarze Taste **BMX** schaltet aus und wieder ein, gehalten zeigt sie ihre vier Regler auf
jeder Seite. Steht D SPARE auf RAISED, verschont DUCK eine angehobene Rolle: +6 dB zur Hälfte, +12 dB ganz.

### CROSS: der Crossbreed-Trick

Fällt ein Kick mit einem Snare-Slice des Breaks zusammen, wird der Anschlag des Kicks abgesenkt, damit die Snare seinen Platz bekommt. Der Tail kommt ganz zurück.

| Regler | Macht |
| --- | --- |
| K1 AMOUNT | Wie viel vom Anschlag weggeht: OFF, 5–100 % |
| K2 LENGTH | Wie lange er unten bleibt: 2–200 ms |
| K3 RETURN | Wie schnell der Kick zurückkommt: 2–200 ms |
| K4 ON | SNARE, SN+GHOST (auch Ghost Notes), ANY HIT, BRK MIX (nur die Snares, die BRK MIX anhebt) |

Fang mit AMOUNT 70 %, LENGTH 30 ms und RETURN 20 ms an. Der erste Kick nach KIL behält seinen Anschlag.


---

## 12. EFFECTS: die FX-Kette

**FX** öffnet eine Kette aus **vier Slots** über dem Break (und über den Drums, wenn MIX › ROUTING THRU sagt).

- **SELECT**: der Slot (1–4).
- **PRESETS**: der Effekt im Slot.
- **ALGORITHM**: der Teil des Slots: **MAIN**, **MORE**, **MOD** (ein LFO: RATE, DEPTH, SHAPE, TARGET).
- **K1–K3**: die Werte des Effekts; **K4**: sein MIX.
- **SEL + FX**: Slot überbrücken. **FX gehalten + ALGORITHM**: den Slot in der Kette verschieben. **SEL + REC**: Effekt zurücksetzen. **FX gehalten** (0,7 s): alle Effekte auf 0 % oder zurück auf 100 %.
- **FX** noch einmal geht zurück zu HOME.

| Effekt | MAIN K1 · K2 · K3 (K4) | MORE |
| --- | --- | --- |
| FILTER | CUTOFF · RESO · MODE | DRIVE, SLOPE, SPREAD |
| CRUNCH | BITS · RATE · DRIVE | TONE, DITHER |
| DRIVE | GAIN · TONE · LEVEL | SHAPE, BIAS, LOW CUT |
| PUNCH | AMOUNT · ATTACK · RELEASE | RATIO, MAKE-UP, SC HPF |
| FLANGER | RATE · DEPTH · FEEDBK | DELAY, SPREAD, SYNC |
| RING MOD | FREQ · SPREAD | WAVE, MODE |
| TREMOLO | RATE · DEPTH · PAN | SHAPE, SMOOTH |
| REVERB | SIZE · TONE · PRE | WIDTH, LOW CUT, MOD, DIFFUSE |
| DELAY | TIME · FEEDBK · TONE (K4 SEND) | WIDTH, LOW CUT, DUCK |
| EQ | LOW · MID · HIGH (K4 MID FREQ) | LOW F, MID Q, HIGH F, LEVEL |
| TAPE | DRIVE · WARMTH · WOW | FLUTTER, WOW RATE, HISS |
| MB COMP | Ein Kompressor mit drei Bändern: AMOUNT, dann je Band THRESH, RATIO, ATTACK, RELEASE, GAIN, X-OVER (mit ALGORITHM hindurch). Seine Seite zeigt die drei Bänder im Spektrum, dazu Eingang, Absenkung, Ratio, Schwelle und Gain | |
| CLIP | DRIVE · KNEE · CEILING | BIAS, OUTPUT |

Nach CLIP kommen **HOT DRIVE** und **LOUD DIST** ([Anleitung](ANLEITUNG.md)).

Ein Slot mit **DELAY** fängt die ECHO-Würfe der Slices und gibt der Taste DUB ihre Werte; ein Slot mit **REVERB** fängt die VERB-Würfe und BAR END von KILL BREAK. Wie viel von der Kette du hörst, bestimmt FX auf MIX
› ROUTING (oder LFO gehalten + K4). **Im BEGINNER**: zwei Slots, nur MAIN, eine kurze Liste von Effekten (danach MAGIC EQ, MAGIC MBC).

Der Kick hat zwei eigene Slots, KICK › FX1 und FX2 (§9).


---

## 13. SYSTEM

**GLO** öffnet SYSTEM auf Seite 1: **SELECT** geht durch MIDI, SETUP, LIGHTS, RESET. **GLO noch einmal**: Seite 2, DISPLAY, SCREEN FX, SCREEN SET; noch einmal: Seite 1 (auf RESET bestätigt GLO das Zurücksetzen;
BEGINNER: eine Seite, GLO noch einmal geht zu HOME).

### MIDI

| Regler | Macht |
| --- | --- |
| K1 CLOCK IN | OFF, FOLLOW (eine MIDI-Clock von außen bestimmt das Tempo und hält die Schleife auf ihren Schlägen), FOLLOW X2 (doppeltes Tempo: Clock 85, FM-1 170), FOLLOW /2 (halbes) |
| K2 CLOCK OUT | Sendet das Tempo des FM-1 als MIDI-Clock |
| K3 METER | Die Anzeige für CPU, Bild und Frames (EXPERT) |
| K4 BPM FINE | Das Tempo in Schritten von 0,1 BPM |
| PRESETS | NOTES IN: ALL, DRUMS (nur die Drum-Noten), OFF |
| ALGORITHM | Der Kanal der Noten: ANY oder 1–16 (für ein Keyboard auf eigenem Kanal) |

**Jede weiße Taste ist hier Tap Tempo**: Ab dem zweiten Tipp folgt das Tempo (Mittel der letzten vier); zwei Sekunden Pause beginnen neu. Die Seite zeigt das Tempo groß mit einem Metronom. Folgt das FM-1 einer
Clock, zeigt die Karte CLOCK IN **SYNC**: wie weit die Schleife von der Clock entfernt ist, in ms (höchstens ein paar, gleichbleibend). Am besten startest du aus der App oder DAW; startest du mit PLAY am FM-1 oder
schließt es im Spiel an, bleibt es von der Stelle aus auf der Clock.

**MIDI-Noten**, auf jedem Kanal oder dem mit ALGORITHM gewählten: 48–63 die Slices (gehalten wie die weißen Tasten), 36 der Kick, 38 die Snare, 39 der Clap, 42 und 44 die Hi-Hat, 46 die offene.

**Ein MIDI-Start** (CLOCK IN an) spielt das Pattern wie PLAY; auf SONG › TRACKS oder PLAY den dort gewählten Track von seinem ersten Eintrag (§8).


### SETUP

| Regler | Macht |
| --- | --- |
| K1 SKIN | Die Farben. Ab Werk WASP; dazu CHROME, FIRE&ICE, AMBER, CORAL, TESS, OUTRUN, THUNDER, CYBERPUNK, MC SALO, ACID, RED, GARRY, PIP-BOY, NEON, BLACKLIGHT, PATINA, SYNTHWAVE, MIAMI, ELECTRIC, ARCTIC, HONEY, IRIS, GLUCKSMAN und MAXENCE |
| K2 KICK EQ | OFF nimmt den KICK EQ aller Kicks heraus, zum Vergleichen (nach jedem Einschalten wieder ON; EXPERT) |
| K3 MODE | BEGINNER, EXPERT (§2) |
| K4 AUTO SAVE | Speichert für dich, wenn PLAY seit 20 Sekunden gestoppt ist, nie beim Spielen |
| PRESETS | 2ND CORE: Die Drums rechnet der zweite Prozessorkern (ON: mehr Luft, bevor die Effekte überlasten). Links sofort OFF, rechts ON ab dem nächsten Einschalten. Die Seite sagt 2 CORES oder 1 CORE und warum |


### DISPLAY

| Regler | Macht |
| --- | --- |
| K1 VIEW | WAVEFORM oder SLICES, auf PERFORM und GENERATOR (im BEGINNER schaltet HOME gehalten um) |
| K2 WAVE TYPE | Die Farben der Wellenformen: RGB, SERATO, 3 BAND, BLUE (CDJ-Ansicht, Bilder von Kick und Drums) |
| K3 WAVE ZOOM | Wie viel Vergangenheit die CDJ-Ansicht zeigt |
| K4 BREAK TIME | NORMAL, HALF, HALF FAST, DOUBLE (§4) |
| ALGORITHM | Die Ansicht von HOME › KICKS: TILES, TOP oder SCROLL (§4) |
| SEL + ALGORITHM | Die Ansicht von BRK SEQ: 32 STEPS (zwei Takte) oder 16 STEPS (ein Takt in voller Breite) |
| PRESETS | Die Farben des Streifens: RGB, 3 BAND, BLUE, SERATO, GREY |

### SCREEN FX und SCREEN SET

**SCREEN FX**: Bildschirm-Effekte, auch mehrere zugleich, je einer auf den weißen Tasten 1–8: **CRT, VHS, GRAIN, RGB, SHAKE, STROBE, 8-BIT, WASPS** (Pixel-Wespen regnen herab und springen einmal). K1 EFFECT und K2
ON / OFF können dasselbe. **K3 ROLL VIEW** bestimmt, was eine gehaltene Roll-Taste zeigt: ROLL (der gefangene Slice in Grau), COLOR (in den Farben von WAVE TYPE), WAVE (nichts, die Seite bleibt).

**SCREEN SET**: K1 AMOUNT, K2 KICK (ein Effekt bei jedem Kick), K3 DROP (ein Ausbruch beim Drop), K4 LENGTH.


### LIGHTS

Die Lichter haben vier Stufen: aus, das **Glimmen** (in Ruhe: Die Taste hat eine Funktion), **mittel** (belegt, oder wo der Sequencer ist) und **hell** (an, spielt).

| Regler | Macht |
| --- | --- |
| K1 GLOW | Die Lichter in Ruhe: OFF, 1–7 (ab Werk 6) |
| K2 PULSE | Die Lichter pulsieren beim Spielen mit der Musik: OFF, KICK, 1/8, 1/4, 1/2, BAR |
| K3 PULSE ON | BUTTONS, WHITE KEYS, BLACK KEYS, ALL KEYS, EVERYTHING |
| K4 STYLE | FLASH, FADE, BREATHE, BLINK, CHASE |

### RESET

Setzt einen Teil auf den Anfang zurück, der Rest bleibt. **K4** wählt den Teil (rechts steht, was zurückgesetzt wird), dann **K2 fünf Rasten** (jede innerhalb von 2 s), dann innerhalb von 5 s **GLO** zum Bestätigen.
Danach steht dort DONE, und die Regler ruhen 3 Sekunden.

| Eintrag | Setzt zurück |
| --- | --- |
| DROP, BUILD | Die Werte von Drop und Build (auch BUILD BRK) |
| KNOB | Die Funktionen von SEL + K1–K4 des spielenden Kicks |
| KICK | Den gewählten Kick: ROTTERDAM, die Lautstärke bleibt |
| KICK TONE | Seine EQs flach (KICK EQ und PRE EQ), die zwei FX-Slots leer |
| ALL KICKS | KICK 1–20 wie ab Werk |
| DRUMS | Den spielenden Speicherplatz von Snare, Hi-Hat und Clap |
| MIX | Den Mixer: Pegel, FX-Fader, Swing, COMP und DUCK aus, MAX OUT −3 dB |
| FX CHAIN | Die vier Slots |
| STEPS | Die Einstellungen der Drum-Schritte dieses Patterns (1 Schlag, ALWAYS, pünktlich), die Schritte bleiben |
| BLACK KEYS | Ihre Werte und Rasten, das Layout bleibt |
| ARP | Die Werte der sechzehn Effekte |
| WHITE KEYS | Die weißen Tasten aller Breaks: ein Slice, keine Tonhöhe, LOOP |
| WHITE LENGTH | Die weißen Tasten des laufenden Breaks: je ein Slice, der Rest bleibt |
| SPLITS | Den Split aller Breaks auf OFF |
| BREAK PATTERNS | BP1–BP16 von BRK SEQ leer |
| SEL KEYS | Die Ebenen SEL und REC |
| TRACK | Start und Breaks dieses Tracks |
| SCREEN | Skin, Bildschirm-Effekte, Zooms und Lichter |
| WIPE MEMORY | Alles Gespeicherte von WASP CHOPPER gelöscht, bevor du eine andere Firmware installierst: Installiere sie gleich danach |
| EVERYTHING | **RESET ALL**: alles wie ab Werk, alle 64 Patterns, sofort gespeichert |

Deine eigenen Breaks, Stimmen und Drum-Samples überleben RESET ALL; WIPE MEMORY löscht auch die Drum-Samples.


---

## 14. Mit dem Computer

Auf der Webseite (Chrome oder Edge, das FM-1 per USB) findest du den Emulator, **Voice Chop** für deine eigenen Vocals, ein FX-Rack für den Browser und den **Flasher**, der WASP CHOPPER installiert oder die
Original-Firmware von M-VAVE zurückspielt: <https://polo317-wav.github.io/wasp-chopper/emulator/>. Das FM-1 nimmt außerdem per USB als Soundkarte auf und versteht MIDI (SYSTEM › MIDI, §13).

## 15. Alle Kürzel

| Kürzel | Macht |
| --- | --- |
| SEL (angetippt) | Die Karte mit den Kürzeln |
| SEL × 2 | SEL eingerastet (blinkt); SEL noch einmal löst es |
| SEL + K1–K4 | Die Live-Regler des Kicks, jede Seite |
| SEL + SELECT | Das Tempo, jede Seite |
| SEL + ALGORITHM | Der Break, jede Seite |
| SEL + PRESETS | Der Kick (KICK 1–20); im KICK-Menü das Pattern |
| SEL + ENV | Build und Drop |
| SEL + EDIT | Die nächste Quelle: KICK, DRUMS, BREAK |
| SEL + ARP | GROOVE; auf Kick, Drum, Drop oder einer Bank von KICK KEYS: kopieren, dann einfügen |
| SEL + SEQ | Das Pattern kopieren, dann einfügen |
| SEL + SAVE | Rückgängig / wiederholen |
| SEL + REC | Auf SEQ: die Spur leeren; auf VOICE: die Stimme aus dem Pattern |
| SEL + FX | Auf EFFECTS: den Slot überbrücken |
| SEL + PLAY | Auf TRACKS: den Track ab diesem Eintrag starten |
| SEL + weiße Taste gehalten | Ihre Schleife zurück auf einen Slice |
| Weiße Taste gehalten + K1–K4 (VOICE, Stopp) | Den Slice der Stimme schneiden: START, END, FINE, BACK |
| REC + K1–K4 | Ihre REC-Funktionen (REC MODE BLACK KEYS) |
| REC + schwarze Taste | Ihre REC-Funktion |
| REC + ALGORITHM | Das BRK SEQ-Pattern, jede Seite |
| REC + SELECT | BREAK TIME, jede Seite |
| REC + PRESETS | Auf BRK SEQ: ein Preset ins BP-Pattern laden |
| HOME gehalten | EXPERT: die andere Seite von HOME (SPLIT+, CHAOS, CHAOS+, SHRED); BEGINNER: Ansicht von PERFORM, Wellenform / Slices |
| HOME gehalten + SELECT | Die Tabs von HOME |
| ENV, LFO, GLO, ARP noch einmal | Die andere Seite, 1/2 oder 2/2 (EXPERT) |
| HOME + PLAY | Zurück zu Takt 1 |
| LFO gehalten + K1–K4 | BREAK, KICK, PERC und FX-Fader, jede Seite |
| FX gehalten | Alle Effekte auf 0 % oder zurück auf 100 % |
| FX gehalten + ALGORITHM | Den Slot in der Kette verschieben |
| Weiße Taste gehalten + FX | Ihr Slice-Effekt |
| EDIT gehalten | Das Bild von Kick und Drums: RGB, WAVE, CLASSIC |
| ENV gehalten | Auf TRACKS: einen Eintrag öffnen oder schließen |
| SEQ gehalten + weiße Taste 1–4 | Den gezeigten Takt auf Takt 1–4 kopieren |
| SEQ gehalten + K1 | Die Spur einen Schritt später oder früher |
| SEQ gehalten + REC | Alle Drum-Spuren leeren |
| OCT− + OCT+ | Die Tonhöhe des Breaks zurück auf 0 |
| Tasten 1–4 auf EDIT | Im Stopp: Kick, Snare, Hi-Hat, Clap anhören |

---

## 16. Die Bedienkarte

Alle Seiten, Tasten und Regler auf einen Blick stehen in den Tabellen von §3 (die Seiten und ihre Tabs), §5 (die schwarzen Tasten) und §15 (die Kürzel).

---

## 17. Speichern und Speicher

- **SAVE** behält alles: Kicks, Drums, Patterns (die 16er-Gruppe im Speicher; die anderen wurden beim Verlassen gespeichert), Tracks, Mixer, Effekte und alle Einstellungen. SAVE leuchtet, wenn sich etwas geändert hat.
- **AUTO SAVE** (SYSTEM › SETUP K4) speichert, wenn PLAY seit 20 Sekunden gestoppt ist, nie beim Spielen (das Schreiben würde den Ton anhalten).
- **Eine gespeicherte Einstellung ändert sich beim Neustart nie.** Einzige Ausnahme: Die Tonhöhe des Breaks steht nach jedem Einschalten auf 0.
- **Geschnittene Slices einer Stimme** speichert das FM-1 von selbst, sobald du die Taste loslässt und die Stimme verklungen ist.
- **Updates behalten, was du gespeichert hast**; eine neue Einstellung beginnt mit ihrem Standardwert.
- **Gespeichertes einer anderen Firmware.** Wechselst du zwischen CHOPPAH oder LOAF BREAKER und WASP CHOPPER (sie nutzen dieselben Speicherplätze), erkennt WASP CHOPPER sein eigenes: Fremdes wird nicht gelesen (das
  FM-1 startet wie neu und sagt ANOTHER FIRMWARE'S SAVE), und dein nächstes SAVE macht den Platz wieder zu dem von WASP CHOPPER.
- **RESET ALL** (SYSTEM › RESET › EVERYTHING) fängt bewusst neu an; **WIPE MEMORY** löscht alles vor einer anderen Firmware.

---

## 18. Hilfe bei Problemen

- **Kein Ton.** MASTER aufdrehen und PLAY drücken. Schau auf MIX › LEVELS (BREAK, KICK, PERC) und K4 SPEAKER (USB OFF schaltet den Lautsprecher stumm, solange ein Computer angeschlossen ist; Kopfhörer spielen immer).
- **Der Kick oder die Drums sind weg.** Vielleicht hält sie eine schwarze Taste zurück: KIL, KDR, KSN, KHH, KCP (ihr Licht zeigt es). Beim KICK schalten DST, DRV, SUB, PEQ, XSB und die SCULPT-Tasten Teile ab.
- **Der Break wechselt nicht.** Beim Spielen kommt ein neuer am Ende der laufenden Schleife (bis zu zwei Takte später), während eines Builds beim Drop (AT THE DROP in der Kopfzeile).
- **Ein Pattern wechselt nicht.** Es wartet, bis die längste Spur des laufenden fertig ist („P2>“ in der Kopfzeile).
- **SAVE OR STOP.** Du hast ungesicherte Änderungen in zwei Gruppen von Patterns: speichern oder stoppen und weitermachen.
- **FX BYPASSED.** Zu viel auf einmal fürs FM-1: Ein Effekt-Slot wird übersprungen, damit der Ton bleibt. Schalte etwas aus oder prüf, ob 2ND CORE auf SYSTEM › SETUP auf ON steht.
- **Das Tempo läuft mit einer Clock auseinander.** Die Karte CLOCK IN auf SYSTEM › MIDI zeigt SYNC. Starte die Clock aus der App oder DAW, oder schalte CLOCK IN aus und wieder ein.
- **Ein Absturz-Bildschirm.** Eine Taste drücken startet neu. Zwei Fehlstarts hintereinander starten den sicheren Modus, den der Installer noch erreicht.
- **Die Installation bricht ab.** Noch einmal auf Install drücken: Sie führt das abgebrochene Schreiben zu Ende.
