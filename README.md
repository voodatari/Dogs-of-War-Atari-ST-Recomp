# Dogs of War – Windows/Linux/macOS port at 60 fps

<a href="https://recomplauncher.com/game/dogs-of-war-atari-st-recomp"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>

<p align="center">
  <a href="https://www.youtube.com/watch?v=bngajk3MZKU"><img src="docs/screenshot.jpg" alt="Dogs of War running with the port / Dogs of War funcionando con el port" width="480"></a><br>
  <a href="https://www.youtube.com/watch?v=bngajk3MZKU">Gameplay video / Vídeo de gameplay</a>
</p>

> **Repository layout** — `source/`: the complete C source (the game translated to C in `source/generated/`, the machine in `source/runtime/`, and the platform backends in `source/host/` and `source/port/`; see `source/README.md` for Windows and Linux builds).
> `build/`: the ready-to-run files: `dowport.exe` (Windows) or `dowport` (Linux), `original/` (empty: you put your own game files there), `data/` (languages and support files), `shaders/`, `music/` and `default.json`.

*Versión en español a continuación / Spanish version below: [Dogs of War – Port para Windows/Linux a 60 fps](#dogs-of-war--port-para-windowslinux-a-60-fps).*

A native Windows and Linux port of **Dogs of War** (Atari ST, Elite 1989, Pera Putnik's HAGA version). The game's own 68000 program, translated to C, runs inside a small
Atari STE machine and is drawn at your monitor's refresh rate: the game logic runs at 25 Hz and the port **interpolates between its frames**, so movement is smooth at 60 Hz
(or 144 Hz…) with very low input latency. It is a single self-contained C program.

**What it is not.** It is not an emulator of the Atari ST: no 68000 instruction is interpreted, and no Atari ROM or TOS is needed.

**Downloads:** [Windows x64 ZIP](https://github.com/voodatari/Dogs-of-War-Atari-ST-Recomp/releases/download/v1.4.1/Dogs-of-War-Atari-ST-Recomp-for-Windows-x64.zip) · [Linux x64 AppImage](https://github.com/voodatari/Dogs-of-War-Atari-ST-Recomp/releases/download/v1.4.1/Dogs-of-War-Atari-ST-Recomp-for-Linux-x64.appimage) · [Linux x64 .tar.xz](https://github.com/voodatari/Dogs-of-War-Atari-ST-Recomp/releases/download/v1.4.1/Dogs-of-War-Atari-ST-Recomp-for-Linux-x64.tar.xz) · [macOS Apple Silicon ZIP](https://github.com/voodatari/Dogs-of-War-Atari-ST-Recomp/releases/download/v1.4.1/Dogs-of-War-Atari-ST-Recomp-for-macOS-arm64.zip) (not tested on a real Mac yet, see [macOS](#macos-apple-silicon-not-tested-on-a-real-mac-yet)). Or let [RecompLauncher](https://recomplauncher.com/game/dogs-of-war-atari-st-recomp) set it up for you (see [With RecompLauncher](#with-recomplauncher)).

**What it adds to the original**
- Frame interpolation to the refresh rate of your monitor, sub-pixel sprites, and low-latency input and audio.
- Modern video: OpenGL, aspect modes, scaling filters, CRT effects and external shaders.
- Sound: chip synthesis, a choice of music (the Atari ST's own, the Amiga's from your own Amiga disk, or MP3 music packs with loop points), multichannel effects with stereo panning and volumes per type.
- Replaceable graphics (graphics packs), three save slots and a "back to the mission map" command, redefinable controls with gamepad support, and menus in English and Spanish.
- Corrections of enemy micro-stutters and of explosion glitches that only appear at high frame rates (all can be switched off).

**What stays the same.** The game itself: missions, enemies, weapons, scoring and the timing of the game logic are those of the original.

## Contents
1. [Features](#features) · 2. [Quick start](#quick-start) · 3. [Controls](#controls) · 4. [Options menu](#options-menu) · 5. [Video](#video) · 6. [Sound and music](#sound-and-music)
7. [Motion and latency](#motion-and-latency) · 8. [Graphics packs](#graphics-packs) · 9. [Game fixes](#game-fixes) · 10. [Saving](#saving) · 11. [Files and folders](#files-and-folders)
12. [Configuration reference](#configuration-reference) · 13. [Troubleshooting](#troubleshooting) · 14. [How it works](#how-it-works) · 15. [Building](#building-from-source) · 16. [Changelog](CHANGELOG.md)

## Features
- **60 fps and beyond**: frame interpolation of the 25 Hz game, optional sub-pixel sprite smoothing, and an optional game-speed mode that matches the refresh rate exactly.
- **Low latency**: fast input polling (1000 Hz), low-latency audio output, tunable emulation margin.
- **Video**: OpenGL output with four aspect modes, three scaling filters, built-in CRT effects (scanlines, phosphor mask, curvature, vignette, glow) and external RetroArch `.glsl` shaders.
- **Sound**: YM2149 chip synthesis, a multichannel mixer for the sampled effects, stereo panning of effects by on-screen position, per-type volumes, and a choice of music: the Atari ST's own, the Amiga version's (from your own disk) or replacement **MP3 music packs**.
- **Graphics packs**: every sprite, tile and fixed screen of the game is dumped to editable PNG sheets; a pack of full-colour replacements is drawn instead, with the original animation and interpolation.
- **Controls**: keyboard and XInput gamepads (two players), fully redefinable, plus pad shortcuts for rocket launcher, grenade and hold position, and an optional **twin-stick** mode (left stick moves, right stick aims and fires).
- **Saving**: the original game has no saves; the port adds three slots and a "back to the mission map" command.
- **Fixes** for stutters and glitches that appear only at high frame rates (all can be switched off).

## Quick start
1. For Windows and a standalone Linux build, put one of these data files directly in the existing `original\` / `original/` folder next to the executable. The Linux AppImage can read either `DOW` (Pera Putnik's HDD conversion, CRC32 `6703B50F`) or `Dogs of War (1989)(Elite)[cr Replicants][t].st` (CRC32 `F6E84D7A`) from `$XDG_DATA_HOME/dogs-of-war/original/`, normally `~/.local/share/dogs-of-war/original/`; set `DOW_ORIGINAL_DIR` to use another folder.
   - **Hard-disk data:** name it `DOW` (no extension); reference CRC32: `6703B50F`. The file is in the `FILES` folder of the Pera Putnik hard-disk version.
   - **Replicants disk image:** `Dogs of War (1989)(Elite)[cr Replicants][t].st`; CRC32: `F6E84D7A` (829,440 bytes). Put it in the `original` folder. The port detects the image by CRC32, so another `.st` filename with that same CRC also works.

   If both files are present, `original/DOW` takes priority. The Replicants image is read directly.
2. Run `dowport.exe` (Windows) or `./dowport` (Linux). While it loads, a **startup screen** lists the files that were found and are going to be used, with a progress bar; it goes on by itself two seconds after loading ends, or at once with a fire button (the **Startup screen** option of the System tab turns it off). On the first start it prepares, in a few seconds, `assets/original/` (the graphics dump, see [Graphics packs](#graphics-packs)); the bar follows that work. If the game data is missing, the game's own window says so and tells you which file goes in which folder; put it there and start the program again.
3. Press **Esc** (or the pad's **Start**) for the options menu.

The Linux AppImages and `.tar.xz` packages include SDL2, so the system SDL2 package is not required at runtime.
SDL selects the available audio backend automatically: desktop Linux normally uses its PulseAudio-compatible
service (including PipeWire's compatibility layer), while systems without it can use another SDL backend such as
ALSA. Set `SDL_AUDIODRIVER` only to override SDL's selection.

### With RecompLauncher
[RecompLauncher](https://recomplauncher.com/game/dogs-of-war-atari-st-recomp) installs the port from the releases of this repository and keeps it up to date. On the game's page, pick first your Atari ST game (the `.st` image or the `DOW` file) and then, optionally, your Amiga version (`.adf` or `.lha`) for the Amiga music: the launcher checks them, shows the main options (full screen, language, graphics, music, CRT effect, picture shape) and starts the game with them, so nothing has to be copied to `original/`. The first start is always full screen, and the game uses the same default options as without the launcher; whatever you change on the launcher's page or in the game's menu is kept. Options, saves, `error.log` and the graphics dump are then kept in the game's data folder of the launcher (`recompdata`). The file that describes all this is `recomplauncher.json`, at the top of every release package. Without the launcher, nothing changes: the program reads `original/` as always.

### macOS (Apple Silicon, not tested on a real Mac yet)
The macOS version (Apple Silicon M1 or newer, macOS 11 or newer; Intel Macs are not supported) is built automatically on GitHub's Mac machines, which have no graphics card: it is only known to build, start and compile its shaders there. **It has not been tried on a real Mac yet; feedback is welcome** (an issue with `error.log`). The ZIP holds `DogsOfWar.app`, `README-macOS.txt` and `recomplauncher.json`. The app is not signed with an Apple developer account: open it the first time with right click > **Open** (the README explains how to remove the quarantine if macOS still refuses). Your game files go in `~/Library/Application Support/Dogs of War/original/`, and options, saves, `error.log` and the graphics dump are kept in `~/Library/Application Support/Dogs of War/`. The menus are used with the keyboard or a gamepad, as on Linux; the *Fast input polling* option has no effect on the Mac.

## Controls
Every key and pad button can be redefined (see below); these are the defaults.

| Action | Keyboard | Gamepad |
|---|---|---|
| Move | Cursor keys | Left stick or D-pad (fixed) |
| Aim and shoot (twin-stick) | – | Right stick, 8 directions: the soldier faces and shoots that way whatever direction he is moving; it also holds fire while pushed (see below) |
| Fire | Ctrl (left or right), Z | A, right trigger |
| Next weapon | A | RB |
| Previous weapon | – | LB (the game only cycles forward; the port jumps straight to the previous category) |
| Quick rocket launcher | – | B: fires the first rocket launcher you bought that still has ammo (RPG-7, L.A.W., M.A.W.), then returns to the weapon you held |
| Quick grenade | – | X: throws a hand grenade (if you bought any), then returns to the previous weapon |
| Hold position | – | Left trigger: the soldier stands still while the stick still turns him, so you can shoot in any direction |
| Menus / shop | 1, 2, Space, Enter… (passed to the game as Atari scancodes) | A also accepts in the shop; in "1 OR 2 PLAYER GAME?" it acts as key 1 (pad 1) or 2 (pad 2) |
| Options menu | **Esc** (inside it, Page Up / Page Down or Tab change tab) | **Start** (B also closes it; L1 / R1 change tab) |
| Leave the mission | – | Back (outside a mission it returns to the title screen) |
| Fullscreen | F11 | – |
| Emulation margin | Page Up / Page Down (`lat` in the window title) | – |
| Reload graphics pack | F9 | – |
| Quit | Alt+F4 | – |

The first pad is player 1 (added to the keyboard) and the second pad is player 2; pads are detected when plugged in.

**Twin-stick mode** (*Controls → Twin-stick: right stick aims*, on by default; off = the original single-stick control): the left stick moves the soldier and the right stick sets where he **faces and shoots**, in 8 directions (45° sectors, 40 % dead zone), whatever way the left stick is moving him: walk up while firing right, strafe while shooting diagonally… When the right stick is released he faces the way he walks again. While the right stick is pushed the original "fire without a direction = stand still" lock is released, so you can start moving without stopping the fire. *Right stick also fires* (on by default) holds the fire button for you while the right stick is pushed; turn it off to aim with the right stick and fire with the usual button. It only acts during a mission, and it uses pad 1 for player 1 and pad 2 for player 2. *Hold position* (left trigger) still works.

**Redefining**: the *Controls* tab of the options menu shows a picture of the gamepad and the option *Redefine keys and gamepad buttons…*, which opens a window with every action. Select an action and press the new key or pad button: **Esc** cancels, **Delete** leaves it
unassigned, and a key already used by another action is taken from it. *Restore default controls* resets everything.

**Typing**: on the screens that ask for text (the name in the high-score table) every letter A–Z (including **Z**, which is also the second fire key, and **V**), the digits, Backspace, Delete and the usual punctuation keys are passed to the game.

| Tab | Contents |
|---|---|
| **Game** | Back to the mission map · Save slot (1–3, with date) · Save game · Load game · Restart game (back to "1 OR 2 PLAYER GAME?", skipping the intro) · Invulnerability · Infinite money (both always off at start-up) |
| **Sound** | Sound on/off · Volume · Music (Amiga / packs) · Music (YM2149F) · Sampled FX · FX (YM2149F) · Multichannel FX · FX stereo panning · Music |
| **Video** | Fullscreen · Aspect ratio · Shader source · Scaling filter · Shader / CRT effect and its controls · Graphics pack |
| **Motion** | Frame interpolation · Sub-pixel smoothing · Game speed · and, under *Latency*: Fast input polling · Low-latency audio · Audio sync trim |
| **Controls** | Twin-stick: right stick aims · Right stick also fires · Redefine keys and gamepad buttons (opens a window, with *Restore default controls*) · picture of the gamepad (drawn by the program from the current controls) |
| **System** | Language · Startup screen · Restore default options (reloads `default.json`) · Credits · Continue · Quit |

### Languages
The texts of the menus (and the messages they show) are read from `data\languages\*.xml`; the program ships with **English** and **Spanish** and the language is chosen in **System → Language** (saved as `language`).
To add a language copy `english.xml`, give the new file a different name, change `name` (what the menu shows) and `code` in its `<language>` line and translate the text inside each `<string id="…">…</string>`; never change an `id`, and keep codes such as `%d` or `%s` (the program fills them in). The new language appears in the menu at the next start. A string missing from a file is shown in English.

## Video
- **Aspect ratio**: original 4:3, square pixels 16:10, stretch, or integer scale.
- **Scaling filter**: sharp, smooth, or sharp bilinear.
- **Shader / CRT effect**: none, scanlines, soft CRT, full CRT, or an external shader. Scanline, phosphor-mask, curvature, brightness, vignette and glow controls apply to the built-in ones (greyed out with an external shader).
- **How it is drawn**: each frame is composed at integer scale (960×600) and one OpenGL pass scales it and applies the effect; if OpenGL is not available a software output is used. Shaders see a 320×200 screen (`InputSize` and, for external shaders, `TextureSize`), so scanlines match the game's lines, while the texture keeps more resolution for sub-pixel movement.
- **Shader source**: what the shaders start from. *Scaled* is the behaviour above. *320x200 averaged* and *320x200 exact* always give the shaders the original 320×200 grid (averaged: each pixel is the mean of its block, so sub-pixel movement shows as blended colours; exact: one sample per block). Saved as `shader_source` (0, 1, 2).
- **Fades**: the darkening that the game does at the end of a mission (it subtracts 1 from every component of its 512-colour palette) is drawn as a smooth, lighter dimming with the original colours at full 8-bit precision.
- **External shaders**: copy **single-pass** `.glsl` files in RetroArch/libretro format (`#if defined(VERTEX) … #elif defined(FRAGMENT)`) into `shaders/`; they appear as "External: name".
  `MVPMatrix`, `Texture`, `InputSize` (320×200), `TextureSize`, `OutputSize`, `FrameCount` and the `#pragma parameter` values are provided. Multi-pass presets (`.glslp`, `.slangp`) are not supported.

### Shaders and licences
**Resolution independence.** The phosphor mask of the built-in CRT effects and of every supplied shader is drawn at its original size (3 pixels per phosphor triad) at 1080 lines and grows in proportion to the picture height above that, so the phosphors look the same at 1080p, 1440p, 4K or any resolution in between (below 1080 lines it stays at 3 pixels). Each screen pixel averages the mask over its own area, so a non-integer scale produces no moire. This applies to `fakelottes`, `fakelottes-geom`, `crt-pi` and `fake-CRT-Geom` (the last one: its *Mask Size* parameter is multiplied by the same factor); `crt-nes-mini` has no mask and its scanlines come from the game's own lines, so it needed no change. The scanlines of all of them already follow the game's lines at any resolution. If you add shaders of your own whose mask is measured in screen pixels, scale it by `max(1.0, OutputSize.y / 1080.0)` the same way.

The `.glsl` shaders supplied in `shaders\` were **not written for this program: they come from the RetroArch / libretro shader collection** ([glsl-shaders](https://github.com/libretro/glsl-shaders)), and each one keeps the authorship and licence of its author. Look at the top of every file: for example `crt-pi.glsl` (davej) is under the GNU GPL version 2 or later, and several files give only the author's name and no licence text, so check their upstream licence before redistributing them. The program only loads them at run time, as separate files, and nothing in it is derived from them; the built-in effects (Scanlines, Soft CRT, Full CRT) are this program's own code.
If you redistribute the program with these shaders, keep their headers and licences with them. Their licences apply to those files only, not to the rest of the program. If you prefer not to ship them, delete the files: the program works without them and the built-in effects stay.

## Sound and music
- **Chip sound**: the YM2149 (3 tones, noise, envelope) is synthesised from the game's register writes with their time stamp inside the frame, so it stays in sync with the picture. The music tempo is the one the game programs on MFP timer C (≈48.6 Hz), independent of the frame rate.
- **Volumes**: overall *Volume* plus four sliders: *Music (Amiga / packs)* (the Amiga disk's music and the packs'), *Music (YM2149F)* (the Atari ST's original songs), *Sampled FX* and *FX (YM2149F)* (effects the chip itself makes). Each one is a gain applied while the sound is mixed, so they move smoothly.
- **Multichannel FX** (off by default): the original plays effect samples on chip channels A and B (one voice each) and a new sample cuts the previous one. With this option the program mixes them: up to 8 voices at the original rate (4915.2 Hz) and 4-bit levels, read sample-and-hold like the chip. Different effects never cut each other; at most 2 instances of the *same* sample play at once (a third fades out the oldest in 10 ms), which stops gunfire and chained explosions from piling up. A soft limiter prevents clipping.
- **FX stereo panning** (off by default): each effect is placed between the speakers by the horizontal position of the object that makes it (enemy, vehicle, explosion, your weapon…) when the sound starts: left edge of the play area 100 % left, centre both equally, right edge 100 % right (linear). Unknown origins are centred. Works with or without *Multichannel FX*.

### Music: Atari ST, Amiga and music packs
The **Music** item of the Sound tab is a single list that goes through every music there is:
- **Atari ST (original)**: the game's own chip music. It is always there and needs nothing.
- **Amiga**: the music of the Amiga version, when its disk is in the `original/` folder (see below).
- **The music packs** you put in `music/` (MP3; OGG and WAV also work): every **subfolder** with songs is a pack (e.g. `music/arrange/`); songs loose in `music/` form the pack "(music folder)".

The list is rescanned each time the menu opens. When you rotate through it the new music **joins the song where the Atari ST's one is** (about; the original music keeps running silently underneath), instead of starting from the beginning. File names inside a pack:

| File | Replaces the chip music of… |
|---|---|
| `mission.mp3` | song 0: intro, title screen and missions |
| `map.mp3` | song 1: the mission map |
| `endlevel.mp3` | song 6: end-of-level jingle (plays while the money is added up) |
| `bonus.mp3` | song 3: the bonus screen that follows |
| `fail.mp3` | song 7: game over |
| `highscores.mp3` | song 5: the high-score table |
| `song2.mp3`, `song4.mp3`, `song8.mp3`… | the remaining song numbers |

- **Loop points**: a song can have a text file with the same name next to it (`mission.txt` for `mission.mp3`) that says where its loop goes:
  ```
  Loop point start = "4345980863"
  Loop point back = "230030420"
  ```
  The numbers are samples of the file **at its own sample rate** (44100 Hz, 48000 Hz…), counted from the start of the file. The song plays from the beginning; when the playback reaches `Loop point start` it jumps back to `Loop point back` and repeats that stretch for as long as the song is needed. An empty file, a missing number, or points outside the song leave it as it was (the whole file in a loop; the last case is noted in `error.log`). It only applies to the songs that loop (`mission`, `map`, `highscores`, `song1`…); the ones that play once ignore it.
- The music keeps playing while the options menu is open: the Atari ST chip music (the game's own music routine goes on running while the rest of the game stands still), the Amiga music and the music packs. The *mission failed* screen waits until its song has ended or a button is pressed.
- With a pack chosen, every song that has a file plays from it and the chip version is muted meanwhile; **songs without a file keep the chip music**, so a single MP3 is enough. With **Atari ST (original)** only the chip music plays. Sound effects always stay.
- `endlevel`, `bonus`, `fail` (and `song2`, `song4`) end by themselves in the original: their file plays **once, in full**, and the game waits for it to finish; pressing fire or any key while one of them plays fades it out (about 0.7 s) and the game goes on. `mission`, `map` and `highscores` **loop without a gap** (digital silence is trimmed at both ends and the audio is read as a ring buffer).
- Files are decoded in the background, in order of use, right after start-up and whenever the pack changes. If a song starts before its file is ready, the chip music stays silent instead of leaking for a moment.

### Music of your Amiga disk
If you also own the **Amiga** version, put its disk in the same `original/` folder as the game data: either the disk image (`.adf`) or the WHDLoad package (`.lha`). Nothing of it is included in this program. The **Music** list then offers **Amiga** next to the Atari ST's and the packs' (it is the one chosen when there is no `arrange` pack). The program reads the sound driver of the Amiga game from your file (its songs and samples; the files are recognised by their content, not by their names) and plays the music in real time **with the game's own sound driver**, the way the Amiga did, instead of from MP3 files. The eight songs follow the same rules as the packs' (looping, ending by themselves, skipping with a button, volume while the options menu is open). It was checked against the Amiga disk image `Dogs of War (1989)(Elite)[cr].adf` and the WHDLoad package of DJ Mike (v2.1). The driver steps at the 50.4 Hz of the Amiga's CIA timer, so it is about 0.75 % faster than recordings made at exactly 50 Hz.

## Motion and latency
**Frame interpolation** (on by default) shows the frames between the game's own 25 logic steps. **Sub-pixel smoothing** draws sprites at their exact in-between position instead of rounding to a whole pixel (it adds no frames).

With interpolation **off**, every game frame is shown as it is and the delay is much smaller, at the price of judder (60 Hz is not a multiple of 25, so frames alternate between 2 and 3 refreshes). **Game speed** removes that judder:
*Original* keeps 25 fps; *Match screen refresh* runs the game at the frame rate that divides the refresh rate (60 Hz: 1.2× speed, 30 logic frames per second, each exactly 2 refreshes; 144 Hz: 48 VBL/s; 100 Hz: 50, exactly original). Music and samples keep their normal speed.

**Latency options** (Latency):
- **Emulation margin** (`latency`, default 3.6 frames; Page Up/Down while playing): how far the emulation runs ahead of the screen. Below about 3.6 the picture has to be extrapolated and the scroll "bounces" when it stops.
- **Fast input polling**: keyboard and pads are read about 1000 times per second on their own thread instead of once per screen frame (up to 16 ms late).
- **Low-latency audio**: small device buffers (about 10 ms through the Windows mixer); the sound is kept in step with the image, its total delay following the emulation margin. **Audio sync trim** (−100…100 ms) shifts the sound later (positive) or earlier (negative) if it does not line up on your PC. If the new output cannot be opened the normal one stays.

## Graphics packs
**The dump.** `assets/original/` is a complete dump of the game's graphics, taken straight from the data the game decompresses into RAM, as editable PNG sheets in canonical order, with an `index.json` (frame number, content hash, memory address and data format of every cell) and its own `README.txt`.
The program makes it by itself the first time it starts (it plays the game with scripted input: intro, title, map, shop and the 12 missions; a few seconds). Delete the folder to make it again.

| Folder | Contents |
|---|---|
| `sprites/` | `player`, `enemy_1`/`enemy_2`, `shots` + `shots_b`, `fx`, `boom`, `turrets`, `vehicle_a..d`, `bullets`. One cell per frame, each with a transparent 4 px margin for soft shadows and glows |
| `tiles/` | `ground_N` (64×32 blocks, also the textures of horizontal-scroll sections) and `objects_N` (16×16 object tiles) for each of the 3 tile sets |
| `screens/` | fixed pictures as layers: `intro_jungle`, `intro_soldier`, `title_logo`, `map`, `shop`, `hud_left`, `hud_right` (+ `.idx.png` index layers) |
| `levels/`, `reference/` | every vertical level assembled, and the 8×8 font; reference only |

**Making a pack.** Create a folder next to the dump (e.g. `assets/mod/`) and copy into it, with the same relative path and name, only the sheets you want to change. Edit them in any pixel-art editor in RGBA
(any number of colours, soft alpha; keep the sheet size or an integer multiple of it). A pack folder in `assets/` is used automatically, or choose it with **Graphics pack**; **F9** reloads it while playing. Only cells that differ from the dump are used; everything else is drawn with the original graphics.

**The example pack `mod`.** It is the pack that is used by default. It contains pictures of the game itself, so it is not handed out: the program carries only what the pack *changes* (the positions and the new values of the changed pixels), and the first time it starts, right after making the dump, it makes `assets/mod/` by copying the dump and applying those differences. If the dump is not the one the differences were taken from, nothing is written (the log says so). It is only made when the folder does not exist, so a pack of that name that you edit is never overwritten; delete it to get the example back.

**How it works.** The game's graphics are 16-colour bitplanes, so a 256-colour picture cannot be written back into its memory. Instead the presenter recognises each graphic by its *content* (the same drawing of colour indices is the same graphic in any mission) and draws your PNG at the same place, with the same animation and the 60 fps interpolation. Screens are layers that replace only the pixels still equal to the original layer's, so text, cursors and scores keep being drawn by the game. Palette fades dim the replacements too.
Not replaced: text and digits, the weapon icon / counters / lives of the side panels, and the rare sprites cut by the screen edge.

## Game fixes
On by default; `enemy_script_fix: false` runs the game exactly as it was. No game file is modified.
- **Enemy script** (`$B0B8`): when an enemy's counter reaches 0 the routine loads the next order and **returns without moving the enemy that frame**, so every order (fire, turn, change animation) loses a frame of movement. Unnoticeable at 25 fps on an Atari; at 60 fps it shows as micro-stutters (it happens in Hatari too). The patch turns the `RTS` at `$B13E` into a `BRA.B` to `$B0C6`. Order durations are unchanged; enemies travel ~1 px more per order.
- **Sound driver**: while a sample effect plays, the driver stops writing the registers of music channels A and B and the noise register. Three conditional jumps (`$41EE2`, `$41EF8`, `$41F32`) are patched so the music keeps playing, and the effect's own register writes go to a separate synthesiser channel.
- **Explosions in horizontal-scroll levels**: the horizontal scroll step (`$49A0`) forgets the explosion list (`$1472`), so explosions and the big fireball stayed fixed on screen while the scenery scrolled. A hook right before that routine's `RTS` adds the missing step.
- `scroll_fix` stabilises the horizontal scroll presentation (see [Configuration reference](#configuration-reference)).

## Saving
The original game has no save feature, so the port stores full snapshots of the machine in `saves/`. Use **Game → Save slot / Save game / Load game** (3 slots, with date) from the map, the shop or in the middle of a mission.
What is always saved is the **map before the current mission** (with the money and missions completed at that moment) and loading returns to that map. **Back to the mission map** does the same without a slot.

## Files and folders
```
dowport.exe          the program
original\DOW         hard-disk data file (reference CRC32 6703B50F)                — or
original\Dogs of War (1989)(Elite)[cr Replicants][t].st  Replicants disk image (CRC32 F6E84D7A)
data\languages\      the texts of the menus, one XML file per language (english.xml, spanish.xml)
default.json         factory options (read when options.json is missing or on "Restore default options")
options.json         your options (written when the menu closes)
shaders\             external .glsl shaders (from the RetroArch collection, see Shaders and licences)
music\               music packs (one subfolder each)
assets\original\    graphics dump (made at the first start)
assets\<pack>\       graphics packs (e.g. assets\mod)
saves\               save slots (.dows) and crash reports
error.log            diagnostics: unusual events, audio gaps
```
The Linux AppImage reads game data from `$XDG_DATA_HOME/dogs-of-war/original/` (normally `~/.local/share/dogs-of-war/original/`); set `DOW_ORIGINAL_DIR` to use another folder.

## Configuration reference
`options.json` is written by the menu. If it does not exist, the options come from `default.json` (or from an older `opciones.json`). Keys that are not in the menu can be edited by hand and take effect at the next start:

| Key | Meaning |
|---|---|
| `enemy_script_fix` | enemy micro-stutter fix (default on) |
| `scroll_fix` | stabilises the horizontal scroll |
| `latency` / `latency_nointerp` | emulation margin in frames (0.5–6; defaults 3.6 / 0.5) |
| `extrapolate`, `filter_x`, `filter_y`, `residual_layer` | presenter details |
| `frame_interpolation`, `subpixel_smoothing`, `game_speed_match` | Motion section |
| `language` | language of the menus: `"en"` or `"es"` (the code of a file in `data\languages`) |
| `loading_seconds` | seconds the loader's text (copyright screen) stays on screen at start-up, between its fade in and its fade out (default 3; 0 = no wait) |
| `fullscreen`, `aspect`, `filter`, `preset`, `external`, `params`, `shader_source` | Video tab (`params` = shader values; `shader_source` 0 = scaled, 1 = 320x200 averaged, 2 = 320x200 exact) |
| `sound`, `volume`, `volume_mp3`, `volume_chip_music`, `volume_samples`, `volume_chip_fx` | volumes |
| `multichannel_sfx`, `stereo_pan`, `mp3_music`, `music_pack` | Sound section (`mp3_music` false = the Atari ST's own music; otherwise `music_pack` is the pack, `@amiga` for the Amiga disk) |
| `fast_input`, `low_latency_audio`, `audio_sync_trim_ms` | Latency section |
| `graphics_pack` | chosen graphics pack |
| `pad_dual_stick` | twin-stick mode: the right stick aims (default `true`) |
| `pad_aim_autofire` | the right stick also holds fire while pushed (default `true`) |
| `key_up`, `key_fire`, … | keys as Windows virtual-key codes (Ctrl = 17) |
| `pad_fire`, … | pad buttons by name: `"A"`, `"RT"`, `"Start"`…, `"none"` |

## Troubleshooting
- **"Game data not found"** (the screen the game shows when it has no data to start from): for Windows or a standalone Linux build, put `DOW` (reference CRC32 `6703B50F`) or a `.st` image with CRC32 `F6E84D7A` directly in `original\` / `original/`. The Linux AppImage reads either file from `$XDG_DATA_HOME/dogs-of-war/original/` (normally `~/.local/share/dogs-of-war/original/`) or its bundled `original/DOW` by default.
- **No sound on Linux**: leave `SDL_AUDIODRIVER` unset so SDL can select an available backend (normally the desktop's PulseAudio-compatible service, including PipeWire, or ALSA). `error.log` records the selected driver.
- **Sound crackles or lags**: raise the emulation margin (Page Up) or turn off *Low-latency audio*; `error.log` lists audio gaps.
- **Judder at 60 Hz**: leave *Frame interpolation* on, or use *Game speed → Match screen refresh* with interpolation off.
- **A graphics pack does nothing**: it only replaces cells that differ from `assets/original/`; delete that folder to rebuild the dump and check the sheet names and sizes.
- **If the game state gets corrupted** (it jumps to garbage code) the port returns automatically to a snapshot from a few seconds earlier and writes `saves/crashN_inicio.dows`, `crashN_entradas.txt` and `crashN_fin.dows` (the snapshot, your inputs since then and the corrupt state) plus a report in `error.log`.

## How it works
- **The game**: its 68000 program is translated to C (`source/generated/`, one C function per routine, running as cooperative fibers). If the game ever jumps to an address that is not game code (a corrupted state) the port goes back to a snapshot from a few seconds earlier and logs it (see Troubleshooting).
- **The machine** (`tos.c`, `runtime/machine.c`): an Atari STE with a mini-TOS (just enough GEMDOS/BIOS/XBIOS for the game), IKBD/ACIA keyboard and joystick, MFP timers and per-scanline palette zones. At every start `boot.c` builds the memory the original loader (`RUNME.TOS` and `HAGA`) leaves when it jumps into the game. All the 68000 code, the loader's included, is already C, so the original data source is used only for game data; the few variables of the loader that the code reads are in the program.
- **Scene capture** (`scene.c`): for every logic frame it records the background (circular scroll buffer), the HUD and every drawn object (enemies, player, bullets, explosions, vehicles…) with its position, and keeps a **sprite atlas**.
- **Presenter** (`render.c`, `present.c`): draws any instant between two logic frames, with scroll and sprites at intermediate positions, enemy-motion filters and scroll stabilisation.
- **Output**: `video.c` (Win32 + OpenGL 3.3), `ym.c`, `mixer.c`, `mp3.c` (vendored minimp3 / stb_vorbis / WAV reader), `audioout.c` (waveOut / WASAPI), `menu.c` (portable `port/ui2d.c`), `input.c` (XInput), `cfg.c`, `gfxpack.c`, `dump.c`.
- **Verification**: the translation was checked against an independent 68000 emulator, instruction by instruction and frame by frame, over the 12 missions (whole 4 MB of RAM, sound registers and palette).

## Building from source
Everything is in `source/` (see `source/README.md`). On Windows, install Zig, MinGW-w64 or Clang and run `source\build.bat`; it writes `build\dowport.exe`. On Debian/Ubuntu Linux, install `build-essential pkg-config libsdl2-dev` and run `bash source/build-linux.sh`; it writes `build/dowport`. On a Mac with Apple Silicon, with the Xcode command line tools and the official `SDL2.framework` in `mac-deps/`, run `bash source/build-mac.sh` and `bash source/package-mac.sh` (it writes `build-mac/dowport` and the `.app` in `dist/`); the releases are built by `.github/workflows/mac.yml`. What is only for the Mac is between `#ifdef __APPLE__`, so the Windows and Linux programs do not change.

## Status
Working: boot from the original files, title, menus, mission map, shop and all 12 missions with 60 fps interpolation on Windows and Linux. Both x64 release builds are available from the [latest release](https://github.com/voodatari/Dogs-of-War-Atari-ST-Recomp/releases/latest), together with a macOS (Apple Silicon) build that has not been tested on a real Mac yet.

Credits: Claude Sonnet 5.5 & VooD.

---

# Dogs of War – Port para Windows/Linux a 60 fps

> **Estructura del repositorio** — `source/`: el código fuente completo en C (el juego traducido a C en `source/generated/`, la máquina en `source/runtime/` y los backends en `source/host/` y `source/port/`; véase `source/README.md` para compilar en Windows y Linux).
> `build/`: el programa listo para ejecutar: `dowport.exe`, `data/` (el fichero del juego original `FILES/DOW`), `shaders/`, `music/` y `default.json`.

Port nativo para Windows y Linux de **Dogs of War** (Atari ST, Elite 1989, versión HAGA de Pera Putnik). El programa 68000 del propio juego, traducido a C, se ejecuta dentro de una pequeña
máquina Atari STE y se dibuja a la frecuencia de refresco de tu monitor: la lógica del juego va a 25 Hz y el port **interpola entre sus fotogramas**, de modo que el movimiento es fluido a 60 Hz
(o 144 Hz…) con una latencia de entrada muy baja. Es un único programa en C, autocontenido.

**Qué es.** El programa 68000 del juego se ha **traducido por completo a C**, y se compila junto con una pequeña máquina Atari STE (mini-TOS, timers, teclado y joystick, vídeo y chip de sonido YM2149) y un host nativo para Windows o Linux en un único ejecutable. La lógica original se ejecuta sin cambios a 25 Hz; el port dibuja las imágenes intermedias.

**Qué no es.** No es un emulador del Atari ST: no se interpreta ninguna instrucción 68000 ni hace falta ninguna ROM o TOS de Atari.

**Descargas:** [ZIP Windows x64](https://github.com/voodatari/Dogs-of-War-Atari-ST-Recomp/releases/download/v1.4.1/Dogs-of-War-Atari-ST-Recomp-for-Windows-x64.zip) · [AppImage Linux x64](https://github.com/voodatari/Dogs-of-War-Atari-ST-Recomp/releases/download/v1.4.1/Dogs-of-War-Atari-ST-Recomp-for-Linux-x64.appimage) · [.tar.xz Linux x64](https://github.com/voodatari/Dogs-of-War-Atari-ST-Recomp/releases/download/v1.4.1/Dogs-of-War-Atari-ST-Recomp-for-Linux-x64.tar.xz) · [ZIP macOS Apple Silicon](https://github.com/voodatari/Dogs-of-War-Atari-ST-Recomp/releases/download/v1.4.1/Dogs-of-War-Atari-ST-Recomp-for-macOS-arm64.zip) (aún sin probar en un Mac real, véase [macOS](#macos-apple-silicon-aún-sin-probar-en-un-mac-real)). O deja que [RecompLauncher](https://recomplauncher.com/game/dogs-of-war-atari-st-recomp) lo prepare por ti (véase [Con RecompLauncher](#con-recomplauncher)).

**Qué añade al original**
- Interpolación de fotogramas a la frecuencia de refresco de tu monitor, sprites subpíxel, y entrada y audio de baja latencia.
- Vídeo moderno: OpenGL, modos de aspecto, filtros de escalado, efectos CRT y shaders externos.
- Sonido: síntesis del chip, a elegir la música (la del Atari ST, la del Amiga desde tu propio disco Amiga o bancos de música MP3 con puntos de bucle), efectos multicanal con panorámica estéreo y volúmenes por tipo.
- Gráficos reemplazables (packs gráficos), tres ranuras de guardado y una orden «volver al mapa de misiones», controles redefinibles con soporte de mando, y menús en inglés y español.
- Correcciones de microtirones de enemigos y de fallos de explosiones que solo aparecen con frecuencias de fotogramas altas (todas se pueden desactivar).

**Qué se mantiene.** El juego en sí: las misiones, los enemigos, las armas, la puntuación y el ritmo de la lógica son los del original.

## Contenido
1. [Características](#características) · 2. [Inicio rápido](#inicio-rápido) · 3. [Controles](#controles) · 4. [Menú de opciones](#menú-de-opciones) · 5. [Vídeo](#vídeo) · 6. [Sonido y música](#sonido-y-música)
7. [Movimiento y latencia](#movimiento-y-latencia) · 8. [Packs gráficos](#packs-gráficos) · 9. [Correcciones del juego](#correcciones-del-juego) · 10. [Guardado](#guardado) · 11. [Ficheros y carpetas](#ficheros-y-carpetas)
12. [Referencia de configuración](#referencia-de-configuración) · 13. [Solución de problemas](#solución-de-problemas) · 14. [Cómo funciona](#cómo-funciona) · 15. [Compilación](#compilación-desde-el-código-fuente) · 16. [Registro de cambios](CHANGELOG.md)

## Características
- **60 fps y más**: interpolación de fotogramas del juego a 25 Hz, suavizado subpíxel opcional de los sprites y un modo opcional de velocidad del juego que coincide exactamente con la frecuencia de refresco.
- **Baja latencia**: lectura rápida de entrada (1000 Hz), salida de audio de baja latencia y margen de emulación ajustable.
- **Vídeo**: salida OpenGL con cuatro modos de aspecto, tres filtros de escalado, efectos CRT incorporados (líneas de escaneo, máscara de fósforo, curvatura, viñeteado, resplandor) y shaders `.glsl` externos de RetroArch.
- **Sonido**: síntesis del chip YM2149, un mezclador multicanal para los efectos muestreados, panorámica estéreo de los efectos según su posición en pantalla, volúmenes por tipo y música a elegir: la del Atari ST, la de la versión Amiga (desde tu propio disco) o **bancos de música MP3** de reemplazo.
- **Packs gráficos**: todos los sprites, tiles y pantallas fijas del juego se vuelcan a hojas PNG editables; se dibuja un pack de reemplazos a todo color en su lugar, con la animación y la interpolación originales.
- **Controles**: teclado y mandos XInput (dos jugadores), totalmente redefinibles, más atajos de mando para el lanzacohetes, la granada y mantener posición, y un modo opcional de **doble stick** (el izquierdo mueve, el derecho apunta y dispara).
- **Guardado**: el juego original no tiene partidas guardadas; el port añade tres ranuras y una orden «volver al mapa de misiones».
- **Correcciones** de tirones y fallos que solo aparecen con frecuencias de fotogramas altas (todas se pueden desactivar).

## Inicio rápido
1. Para Windows y una compilación Linux independiente, coloca uno de estos ficheros de datos directamente en la carpeta `original\` / `original/` junto al ejecutable. La AppImage de Linux puede leer `DOW` (conversión a disco duro de Pera Putnik, CRC32 `6703B50F`) o `Dogs of War (1989)(Elite)[cr Replicants][t].st` (CRC32 `F6E84D7A`) desde `$XDG_DATA_HOME/dogs-of-war/original/`, normalmente `~/.local/share/dogs-of-war/original/`; define `DOW_ORIGINAL_DIR` para usar otra carpeta.
   - **Datos de disco duro:** el fichero debe llamarse `DOW` (sin extensión); CRC32 de referencia: `6703B50F`. Está en la carpeta `FILES` de la versión de disco duro de Pera Putnik.
   - **Imagen de disco Replicants:** `Dogs of War (1989)(Elite)[cr Replicants][t].st`; CRC32: `F6E84D7A` (829.440 bytes). Colócala en la carpeta `original`. El port la detecta por CRC32, así que también sirve otro nombre `.st` con ese mismo CRC.

   Si están los dos, se usa `original/DOW`. La imagen Replicants se lee directamente.
2. Ejecuta `dowport.exe` (Windows) o `./dowport` (Linux). Mientras carga, una **pantalla de inicio** enumera los ficheros encontrados que se van a usar, con una barra de progreso; pasa sola dos segundos después de terminar la carga, o al instante con un botón de disparo (la opción **Pantalla de inicio** de la pestaña Sistema la desactiva). En el primer arranque prepara, en unos segundos, `assets/original/` (el volcado de gráficos, véase [Packs gráficos](#packs-gráficos)); la barra sigue ese trabajo. Si faltan los datos del juego, la propia ventana del juego lo dice y explica qué fichero va en qué carpeta; ponlo ahí y vuelve a iniciar el programa.
3. Pulsa **Esc** (o **Start** del mando) para abrir el menú de opciones.

Las AppImage y los paquetes `.tar.xz` de Linux incluyen SDL2, así que no hace falta instalar SDL2 en el sistema
para ejecutarlos. SDL elige automáticamente el backend de audio disponible: normalmente usa el servicio de
escritorio compatible con PulseAudio (también mediante la capa de compatibilidad de PipeWire) y, si no está,
puede usar otro backend de SDL como ALSA. Define `SDL_AUDIODRIVER` solo si quieres anular esa selección.

### Con RecompLauncher
[RecompLauncher](https://recomplauncher.com/game/dogs-of-war-atari-st-recomp) instala el port desde las versiones publicadas de este repositorio y lo mantiene al día. En la página del juego eliges primero tu juego de Atari ST (la imagen `.st` o el fichero `DOW`) y después, si quieres, tu versión de Amiga (`.adf` o `.lha`) para la música de Amiga: el launcher los comprueba, muestra las opciones principales (pantalla completa, idioma, gráficos, música, efecto CRT, forma de la imagen) y arranca el juego con ellos, sin copiar nada a `original/`. El primer arranque es siempre a pantalla completa, y el juego usa las mismas opciones por defecto que sin el launcher; lo que cambies en la página del launcher o en el menú del juego se conserva. Las opciones, las partidas guardadas, `error.log` y el volcado de gráficos se guardan entonces en la carpeta de datos del juego del launcher (`recompdata`). El fichero que describe todo esto es `recomplauncher.json`, en la raíz de cada paquete publicado. Sin el launcher no cambia nada: el programa lee `original/` como siempre.

### macOS (Apple Silicon, aún sin probar en un Mac real)
La versión para macOS (Apple Silicon M1 o posterior, macOS 11 o posterior; los Mac con Intel no están soportados) se compila automáticamente en las máquinas Mac de GitHub, que no tienen tarjeta gráfica: solo se sabe que compila, arranca y compila sus shaders allí. **Aún no se ha probado en un Mac real; se agradecen los comentarios** (una incidencia con `error.log`). El ZIP contiene `DogsOfWar.app`, `README-macOS.txt` y `recomplauncher.json`. La app no está firmada con una cuenta de desarrollador de Apple: ábrela la primera vez con clic derecho > **Abrir** (el README explica cómo quitar la cuarentena si macOS sigue negándose). Tus ficheros del juego van en `~/Library/Application Support/Dogs of War/original/`, y las opciones, partidas, `error.log` y el volcado de gráficos se guardan en `~/Library/Application Support/Dogs of War/`. Los menús se manejan con el teclado o el mando, como en Linux; la opción *Lectura rápida de entrada* no tiene efecto en el Mac.

## Controles
Todas las teclas y botones del mando se pueden redefinir (véase más abajo); estos son los valores por defecto.

| Acción | Teclado | Mando |
|---|---|---|
| Mover | Teclas de cursor | Stick izquierdo o cruceta (fijo) |
| Apuntar y disparar (doble stick) | – | Stick derecho, 8 direcciones: el soldado mira y dispara en esa dirección sea cual sea la dirección en que se mueva; además mantiene el disparo mientras está pulsado (véase más abajo) |
| Disparar | Ctrl (izquierdo o derecho), Z | A, gatillo derecho |
| Arma siguiente | A | RB |
| Arma anterior | – | LB (el juego solo avanza; el port salta directamente a la categoría anterior) |
| Lanzacohetes rápido | – | B: dispara el primer lanzacohetes comprado que aún tenga munición (RPG-7, L.A.W., M.A.W.) y vuelve al arma que llevabas |
| Granada rápida | – | X: lanza una granada de mano (si compraste alguna) y vuelve al arma anterior |
| Mantener posición | – | Gatillo izquierdo: el soldado se queda quieto pero el stick sigue girándolo, así puedes disparar en cualquier dirección |
| Menús / tienda | 1, 2, Espacio, Intro… (se pasan al juego como scancodes del Atari) | A también acepta en la tienda; en «1 OR 2 PLAYER GAME?» actúa como la tecla 1 (mando 1) o 2 (mando 2) |
| Menú de opciones | **Esc** (dentro, Re Pág / Av Pág o Tab cambian de pestaña) | **Start** (B también lo cierra; L1 / R1 cambian de pestaña) |
| Abandonar la misión | – | Back (fuera de una misión vuelve a la pantalla de título) |
| Pantalla completa | F11 | – |
| Margen de emulación | Re Pág / Av Pág (`lat` en el título de la ventana) | – |
| Recargar el pack gráfico | F9 | – |
| Salir | Alt+F4 | – |

El primer mando es el jugador 1 (se suma al teclado) y el segundo mando es el jugador 2; los mandos se detectan al conectarlos.

**Modo doble stick** (*Controles → Doble stick: el derecho apunta*, activado por defecto; desactivado = el control original con un solo stick): el stick izquierdo mueve al soldado y el derecho fija hacia dónde **mira y dispara**, en 8 direcciones (sectores de 45°, zona muerta del 40 %), sea cual sea la dirección en que lo mueva el izquierdo: andar hacia arriba disparando a la derecha, desplazarse lateralmente disparando en diagonal… Al soltar el derecho, vuelve a mirar hacia donde camina. Mientras el derecho está pulsado se suspende el bloqueo original «disparar sin dirección = quedarse quieto», de modo que puedes empezar a moverte sin dejar de disparar. *El stick derecho también dispara* (activado por defecto) mantiene el botón de disparo por ti mientras el derecho está pulsado; desactívalo para apuntar con el derecho y disparar con el botón de siempre. Solo actúa durante una misión, y usa el mando 1 para el jugador 1 y el mando 2 para el jugador 2. *Mantener posición* (gatillo izquierdo) sigue funcionando.

**Redefinir**: la pestaña *Controles* del menú de opciones muestra una imagen del mando y la opción *Redefinir teclas y botones del mando…*, que abre una ventana con todas las acciones. Selecciona una acción y pulsa la nueva tecla o botón del mando: **Esc** cancela, **Supr** la deja
sin asignar, y una tecla que ya usa otra acción se le quita. *Restaurar controles por defecto* lo devuelve todo a su valor original.

**Escribir**: en las pantallas que piden texto (el nombre en la tabla de récords) se pasan al juego todas las letras A–Z (incluidas la **Z**, que además es la segunda tecla de disparo, y la **V**), los dígitos, Retroceso, Supr y las teclas de puntuación habituales.

| Pestaña | Contenido |
|---|---|
| **Juego** | Volver al mapa de misiones · Ranura de guardado (1–3, con fecha) · Guardar partida · Cargar partida · Reiniciar juego (vuelve a «1 OR 2 PLAYER GAME?», saltándose la intro) · Invulnerabilidad · Dinero infinito (los dos siempre desactivados al arrancar) |
| **Sonido** | Sonido sí/no · Volumen · Música (Amiga / bancos) · Música (YM2149F) · Efectos muestreados · Efectos (YM2149F) · Efectos multicanal · Panorámica estéreo de efectos · Música |
| **Vídeo** | Pantalla completa · Relación de aspecto · Origen del shader · Filtro de escalado · Shader / efecto CRT y sus controles · Pack gráfico |
| **Movimiento** | Interpolación de fotogramas · Suavizado subpíxel · Velocidad del juego · y, bajo *Latencia*: Lectura rápida de entrada · Audio de baja latencia · Ajuste de sincronía del audio |
| **Controles** | Doble stick: el derecho apunta · El stick derecho también dispara · Redefinir teclas y botones del mando (abre una ventana, con *Restaurar controles por defecto*) · imagen del mando (la dibuja el programa a partir de los controles actuales) |
| **Sistema** | Idioma · Pantalla de inicio · Restaurar opciones por defecto (recarga `default.json`) · Créditos · Continuar · Salir |

### Idiomas
Los textos de los menús (y los mensajes que muestran) se leen de `data\languages\*.xml`; el programa incluye **inglés** y **español** y el idioma se elige en **Sistema → Idioma** (se guarda como `language`).
Para añadir un idioma copia `english.xml`, dale al nuevo fichero otro nombre, cambia `name` (lo que muestra el menú) y `code` en su línea `<language>` y traduce el texto de cada `<string id="…">…</string>`; no cambies nunca un `id` y conserva códigos como `%d` o `%s` (el programa los rellena). El nuevo idioma aparece en el menú en el siguiente arranque. Una cadena que falte en un fichero se muestra en inglés.

## Vídeo
- **Relación de aspecto**: 4:3 original, píxeles cuadrados 16:10, estirar o escala entera.
- **Filtro de escalado**: nítido, suave o bilineal nítido.
- **Shader / efecto CRT**: ninguno, líneas de escaneo, CRT suave, CRT completo o un shader externo. Los controles de líneas de escaneo, máscara de fósforo, curvatura, brillo, viñeteado y resplandor se aplican a los incorporados (aparecen atenuados con un shader externo).
- **Cómo se dibuja**: cada fotograma se compone a escala entera (960×600) y una pasada de OpenGL lo escala y aplica el efecto; si OpenGL no está disponible se usa una salida por software. Los shaders ven una pantalla de 320×200 (`InputSize` y, en los shaders externos, `TextureSize`), de modo que las líneas de escaneo coinciden con las líneas del juego, mientras que la textura conserva más resolución para el movimiento subpíxel.
- **Origen del shader**: de qué parten los shaders. *Escalado* es el comportamiento descrito arriba. *320x200 promediado* y *320x200 exacto* dan siempre a los shaders la cuadrícula original de 320×200 (promediado: cada píxel es la media de su bloque, así que el movimiento subpíxel se ve como colores mezclados; exacto: una muestra por bloque). Se guarda como `shader_source` (0, 1, 2).
- **Fundidos**: el oscurecimiento que hace el juego al terminar una misión (resta 1 a cada componente de su paleta de 512 colores) se dibuja como un oscurecimiento suave y más ligero, con los colores originales a 8 bits de precisión.
- **Shaders externos**: copia en `shaders/` ficheros `.glsl` de **una sola pasada** en formato RetroArch/libretro (`#if defined(VERTEX) … #elif defined(FRAGMENT)`); aparecen como «Externo: nombre».
  Se proporcionan `MVPMatrix`, `Texture`, `InputSize` (320×200), `TextureSize`, `OutputSize`, `FrameCount` y los valores de `#pragma parameter`. Los presets de varias pasadas (`.glslp`, `.slangp`) no están soportados.

### Shaders y licencias
**Independencia de la resolución.** La máscara de fósforo de los efectos CRT incorporados y de todos los shaders incluidos se dibuja a su tamaño original (3 píxeles por tríada de fósforo) con 1080 líneas y crece en proporción a la altura de la imagen por encima de eso, de modo que los fósforos se ven igual a 1080p, 1440p, 4K o cualquier resolución intermedia (por debajo de 1080 líneas se queda en 3 píxeles). Cada píxel de la pantalla promedia la máscara sobre su propia área, así que una escala no entera no produce muaré. Esto vale para `fakelottes`, `fakelottes-geom`, `crt-pi` y `fake-CRT-Geom` (en el último, su parámetro *Mask Size* se multiplica por el mismo factor); `crt-nes-mini` no tiene máscara y sus scanlines salen de las líneas del propio juego, así que no necesitó cambios. Las scanlines de todos ya siguen las líneas del juego a cualquier resolución. Si añades shaders propios cuya máscara se mida en píxeles de pantalla, escálala por `max(1.0, OutputSize.y / 1080.0)` de la misma forma.

Los shaders `.glsl` que se incluyen en `shaders\` **no se han escrito para este programa: proceden de la colección de shaders de RetroArch / libretro** ([glsl-shaders](https://github.com/libretro/glsl-shaders)), y cada uno conserva la autoría y la licencia de su autor. Mira el principio de cada fichero: por ejemplo `crt-pi.glsl` (davej) está bajo la GNU GPL versión 2 o posterior, y varios ficheros solo indican el nombre del autor y no incluyen texto de licencia, así que comprueba su licencia original antes de redistribuirlos. El programa solo los carga en tiempo de ejecución, como ficheros independientes, y nada de él deriva de ellos; los efectos incorporados (Líneas de escaneo, CRT suave, CRT completo) son código propio de este programa.
Si redistribuyes el programa con estos shaders, conserva con ellos sus cabeceras y licencias. Sus licencias se aplican solo a esos ficheros, no al resto del programa. Si prefieres no incluirlos, borra los ficheros: el programa funciona sin ellos y los efectos incorporados siguen disponibles.

## Sonido y música
- **Sonido del chip**: el YM2149 (3 tonos, ruido, envolvente) se sintetiza a partir de las escrituras de registros del juego con su marca de tiempo dentro del fotograma, así que se mantiene sincronizado con la imagen. El tempo de la música es el que el juego programa en el timer C del MFP (≈48,6 Hz), independiente de la frecuencia de fotogramas.
- **Volúmenes**: *Volumen* general más cuatro deslizadores: *Música (Amiga / bancos)* (la del disco Amiga y la de los bancos), *Música (YM2149F)* (las canciones originales del Atari ST), *Efectos muestreados* y *Efectos (YM2149F)* (los efectos que hace el propio chip). Cada uno es una ganancia que se aplica al mezclar el sonido, así que se mueven con suavidad.
- **Efectos multicanal** (desactivado por defecto): el original reproduce las muestras de efectos en los canales A y B del chip (una voz cada uno) y una muestra nueva corta la anterior. Con esta opción el programa las mezcla: hasta 8 voces a la frecuencia original (4915,2 Hz) y niveles de 4 bits, leídas con muestreo y retención como el chip. Efectos distintos nunca se cortan entre sí; como máximo suenan 2 instancias de la *misma* muestra a la vez (una tercera apaga la más antigua en 10 ms), lo que evita que los disparos y las explosiones encadenadas se amontonen. Un limitador suave evita la saturación.
- **Panorámica estéreo de efectos** (desactivada por defecto): cada efecto se coloca entre los altavoces según la posición horizontal del objeto que lo produce (enemigo, vehículo, explosión, tu arma…) cuando empieza el sonido: borde izquierdo de la zona de juego 100 % izquierda, centro los dos por igual, borde derecho 100 % derecha (lineal). Los orígenes desconocidos se centran. Funciona con o sin *Efectos multicanal*.

### Música: Atari ST, Amiga y bancos de música
El elemento **Música** de la pestaña Sonido es una única lista que recorre toda la música disponible:
- **Atari ST (original)**: la música del chip del propio juego. Siempre está y no necesita nada.
- **Amiga**: la música de la versión Amiga, cuando su disco está en la carpeta `original/` (véase más abajo).
- **Los bancos de música** que pongas en `music/` (MP3; también funcionan OGG y WAV): cada **subcarpeta** con canciones es un banco (p. ej. `music/arrange/`); las canciones sueltas en `music/` forman el banco «(carpeta de música)».

La lista se vuelve a explorar cada vez que se abre el menú. Al rotar por ella, la música nueva **entra en la canción por donde va la del Atari ST** (más o menos; la original sigue sonando en silencio por debajo), en lugar de empezar desde el principio. Nombres de fichero dentro de un banco:

| Fichero | Sustituye la música del chip de… |
|---|---|
| `mission.mp3` | canción 0: intro, pantalla de título y misiones |
| `map.mp3` | canción 1: el mapa de misiones |
| `endlevel.mp3` | canción 6: tonada de fin de nivel (suena mientras se suma el dinero) |
| `bonus.mp3` | canción 3: la pantalla de bonus que sigue |
| `fail.mp3` | canción 7: fin de la partida |
| `highscores.mp3` | canción 5: la tabla de puntuaciones |
| `song2.mp3`, `song4.mp3`, `song8.mp3`… | los números de canción restantes |

- **Puntos de bucle**: una canción puede tener al lado un fichero de texto con el mismo nombre (`mission.txt` para `mission.mp3`) que indica dónde va su bucle:
  ```
  Loop point start = "4345980863"
  Loop point back = "230030420"
  ```
  Los números son muestras del fichero **a su propia frecuencia de muestreo** (44100 Hz, 48000 Hz…), contadas desde el inicio del fichero. La canción suena desde el principio; cuando la reproducción llega a `Loop point start` salta a `Loop point back` y repite ese tramo mientras haga falta la canción. Un fichero vacío, un número que falte o puntos fuera de la canción la dejan como estaba (el fichero entero en bucle; el último caso se anota en `error.log`). Solo se aplica a las canciones que hacen bucle (`mission`, `map`, `highscores`, `song1`…); las que suenan una sola vez lo ignoran.
- La música sigue sonando mientras el menú de opciones está abierto: la del chip del Atari ST (la rutina de música del propio juego sigue funcionando mientras el resto del juego está parado), la de Amiga y la de los bancos. La pantalla de *misión fallida* espera a que termine su canción o a que se pulse un botón.
- Con un banco elegido, toda canción que tenga fichero suena desde él y la versión del chip se silencia entretanto; **las canciones sin fichero conservan la música del chip**, así que basta con un solo MP3. Con **Atari ST (original)** solo suena la música del chip. Los efectos de sonido se mantienen siempre.
- `endlevel`, `bonus`, `fail` (y `song2`, `song4`) terminan por sí solas en el original: su fichero suena **una vez, completo**, y el juego espera a que acabe; si se pulsa fuego o cualquier tecla mientras suena una de ellas, se apaga con un fundido (unos 0,7 s) y el juego continúa. `mission`, `map` y `highscores` **hacen bucle sin cortes** (se recorta el silencio digital en ambos extremos y el audio se lee como un búfer circular).
- Los ficheros se decodifican en segundo plano, por orden de uso, justo después del arranque y cada vez que cambia el banco. Si una canción empieza antes de que su fichero esté listo, la música del chip permanece en silencio en lugar de colarse un momento.

### Música de tu disco Amiga
Si tienes también la versión de **Amiga**, pon su disco en la misma carpeta `original/` que los datos del juego: la imagen de disco (`.adf`) o el paquete de WHDLoad (`.lha`). Nada de ello va incluido en este programa. La lista de **Música** ofrecerá entonces **Amiga** junto a la del Atari ST y la de los bancos (es la que se elige cuando no hay un banco `arrange`). El programa lee de tu fichero el controlador de sonido del juego de Amiga (sus canciones y sus muestras; los ficheros se reconocen por su contenido, no por su nombre) y toca la música en tiempo real **con el propio controlador del juego**, como lo hacía el Amiga, en lugar de usar ficheros MP3. Las ocho canciones siguen las mismas reglas que las de los bancos (repetición, las que terminan solas, saltarlas con un botón, volumen con el menú de opciones abierto). Se ha comprobado con la imagen de disco `Dogs of War (1989)(Elite)[cr].adf` y con el paquete de WHDLoad de DJ Mike (v2.1). El controlador avanza a los 50,4 Hz del temporizador CIA del Amiga, así que va un 0,75 % más rápido que las grabaciones hechas a 50 Hz exactos.

## Movimiento y latencia
La **interpolación de fotogramas** (activada por defecto) muestra los fotogramas intermedios entre los 25 pasos lógicos del propio juego. El **suavizado subpíxel** dibuja los sprites en su posición intermedia exacta en lugar de redondearla a un píxel entero (no añade fotogramas).

Con la interpolación **desactivada**, cada fotograma del juego se muestra tal cual y el retardo es mucho menor, a costa de tirones (60 Hz no es múltiplo de 25, así que los fotogramas alternan entre 2 y 3 refrescos). La **Velocidad del juego** elimina esos tirones:
*Original* mantiene 25 fps; *Ajustar al refresco* ejecuta el juego a la frecuencia de fotogramas que divide la frecuencia de refresco (60 Hz: velocidad 1,2×, 30 fotogramas lógicos por segundo, cada uno exactamente 2 refrescos; 144 Hz: 48 VBL/s; 100 Hz: 50, exactamente el original). La música y las muestras mantienen su velocidad normal.

**Opciones de latencia** (Latencia):
- **Margen de emulación** (`latency`, por defecto 3,6 fotogramas; Re Pág/Av Pág mientras juegas): cuánto se adelanta la emulación a la pantalla. Por debajo de unos 3,6 hay que extrapolar la imagen y el scroll «rebota» al detenerse.
- **Lectura rápida de entrada**: el teclado y los mandos se leen unas 1000 veces por segundo en su propio hilo en lugar de una vez por fotograma de pantalla (hasta 16 ms tarde).
- **Audio de baja latencia**: búferes pequeños del dispositivo (unos 10 ms a través del mezclador de Windows); el sonido se mantiene sincronizado con la imagen y su retardo total sigue al margen de emulación. El **Ajuste de sincronía del audio** (−100…100 ms) desplaza el sonido más tarde (positivo) o más pronto (negativo) si no cuadra en tu PC. Si no se puede abrir la nueva salida, se mantiene la normal.

## Packs gráficos
**El volcado.** `assets/original/` es un volcado completo de los gráficos del juego, tomado directamente de los datos que el juego descomprime en la RAM, como hojas PNG editables en orden canónico, con un `index.json` (número de fotograma, hash del contenido, dirección de memoria y formato de datos de cada celda) y su propio `README.txt`.
El programa lo genera solo la primera vez que arranca (juega al juego con entradas guionizadas: intro, título, mapa, tienda y las 12 misiones; unos pocos segundos). Borra la carpeta para generarlo de nuevo.

| Carpeta | Contenido |
|---|---|
| `sprites/` | `player`, `enemy_1`/`enemy_2`, `shots` + `shots_b`, `fx`, `boom`, `turrets`, `vehicle_a..d`, `bullets`. Una celda por fotograma, cada una con un margen transparente de 4 px para sombras y brillos suaves |
| `tiles/` | `ground_N` (bloques de 64×32, también las texturas de las secciones de scroll horizontal) y `objects_N` (tiles de objetos de 16×16) para cada uno de los 3 conjuntos de tiles |
| `screens/` | imágenes fijas por capas: `intro_jungle`, `intro_soldier`, `title_logo`, `map`, `shop`, `hud_left`, `hud_right` (+ capas de índices `.idx.png`) |
| `levels/`, `reference/` | cada nivel vertical ensamblado y la fuente de 8×8; solo de referencia |

**Crear un pack.** Crea una carpeta junto al volcado (p. ej. `assets/mod/`) y copia en ella, con la misma ruta relativa y el mismo nombre, solo las hojas que quieras cambiar. Edítalas en cualquier editor de pixel art en RGBA
(cualquier número de colores, alfa suave; conserva el tamaño de la hoja o un múltiplo entero de él). Una carpeta de pack en `assets/` se usa automáticamente, o elígela con **Pack gráfico**; **F9** la recarga mientras juegas. Solo se usan las celdas que difieren del volcado; todo lo demás se dibuja con los gráficos originales.

**El pack de ejemplo `mod`.** Es el pack que se usa por defecto. Contiene imágenes del propio juego, así que no se reparte: el programa lleva solo lo que el pack *cambia* (las posiciones y los valores nuevos de los píxeles cambiados) y, la primera vez que arranca, justo después de hacer el volcado, crea `assets/mod/` copiando el volcado y aplicando esas diferencias. Si el volcado no es aquel del que se tomaron las diferencias, no escribe nada (el registro lo dice). Solo se crea si la carpeta no existe, así que un pack con ese nombre que edites nunca se sobrescribe; bórralo para recuperar el de ejemplo.

**Cómo funciona.** Los gráficos del juego son planos de bits de 16 colores, así que una imagen de 256 colores no se puede volver a escribir en su memoria. En su lugar, el presentador reconoce cada gráfico por su *contenido* (el mismo dibujo de índices de color es el mismo gráfico en cualquier misión) y dibuja tu PNG en el mismo lugar, con la misma animación y la interpolación a 60 fps. Las pantallas son capas que reemplazan solo los píxeles aún iguales a los de la capa original, de modo que los textos, cursores y marcadores los sigue dibujando el juego. Los fundidos de paleta también oscurecen los reemplazos.
No se reemplazan: los textos y dígitos, el icono del arma / contadores / vidas de los paneles laterales y los raros sprites cortados por el borde de la pantalla.

## Correcciones del juego
Activadas por defecto; `enemy_script_fix: false` ejecuta el juego exactamente como era. No se modifica ningún fichero del juego.
- **Script de enemigos** (`$B0B8`): cuando el contador de un enemigo llega a 0 la rutina carga la orden siguiente y **vuelve sin mover al enemigo ese fotograma**, así que cada orden (disparar, girar, cambiar de animación) pierde un fotograma de movimiento. Imperceptible a 25 fps en un Atari; a 60 fps se nota como microtirones (también ocurre en Hatari). El parche convierte el `RTS` de `$B13E` en un `BRA.B` a `$B0C6`. La duración de las órdenes no cambia; los enemigos recorren ~1 px más por orden.
- **Controlador de sonido**: mientras suena un efecto muestreado, el controlador deja de escribir los registros de los canales A y B de la música y el registro de ruido. Se parchean tres saltos condicionales (`$41EE2`, `$41EF8`, `$41F32`) para que la música siga sonando, y las escrituras de registros del propio efecto van a un canal de síntesis aparte.
- **Explosiones en niveles de scroll horizontal**: el paso del scroll horizontal (`$49A0`) olvida la lista de explosiones (`$1472`), así que las explosiones y la gran bola de fuego se quedaban fijas en pantalla mientras el escenario se desplazaba. Un gancho justo antes del `RTS` de esa rutina añade el paso que falta.
- `scroll_fix` estabiliza la presentación del scroll horizontal (véase [Referencia de configuración](#referencia-de-configuración)).

## Guardado
El juego original no tiene función de guardado, así que el port almacena instantáneas completas de la máquina en `saves/`. Usa **Juego → Ranura de guardado / Guardar partida / Cargar partida** (3 ranuras, con fecha) desde el mapa, la tienda o en mitad de una misión.
Lo que siempre se guarda es el **mapa anterior a la misión actual** (con el dinero y las misiones completadas en ese momento) y al cargar se vuelve a ese mapa. **Volver al mapa de misiones** hace lo mismo sin ranura.

## Ficheros y carpetas
```
dowport.exe          el programa
original\DOW         datos de disco duro (CRC32 de referencia 6703B50F)            — o
original\Dogs of War (1989)(Elite)[cr Replicants][t].st  imagen Replicants (CRC32 F6E84D7A)
data\languages\      los textos de los menús, un fichero XML por idioma (english.xml, spanish.xml)
default.json         opciones de fábrica (se leen si falta options.json o con «Restaurar opciones por defecto»)
options.json         tus opciones (se escribe al cerrar el menú)
shaders\             shaders .glsl externos (de la colección de RetroArch, véase Shaders y licencias)
music\               bancos de música (una subcarpeta cada uno)
assets\original\    volcado de gráficos (se crea en el primer arranque)
assets\<pack>\       packs gráficos (p. ej. assets\mod)
saves\               ranuras de guardado (.dows) e informes de fallo
error.log            diagnóstico: sucesos inusuales, cortes de audio
```

## Referencia de configuración
`options.json` lo escribe el menú. Si no existe, las opciones salen de `default.json` (o de un antiguo `opciones.json`). Las claves que no están en el menú se pueden editar a mano y surten efecto en el siguiente arranque:

| Clave | Significado |
|---|---|
| `enemy_script_fix` | corrección del microtirón de los enemigos (activada por defecto) |
| `scroll_fix` | estabiliza el scroll horizontal |
| `latency` / `latency_nointerp` | margen de emulación en fotogramas (0,5–6; por defecto 3,6 / 0,5) |
| `extrapolate`, `filter_x`, `filter_y`, `residual_layer` | detalles del presentador |
| `frame_interpolation`, `subpixel_smoothing`, `game_speed_match` | sección Movimiento |
| `language` | idioma de los menús: `"en"` o `"es"` (el código de un fichero de `data\languages`) |
| `loading_seconds` | segundos que el texto del cargador (pantalla de copyright) permanece en pantalla al arrancar, entre su fundido de entrada y su fundido de salida (por defecto 3; 0 = sin espera) |
| `fullscreen`, `aspect`, `filter`, `preset`, `external`, `params`, `shader_source` | pestaña Vídeo (`params` = valores del shader; `shader_source` 0 = escalado, 1 = 320x200 promediado, 2 = 320x200 exacto) |
| `sound`, `volume`, `volume_mp3`, `volume_chip_music`, `volume_samples`, `volume_chip_fx` | volúmenes |
| `multichannel_sfx`, `stereo_pan`, `mp3_music`, `music_pack` | sección Sonido (`mp3_music` falso = la música del propio Atari ST; si no, `music_pack` es el banco, `@amiga` para el disco Amiga) |
| `fast_input`, `low_latency_audio`, `audio_sync_trim_ms` | sección Latencia |
| `graphics_pack` | pack gráfico elegido |
| `pad_dual_stick` | modo doble stick: el derecho apunta (por defecto `true`) |
| `pad_aim_autofire` | el stick derecho también mantiene el disparo mientras está pulsado (por defecto `true`) |
| `key_up`, `key_fire`, … | teclas como códigos de tecla virtual de Windows (Ctrl = 17) |
| `pad_fire`, … | botones del mando por nombre: `"A"`, `"RT"`, `"Start"`…, `"none"` |

## Solución de problemas
- **«No se encuentran los datos del juego»** (la pantalla que muestra el juego cuando no tiene con qué arrancar): para Windows o una compilación Linux independiente, coloca `DOW` (CRC32 de referencia `6703B50F`) o una imagen `.st` con CRC32 `F6E84D7A` directamente en `original\` / `original/`. La AppImage de Linux lee cualquiera de los ficheros desde `$XDG_DATA_HOME/dogs-of-war/original/` (normalmente `~/.local/share/dogs-of-war/original/`) o usa por defecto su `original/DOW` incluido.
- **No hay sonido en Linux**: deja `SDL_AUDIODRIVER` sin definir para que SDL seleccione un backend disponible (normalmente el servicio compatible con PulseAudio del escritorio, incluido PipeWire, o ALSA). `error.log` muestra el driver seleccionado.
- **El sonido crepita o se retrasa**: sube el margen de emulación (Re Pág) o desactiva *Audio de baja latencia*; `error.log` lista los cortes de audio.
- **Tirones a 60 Hz**: deja activada la *Interpolación de fotogramas*, o usa *Velocidad del juego → Ajustar al refresco* con la interpolación desactivada.
- **Un pack gráfico no hace nada**: solo reemplaza las celdas que difieren de `assets/original/`; borra esa carpeta para regenerar el volcado y comprueba los nombres y tamaños de las hojas.
- **Si el estado del juego se corrompe** (salta a código basura) el port vuelve automáticamente a una instantánea de unos segundos antes y escribe `saves/crashN_inicio.dows`, `crashN_entradas.txt` y `crashN_fin.dows` (la instantánea, tus entradas desde entonces y el estado corrupto) además de un informe en `error.log`.

## Cómo funciona
- **El juego**: su programa 68000 está traducido a C (`source/generated/`, una función C por rutina, ejecutándose como fibras cooperativas). Si alguna vez el juego salta a una dirección que no es código del juego (un estado corrupto) el port vuelve a una instantánea de unos segundos antes y lo registra (véase Solución de problemas).
- **La máquina** (`tos.c`, `runtime/machine.c`): un Atari STE con un mini-TOS (justo el GEMDOS/BIOS/XBIOS que necesita el juego), teclado y joystick IKBD/ACIA, timers del MFP y zonas de paleta por línea de escaneo. En cada arranque `boot.c` construye la memoria que deja el cargador original (`RUNME.TOS` y `HAGA`) cuando salta al juego. Todo el código 68000, el del cargador incluido, ya es C, así que la fuente original solo aporta los datos del juego; las pocas variables del cargador que lee el código están en el programa.
- **Captura de escena** (`scene.c`): para cada fotograma lógico registra el fondo (búfer circular de scroll), el HUD y cada objeto dibujado (enemigos, jugador, balas, explosiones, vehículos…) con su posición, y mantiene un **atlas de sprites**.
- **Presentador** (`render.c`, `present.c`): dibuja cualquier instante entre dos fotogramas lógicos, con scroll y sprites en posiciones intermedias, filtros del movimiento de los enemigos y estabilización del scroll.
- **Salida**: `video.c` (Win32 + OpenGL 3.3), `ym.c`, `mixer.c`, `mp3.c` (minimp3 / stb_vorbis / lector WAV incluidos), `audioout.c` (waveOut / WASAPI), `menu.c` (`port/ui2d.c` portable), `input.c` (XInput), `cfg.c`, `gfxpack.c`, `dump.c`.
- **Verificación**: la traducción se comprobó contra un emulador 68000 independiente, instrucción por instrucción y fotograma a fotograma, en las 12 misiones (los 4 MB de RAM completos, los registros de sonido y la paleta).

## Compilación desde el código fuente
Todo está en `source/` (véase `source/README.md`). En Windows, instala Zig, MinGW-w64 o Clang y ejecuta `source\build.bat`; escribe `build\dowport.exe`. En Debian/Ubuntu Linux, instala `build-essential pkg-config libsdl2-dev` y ejecuta `bash source/build-linux.sh`; escribe `build/dowport`. En un Mac con Apple Silicon, con las herramientas de línea de comandos de Xcode y el `SDL2.framework` oficial en `mac-deps/`, ejecuta `bash source/build-mac.sh` y `bash source/package-mac.sh` (escribe `build-mac/dowport` y la `.app` en `dist/`); las versiones publicadas las compila `.github/workflows/mac.yml`. Lo que es solo para Mac está entre `#ifdef __APPLE__`, así que los programas de Windows y Linux no cambian.

## Estado
Funciona: arranque desde los ficheros originales, título, menús, mapa de misiones, tienda y las 12 misiones con interpolación a 60 fps en Windows y Linux. Las compilaciones x64 de ambas plataformas están disponibles en la [última versión](https://github.com/voodatari/Dogs-of-War-Atari-ST-Recomp/releases/latest), junto a una compilación para macOS (Apple Silicon) aún sin probar en un Mac real.

Créditos: Claude Sonnet 5.5 y VooD.
