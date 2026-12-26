<p align="center"><img src="emulator/media/wasp_chopper_graffiti.gif" alt="Das WASP CHOPPER Graffiti von DJ Poloch 23" width="520"></p>

<h1 align="center">WASP CHOPPER</h1>
<p align="center"><b>Firmware für das M-VAVE FM-1 von DJ Poloch 23 · Beta Release 0.9.4.0</b><br>
Hardcore-Kicks, gechoppte Breaks und deine eigenen Vocals im Takt.<br>
<b>Bang Corrupt Music. Make Firmware Not War.</b><br>
Basiert auf <a href="https://github.com/FLEXOR-R/loaf-breaker">LOAF BREAKER</a> von FLEXOR.</p>

<p align="center">
<a href="https://polo317-wav.github.io/wasp-chopper/emulator/"><b>Im Browser ausprobieren</b></a> ·
<a href="https://polo317-wav.github.io/wasp-chopper/emulator/#video"><b>Video ansehen</b></a> ·
<a href="https://polo317-wav.github.io/wasp-chopper/emulator/#wasp-flash"><b>Aufs FM-1 spielen</b></a> ·
<a href="https://github.com/polo317-wav/wasp-chopper/releases/latest/download/wasp-chopper.fwsc"><b>Firmware herunterladen</b></a> ·
<a href="firmware/ANLEITUNG.md">Anleitung</a> ·
<a href="README.en.md">English</a>
</p>

<p align="center">
<img src="emulator/media/shot_logo.png" width="200" alt="Startbild">
<img src="emulator/media/shot_perform.png" width="200" alt="PERFORM: der Break in 16 Slices">
<img src="emulator/media/shot_voice.png" width="200" alt="VOICE: eigene Vocals in 16 Slices">
<img src="emulator/media/shot_voicefx.png" width="200" alt="VOICE FX: Slicer, Delay, acht Filter, Crush">
<img src="emulator/media/shot_hot.png" width="200" alt="HOT DRIVE in der FX-Kette">
</p>

---

## Inhalt

- [Update News](#update-news)
- [Was ist das?](#was-ist-das)
- [Zum ersten Mal Firmware wechseln?](#zum-ersten-mal-firmware-wechseln)
- [Erster Start: so geht's](#erster-start-so-gehts)
- [Zurück zur Original-Firmware](#zurück-zur-original-firmware)
- [Hilfe bei Problemen](#hilfe-bei-problemen)
- [Die Bedienung in Kürze](#die-bedienung-in-kürze)
- [Was ist anders als bei LOAF BREAKER?](#was-ist-anders-als-bei-loaf-breaker)
- [Aufbau des Repos](#aufbau-des-repos)
- [Selbst bauen](#selbst-bauen)
- [Auch von DJ Poloch 23](#auch-von-dj-poloch-23)
- [Lizenz und Dank](#lizenz-und-dank)

## Update News

WASP CHOPPER ist in der **Beta**. Der Knopf „WASP-Firmware laden (neueste)“ im Flasher holt immer die aktuelle Version.

### 0.9.4.0 Beta (26. Dezember 2026)

- **SCRATCH:** VNL halten und K1 ganz nach rechts drehen, schon wird der laufende Slice im Takt gescratcht. K3 wählt die Bewegung (BABY, CHIRP, TRANS, CUT), K4 das Tempo. Bei HAND drehst du die Platte selbst mit ALGORITHM. Nach dem Loslassen ist der Break wieder auf dem Beat.
- **STRETCH:** HLF halten und K1 weiter nach links drehen: 1/8, 1/16 oder 1/32. Der Klang bleibt fast stehen, die Tonhöhe bleibt.
- **Beides auch auf der Stimme:** Auf VOICE machen VNL und HLF dasselbe mit deinen Vocals.
- **KEEP PITCH:** Der Break behält seine Tonhöhe in jedem Tempo. Einschalten auf SOUNDS › BREAK mit K1 PITCH, ab Werk bleibt es wie bisher.

### 0.9.3.0 Beta (25. Dezember 2026)

- **Slices am Gerät schneiden:** Im Stopp auf VOICE eine weiße Taste halten und K1 START oder K2 END drehen. Du hörst den Slice sofort, das FM-1 speichert den Schnitt von selbst.
- **KICKS und KICK KEYS sind fertig:** Sie sind kein Test mehr.
- **Repariert (von LOAF BREAKER übernommen):** Chains starten nach einem Stopp wieder im Takt, Drops in Chains landen auf ihrem Platz, KICK TONE setzt auch den PRE EQ zurück, ein eingebauter Kick klingt immer wie er selbst, auch nach einem kopierten.
- **Das Handbuch gibt es jetzt auf Deutsch,** die README und die Anleitung auch auf Englisch.

### 0.9.2.0 Beta (25. Dezember 2026)

- **Chops ins Pattern aufnehmen:** Auf VOICE REC drücken, dann PLAY, und auf den weißen Tasten spielen. Das Pattern merkt sich deine Chops über 2 Takte.
- **Jedes Pattern mit eigener Stimme:** Wechselt das Pattern, wechselt die Stimme mit. Kopieren, Rückgängig und SAVE gehen wie gewohnt.
- **Wieder löschen:** SEL halten und REC drücken nimmt die Stimme aus dem Pattern.
- **Behoben:** Den ganzen Break in SEQ um einen Schritt verschieben bringt Kick und Drums nicht mehr durcheinander.

### 0.9.1.1 Beta (23. Dezember 2026)

- **REV läuft leichter:** Rückwärts braucht die Stimme nur noch einen Bruchteil der Rechenzeit. Das soll Aussetzer bei langen Samples verhindern. Der Klang ist derselbe.

### 0.9.1.0 Beta (23. Dezember 2026)

- **Sicherer:** Die Seite VOICE berechnet ihre Wellenform jetzt anders. Eine mögliche Ursache für Abstürze ist damit weg.
- **Mehr Luft im Speicher:** Jede Stimme hat fest 16 Slices, so viele wie weiße Tasten. Deine Samples klingen wie vorher.

### 0.9.0.9 Beta (23. Dezember 2026)

Das erste große Release. Alles, was seit dem Start dazugekommen ist, in einer Version.

**Deine Vocals**

- **Eigene Samples im Takt:** Bis zu 8 Stimmen, jede in 16 Slices auf den weißen Tasten. Das FM-1 streckt sie live auf dein Tempo, die Tonhöhe bleibt gleich.
- **Mitgeliefert:** REGGAE, AUTOTUNE und DANCING.
- **Effekte auf der Stimme:** Auf VOICE spielen die schwarzen Tasten Rolls, Reverse, Freeze, Half Speed, Bandstopp, Gate, Random, Filter und Dub auf der Stimme. Der Break läuft weiter.
- **Laut genug:** Alle Stimmen werden auf eine ähnliche Lautheit gebracht. K4 LEVEL regelt nach.
- **Farbige Wellenform:** leise Stellen orange, laute fast weiß, wie bei einem XDJ.

**VOICE FX**

- **Ein eigener Tab** neben VOICE: SLICER, DELAY, FILTER und CRUSH nur für die Stimme.
- **Acht Filter:** SWEEP, LOW CUT, BODY, CLEAR, DE-ESS, PHONE, MEGA und VOWEL. ALGORITHM wählt, K3 stellt die Stärke ein.

**Sound**

- **HOT DRIVE:** warme, schiefe Verzerrung mit Schub in den Mitten.
- **LOUD DIST:** eine harte Wand mit viel Gain und hellem Biss.

**Der WASP-Look**

- **Gelb auf Schwarz,** mit dem WASP CHOPPER Graffiti von DJ Poloch 23 beim Einschalten und beim Update.
- **Es regnet Wespen:** der Bildschirm-Effekt WASPS unter SYSTEM › SCREEN FX.

**Sofort spielbereit**

- **Ohne Fragen:** Einschalten, PLAY drücken, los. Alle Seiten gibt es im Modus EXPERT unter GLO › SETUP.
- **Jeder Tipp zählt:** Auch ganz kurze Tipps auf die weißen Tasten kommen an.

**Was heißt Beta?** Die Funktionen stehen, kleine Fehler kann es noch geben. Findest du einen, melde ihn auf [GitHub](https://github.com/polo317-wav/wasp-chopper/issues).

## Was ist das?

Das FM-1 von M-VAVE kann statt seiner eigenen Firmware auch Firmware aus der Community laden. **WASP CHOPPER** macht daraus eine Maschine für Hardcore, Gabber und Breakcore:

- **Breaks choppen:** Amen- und Funk-Breaks in 16 Slices, live auf den weißen Tasten gespielt.
- **Hardcore-Kicks:** zwanzig Kick-Speicher mit Distortion, Scream und KICK LAB.
- **Eigene Vocals im Takt (neu):** Auf der Seite **VOICE** werden deine Samples in 16 Slices geschnitten und live auf
  das Tempo des Tracks gestreckt, die Tonhöhe bleibt dabei gleich. Dabei sind REGGAE (188 BPM), AUTOTUNE und
  DANCING (160 BPM).
- **VOICE FX (neu):** ein eigener Tab mit Slicer, Delay, acht Filtern und Crush, nur für die Stimme.
- **HOT DRIVE und LOUD DIST (neu)** in der Effektkette.
- **Der WASP-Look (neu):** Gelb auf Schwarz, mit dem WASP CHOPPER Graffiti beim Einschalten.

Keine Lust zu installieren? Auf der [Webseite](https://polo317-wav.github.io/wasp-chopper/emulator/)
läuft genau diese Firmware im Browser, ganz ohne FM-1.

## Zum ersten Mal Firmware wechseln?

Keine Angst: Der Flasher kann die Original-Firmware von M-VAVE jederzeit wieder zurückspielen ([siehe unten](#zurück-zur-original-firmware)).

### Das brauchst du

- Einen **Computer** (Windows, Mac, Linux oder Chromebook). Handy und Tablet gehen nicht.
- **Google Chrome** oder **Microsoft Edge**. Safari und Firefox können das FM-1 nicht ansprechen.
- Ein **USB-Kabel, das Daten überträgt**, kein reines Ladekabel. Am besten das, das beim FM-1 dabei war.
- Dein **FM-1**, eingeschaltet.

### Schritt für Schritt

1. **Webseite öffnen:** [polo317-wav.github.io/wasp-chopper/emulator](https://polo317-wav.github.io/wasp-chopper/emulator/#wasp-flash)
   in Chrome oder Edge. Ganz unten ist der **FLASHER**.
2. **FM-1 anschließen:** Das FM-1 per USB direkt an den Computer anschließen, ohne Hub, und einschalten.
3. **Firmware laden:** Auf den gelben Knopf **„WASP-Firmware laden (neueste)“** drücken. Er holt automatisch die
   aktuelle Version.
4. **Install drücken:** Der Browser fragt einmal nach dem Zugriff auf **MIDI-Geräte**. Das musst du **erlauben**.
5. **Warten:** Auf dem FM-1 erscheinen **UPDATING** und ein Balken. Das dauert etwa eine Minute.
   **Währenddessen das Kabel nicht ziehen** und den Computer nicht in den Ruhezustand schicken.
6. **Fertig:** Das FM-1 startet neu und zeigt das WASP CHOPPER Graffiti. Weiter geht's mit dem
   [ersten Start](#erster-start-so-gehts).

> **Lieber mit Datei?** Lade [wasp-chopper.fwsc](https://github.com/polo317-wav/wasp-chopper/releases/latest/download/wasp-chopper.fwsc)
> herunter und wähle sie im Flasher unter „Oder eine Firmware-Datei wählen“ aus. Der Rest bleibt gleich.

> **Tipp:** Was du in der vorherigen Firmware gespeichert hast, kann beim Wechsel verloren gehen.

### Vor einem Update: sichern

Läuft auf deinem FM-1 schon WASP CHOPPER, speichert die
[Webseite](https://polo317-wav.github.io/wasp-chopper/emulator/#sichern) unter **„Erst sichern, dann updaten“** alles in
eine Datei: Einstellungen, Kicks, Patterns, Songs und deine Samples. Nicht dabei ist die Kalibrierung der Tasten, die
gehört zum Gerät.

- **Sichern:** Track stoppen, **„Jetzt sichern“** drücken. Auf dem FM-1 ändert sich nichts.
- **Zurückspielen:** Datei wählen, **„Zurückspielen“** drücken und am FM-1 mit **SEL** bestätigen (**HOME** bricht ab).
  Das FM-1 startet dabei neu.

Diese Funktion ist neu und noch in der Testphase.

## Erster Start: so geht's

1. Nach der Animation bist du sofort auf der Seite PERFORM, im Modus **BEGINNER** mit dem Wichtigsten.
2. **PLAY** drücken: Der Break läuft.
3. Die **weißen Tasten** spielen die 16 Slices des Breaks.
4. **ALGORITHM** drehen: ein anderer Break.
5. **HOME** mehrmals drücken, bis **VOICE** leuchtet: Dort sind deine Vocals. Die weißen Tasten spielen ihre Slices.

**Alle Seiten und Einstellungen** gibt es im Modus **EXPERT**: **GLO** drücken, zu **SETUP** gehen, **K3 MODE** nach rechts drehen.

## Zurück zur Original-Firmware

Im selben Flasher, im unteren Teil: **„Back to the stock firmware“**. Alternativ geht es mit M-VAVEs eigenem
Programm **M-UPGRADE** ([m-vave.com/download](https://www.m-vave.com/download)).

## Hilfe bei Problemen

<details>
<summary><b>Der Flasher findet mein FM-1 nicht</b></summary>

- Nimm **Chrome oder Edge**, nicht Safari oder Firefox.
- Hast du den **MIDI-Zugriff erlaubt**? Wenn nicht: Links in der Adresszeile auf das Schloss klicken, MIDI erlauben,
  die Seite neu laden.
- Probier ein **anderes USB-Kabel**. Viele Kabel laden nur und übertragen keine Daten.
- Schließ das FM-1 **direkt** an, nicht über einen USB-Hub oder eine Docking-Station.
- Schließ andere Programme, die MIDI benutzen (DAW, M-UPGRADE), und lade die Seite neu.
</details>

<details>
<summary><b>Das Update wurde abgebrochen (Kabel gezogen, Computer eingeschlafen)</b></summary>

Kein Grund zur Panik. Startet das FM-1 zweimal nicht, kommt es in einen **Sicherheitsmodus**, den der Flasher
wieder findet. Einfach erneut anschließen und noch einmal installieren, oder die Original-Firmware zurückspielen.
</details>

<details>
<summary><b>Das FM-1 bleibt dunkel oder startet nicht</b></summary>

FM-1 ausschalten, ein paar Sekunden warten, wieder einschalten. Hilft das nicht: anschließen und im Flasher die
Original-Firmware zurückspielen. Auf dem Mac gibt es außerdem eine Anleitung, um ein FM-1 zu retten, das nicht mehr
startet (im Flasher verlinkt).
</details>

<details>
<summary><b>Kein Ton</b></summary>

Den **MASTER**-Knopf aufdrehen und **PLAY** drücken. Kopfhörer stecken? Dann kommt der Ton nur dort heraus.
</details>

<details>
<summary><b>Ich habe noch eine Frage oder einen Fehler gefunden</b></summary>

Am einfachsten über [„Fehler gefunden?“](https://polo317-wav.github.io/wasp-chopper/emulator/#melden) auf der Webseite, oder schreib direkt ein [Issue](https://github.com/polo317-wav/wasp-chopper/issues): was du gemacht hast, was
passiert ist und welche Version auf dem Startbild steht.
</details>

## Die Bedienung in Kürze

| Bedienelement | Was es macht |
|---|---|
| **PLAY** | Start und Stopp |
| **Weiße Tasten** | Die 16 Slices des Breaks (auf VOICE: die Slices deiner Vocals) |
| **Schwarze Tasten** | Live-Effekte wie Rolls, Kill, Filter (ab Werk belegt; auf VOICE auf der Stimme) |
| **ALGORITHM** | Den Break wechseln (auf VOICE: die Stimme, auf VOICE FX: den Filter) |
| **SELECT** | Das Tempo |
| **KNOB 1–4** | Die vier Werte der Seite, die unten auf dem Display stehen |
| **HOME** | Die Live-Seiten: PERFORM, VOICE, VOICE FX, KICKS … |
| **EDIT** | Kick und Drums bearbeiten |
| **FX** | Die Effektkette (hier sind HOT DRIVE und LOUD DIST) |
| **SEQ** | Der Sequencer |
| **SAVE** | Alles speichern |
| **GLO** | Einstellungen: Modus, Aussehen, MIDI, Reset |

**Auf der VOICE-Seite:** K1 GATE (Slices kürzen), K2 PITCH (−12 bis +12 Halbtöne), K3 MODE (CHOP, KEYS, FREE),
K4 LEVEL. Mit PLAY läuft die Stimme im Takt mit. Eine gehaltene Taste wiederholt ihren Slice. Die schwarzen Tasten
spielen hier ihre Effekte auf der Stimme statt auf dem Break: Rolls (R8, R16, R32), REV, FRZ, HLF, VNL (Bandstopp und Scratch),
GAT, RND, FLT und DUB. Der Break läuft dabei unverändert weiter.

**Slices schneiden:** im Stopp eine weiße Taste halten, K1 START, K2 END, K3 FINE, K4 BACK.

**Chops aufnehmen:** auf VOICE REC, dann PLAY, und spielen. SEL halten + REC löscht die Stimme aus dem Pattern.

**Auf der Seite VOICE FX:** K1 SLICER, K2 DELAY, K3 FILTER, K4 CRUSH. ALGORITHM wählt den Filter: SWEEP, LOW CUT, BODY,
CLEAR, DE-ESS, PHONE, MEGA oder VOWEL.

Alles Weitere steht in der ausführlichen [Anleitung](firmware/ANLEITUNG.md). Alle übrigen
Seiten, Regler und Tastenkürzel erklärt das [Handbuch](firmware/HANDBUCH.md) (auch [auf Englisch](firmware/MANUAL.md)).

### Eigene Vocals aufs FM-1

Auf der [Webseite](https://polo317-wav.github.io/wasp-chopper/emulator/) unter **VOICE CHOP**:
Sample hineinziehen. Die Seite erkennt das Tempo und schneidet an den Silben. Unter **Effekte** peppst du es auf, zum
Beispiel mit Hardcore, Dämon, Megafon, Roboter oder Stotter. Dann **„Aufs FM-1 senden (USB)“** drücken.

Unter **Deine Vocals** kannst du jedes Sample ersetzen oder löschen, auch die mitgelieferten. Oben rechts wählst du
zwischen Emulator und FM-1. Die mitgelieferten holst du jederzeit zurück.

## Was ist anders als bei LOAF BREAKER?

| | LOAF BREAKER | WASP CHOPPER |
|---|---|---|
| Eigene Vocals im Takt (VOICE) | – | 16 Slices, Time-Stretch, Tonhöhe bleibt |
| Stimme im Pattern | – | Chops mit REC aufnehmen, eigene Stimme pro Pattern |
| Slices am Gerät schneiden | – | Taste halten, K1 bis K4 |
| Effekte auf der Stimme | – | Die schwarzen Tasten wirken auf VOICE auf die Stimme |
| VOICE FX | – | Eigener Tab: Slicer, Delay, acht Filter, Crush |
| Mitgelieferte Vocals | – | REGGAE, AUTOTUNE, DANCING |
| HOT DRIVE / LOUD DIST | – | ja |
| Look | Rot | Gelb auf Schwarz (WASP) |
| Startbild | LOAF LORD | WASP CHOPPER Graffiti |
| Tutorial | 18 Schritte | entfernt, um Platz für neue Funktionen zu schaffen |
| Kicks, Breaks, Drums, Sequencer, Songs | ja | alles übernommen |
| Fernsteuerung „Studio“ | ja | – (aus Platzgründen auf dem Gerät entfernt) |

## Aufbau des Repos

```
wasp-chopper/
├── README.md          diese Seite (README.en.md: Englisch)
├── fmhub.json         die Karte für The Firmware Hub
├── firmware.json      die Beschreibung der Firmware (für Hubs und Apps)
├── index.html         leitet zur Webseite weiter
├── words/             Texte für die Sprachausgabe
├── emulator/          die Webseite: Emulator, Voice Chop, FX-Rack, Flasher
│   ├── index.html
│   ├── fw/            der Emulator (WebAssembly) und eine Kopie der Firmware
│   ├── media/         Bilder und das Graffiti
│   ├── voices/        die mitgelieferten Vocals
│   └── src/           die Werkzeuge, mit denen die Seite gebaut wird
├── firmware/          alles zum Bauen der Firmware
│   ├── app/           der Code (VOICE: app/dsp/vox.c)
│   ├── base/          fm1-base und felucca-bsp (die Plattform)
│   ├── breaks/        die Breaks
│   ├── tools/, tests/, scripts/
│   ├── ANLEITUNG.md   die ausführliche Anleitung (GUIDE.md: Englisch)
│   ├── HANDBUCH.md    das Handbuch (MANUAL.md: Englisch)
│   └── NOTICE.md      die Herkunft des Codes
└── .github/workflows/
    └── firmware.yml   baut bei jeder Änderung in firmware/ automatisch die Firmware
```

Bei jeder Änderung im Ordner `firmware/` baut GitHub die Firmware neu und stellt sie als Release
**WASP CHOPPER** bereit:

| Datei | Wofür |
|---|---|
| `wasp-chopper.fwsc` | Die Firmware fürs FM-1 |
| `wasp-chopper.wasm` | Der Emulator im Browser |
| `wasp-chopper.rfm1` | Dieselbe Firmware für Host-Apps und Hubs (z. B. RemoteFM1) |

## Selbst bauen

Linux oder macOS (mit Docker/OrbStack), im Ordner `firmware/`:

```sh
scripts/bootstrap.sh     # einmal: fm1-base, JieLi-Toolchain, Python-Pakete
./build.sh               # die Firmware: app/build/wasp-chopper.fwsc
./build.sh --web         # der Emulator: app/build/emu/
./build.sh --host        # der Simulator für den Computer
./build.sh test          # die Engine-Tests
```

Die Webseite baut `emulator/src/build_page.py`.

## Auch von DJ Poloch 23

[**Wasptribe**](https://github.com/polo317-wav/wasp-Tribe-): Firmware für die Korg Electribe 2 Sampler, aktuell
Version 0.3.1.2 (Testversion), stabil ist 0.3.0.9.

## Lizenz und Dank

MPL-2.0, siehe [LICENSE](LICENSE). WASP CHOPPER ist von **DJ Poloch 23** und baut auf der Arbeit anderer auf:

- [LOAF BREAKER](https://github.com/FLEXOR-R/loaf-breaker) von FLEXOR
- [CHOPPAH](https://github.com/profikid/fm1-break-choppah) von Laurens Profittlich (profikid)
- [fm1-base](https://github.com/charlesvestal/fm1-base) von Charles Vestal, mit dem Web-Installer und dem Emulator
- [felucca-bsp](https://github.com/hugelton/felucca-bsp) und Felucca von Leo Kuroshita (Hügelton Instruments)

Die Breaks: Cyberworm's Amens sind lizenzfrei, die Rechte an den Funk-Klassikern liegen bei ihren Urhebern (siehe
[firmware/breaks](firmware/breaks)). Die Installation geschieht auf eigene Gefahr; die Original-Firmware lässt sich
jederzeit zurückspielen. Nicht verbunden mit M-VAVE.

Beim Programmieren wurde Claude, eine KI von Anthropic, als Werkzeug benutzt.

Die Webseite nutzt [three.js](https://threejs.org) (MIT), [GSAP](https://gsap.com) (Standard-Lizenz von GreenSock),
[Lenis](https://github.com/darkroomengineering/lenis) (MIT), die Schriften Jersey 10, Dela Gothic One und Hanken Grotesk (SIL OFL 1.1) und die Sprite-Stacking-Technik
aus [danielwh2/sprite-stacking](https://github.com/danielwh2/sprite-stacking) (MIT).
Das orange Laufband ist eine Anpassung von ScrollVelocity aus [React Bits](https://reactbits.dev) (MIT + Commons Clause).
Die Gestaltung folgt [Unslop](https://github.com/heydamir/unslop) von Damir Sokolovsky (CC BY 4.0).
