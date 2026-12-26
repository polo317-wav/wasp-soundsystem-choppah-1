<p align="center"><img src="emulator/media/wasp_chopper_graffiti.gif" alt="The WASP CHOPPER graffiti by DJ Poloch 23" width="520"></p>

<h1 align="center">WASP CHOPPER</h1>
<p align="center"><b>Firmware for the M-VAVE FM-1 by DJ Poloch 23 · Beta release 0.9.4.0</b><br>
Hardcore kicks, chopped breaks and your own vocals on the beat.<br>
<b>Bang Corrupt Music. Make Firmware Not War.</b><br>
Based on <a href="https://github.com/FLEXOR-R/loaf-breaker">LOAF BREAKER</a> by FLEXOR.</p>

<p align="center">
<a href="https://polo317-wav.github.io/wasp-chopper/emulator/"><b>Try it in the browser</b></a> ·
<a href="https://polo317-wav.github.io/wasp-chopper/emulator/#video"><b>Watch the video</b></a> ·
<a href="https://polo317-wav.github.io/wasp-chopper/emulator/#wasp-flash"><b>Install on the FM-1</b></a> ·
<a href="https://github.com/polo317-wav/wasp-chopper/releases/latest/download/wasp-chopper.fwsc"><b>Download the firmware</b></a> ·
<a href="firmware/GUIDE.md">Guide</a> ·
<a href="README.md">Deutsch</a>
</p>

<p align="center">
<img src="emulator/media/shot_logo.png" width="200" alt="Start screen">
<img src="emulator/media/shot_perform.png" width="200" alt="PERFORM: the break in 16 slices">
<img src="emulator/media/shot_voice.png" width="200" alt="VOICE: your own vocals in 16 slices">
<img src="emulator/media/shot_voicefx.png" width="200" alt="VOICE FX: slicer, delay, eight filters, crush">
<img src="emulator/media/shot_hot.png" width="200" alt="HOT DRIVE in the FX chain">
</p>

---

## Contents

- [Update News](#update-news)
- [What is it?](#what-is-it)
- [Changing firmware for the first time?](#changing-firmware-for-the-first-time)
- [First start](#first-start)
- [Back to the original firmware](#back-to-the-original-firmware)
- [Help with problems](#help-with-problems)
- [The controls in short](#the-controls-in-short)
- [What is different from LOAF BREAKER?](#what-is-different-from-loaf-breaker)
- [What is in the repo](#what-is-in-the-repo)
- [Build it yourself](#build-it-yourself)
- [Also by DJ Poloch 23](#also-by-dj-poloch-23)
- [Licence and thanks](#licence-and-thanks)

## Update News

WASP CHOPPER is in **beta**. The flasher's button "Load the WASP firmware (latest)" always fetches the current version.

### 0.9.4.0 Beta (26 December 2026)

- **SCRATCH:** hold VNL and turn K1 all the way right, and the slice playing is scratched in time. K3 picks the move (BABY, CHIRP, TRANS, CUT), K4 the speed. With HAND you turn the record yourself, with ALGORITHM. Let go, and the break is back on the beat.
- **STRETCH:** hold HLF and turn K1 further left: 1/8, 1/16 or 1/32. The sound all but stands still, its pitch stays.
- **Both on the voice too:** on VOICE, VNL and HLF do the same to your vocals.
- **KEEP PITCH:** the break keeps its pitch at any tempo. Switch it on at SOUNDS › BREAK with K1 PITCH; from the factory all stays as it was.

### 0.9.3.0 Beta (25 December 2026)

- **Cut slices on the device:** stopped, on VOICE, hold a white key and turn K1 START or K2 END. You hear the slice at once, and the FM-1 saves the cut by itself.
- **KICKS and KICK KEYS are finished:** they are no longer a test.
- **Repairs (taken over from LOAF BREAKER):** chains start in time again after a stop, drops in chains land on their place, KICK TONE resets the PRE EQ too, and a built-in kick always sounds like itself, even after a copied one.
- **The manual is now in German too,** the README and the guide in English.

### 0.9.2.0 Beta (25 December 2026)

- **Record chops into the pattern:** on VOICE press REC, then PLAY, and play the white keys. The pattern keeps your chops over 2 bars.
- **Each pattern with its own voice:** when the pattern changes, the voice changes with it. Copy, undo and SAVE work as usual.
- **Clear it again:** hold SEL and press REC to take the voice out of the pattern.
- **Fixed:** shifting the whole break by a step in SEQ no longer scrambles the kick and drums.

### 0.9.1.1 Beta (23 December 2026)

- **REV runs lighter:** backwards, the voice needs only a fraction of the computing time. This should prevent dropouts with long samples. The sound is the same.

### 0.9.1.0 Beta (23 December 2026)

- **Safer:** the VOICE page works out its waveform in a different way. One possible cause of crashes is gone.
- **More room in memory:** every voice has exactly 16 slices, as many as there are white keys. Your samples sound as before.

### 0.9.0.9 Beta (23 December 2026)

The first big release: everything added since the start, in one version.

**Your vocals**

- **Your own samples on the beat:** up to 8 voices, each in 16 slices on the white keys. The FM-1 stretches them live to your tempo, the pitch stays the same.
- **Included:** REGGAE, AUTOTUNE and DANCING.
- **Effects on the voice:** on VOICE the black keys play rolls, reverse, freeze, half speed, tape stop, gate, random, filter and dub on the voice. The break plays on.
- **Loud enough:** all voices are brought to a similar loudness. K4 LEVEL adjusts it.
- **Coloured waveform:** quiet parts orange, loud ones almost white, as on an XDJ.

**VOICE FX**

- **A tab of its own** next to VOICE: SLICER, DELAY, FILTER and CRUSH for the voice alone.
- **Eight filters:** SWEEP, LOW CUT, BODY, CLEAR, DE-ESS, PHONE, MEGA and VOWEL. ALGORITHM picks one, K3 sets how strong it is.

**Sound**

- **HOT DRIVE:** warm, lopsided distortion with a push in the mids.
- **LOUD DIST:** a hard wall with lots of gain and a bright bite.

**The WASP look**

- **Yellow on black,** with the WASP CHOPPER graffiti by DJ Poloch 23 at power-on and during an update.
- **It rains wasps:** the screen effect WASPS under SYSTEM › SCREEN FX.

**Ready to play at once**

- **No questions asked:** switch on, press PLAY, go. All pages are in EXPERT mode, under GLO › SETUP.
- **Every tap counts:** even very short taps on the white keys register.

**What does beta mean?** The features are in place, small faults may still turn up. If you find one, report it on [GitHub](https://github.com/polo317-wav/wasp-chopper/issues).

## What is it?

The FM-1 by M-VAVE can load community firmware instead of its own. **WASP CHOPPER** turns it into a machine for hardcore, gabber and breakcore:

- **Chop breaks:** amen and funk breaks in 16 slices, played live on the white keys.
- **Hardcore kicks:** twenty kick memories with distortion, scream and the KICK LAB.
- **Your own vocals on the beat:** the **VOICE** page cuts your samples into 16 slices and stretches them live to the
  track's tempo, the pitch stays the same. REGGAE (188 BPM), AUTOTUNE and DANCING (160 BPM) are included.
- **VOICE FX:** a tab of its own with slicer, delay, eight filters and crush, for the voice alone.
- **HOT DRIVE and LOUD DIST** in the effects chain.
- **The WASP look:** yellow on black, with the WASP CHOPPER graffiti at power-on.

Don't want to install anything? This very firmware runs in the browser on the
[website](https://polo317-wav.github.io/wasp-chopper/emulator/), no FM-1 needed.

## Changing firmware for the first time?

Don't worry: the flasher can put M-VAVE's original firmware back at any time ([see below](#back-to-the-original-firmware)).

### What you need

- A **computer** (Windows, Mac, Linux or Chromebook). Phones and tablets don't work.
- **Google Chrome** or **Microsoft Edge**. Safari and Firefox can't talk to the FM-1.
- A **USB cable that carries data**, not a charging cable. The one that came with the FM-1 is best.
- Your **FM-1**, switched on.

### Step by step

1. **Open the website:** [polo317-wav.github.io/wasp-chopper/emulator](https://polo317-wav.github.io/wasp-chopper/emulator/#wasp-flash)
   in Chrome or Edge. The **FLASHER** is at the very bottom.
2. **Connect the FM-1:** by USB straight to the computer, without a hub, and switch it on.
3. **Load the firmware:** press the yellow button **"Load the WASP firmware (latest)"**. It fetches the current version.
4. **Press Install:** the browser asks once for access to **MIDI devices**. You have to **allow** it.
5. **Wait:** the FM-1 shows **UPDATING** and a bar. It takes about a minute.
   **Don't pull the cable meanwhile**, and don't let the computer go to sleep.
6. **Done:** the FM-1 restarts and shows the WASP CHOPPER graffiti. Go on with the [first start](#first-start).

> **Prefer a file?** Download [wasp-chopper.fwsc](https://github.com/polo317-wav/wasp-chopper/releases/latest/download/wasp-chopper.fwsc)
> and pick it in the flasher as your own firmware file. The rest is the same.

> **Note:** what you saved in the previous firmware can be lost when you change over.

### Before an update: back up

If your FM-1 already runs WASP CHOPPER, the
[website](https://polo317-wav.github.io/wasp-chopper/emulator/#sichern) saves everything into one file: settings, kicks,
patterns, songs and your samples. The keys' calibration is not included, it belongs to the device.

- **Back up:** stop the track and press the backup button. Nothing changes on the FM-1.
- **Restore:** pick the file, press restore and confirm on the FM-1 with **SEL** (**HOME** cancels). The FM-1 restarts.

This function is new and still being tested.

## First start

1. After the animation you are on the PERFORM page at once, in **BEGINNER** mode with the essentials.
2. Press **PLAY**: the break runs.
3. The **white keys** play the break's 16 slices.
4. Turn **ALGORITHM**: another break.
5. Press **HOME** until **VOICE** lights up: your vocals are there. The white keys play their slices.

**All pages and settings** are in **EXPERT** mode: press **GLO**, go to **SETUP** and turn **K3 MODE** to the right.

## Back to the original firmware

In the same flasher, in its lower part: **"Back to the stock firmware"**. M-VAVE's own program **M-UPGRADE**
([m-vave.com/download](https://www.m-vave.com/download)) does it too.

## Help with problems

<details>
<summary><b>The flasher doesn't find my FM-1</b></summary>

- Use **Chrome or Edge**, not Safari or Firefox.
- Did you **allow MIDI access**? If not: click the lock at the left of the address bar, allow MIDI, reload the page.
- Try **another USB cable**. Many cables only charge and carry no data.
- Connect the FM-1 **directly**, not through a USB hub or a docking station.
- Close other programs that use MIDI (a DAW, M-UPGRADE) and reload the page.
</details>

<details>
<summary><b>The update was interrupted (cable pulled, computer asleep)</b></summary>

No need to panic. If the FM-1 fails to start twice, it goes into a **safe mode** that the flasher finds again. Connect it
again and install once more, or put the original firmware back.
</details>

<details>
<summary><b>The FM-1 stays dark or doesn't start</b></summary>

Switch the FM-1 off, wait a few seconds, switch it on again. If that doesn't help: connect it and put the original
firmware back with the flasher. For the Mac there is also a guide to rescue an FM-1 that no longer starts (linked in the
flasher).
</details>

<details>
<summary><b>No sound</b></summary>

Turn the **MASTER** knob up and press **PLAY**. Headphones plugged in? Then the sound comes out only there.
</details>

<details>
<summary><b>I have a question or found a fault</b></summary>

The easiest way is ["Found a fault?"](https://polo317-wav.github.io/wasp-chopper/emulator/#melden) on the website, or
write an [issue](https://github.com/polo317-wav/wasp-chopper/issues): what you did, what happened, and the version on the
start screen.
</details>

## The controls in short

| Control | What it does |
|---|---|
| **PLAY** | Start and stop |
| **White keys** | The break's 16 slices (on VOICE: your vocals' slices) |
| **Black keys** | Live effects such as rolls, kill, filter (on VOICE: on the voice) |
| **ALGORITHM** | Change the break (on VOICE: the voice, on VOICE FX: the filter) |
| **SELECT** | The tempo |
| **KNOB 1–4** | The page's four values, shown at the bottom of the screen |
| **HOME** | The live pages: PERFORM, VOICE, VOICE FX, KICKS … |
| **EDIT** | Edit the kick and the drums |
| **FX** | The effects chain (HOT DRIVE and LOUD DIST are here) |
| **SEQ** | The sequencer |
| **SAVE** | Save everything |
| **GLO** | Settings: mode, look, MIDI, reset |

**On the VOICE page:** K1 GATE (shorten slices), K2 PITCH (−12 to +12 semitones), K3 MODE (CHOP, KEYS, FREE), K4 LEVEL.
With PLAY the voice runs on the beat. A key held repeats its slice. The black keys play their effects on the voice here
instead of the break: rolls (R8, R16, R32), REV, FRZ, HLF, VNL (tape stop and scratch), GAT, RND, FLT and DUB. The break plays on
unchanged.

**Cut slices:** stopped, hold a white key: K1 START, K2 END, K3 FINE, K4 BACK.

**Record chops:** on VOICE press REC, then PLAY, and play. Hold SEL + REC to take the voice out of the pattern.

**On the VOICE FX page:** K1 SLICER, K2 DELAY, K3 FILTER, K4 CRUSH. ALGORITHM picks the filter: SWEEP, LOW CUT, BODY,
CLEAR, DE-ESS, PHONE, MEGA or VOWEL.

The [guide](firmware/GUIDE.md) has the details. All other pages, knobs and shortcuts are in the
[manual](firmware/MANUAL.md).

### Your own vocals on the FM-1

On the [website](https://polo317-wav.github.io/wasp-chopper/emulator/) under **VOICE CHOP**: drag a sample in. The page
detects the tempo and cuts at the syllables. **Effects** spice it up, for example with hardcore, demon, megaphone, robot
or stutter. Then send it to the FM-1 by USB.

Under **Your vocals** you can replace or delete any sample, the included ones too. At the top right you choose between the
emulator and the FM-1. You can bring the included ones back at any time.

## What is different from LOAF BREAKER?

| | LOAF BREAKER | WASP CHOPPER |
|---|---|---|
| Your own vocals on the beat (VOICE) | – | 16 slices, time stretch, pitch stays |
| Voice in the pattern | – | Record chops with REC, a voice per pattern |
| Cut slices on the device | – | Hold a key, K1 to K4 |
| Effects on the voice | – | The black keys act on the voice on VOICE |
| VOICE FX | – | A tab of its own: slicer, delay, eight filters, crush |
| Included vocals | – | REGGAE, AUTOTUNE, DANCING |
| HOT DRIVE / LOUD DIST | – | yes |
| Look | Red | Yellow on black (WASP) |
| Start screen | LOAF LORD | WASP CHOPPER graffiti |
| Tutorial | 18 steps | removed to make room for new features |
| Kicks, breaks, drums, sequencer, songs | yes | all taken over |
| "Studio" remote control | yes | – (removed on the device for lack of room) |

## What is in the repo

| Path | What it is |
|---|---|
| `emulator/` | The website: emulator, Voice Chop, FX rack, flasher |
| `firmware/app/` | The firmware's code (the voice: `app/dsp/vox.c`) |
| `firmware/base/` | fm1-base and felucca-bsp, the platform |
| `firmware/breaks/` | The breaks |
| `firmware/tests/` | The engine tests and the simulator's scenarios |
| `firmware/GUIDE.md`, `MANUAL.md`, `NOTICE.md` | The guide, the manual, where the code comes from |
| `.github/workflows/firmware.yml` | Builds the firmware at every change in `firmware/` |

At every change in `firmware/`, GitHub builds the firmware and puts it out as the release **WASP CHOPPER**:

| File | For |
|---|---|
| `wasp-chopper.fwsc` | The firmware for the FM-1 |
| `wasp-chopper.wasm` | The emulator in the browser |
| `wasp-chopper.rfm1` | The same firmware for host apps and hubs (such as RemoteFM1) |

## Build it yourself

Linux or macOS (with Docker/OrbStack), in the folder `firmware/`:

```sh
scripts/bootstrap.sh     # once: fm1-base, the JieLi toolchain, Python packages
./build.sh               # the firmware: app/build/wasp-chopper.fwsc
./build.sh --web         # the emulator: app/build/emu/
./build.sh --host        # the simulator for the computer
./build.sh test          # the engine tests
```

`emulator/src/build_page.py` builds the website.

## Also by DJ Poloch 23

[**Wasptribe**](https://github.com/polo317-wav/wasp-Tribe-): firmware for the Korg Electribe 2 Sampler, currently version
0.3.1.2 (a test version), the stable one is 0.3.0.9.

## Licence and thanks

MPL-2.0, see [LICENSE](LICENSE). WASP CHOPPER is by **DJ Poloch 23** and builds on the work of others:

- [LOAF BREAKER](https://github.com/FLEXOR-R/loaf-breaker) by FLEXOR
- [CHOPPAH](https://github.com/profikid/fm1-break-choppah) by Laurens Profittlich (profikid)
- [fm1-base](https://github.com/charlesvestal/fm1-base) by Charles Vestal, with the web installer and the emulator
- [felucca-bsp](https://github.com/hugelton/felucca-bsp) and Felucca by Leo Kuroshita (Hügelton Instruments)

The breaks: Cyberworm's Amens are licence-free, the rights to the funk classics lie with their authors (see
[firmware/breaks](firmware/breaks)). You install at your own risk; the original firmware can be put back at any time. Not
affiliated with M-VAVE.

Claude, an AI by Anthropic, was used as a tool in programming.

The website uses [three.js](https://threejs.org) (MIT), [GSAP](https://gsap.com) (GreenSock's standard licence),
[Lenis](https://github.com/darkroomengineering/lenis) (MIT), the fonts Jersey 10, Dela Gothic One and Hanken Grotesk (SIL OFL 1.1) and the sprite stacking technique from
[danielwh2/sprite-stacking](https://github.com/danielwh2/sprite-stacking) (MIT).
The orange ticker is an adaptation of ScrollVelocity from [React Bits](https://reactbits.dev) (MIT + Commons Clause).
The design follows [Unslop](https://github.com/heydamir/unslop) by Damir Sokolovsky (CC BY 4.0).
